# Using Caml Heavy V3.1 on Linux

This guide describes the supplied V3.1 system and the Linux port. The V2.6.1
[reference manual](v2/manual/manual.pdf), [primer](v2/primer/primer.pdf) and
[interface manual](v2/manual/interface.pdf) remain useful for the language and
libraries, but need the V2/V3 migration notes below. Caml Heavy is a separate
implementation from Caml Light and OCaml; their installation instructions,
object formats and library names do not apply here.

## Starting and leaving

From the port root:

```sh
bin/caml
bin/caml program.ml
bin/caml -r work.core
```

Without a source file, Caml prints its historical banner and the `#` prompt.
Enter complete phrases followed by `;;`. A phrase can span several lines.
Control-C interrupts a computation and returns to the environment; Control-D
on empty input or `quit ();;` ends the session.

The working directory belongs to the user, even when the launcher is called
from somewhere other than the port root. Relative program and checkpoint names
are resolved from that directory. Use a writable working copy for examples that
generate grammars, object files or pretty-printers.

| Option | Effect |
|---|---|
| `-help`, `-h`, `--help` | Print command usage |
| `-r NAME`, `--image NAME` | Restore a checkpoint; append `.core` if absent |
| `--no-image` | Bootstrap from sources instead of loading the prepared image |
| `--log FILE` | Write complete diagnostics to this file |
| `--verbose-bootstrap` | Show bootstrap/compiler diagnostics on the terminal |

The development-tree default log is `logs/caml-run.log`. Installed/extracted
distributions use `$XDG_STATE_HOME/caml-heavy/caml-run.log`, or
`$HOME/.local/state/caml-heavy/caml-run.log` if XDG_STATE_HOME is unset or relative.
`--log` overrides either default. The historical
version-selection and small/big memory arguments are not implemented by the
current single-image launcher. Invalid options and rejected checkpoints return
status 2; execution failures return status 1.

## Temporary files and caches

Each Caml process uses a private directory under `$TMPDIR`, or `/tmp` when
`TMPDIR` is unset or empty. Starting a current prepared image does not generate
compiler files or private ELF copies: the start adapters are already prepared
and the image's common native base library is loaded directly. Its module
instances retain separate literal tables. Compilation during
the session creates temporary files. Compiler source and descriptor files are
removed after a module is loaded. Newly generated native module files remain
available for checkpoint saves and are removed with the private directory at process exit,
including on SIGTERM and SIGHUP. SIGINT interrupts evaluation and keeps the
session's modules available. Killing the launcher itself with SIGKILL, or a
system crash, can leave this directory behind because cleanup cannot run.

The development-tree `build/cache/` and `build/foreign/` directories, diagnostic logs and
explicitly saved checkpoints are persistent files. They are not removed when
a session ends. Keep each checkpoint's core, metadata and native module
directory together.

Installed/extracted distributions keep their compiler and external-object caches
under `$XDG_CACHE_HOME/caml-heavy/{gell,foreign}`, falling back to
`$HOME/.cache/caml-heavy/`. An absolute `CAML_CACHE_DIRECTORY` overrides the base
directory in either a development tree or an installation. These user directories
are created privately; normal operation leaves the installation tree unchanged.
No Make, G++ or Python command is needed at runtime. Build the source tree
explicitly with `make` before using its launchers.

A base-image rebuild waits for sessions started from that image to end. Their
module files must remain available for execution and later checkpoint saves.
The shared coordination file `build/.image-use.lock` is persistent and reused.

## Phrases and errors

```ocaml
let add x = fun y -> x + y;;
let add19 = add 19;;
add19 23;;
let recovered = try failwith "example" with failure message -> message;;
```

The interactive evaluator reports type errors and exceptions and normally
continues with existing definitions. A batch file stops on failure. Caml syntax
and names follow this historical system; use the bundled examples rather than
assuming a modern OCaml program will compile unchanged.

