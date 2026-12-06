// Translate Berkeley Yacc tables to the historical Caml Heavy parser ABI.
#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

namespace fs = std::filesystem;
using Table = std::vector<int>;
using Tables = std::map<std::string, Table>;
static constexpr auto multiline = std::regex::ECMAScript | std::regex::multiline;
static void require(bool condition, const std::string &message) {
    if (!condition) throw std::runtime_error(message);
}
static std::string read(const fs::path &path) {
    std::ifstream stream(path, std::ios::binary);
    require(bool(stream), "cannot open " + path.string());
    std::ostringstream contents; contents << stream.rdbuf();
    require(!stream.bad(), "cannot read " + path.string());
    std::string result = contents.str(), normalized;
    for (size_t i = 0; i < result.size(); ++i) {
        require(result[i] != 0, "NUL in input " + path.string());
        if (result[i] == '\r') {
            normalized += '\n';
            if (i+1 < result.size() && result[i+1] == '\n') ++i;
        } else normalized += result[i];
    }
    return normalized;
}
static void write(const fs::path &path, const std::string &text) {
    std::ofstream stream(path, std::ios::binary);
    require(bool(stream), "cannot create " + path.string());
    stream << text; stream.close();
    require(bool(stream), "cannot write " + path.string());
}
static int integer(const std::string &text) {
    size_t end; long long value = std::stoll(text, &end);
    require(end == text.size() && value >= INT_MIN && value <= INT_MAX, "integer out of range");
    return int(value);
}
static std::string trim(std::string text) {
    auto first = text.find_first_not_of(" \t\n\r\f\v");
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(" \t\n\r\f\v")-first+1);
}
static std::string replace(const std::string &text, const std::regex &pattern,
                           const std::function<std::string(const std::smatch &)> &replacement) {
    std::string result; size_t end = 0;
    for (std::sregex_iterator at(text.begin(), text.end(), pattern), last; at != last; ++at) {
        const auto &match = *at;
        result.append(text, end, size_t(match.position())-end);
        result += replacement(match); end = size_t(match.position()+match.length());
    }
    result.append(text, end, std::string::npos); return result;
}
static std::string assign_tokens(const std::string &grammar) {
    size_t separator = grammar.find("%%");
    require(separator != std::string::npos, "missing Yacc grammar separator");
    std::istringstream header(grammar.substr(0, separator)); std::string line, result;
    std::map<std::string, int> assigned; int next = 269;
    const std::regex token("([A-Za-z_][\\w.]*)\\s*(\\d+)?");
    while (std::getline(header, line)) {
        if (line.rfind("%token ", 0) != 0) { result += line + "\n"; continue; }
        std::string declarations = line.substr(7);
        for (std::sregex_iterator at(declarations.begin(), declarations.end(), token), last; at != last; ++at) {
            std::string name = (*at)[1];
            if (assigned.count(name)) continue;
            int value = (*at)[2].matched ? integer((*at)[2]) : next;
            require(value < INT_MAX, "token number out of range");
            assigned[name] = value; next = std::max(next, value+1);
            result += "%token " + name + " " + std::to_string(value) + "\n";
        }
    }
    return result + "%%" + grammar.substr(separator+2);
}
struct Native {
    Tables tables; int final = 0, max_token = 0;
    const Table &operator[](const std::string &name) const { return tables.at(name); }
};
static Native arrays(const std::string &source) {
    Native result; std::smatch match; const std::regex number("-?[0-9]+");
    for (const char *name : {"yylhs", "yylen", "yydefred", "yydgoto", "yysindex", "yyrindex", "yygindex", "yytable", "yycheck"}) {
        std::regex pattern(std::string("\\b") + name + "\\[\\]\\s*=\\s*\\{");
        require(std::regex_search(source, match, pattern), std::string("Byacc output lacks ") + name);
        size_t start = size_t(match.position()+match.length()), end = source.find("};", start);
        require(end != std::string::npos, std::string("unterminated Byacc table ") + name);
        std::string contents = source.substr(start, end-start); Table values;
        for (std::sregex_iterator at(contents.begin(), contents.end(), number), last; at != last; ++at)
            values.push_back(integer(at->str()));
        result.tables[name] = std::move(values);
    }
    for (const char *name : {"YYFINAL", "YYMAXTOKEN"}) {
        require(std::regex_search(source, match, std::regex(std::string("#define\\s+") + name + "\\s+([0-9]+)")),
                std::string("Byacc output lacks ") + name);
        (std::string(name) == "YYFINAL" ? result.final : result.max_token) = integer(match[1]);
    }
    size_t states = result["yydefred"].size();
    require(states > 0 && states < INT_MAX && result["yysindex"].size() == states &&
            result["yyrindex"].size() == states && result["yygindex"].size() == result["yydgoto"].size() &&
            result["yycheck"].size() == result["yytable"].size() &&
            result["yylhs"].size() == result["yylen"].size() && result.final >= 0 && size_t(result.final) < states,
            "inconsistent Byacc table dimensions");
    require(result.max_token < INT_MAX, "token number out of range"); return result;
}
static int lookup(const Native &tables, int offset, int key) {
    long long index = static_cast<long long>(offset) + key;
    if (offset && index >= 0 && size_t(index) < tables["yycheck"].size() && tables["yycheck"][size_t(index)] == key)
        return tables["yytable"][size_t(index)];
    return INT_MIN;
}
static Tables convert(const Native &native) {
    int states = int(native["yydefred"].size()); Tables old;
    auto &check = old["yychk"]; check.assign(size_t(states), -32767);
    auto &action = old["yyact"]; auto &pact = old["yypact"]; auto &defaults = old["yydef"];
    auto &exceptions = old["yyexca"]; auto &pgo = old["yypgo"]; pgo.push_back(0);
    std::set<int> used_bases;
    auto incoming = [&](int state, int symbol) {
        require(state >= 0 && state < states, "Byacc target state out of range");
        require(check[size_t(state)] == -32767 || check[size_t(state)] == symbol,
                "Byacc merged states with different incoming symbols");
        check[size_t(state)] = symbol;
    };
    auto row = [&](const std::map<int, int> &values) {
        if (values.empty()) return -1000;
        int first = values.begin()->first, last = values.rbegin()->first;
        require(last < INT_MAX-1 && action.size() < size_t(INT_MAX-last-1), "parser action table is too large");
        int base = int(action.size())-first;
        while (used_bases.count(base) || base <= -1000) { action.push_back(0); ++base; }
        used_bases.insert(base); action.resize(action.size()+size_t(last-first)+1, 0);
        for (const auto &[key, value] : values) action.at(size_t(base+key)) = value;
        return base;
    };
    for (int state = 0; state < states; ++state) {
        int def = native["yydefred"][size_t(state)]; std::map<int, int> shifts, reductions;
        for (int token = 0; token <= native.max_token; ++token) {
            int target = lookup(native, native["yysindex"][size_t(state)], token);
            if (target != INT_MIN) { shifts[token] = target; incoming(target, token); }
            int rule = lookup(native, native["yyrindex"][size_t(state)], token);
            if (rule != INT_MIN) reductions[token] = rule;
        }
        pact.push_back(row(shifts));
        // Preserve classic prefix reductions when the enclosing lexer supplies >>.
        if (!def && !reductions.empty()) {
            std::map<int, int> counts; int best = 0;
            for (const auto &[token, rule] : reductions) { (void)token; ++counts[rule]; }
            for (const auto &[rule, count] : counts) if (count > best) { def = rule; best = count; }
        }
        if (state == native.final) reductions[0] = -1;
        for (auto at = reductions.begin(); at != reductions.end(); )
            if (at->second == def) at = reductions.erase(at); else ++at;
        if (!reductions.empty()) {
            defaults.push_back(-2); exceptions.insert(exceptions.end(), {-1, state});
            for (const auto &[token, rule] : reductions) exceptions.insert(exceptions.end(), {token, rule});
            exceptions.insert(exceptions.end(), {-2, def});
        } else defaults.push_back(def);
    }
    for (size_t nonterminal = 0; nonterminal < native["yydgoto"].size(); ++nonterminal) {
        int def = native["yydgoto"][nonterminal]; std::map<int, int> values{{0, def}};
        incoming(def, -int(nonterminal+1));
        for (int state = 0; state < states; ++state) {
            int target = lookup(native, native["yygindex"][nonterminal], state);
            if (target != INT_MIN) { values[state+1] = target; incoming(target, -int(nonterminal+1)); }
        }
        values.emplace(states, def); pgo.push_back(row(values));
    }
    if (exceptions.empty()) exceptions = {-1, -1, -2, 0};
    old["yyr1"].push_back(0);
    for (size_t rule = 1; rule < native["yylhs"].size(); ++rule) old["yyr1"].push_back(native["yylhs"][rule]+1);
    old["yyr2"] = native["yylen"]; return old;
}
static std::string translate(const std::string &grammar, const std::string &generated) {
    const std::regex separator("^%%\\s*$", multiline); std::vector<std::string> parts;
    size_t end = 0;
    for (std::sregex_iterator at(grammar.begin(), grammar.end(), separator), last; at != last; ++at) {
        parts.push_back(grammar.substr(end, size_t(at->position())-end)); end = size_t(at->position()+at->length());
    }
    parts.push_back(grammar.substr(end)); require(parts.size() == 3, "expected two Yacc grammar separators");
    const std::string caml_marker = "(* Caml part *)"; size_t marker = parts[2].find(caml_marker);
    require(marker != std::string::npos, "missing Caml grammar metadata");
    std::string lexical = parts[2].substr(0, marker), caml = parts[2].substr(marker+caml_marker.size()); std::smatch syntax;
    const std::regex syntax_pattern("let current_syntax = \"([A-Za-z_][A-Za-z_0-9]*)\";;");
    require(std::regex_search(lexical, syntax, syntax_pattern), "missing Caml grammar metadata");
    std::string name = syntax[1]; lexical = std::regex_replace(lexical, syntax_pattern, "");
    Native native = arrays(generated); Tables old = convert(native); std::ostringstream out;
    out << "directive open_env \"" << name << "\";;\nlet syntax_name = \"" << name << "\";;\n" << lexical;
    for (const char *key : {"yyexca", "yyact", "yypact", "yypgo", "yyr1", "yyr2", "yychk", "yydef"}) {
        out << "let " << key << " = [|\n"; const auto &values = old.at(key);
        for (size_t i = 0; i < values.size(); ++i) {
            out << values[i]; if (i+1 < values.size()) out << ';';
            if ((i+1) % 16 == 0 || i+1 == values.size()) out << '\n';
        }
        out << "|];;\n";
    }
    out << "let " << name << "_yytabs = (yyexca,yyact,yypact,yypgo,yyr1,yyr2,yychk,yydef);;\n"
        << "let " << name << "_yyact_vect = vector " << native["yylen"].size() << " of (fun () -> !yy_val);;\n";
    const std::regex cases("^case ([0-9]+):[ \t\r]*\n", multiline);
    const std::regex lines("^#line[^\n]*\n", multiline), values("yystack\\.l_mark\\[(-?[0-9]+)\\]"); size_t count = 0;
    for (std::sregex_iterator at(generated.begin(), generated.end(), cases), last; at != last; ++at) {
        std::string number = (*at)[1]; size_t start = size_t(at->position()+at->length());
        size_t end_action = generated.find("\nbreak;", start);
        require(end_action != std::string::npos, "unterminated semantic action " + number);
        std::string body = trim(std::regex_replace(generated.substr(start, end_action-start+1), lines, ""));
        require(body.size() >= 2 && body.front() == '{' && body.back() == '}', "unexpected semantic action " + number);
        body = replace(body.substr(1, body.size()-2), values, [](const std::smatch &match) {
            int index = integer(match[1]); require(index != INT_MIN, "semantic stack index out of range");
            return "(peek_val " + std::to_string(-index) + ")";
        });
        out << "vect_assign(" << name << "_yyact_vect," << number << ",(fun () -> Repr (" << body << ")));;\n"; ++count;
    }
    require(count > 0, "no semantic actions in Byacc output");
    out << "\nlet " << name << "_yyactions n = vect_item(" << name << "_yyact_vect,n) ();;\n"
        << "let " << name << "_lsyntax =\n (" << name << "_strings," << name << "_double,\n"
        << "  (" << name << "_NUM," << name << "_INT," << name << "_FLOAT," << name << "_IDENT," << name << "_BOOL," << name << "_STRING,\n"
        << "   " << name << "_INFIX," << name << "_CHAR," << name << "_EOF," << name << "_BIGINT," << name << "_RATIO," << name << "_DYN),\n"
        << "  (" << name << "_strdelim," << name << "_cmndelim)," << name << "_sub_syntaxes);;\n"
        << "let " << name << "_psyntax = (" << name << "_yyactions," << name << "_yytabs," << old["yyact"].size() << ");;\n"
        << "let " << name << "_syntax = CAML_system_make_Syntax\n (\"" << name << "\"," << name << "_syntax_flag," << name << "_lsyntax," << name << "_psyntax);;\n"
        << "add_syntax (make_parser " << name << "_syntax_type " << name << "_syntax);();;\n" << caml;
    return out.str();
}
struct Temporary {
    fs::path path;
    Temporary() {
        std::string pattern = (fs::temp_directory_path() / "caml-yacc-XXXXXX").string();
        std::vector<char> writable(pattern.begin(), pattern.end()); writable.push_back(0);
        require(mkdtemp(writable.data()) != nullptr, "cannot create parser staging directory"); path = writable.data();
    }
    ~Temporary() { std::error_code error; fs::remove_all(path, error); }
};
static void byacc(const fs::path &source, const fs::path &output, bool verbose) {
    std::string input = source.string(), target = output.string();
    std::vector<char *> arguments{const_cast<char *>("byacc"), const_cast<char *>("-o"), target.data()};
    if (verbose) arguments.push_back(const_cast<char *>("-v"));
    arguments.push_back(input.data()); arguments.push_back(nullptr);
    pid_t child = fork(), waited; int status;
    require(child >= 0, "cannot start Byacc");
    if (!child) { execvp("byacc", arguments.data()); std::cerr << "camlyacc: cannot execute Byacc: " << strerror(errno) << '\n'; _exit(127); }
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    require(waited > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0, "Byacc failed");
}
static void publish(const fs::path &target, const std::string &text) {
    std::string pattern = target.string() + ".tmp.XXXXXX"; std::vector<char> path(pattern.begin(), pattern.end()); path.push_back(0);
    int fd = mkstemp(path.data()); require(fd >= 0, "cannot create output for " + target.string());
    int error = 0; size_t offset = 0;
    while (offset < text.size()) {
        ssize_t count = ::write(fd, text.data()+offset, text.size()-offset);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) { error = errno ? errno : EIO; break; }
        offset += size_t(count);
    }
    if (!error && fsync(fd)) error = errno;
    if (close(fd) && !error) error = errno;
    if (!error && rename(path.data(), target.c_str())) error = errno;
    if (error) { unlink(path.data()); throw std::runtime_error("cannot publish output: " + std::string(strerror(error))); }
}
int main(int argc, char **argv) {
    try {
        bool verbose = false; std::string name;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "-v") verbose = true;
            else if ((arg == "-h" || arg == "--help") && argc == 2) { std::cout << "usage: camlyacc [-v] NAME\n"; return 0; }
            else { require(name.empty() && !arg.empty() && arg.front() != '-', "usage: camlyacc [-v] NAME"); name = arg; }
        }
        require(!name.empty(), "usage: camlyacc [-v] NAME");
        std::string grammar = read(fs::absolute(name + ".ly")); Temporary stage;
        auto source = stage.path / "grammar.ly", output = stage.path / "parser.c";
        write(source, assign_tokens(grammar)); byacc(source, output, verbose);
        publish(name + "_mly.ml", translate(grammar, read(output))); return 0;
    } catch (const std::exception &error) { std::cerr << "camlyacc: " << error.what() << '\n'; return 1; }
}
