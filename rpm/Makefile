# Invoke with make -C rpm from the project root.
RPMBUILD ?= rpmbuild
RPMSPEC ?= rpmspec
RPMBUILD_FLAGS ?=
PROJECT_ROOT := $(abspath ..)
TOPDIR ?= $(PROJECT_ROOT)/build/rpm
SPEC := $(CURDIR)/caml-heavy.spec
VERSION := $(shell $(RPMSPEC) -q --srpm --qf '%{VERSION}' '$(SPEC)')
SOURCE := $(TOPDIR)/SOURCES/caml-heavy-$(VERSION).tar.xz
SOURCE_DATE_EPOCH ?= 0
shell_quote = '$(subst ','"'"',$(1))'

.PHONY: all rpm srpm source lint clean help
all: rpm

# -ba produces both the binary RPM and a rebuildable source RPM.
rpm: source
	$(RPMBUILD) -ba --define $(call shell_quote,_topdir $(TOPDIR)) --define $(call shell_quote,_tmppath $(TOPDIR)/tmp) $(RPMBUILD_FLAGS) $(call shell_quote,$(TOPDIR)/SPECS/caml-heavy.spec)

srpm: source
	$(RPMBUILD) -bs --define $(call shell_quote,_topdir $(TOPDIR)) --define $(call shell_quote,_tmppath $(TOPDIR)/tmp) $(RPMBUILD_FLAGS) $(call shell_quote,$(TOPDIR)/SPECS/caml-heavy.spec)

# Always refresh the snapshot. Never import an existing image, cached modules,
# installed Le-Lisp binaries/headers, logs, or generated documentation scratch.
source:
	@set -eu; for directory in BUILD BUILDROOT RPMS SOURCES SPECS SRPMS tmp; do \
		mkdir -p $(call shell_quote,$(TOPDIR))/"$$directory"; \
	done; \
	chmod 700 $(call shell_quote,$(TOPDIR)/tmp); \
	touch $(call shell_quote,$(TOPDIR)/.caml-heavy-rpm-build); \
	cp -- $(call shell_quote,$(SPEC)) $(call shell_quote,$(TOPDIR)/SPECS/caml-heavy.spec); \
	temporary=$(call shell_quote,$(SOURCE)).tmp.$$$$; \
	trap 'rm -f -- "$$temporary"' 0; \
	tar --sort=name --owner=0 --group=0 --numeric-owner \
		--mtime=$(call shell_quote,@$(SOURCE_DATE_EPOCH)) \
		--exclude=__pycache__ --exclude='*.pyc' --exclude=.build \
		--exclude=runtime/lelisp/bin --exclude=runtime/lelisp/include \
		--exclude=runtime/lelisp/SHA256SUMS \
		--exclude=runtime/installed \
		--transform=$(call shell_quote,s|^|caml-heavy-$(VERSION)/|) \
		-cJf "$$temporary" -C $(call shell_quote,$(PROJECT_ROOT)) \
		README.md COPYRIGHT VERSION Makefile bin src lib examples man docs runtime tests rpm; \
	chmod 644 "$$temporary"; mv -f -- "$$temporary" $(call shell_quote,$(SOURCE)); \
	printf 'Created %s\n' $(call shell_quote,$(SOURCE))

lint:
	$(RPMSPEC) --parse $(call shell_quote,$(SPEC)) > /dev/null
	rpmlint $(call shell_quote,$(SPEC))

clean:
	@test -f $(call shell_quote,$(TOPDIR)/.caml-heavy-rpm-build) || { \
		printf '%s\n' 'Refusing to clean an unrecognized RPM build directory.' >&2; exit 1; }
	@set -eu; for directory in BUILD BUILDROOT RPMS SOURCES SPECS SRPMS tmp; do \
		rm -rf -- $(call shell_quote,$(TOPDIR))/"$$directory"; \
	done

help:
	@printf '%s\n' \
		'make -C rpm             Build binary and source RPMs' \
		'make -C rpm srpm        Build only the source RPM' \
		'make -C rpm source      Refresh the clean source snapshot' \
		'make -C rpm lint        Parse and lint the SPEC file' \
		'make -C rpm clean       Remove this package build and RPM outputs' \
		'TOPDIR=...              Override the default ../build/rpm workspace' \
		'RPMBUILD_FLAGS=...      Pass additional options to rpmbuild'