## Loading and compiling files

For a module named `example.ml`:

```ocaml
#use "example";;
#compile "example";;
#load "example";;
```

`#use` follows the historical source/object loading rules. `#compile` compiles
and loads the result, so an initializer can run or raise an exception during
that command. `#load` loads the compiled module. A successful compilation
produces a persistent Caml `.lo` object; it can be loaded in a fresh session
without its `.ml` source. Declared dependencies must still be available.

Generated native compiler-cache files are internal implementation artifacts.
Keep and distribute persistent Caml `.lo` files together with their required
libraries, rather than treating cached `.so` or `.le` files as module packages.

Libraries are under `lib/caml/`, with contributed packages in `lib/caml/contrib/`.
The historical autoload registrations resolve their configured directories.
For example, after defining a function, the profiling library can be used as:

```ocaml
let my_add x = x + 1;;
timing "my_add";;
my_add 41;;
timer false;;
```

Contributed packages are preserved for completeness. Their presence does not
mean that every historical platform dependency or optional feature has been
ported. The checked examples include the Lambda grammar, its generated
pretty-printer, annotated grammars and the `printf` quotation.

## Saving and restoring a session

In the interactive console:

```ocaml
save_caml_image ("work", "My Caml session");;
reset ();;
restore_image "another-session";;
```

The save creates `work.core`, `work.core.json` and native module generations
under `work.core.modules/`. Keep them together. `reset` returns to the last
checkpoint, or to the startup image if none has been saved. Definitions and
reference mutations made after that checkpoint are discarded.

Start that session later with `bin/caml -r work.core`. The port checks runtime
and source compatibility and file checksums before loading it. Stop active
sessions before moving the complete installation tree; the prepared image does
not need to be rebuilt afterward. New checkpoints can also move when their
core, JSON metadata and module directory stay together. User-provided absolute
paths in strings and program data are deliberately preserved. A checkpoint
still belongs to its runtime and port revision; checkpoints from older port
revisions must be recreated.

Image commands require an interactive session and are rejected in batch source
files. Sessions using external C libraries or process addresses cannot currently
be saved. Live X11 resources and external files/sockets are not preserved across
restore; close such resources and use a clean checkpoint.

## X11 and widgets

The binary RPM and distribution archive include prepared X11 and Rogloglo
modules. In a source checkout, build them with `make graphics`; this requires
X11 development files and uses no Python.

```ocaml
#load "x11";;
```

Load the widget toolkit, including its X11 bindings, with:

```ocaml
#load "rogloglo";;
```

Opening windows requires an X server. These are Caml bindings to the system
`libX11`, independent of Le-Lisp's graphical facilities. Their loader paths
follow the current Caml installation, including after relocation. Live display
connections remain external C state and cannot be saved in checkpoints.

## V2.6.1 to V3.1: language and library changes

This section summarizes the original V3.1 [CHANGES](provenance/v3-CHANGES), which explicitly
compares V3.1 with V2.6.1. The accompanying [BUGS_FIXES](provenance/v3-BUGS_FIXES) records
subsequent fixes through September 1992. These are historical version changes,
separate from the Linux implementation changes listed below. The notes are a
migration guide, not a complete claim of compatibility for every V2 example.

### Arithmetic is the main compatibility difference

V3.1 rewrote the arithmetic packages. Its default standard mode uses small
integers and floating-point numbers; the release notes give the ordinary integer
range as -32767 to +32767. Do not infer a wider Caml `int` from the 64-bit host.
Extended arithmetic uses arbitrary-size rationals of type `num` and is identified
by the release notes as the V2.6.1 compatibility mode.

```ocaml
#standard arith false;;
let big = num_of_string "12345678901234567890";;
string_of_num big;;
#standard arith true;;
```

Use `#arith overloading;;` for the arithmetic-overloading mode described by the
release notes. Select the intended mode explicitly when adapting V2 examples.
Printed numeric values can use approximate formatting; use an explicit string
conversion when checking large exact values.

