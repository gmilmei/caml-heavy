# Caml Heavy V3.1 for Linux/x86_64

Caml Heavy is the historical Caml system developed at INRIA. This port uses
the supplied V3.1 implementation from the early 1990s: its parser, type checker,
LAP compiler, libraries and extensible grammars run on Le-Lisp. It is separate
from Caml Light and modern OCaml.

The current port runs on the portable 64-bit Le-Lisp 15.26 kernel. It preserves
the historical evaluator, greeting and `#` prompt while adapting native code
loading, files, signals, checkpoints and optional X11 bindings to Linux.
The normal build, launcher and running Caml system require no Python interpreter.

This working development tree includes a minimal Le-Lisp runtime under
`runtime/lelisp/`, copied from the installed package during the build. A prepared
image runs and compiles Caml code without an installed Le-Lisp package.
Install and archive targets produce a relocatable distribution without Python
files. Graphics and widget builds are native too. Python remains only in the
development test harnesses. All needed Caml sources and libraries are included here.

## Build

Install the 64-bit `lelisp` package, GCC, G++ with C++17 support, GNU Binutils, GNU Make,
libffi development files and Berkeley Yacc (`byacc`). Le-Lisp itself does not
need to be rebuilt. The development test harnesses still need Python 3.

From this directory:

```sh
make
```

This builds native support and prepares `build/caml.core` with its native
modules. Building a new image takes longer than starting an existing one.
The native `build/caml-image` tool builds the image and checks its language
implementation. Run `make runtime` to build only the native support tools.
GCC remains necessary during normal Caml compilation; the Le-Lisp C headers are
included in the runtime bundle. The installed Le-Lisp package is needed only for
source/image rebuilds. `make runtime-bundle` refreshes the copied kernel, headers,
license and checksums.
With up-to-date tools and a current image, startup loads the prepared native
base library directly and generates no compiler working files. The built-in
modules share `build/caml.core.modules/caml-base.so`; newly compiled user code
continues to use individual dynamic modules.

Optional graphics builds need X11 development files; their tests also use Xvfb.
Run `make graphics`, then use `#load "x11";;` or `#load "rogloglo";;` in Caml.
The binary RPM and distribution archive include the prepared graphics modules.
Rebuilding the manuals needs `latexmk`, `pdflatex`, GNU awk and Make. The
reference manual additionally uses Ghostscript to convert its historical
PostScript figures. Documentation builds require no Python.
Binary RPMs contain the finished PDFs; use the source RPM or development tree
to rebuild the manuals.

```sh
make test
make test-base         # common-library literals, GC, image restore and new code
make test-session
make test-native-image  # isolated build/restore checks without Python
make test-bundled-runtime  # denies access to the installed Le-Lisp (needs Landlock)
make test-relocation      # moves the tree and checkpoints (needs Landlock)
make test-install         # staged, read-only install and archive checks
make test-gui       # optional; needs a local X server socket via Xvfb
make docs          # optional; rebuilds all three supplied PDFs
```

## Install and distribute

Install into a chosen prefix, or stage a system package:

```sh
make install PREFIX="$HOME/.local"
make install PREFIX=/usr/local DESTDIR="$PWD/build/staging"
make dist
```

`PREFIX/bin/` contains the commands, `PREFIX/libexec/caml-heavy/` the runtime,
and `PREFIX/share/` the command manpages and documentation. The complete prefix
can be moved. Updates require stopped sessions and refuse unrelated commands or
unmanaged files inside the managed installation directories.

`make dist` writes `build/caml-heavy-3.1.1-linux-x86_64.tar.xz` using the version
in `VERSION`. Extract it and run `caml-heavy-3.1.1/bin/caml`. Creating the archive
also builds graphics and requires X11 development files, GNU Tar and XZ.
It includes the runtime, current image modules, sources, prepared graphics,
libraries, examples, documentation, `rpm/` and file checksums; build caches and test
harnesses are omitted. Neither normal startup nor the installed runtime invokes
Make, G++ or Python. GCC and system C development headers are still required for
Caml compilation; parser generation also needs Byacc.

Build Fedora-oriented binary and source RPMs with `make -C rpm`. See
[RPM packaging](rpm/README.md) for dependencies, output paths and packaging
exceptions.

## Usage

Start an interactive session:

```sh
./bin/caml
```

Enter phrases ending in `;;`, for example:

```ocaml
let add x = fun y -> x + y;;
add 19 23;;
quit ();;
```

Control-C interrupts a running computation. Control-D on empty input ends the
session. Pipes and redirected files are supported.

Run a source file or restore a saved checkpoint:

```sh
./bin/caml tests/smoke.ml
./bin/caml -r session.core
./bin/caml -help
```

The command works from another working directory. `--image` is an alias for
`-r`; `--log FILE` selects the diagnostic log. Stop running sessions before
moving the complete tree. Its prepared image and bundled runtime can then start
at the new location without rebuilding. Keep a checkpoint's `.core`, `.core.json`
and `.core.modules/` together when moving it. Absolute paths supplied by user
programs remain unchanged.

The historical source/object directives are available:

```ocaml
#use "example";;
#compile "example";;
#load "example";;
```

For arithmetic modes, modules, checkpoints, libraries and migration from V2,
read [docs/MANUAL.md](docs/MANUAL.md). In particular, V3's default arithmetic
mode differs from V2.6.1; the old manuals should be read with that guide.

## Documentation

- [User manual and V2/V3 differences](docs/MANUAL.md)
- [Historical manuals and their local build instructions](docs/MANUAL.md#building-the-historical-pdfs)
- [Port internals, validation and implementation limits](docs/PORTING.md)
- [Historical source inventory](docs/SOURCES.md)
- Command manpages: `man -l man/man1/caml.1` and `man -l man/man1/camlyacc.1`

Compiler/runtime LAP sources are in `src/caml/`, loadable libraries in
`lib/caml/`, historical examples in `examples/`, and manuals in
`docs/v2/manual/` and `docs/v2/primer/`. Generated runtime files go to `build/`
and diagnostics to `logs/`.

The original INRIA [copyright and permission notice](COPYRIGHT) is included.
