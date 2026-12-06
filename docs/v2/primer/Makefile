DOCUMENTS := Primer.ml
PDFS := primer.pdf
# Self-contained PDF build with latexmk and pdflatex.
SHELL := /bin/sh
DOC_TOOLS := $(CURDIR)
WORK := $(CURDIR)/.build
INPUTS := $(wildcard *.tex *.sty *.ml *.ps *.box *.bitmap)

.PHONY: all prepare clean
all: $(PDFS)

prepare:
	@set -eu; rm -rf "$(WORK)"; mkdir -p "$(WORK)"; \
	cp $(INPUTS) "$(WORK)/"; \
	find "$(WORK)" -type f -name '*.tex' | while IFS= read -r file; do \
	  gawk -f "$(DOC_TOOLS)/wrap-verbatim.awk" "$$file" | \
	    sed -e '/^[[:space:]]*\\documentstyle\[/s/]{/,graphicx]{/' \
	      -e 's/\\include{\([^}]*\)\.idx}/\\clearpage\\input{\1.ind}\\clearpage/' \
	      -e 's/\\include{\([^}]*\)\.glo}/\\clearpage\\input{\1.gls}\\clearpage/' \
	      -e 's/\\input{\([^}]*\)\.idx.tex}/\\input{\1.ind}/' > "$$file.tmp"; \
	  mv "$$file.tmp" "$$file"; \
	done; \
	for name in $(DOCUMENTS); do \
	  : > "$(WORK)/$$name.ind"; : > "$(WORK)/$$name.gls"; \
	done

$(WORK)/%.pdf: prepare
	cd "$(WORK)" && CAML_DOC_INDEX="$(DOC_TOOLS)/index.awk" \
	  latexmk -pdf -r "$(DOC_TOOLS)/latexmkrc" \
	  -interaction=nonstopmode -halt-on-error "$*.tex"

define publish_pdf
	@set -eu; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	cp "$<" "$$temporary"; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"
	@printf 'Built %s\n' "$(CURDIR)/$@"
endef

clean:
	rm -rf "$(WORK)"

primer.pdf: $(WORK)/Primer.ml.pdf
	$(publish_pdf)
