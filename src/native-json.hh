// Small strict JSON reader/writer for native port metadata; no external library.
#ifndef CAML_NATIVE_JSON_HH
#define CAML_NATIVE_JSON_HH
#include <cctype>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace caml {
inline size_t utf8_width(const std::string &text, size_t position) {
    unsigned char lead = static_cast<unsigned char>(text[position]);
    if (lead < 128) return 1;
    size_t width = lead >= 0xc2 && lead <= 0xdf ? 2 : lead >= 0xe0 && lead <= 0xef ? 3 : lead >= 0xf0 && lead <= 0xf4 ? 4 : 0;
    if (!width || text.size()-position < width) return 0;
    unsigned value = lead & ((1u << (7-width))-1);
    for (size_t i = 1; i < width; ++i) {
        unsigned char byte = static_cast<unsigned char>(text[position+i]);
        if ((byte & 0xc0) != 0x80) return 0;
        value = (value << 6) | (byte & 63);
    }
    if ((width == 2 && value < 128) || (width == 3 && value < 2048) || (width == 4 && value < 65536) ||
        value > 0x10ffff || (value >= 0xd800 && value <= 0xdfff)) return 0;
    return width;
}
struct Json {
    enum Kind { Null, String, Number, Boolean, Object, Array } kind = Null;
    std::string text;
    std::map<std::string, Json> object;
    std::vector<Json> array;
    static Json string(std::string value) { Json out; out.kind = String; out.text = std::move(value); return out; }
    static Json number(std::string value) { Json out; out.kind = Number; out.text = std::move(value); return out; }
    const Json &at(const std::string &key) const {
        if (kind != Object || !object.count(key)) throw std::runtime_error("Missing JSON field: " + key);
        return object.at(key);
    }
    const std::string &string() const {
        if (kind != String) throw std::runtime_error("Expected a JSON string");
        return text;
    }
};
class JsonReader {
    const std::string &input; size_t position = 0;
    [[noreturn]] void fail() const { throw std::runtime_error("Invalid JSON at byte " + std::to_string(position)); }
    void whitespace() { while (position < input.size() && (input[position] == ' ' || input[position] == '\n' || input[position] == '\r' || input[position] == '\t')) ++position; }
    bool take(char byte) { if (position < input.size() && input[position] == byte) { ++position; return true; } return false; }
    unsigned word() {
        unsigned result = 0;
        for (int i = 0; i < 4; ++i) {
            if (position == input.size()) fail();
            unsigned char byte = static_cast<unsigned char>(input[position++]);
            unsigned digit = byte >= '0' && byte <= '9' ? byte-'0' : byte >= 'a' && byte <= 'f' ? byte-'a'+10 : byte >= 'A' && byte <= 'F' ? byte-'A'+10 : 16;
            if (digit == 16) fail();
            result = result*16+digit;
        }
        return result;
    }
    static void utf8(std::string &out, unsigned value) {
        if (value < 128) out += char(value);
        else if (value < 2048) { out += char(0xc0 | value >> 6); out += char(0x80 | (value & 63)); }
        else if (value < 65536) { out += char(0xe0 | value >> 12); out += char(0x80 | ((value >> 6) & 63)); out += char(0x80 | (value & 63)); }
        else { out += char(0xf0 | value >> 18); out += char(0x80 | ((value >> 12) & 63)); out += char(0x80 | ((value >> 6) & 63)); out += char(0x80 | (value & 63)); }
    }
    std::string string() {
        if (!take('"')) fail();
        std::string out;
        while (position < input.size()) {
            unsigned char byte = static_cast<unsigned char>(input[position++]);
            if (byte == '"') return out;
            if (byte < 32) fail();
            if (byte != '\\') {
                size_t width = utf8_width(input, position-1); if (!width) fail();
                out.append(input, position-1, width); position += width-1; continue;
            }
            if (position == input.size()) fail();
            switch (input[position++]) {
            case '"': out += '"'; break; case '\\': out += '\\'; break; case '/': out += '/'; break;
            case 'b': out += '\b'; break; case 'f': out += '\f'; break; case 'n': out += '\n'; break;
            case 'r': out += '\r'; break; case 't': out += '\t'; break;
            case 'u': {
                unsigned value = word();
                if (value >= 0xd800 && value <= 0xdbff) {
                    if (!take('\\') || !take('u')) fail();
                    unsigned low = word(); if (low < 0xdc00 || low > 0xdfff) fail();
                    value = 0x10000 + ((value-0xd800) << 10) + low-0xdc00;
                } else if (value >= 0xdc80 && value <= 0xdcff) {
                    // Match Python's Unix filename surrogateescape convention.
                    out += char(value-0xdc00); break;
                } else if (value >= 0xdc00 && value <= 0xdfff) fail();
                utf8(out, value); break;
            }
            default: fail();
            }
        }
        fail();
    }
    Json value(unsigned depth) {
        if (depth > 64) fail();
        whitespace(); if (position == input.size()) fail();
        Json out;
        if (input[position] == '"') return Json::string(string());
        if (take('{')) {
            out.kind = Json::Object; whitespace(); if (take('}')) return out;
            do {
                whitespace(); std::string key = string(); whitespace(); if (!take(':')) fail();
                Json item = value(depth+1);
                if (!out.object.emplace(std::move(key), std::move(item)).second) fail();
                whitespace(); if (take('}')) return out;
            } while (take(','));
            fail();
        }
        if (take('[')) {
            out.kind = Json::Array; whitespace(); if (take(']')) return out;
            do { out.array.push_back(value(depth+1)); whitespace(); if (take(']')) return out; } while (take(','));
            fail();
        }
        for (const char *literal : {"true", "false", "null"}) {
            std::string word = literal;
            if (input.compare(position, word.size(), word) == 0) {
                position += word.size(); out.kind = word == "null" ? Json::Null : Json::Boolean; out.text = word; return out;
            }
        }
        size_t start = position; take('-');
        auto digit = [&]() { return position < input.size() && input[position] >= '0' && input[position] <= '9'; };
        if (!take('0')) { if (!digit() || input[position] == '0') fail(); while (digit()) ++position; }
        if (take('.')) { if (!digit()) fail(); while (digit()) ++position; }
        if (take('e') || take('E')) { if (!take('+')) take('-'); if (!digit()) fail(); while (digit()) ++position; }
        return Json::number(input.substr(start, position-start));
    }
public:
    explicit JsonReader(const std::string &text) : input(text) {}
    Json parse() { Json out = value(0); whitespace(); if (position != input.size()) fail(); return out; }
};
inline std::string json_quote(const std::string &text) {
    static const char hex[] = "0123456789abcdef";
    std::string out = "\"";
    for (size_t position = 0; position < text.size(); ++position) {
        unsigned char byte = static_cast<unsigned char>(text[position]);
        if (byte == '"' || byte == '\\') { out += '\\'; out += char(byte); }
        else if (byte < 32) { out += "\\u00"; out += hex[byte >> 4]; out += hex[byte & 15]; }
        else if (byte < 128) out += char(byte);
        else {
            size_t width = utf8_width(text, position);
            if (width) { out.append(text, position, width); position += width-1; }
            else { out += "\\udc"; out += hex[byte >> 4]; out += hex[byte & 15]; }
        }
    }
    return out + '"';
}
inline std::string json_dump(const Json &value) {
    if (value.kind == Json::String) return json_quote(value.text);
    if (value.kind == Json::Number || value.kind == Json::Boolean) return value.text;
    if (value.kind == Json::Null) return "null";
    std::string out = value.kind == Json::Object ? "{" : "["; bool first = true;
    auto item = [&](const std::string &text) { if (!first) out += ','; out += text; first = false; };
    if (value.kind == Json::Object) for (const auto &[key, child] : value.object) item(json_quote(key) + ':' + json_dump(child));
    else for (const auto &child : value.array) item(json_dump(child));
    return out + (value.kind == Json::Object ? '}' : ']');
}
}
#endif
