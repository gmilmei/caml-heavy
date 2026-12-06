PYTHON ?= python3
VERSION := $(strip $(file <VERSION))
CC = /usr/bin/gcc
CXX = /usr/bin/g++
LELISP_ROOT ?= /usr/lib64/lelisp
PREFIX ?= /usr/local
DESTDIR ?=
DISTFILE ?= build/caml-heavy-$(VERSION)-linux-x86_64.tar.xz
PACKAGE_FLAGS ?=
LELISP_INCLUDE ?= $(if $(wildcard runtime/lelisp/include/lelispc.h),$(CURDIR)/runtime/lelisp/include,$(LELISP_ROOT)/C/include)
shell_quote = '$(subst ','"'"',$(1))'
RUNTIME_CFLAGS = -std=c11 -Wall -Wextra -Werror -Wno-comment -O2 -fPIC -shared -DLLC64BITS -I$(call shell_quote,$(LELISP_INCLUDE))
LELISP_HEADERS = $(wildcard runtime/lelisp/include/*.h $(LELISP_INCLUDE)/*.h)

.PHONY: all image runtime runtime-bundle install dist test test-runtime test-base test-session test-gui test-sockets test-native-image test-bundled-runtime test-relocation test-install graphics docs

all: image

image: runtime build/caml-image
	build/caml-image

runtime: runtime-bundle build/caml build/caml-native build/caml-cache build/caml-base build/caml-graphics build/camlyacc build/caml-session build/statistics-runtime.so build/streams-runtime.so build/foreign-runtime.so build/session-runtime.so build/image-relocate.so

RUNTIME_BUNDLE = runtime/lelisp
RUNTIME_HEADERS = $(addprefix $(RUNTIME_BUNDLE)/include/,lelispc.h lldata.h llc.h)
runtime-bundle: $(RUNTIME_BUNDLE)/SHA256SUMS

$(RUNTIME_BUNDLE)/bin $(RUNTIME_BUNDLE)/include:
	mkdir -p "$@"

$(RUNTIME_BUNDLE)/bin/lelisp64bin: $(wildcard $(LELISP_ROOT)/C/lelisp64bin) | $(RUNTIME_BUNDLE)/bin
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	cp -- "$(LELISP_ROOT)/C/lelisp64bin" "$$temporary"; chmod 755 "$$temporary"; mv -f "$$temporary" "$@"

$(RUNTIME_BUNDLE)/include/%.h: $(wildcard $(LELISP_ROOT)/C/include/*.h) | $(RUNTIME_BUNDLE)/include
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	cp -- "$(LELISP_ROOT)/C/include/$*.h" "$$temporary"; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

$(RUNTIME_BUNDLE)/LICENSE: $(wildcard docs/provenance/lelisp-LICENSE.txt) | $(RUNTIME_BUNDLE)/bin
	cp -- docs/provenance/lelisp-LICENSE.txt "$@"
	chmod 644 "$@"

$(RUNTIME_BUNDLE)/SHA256SUMS: $(RUNTIME_BUNDLE)/bin/lelisp64bin $(RUNTIME_HEADERS) $(RUNTIME_BUNDLE)/LICENSE
	@set -e; cd "$(RUNTIME_BUNDLE)"; temporary="SHA256SUMS.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	sha256sum bin/lelisp64bin include/lelispc.h include/lldata.h include/llc.h LICENSE > "$$temporary"; \
	chmod 644 "$$temporary"; mv -f "$$temporary" SHA256SUMS

build:
	mkdir -p $@

build/caml-native: src/caml-native.c src/sha256.c src/sha256.h src/cache-directory.h Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) -std=c11 -Wall -Wextra -Werror -O2 src/caml-native.c src/sha256.c -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml-cache: src/caml-cache.c src/sha256.c src/sha256.h src/cache-directory.h Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) -std=c11 -Wall -Wextra -Werror -O2 src/caml-cache.c src/sha256.c -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/camlyacc: src/camlyacc.cc Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $< -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/sha256.o: src/sha256.c src/sha256.h Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) -std=c11 -Wall -Wextra -Werror -O2 -c $< -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml: src/caml.cc src/runtime-config.hh src/cache-directory.h Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $< -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml-base: src/caml-base.cc src/runtime-config.hh src/cache-directory.h src/native-json.hh Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 -pthread $< -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml-image: src/caml-image.cc src/runtime-config.hh src/cache-directory.h src/native-json.hh Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $< -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml-session: src/caml-session.cc src/native-json.hh src/runtime-config.hh src/cache-directory.h src/sha256.h build/sha256.o Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $< build/sha256.o -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml-package: src/caml-package.cc src/native-json.hh src/sha256.h build/sha256.o Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $< build/sha256.o -o "$$temporary"; \
	mv -f "$$temporary" "$@"

build/caml-graphics: src/caml-graphics.cc src/native-json.hh src/sha256.h build/sha256.o Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $< build/sha256.o -o "$$temporary"; \
	mv -f "$$temporary" "$@"

install: image build/caml-package
	build/caml-package --install --prefix $(call shell_quote,$(PREFIX)) --destdir $(call shell_quote,$(DESTDIR)) $(PACKAGE_FLAGS)

dist: image graphics build/caml-package
	build/caml-package --dist $(call shell_quote,$(DISTFILE)) $(PACKAGE_FLAGS)

build/statistics-runtime.so: src/statistics-runtime.c $(LELISP_HEADERS) Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) $(RUNTIME_CFLAGS) $< -o "$$temporary"; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

build/streams-runtime.so: src/streams-runtime.c $(LELISP_HEADERS) Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) $(RUNTIME_CFLAGS) $< -o "$$temporary"; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

build/foreign-runtime.so: src/foreign-runtime.c $(LELISP_HEADERS) Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) $(RUNTIME_CFLAGS) $< -o "$$temporary" -lffi -ldl; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

build/session-runtime.so: src/session-runtime.c $(LELISP_HEADERS) Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) $(RUNTIME_CFLAGS) $< -o "$$temporary" -ldl; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

build/image-relocate.so: src/image-relocate.c $(LELISP_HEADERS) Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) $(RUNTIME_CFLAGS) $< -o "$$temporary" -ldl; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

build/statistics-probe.so: tests/statistics-probe.c $(LELISP_HEADERS) Makefile | build
	@set -e; temporary="$@.tmp.$$$$"; trap 'rm -f "$$temporary"' 0; \
	$(CC) $(RUNTIME_CFLAGS) $< -o "$$temporary"; chmod 644 "$$temporary"; mv -f "$$temporary" "$@"

test-native-image: runtime build/caml-image
	sh tests/check-native-image.sh

test-base: runtime
	sh tests/check-base.sh

test-bundled-runtime: image
	$(PYTHON) tests/check-bundled-runtime.py

test-relocation: image
	$(PYTHON) tests/check-relocation.py

test-install: image build/caml-package
	$(PYTHON) tests/check-install.py

test-runtime: runtime
	$(PYTHON) tests/check.py

test: image
	sh tests/check-base.sh
	$(PYTHON) tests/check-layout.py
	$(PYTHON) tests/check-native-tools.py
	$(PYTHON) tests/check-native-cache.py
	$(PYTHON) tests/check-statistics.py
	$(PYTHON) tests/check-console.py
	$(PYTHON) tests/check-temporary-files.py
	sh tests/check-native-loading.sh
	$(PYTHON) tests/check-yacc.py
	$(PYTHON) tests/check-startup.py

test-session:
	$(PYTHON) tests/check-native-session.py
	sh tests/check-native-loading.sh tests/check-session.py

test-gui:
	$(PYTHON) tests/check-xlib.py
	$(PYTHON) tests/check-widgets.py

test-sockets:
	$(PYTHON) tests/check-xlib-sockets.py

graphics: runtime build/caml-graphics
	build/caml-graphics --widgets

docs:
	$(MAKE) -C docs/v2/manual
	$(MAKE) -C docs/v2/primer