### Other historical changes

| Area | V3.1 change relative to V2.6.1 |
|---|---|
| Patterns | More general `pattern as pattern`; or-patterns; guards with `when`; labelled matching with `continue` |
| Match checking | Partial and unused matches are detected; `#exhaustive matches true;;` can forbid them |
| Overloading | Explicit operator overloading, for example `overload prefix + with add_int, add_float;;` |
| Loops | Syntactic `for ... do ... done` loops and `exit` |
| Exceptions | Ordinary values of type `exc`; use an exception value with `raise` instead of the old `reraise` construct |
| Characters | A basic `char` type, backtick character literals and character-oriented functions |
| Type declarations | Extensible types, external types and experimental annotated types |
| Lexical macros | Definitions through pragmas and expansion through `##` |
| Grammars | New tokens including EOF; `symbol_start` and `symbol_end` expose source positions |
| Operators | V3 spellings include `&&`, `||`, pointer comparisons `==`/`!=`, and exponentiation `**` |
| Libraries | X bindings, a Caml make facility, `printf` quotations, structured external I/O and type-based function search |
| Pretty-printing | Experimental generation of pretty-printers from annotated grammars |

The later fix list also renames the library function `repeat` to `do_repeat` and
records that exponentiation became right-associative. Consult the active V3
sources and examples when a V2 manual signature or spelling disagrees with the
running system. Both overloading and modules already appear in the V2 manuals;
they should not be described wholesale as features first introduced by V3.

## Linux-port differences and current limits

- The host is 64-bit Linux, using portable Le-Lisp and native C modules. Caml's
  historical small integers are retained; external machine addresses support
  the additional `Addr_wide` representation.
- The launcher supports files, pipes, regular-file input and Ctrl-C while
  preserving the original visible greeting and prompt. Diagnostics are logged.
- Checkpoints add integrity metadata and native module directories. They are
  tied to the current runtime and port revision. Their module paths are relative
  to the checkpoint's directory, so installation and checkpoint moves are supported.
- The native `camlyacc` adapter uses Berkeley Yacc. Historical grammars and
  quotations retain their parser interface and prefix-reduction behavior.
- The C interface accepts ELF64/x86_64 PIC objects and shared libraries. Foreign
  C state prevents saving checkpoints. C interfaces expecting old machine-sized
  addresses need the port's wrappers.
- The original Xlib and core Rogloglo widget/graphics examples are adapted and
  tested, but the entire historical graphical demonstration and all contributed
  libraries are not yet verified. Original machine-specific object files and
  NeWS/PostScript services cannot be assumed to work on Linux.
- The bundled `runtime/lelisp/` kernel and headers support normal operation
  without an installed Le-Lisp package. Source/image rebuilds require that
  package. Install/archive payloads omit Python files; Python remains only in
  development tests. Graphics builds use the native `build/caml-graphics` tool.
  The normal image build uses
  the native `build/caml-image` tool.
- The historical online-help topic texts are not installed with the retained
  index and viewer. Use the PDFs and the command manpages in this tree.

See [PORTING.md](PORTING.md) for the loader, compiler cache, relocation, ABI and
checkpoint implementation. See [SOURCES.md](SOURCES.md) for original-file
provenance and the directory adaptations.

## Building the historical PDFs

Each documentation directory is self-contained:

```sh
make -C docs/v2/manual
make -C docs/v2/primer
```

The first builds `manual.pdf` and `interface.pdf`; the second builds `primer.pdf`.
Each directory contains its own Makefile and helpers and can be copied elsewhere
and built independently. `latexmk` drives `pdflatex`, indexes and glossaries.
The manual's PostScript figures are converted to PDF with Ghostscript. Use
`make clean` inside either directory to remove its private `.build/` workspace
while keeping the finished PDFs. No Python or Caml execution is needed.
