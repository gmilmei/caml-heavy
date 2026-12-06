# Rebuild the historical LaTeX index/glossary files without running Caml V2.
function breakable(term,    text, result, c, k) {
    if (substr(term, 1, 5) != "\\verb" || substr(term, 6, 1) != substr(term, length(term), 1))
        return term
    text = substr(term, 7, length(term) - 7)
    result = "{\\tt "
    for (k = 1; k <= length(text); ++k) {
        c = substr(text, k, 1)
        if (c == "\\") result = result "{\\char92}"
        else if (c == "^") result = result "{\\char94}"
        else if (c == "~") result = result "{\\char126}"
        else if (c ~ /[#$%&_{}]/) result = result "\\" c
        else result = result c
    }
    return result "}"
}
/^\\(index|glossary)entry\{/ {
    term = $0
    sub(/^\\[a-z]+entry\{/, "", term)
    sub(/\}\{[^{}]*\}$/, "", term)
    page = $0
    sub(/^.*\}\{/, "", page)
    sub(/\}$/, "", page)
    entries[term][page] = 1
}
END {
    if (kind == "index") print "\\begin{theindex}"
    else print "\\chapter*{GLOSSARY}\n\\section*{CAML predefined values}\n\\markboth{GLOSSARY}{GLOSSARY}\n\\begin{trivlist}"
    count = asorti(entries, terms, "@ind_str_asc")
    for (i = 1; i <= count; ++i) {
        term = terms[i]
        n = asorti(entries[term], pages, "@ind_num_asc")
        numbers = ""
        for (j = 1; j <= n; ++j) numbers = numbers (j > 1 ? ", " : "") pages[j]
        if (kind == "index") printf "\\item{%s} \\dotfill {%s}\n", term, numbers
        else printf "\\item[] %s \\dotfill {%s}\n", breakable(term), numbers
    }
    print kind == "index" ? "\\end{theindex}" : "\\end{trivlist}"
}
