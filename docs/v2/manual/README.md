# Caml V2.6.1 manual

This self-contained directory holds the LaTeX sources and finished `manual.pdf` and `interface.pdf`.
Run `make` here to rebuild; run `make clean` to remove `.build/` while preserving
the finished PDFs. The directory can be copied elsewhere and built independently.
All required Make rules, index/glossary helpers and configuration are local.

Requirements: latexmk, pdfLaTeX, GNU awk, Make and Ghostscript, plus standard Unix tools.
`latexmk` runs `pdflatex` directly. Indexes and glossaries are rebuilt as dependencies.
Historical PostScript figures are converted to PDF using their supplied crop boxes.

The `.ml.tex` files preserve historical Caml examples and their output and are
required build inputs. Original masters and companion examples are retained;
examples are not executed. Historical auxiliary files, DVI/PS manuals,
temporary files, the tar archive and obsolete scripts have been removed.
Changes for modern TeX and line wrapping affect build copies, not chapter sources.
