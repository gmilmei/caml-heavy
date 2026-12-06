# Wrap only verbatim examples in build copies; preserve every source archive.
function replace(text, needle, replacement,    result, pos) {
    result = ""
    while ((pos = index(text, needle))) {
        result = result substr(text, 1, pos - 1) replacement
        text = substr(text, pos + length(needle))
    }
    return result text
}
/^[ \t]*\\begin\{document\}/ { print; print "\\sloppy"; next }
/^[ \t]*\\begin\{verbatim\}/ { verbatim = 1; print; next }
/^[ \t]*\\end\{verbatim\}/ { verbatim = 0; print; next }
verbatim && length($0) > 64 {
    line = $0
    prefix = ""
    while (length(prefix line) > 64) {
        width = 64 - length(prefix)
        cut = width
        for (i = width; i > 8; --i)
            if (substr(line, i, 1) == " ") { cut = i; break }
        print prefix substr(line, 1, cut)
        line = substr(line, cut + 1)
        prefix = "    "
    }
    print prefix line
    next
}
{
    line = $0
    if (!verbatim) {
        line = replace(line, "\\begin{tabular}", "\\begingroup\\footnotesize\\setlength{\\tabcolsep}{3pt}\\begin{tabular}")
        line = replace(line, "\\end{tabular}", "\\end{tabular}\\endgroup")
    }
    print line
}
