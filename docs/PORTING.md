# Linux/x86_64 port notes

## Status and dependencies

The historical Caml Heavy V3.1 parser, type checker, LAP compiler, toplevel,
standard library and basic Rogloglo widgets run on the portable 64-bit
Le-Lisp 15.26 kernel. Caml Light is not part of this project.

This is a development snapshot, not the final distribution. Python remains only
in development tests; normal builds, graphics preparation and runtime operations
use native tools. **The remaining Python test code and dependencies must be
replaced and removed before release.** Normal use
selects the bundled kernel and GELL headers under `runtime/lelisp/`; no installed
Le-Lisp tree is needed for a current prepared image and ordinary compilation.
Source and image rebuilds may assume the installed `lelisp` package. Rebuilding
or vendoring Le-Lisp itself is not required. `make runtime-bundle` copies its
installed kernel and three GELL headers and records their SHA-256 checksums and
license. Native modules remain with the Caml image; Le-Lisp's bootstrap sources
are not needed for normal use.
Historical sources are integrated under `src/caml/`, libraries under
`lib/caml/`, and X11 C sources under `src/x11/`. No reference tree is required
by the build or runtime. Installation-tree and checkpoint moves, staged installs
and archive generation are supported. Further startup profiling and remaining
development-tool replacement remain open.
A previous warm native-launcher measurement took 4.14 seconds to the first prompt,
with a current image and up-to-date tools. The previous 11.658-second measurement
used the Python launcher; these are not controlled cold-start benchmarks.
GCC, G++ with C++17 support, libffi development files and Byacc are required.
The native grammar adapter uses the system C++ standard library. Optional graphics tests
require libX11 development files and Xvfb. GNU awk, latexmk, pdfLaTeX and Ghostscript
are needed only to rebuild the historical PDF manuals.

All required Caml files are included in the active tree. No external extraction
directory is needed. Redundant Caml and Le-Lisp inspection copies have been
removed; origin records, original checksums, the Le-Lisp patch and license remain
under `docs/provenance/`. The original input archive is retained outside the port.
`docs/sources.json` records the origins and checksums of the 328 adopted files;
`docs/SOURCES.md` explains the five directory constants adapted in `sys.lo`.
System installations and the original input archive are not modified.

## Entry points and runtime process

User commands, source/object loading and migration notes are documented in
[MANUAL.md](MANUAL.md). This file records implementation details and validation.

`bin/caml` checks native support through Make and executes `build/caml`.
`src/caml.cc` reads `src/runtime-config.hh`, validates the selected image through
`caml-session`, and starts the portable kernel. Its relay logs raw output, hides
internal GELL messages and forwards input and signals. The original launcher
instead used `exec` to hand the terminal directly to Le-Lisp.

The kernel and helper processes run from the port root; `CAML_RUN_DIRECTORY`
retains the user's directory for Caml file operations. Persistent Caml `.lo`
objects contain LAP; generated native GELL `.lo`/`.le` files are loader artifacts.
Cores contain native addresses and recorded absolute paths. Their validity is
bound to the current sources, runtime and ABI headers, independently of the
installation location. The launcher supplies the current installation root and
validated module directory as `CAML_SESSION_ROOT` and
`CAML_IMAGE_MODULE_DIRECTORY`; direct development kernel checks must supply
this startup environment as well.

## Implementation

`src/installation.ll` captures installation-owned string objects before the
first user program is evaluated. Restore exchanges their backing strings with
rebased replacements, preserving object identity and aliases in native literal
tables. It does not rescan user checkpoints for matching text, so later user
strings are preserved even when they contain the former installation path.
String rebasing runs after native code addresses and bindings are restored,
when allocation and GC callbacks can safely execute.

Native module restore resolves each saved basename against the validated
current image/module directory before loading code. The Lisp module records
are updated afterward for later snapshots. Base fingerprints hash relative
source labels and content rather than the installation prefix; bundled include
paths in compiler cache keys use a location-independent label. Checkpoint
metadata version 2 stores its module generation relative to the core's parent.
Earlier port revisions' checkpoints must be recreated. `make test-relocation`
copies and moves a tree, denies access to its original source tree and installed
Le-Lisp, and verifies autoload, compilation, cache reuse, user string preservation
and multiple checkpoint generations.

`make runtime` builds the native support libraries, `build/caml-native`
and `build/caml-cache` directly with Make and GCC. `build/camlyacc` and
`build/caml` use G++.
`build/caml-session` also uses C++17 and the shared C SHA-256 implementation.
Image/source builds prepare these libraries explicitly. Runtime initialization
checks for the prepared files and never starts Make. The native utility hashes files, prepares external ELF objects and
generates persistent foreign-binding identifiers.
Object linking uses a locked, content-addressed cache and atomic replacement;
shared libraries retain their original location for relative ELF dependencies.
Binding identifiers preserve the previous JSON/SHA-256/base32 encoding,
including Unicode and non-UTF-8 Unix filenames, so compiled callers remain
compatible. Failed requests preserve an existing result file.

Python remains only in development tests. The previous
Python launcher and console relay have been removed. The test-only checkpoint
bridge lives in `tests/session.py` and is never loaded by Caml. Native startup,
checkpoint operations and their fingerprints do not depend on Python files.
Removing the remaining development tooling is still a release requirement.

## Installation and distribution

The native base lives in one `build/caml.core.modules/caml-base.so`. A translation
pass captures each generated GELL C source, header and normalized compiler key.
`src/caml-base.cc` compiles separate translation units, exports a unique
descriptor per logical module and localizes other module-defined symbols with
Objcopy before linking. Even equivalent translations retain independent static
literal tables and bindings. A second bootstrap verifies each translation key
and binds the newly constructed Lisp literal vectors directly to those base
descriptors. The saved image is therefore created with the final library's code
layout; individual-module code offsets are never guessed during consolidation.

`src/base-loader.ll` uses the native session registry for these descriptors.
The relocation helper records the common ELF executable segment for each base
descriptor and merges identical segment mappings before scanning saved pointer
slots. This covers internal LAP labels as well as exported entries. Snapshots
copy the base library once and retain individual files for later dynamic code.
The base manifest records logical module count, library filename and SHA-256;
startup validates the library checksum. `make test-base` checks independent
mutable literals, GC, saved code addresses and dynamic code after restore.

`src/caml-package.cc` implements `make install PREFIX=... DESTDIR=...` and
`make dist`. The install layout uses `bin/`, `libexec/caml-heavy/`,
`share/man/man1/` and `share/doc/caml-heavy/` under the prefix. External shell
launchers use relative paths, so moving the whole prefix preserves them. The
normal `bin/caml` and `bin/camlyacc` entry points execute prepared binaries and
report a missing build rather than invoking Make.

Payload staging copies only the current image's recorded module inventory,
excluding obsolete module files, caches, logs, Python files and development test
harnesses. Native image-validation inputs are retained. `DISTRIBUTION.json`
records payload file checksums. A shared source-image lease prevents packaging
from racing an image rebuild; staged source/runtime fingerprints are validated
before publication. The marker `runtime/installed` selects per-user runtime
storage. Distribution archives include `rpm/` and use the version from `VERSION`
in both their `.tar.xz` filename and top-level directory. RPMs and distribution
archives include the prepared native X11 library and Rogloglo sources.

The RPM install uses `PACKAGE_FLAGS=--pdf-docs`: both installed `docs/v2`
copies contain only finished PDFs. The source RPM retains the complete manual
sources and local build support. Filtering happens before payload checksums are
generated; no packaged inventory entries refer to omitted documentation inputs.

Installed caches use XDG_CACHE_HOME (or HOME/.cache), with `gell` and `foreign`
subdirectories under `caml-heavy`. Default installed logs use XDG_STATE_HOME
(or HOME/.local/state). An absolute CAML_CACHE_DIRECTORY overrides cache
selection. `src/cache-directory.h` is shared by the native launcher and helpers.
New user directories are private. No installation-tree write is required during
normal evaluation, compilation, parser generation or external-object linking.

Updates take an exclusive installed-image lease and refuse active sessions,
unrecognized command/documentation targets and unmanaged files. New payloads
and external files are staged before replacement; reported publication errors
roll back the managed targets. If rollback itself fails, staging directories
and remaining backups are retained and their paths are printed for recovery.
This is not a single crash-atomic transaction
across all install directories. `make test-install` checks staged prefixes,
read-only moved trees, XDG storage, parser generation, checkpoints, C objects,
update protection and extracted archives with Make/Python/Le-Lisp access denied.
Archives normalize ownership and use SOURCE_DATE_EPOCH (zero by default) for tar
timestamps. User caches, logs and checkpoints are not part of the archive.

The port uses a copy of the installed portable 64-bit Le-Lisp kernel, with larger zones
than its small default core. GELL translates LAP to C, and GCC builds native
modules. Original machine patches that restore Sun/Sony code addresses and
terminal state are replaced by local portable adapters.

The loader passes live LAP objects to GELL. Printing instructions through a
temporary file could insert line breaks inside string literals. Compiled
closures and references retain normal Le-Lisp GC roots. Native exception
frames keep Caml exceptions out of interpreted host-Lisp loader frames.

`src/caml-cache.c` caches generated C modules using the complete C
instructions, runtime ABI and headers as its key. Only module identifiers,
comments and timestamps are normalized. Fresh literal tables and closures
are rebound on every load; old Lisp addresses are never cached.
The native cache preserves existing cache keys and JSON metadata. Per-key
locks serialize concurrent compilation; atomic publication preserves output
files on compiler failure. Cache hits rewrite only the elaboration descriptor
and function bindings, retaining the new module's literal-table lookup.
Binary/metadata mismatches and damaged ELF entries trigger recompilation.
`build/caml-cache --key SOURCE` prints the cache key without compiling.

`src/image-relocate.c` records executable ELF ranges in loader order and
relocates code addresses in closures, Lisp objects and VM stack entries.
Float, string and bignum payloads are not scanned as pointers. Native literal
tables are repopulated after restore. Helper libraries rebind their own
runtime entry points rather than treating arbitrary shared-library data as
relocatable GELL modules.
Snapshot module instances are restored directly from their separate immutable
files. New runtime modules still use independent private ELF copies, since a
cached descriptor can be instantiated with different live literals. The native
registry rejects accidental reuse of the same module instance. Address capture
matches descriptors and timestamps in loader order, including after snapshot
paths have changed; it does not depend on a temporary filename prefix.
Launchers retain a shared lock on `build/.image-use.lock` while using the base
image. An actual rebuild takes the exclusive lock before invalidating the
manifest or touching core/module files. This prevents in-place snapshot writes
from modifying directly mapped code or breaking subsequent checkpoint copies.
The writer's wait is interruptible; a current-image check needs no exclusive
lock. Custom checkpoint generations already have separate immutable files.

The native launcher, checkpoint fingerprints and compiler cache select the
bundled kernel and headers when present. The Make rules can reuse a complete
bundle when the installed package is absent. Cold bootstrap retains the
installed package's startup and Lisp-library paths. `tests/check-bundled-runtime.py`
uses a test-only Landlock policy to deny read/execute access to
`/usr/lib64/lelisp` for Caml and all child processes; it checks compilation,
checkpoint save/restore/reset and foreign calls with Python PATH guards.
Initial image builds pin loaded native modules in a private build directory
until the snapshot has copied them into the image's module directory. Saving
does not depend on compiler temporary files remaining available. The private
directory is removed after the build, and normal module loading is restored
before the core is saved.

`src/caml-image.cc` implements the normal image build without Python. It
serializes builders with a private lock, pins bootstrap modules, checks the
saved image with the language suite, verifies that its source fingerprint has
not changed and atomically publishes the validated JSON manifest. Failed or
interrupted rebuilds leave no valid manifest for a partial image. Child process
groups are terminated on errors or signals, and private staging directories are
removed. `build/caml-image --rebuild` forces a build; `--runtime-test` saves a
small image and checks code/closure relocation across three restores.
The base image includes `frontend.ll`, `execution.ll` and `console-support.ll`,
including the statistics, streams, foreign-call and checkpoint adapters. Startup
only rebinds process-local helper functions and enters the selected evaluator.
Console and batch image commands share the prepared hooks; batch calls are
rejected by the request dispatcher. The base fingerprint includes the prepared
adapter sources and their helper binaries so changes force an image rebuild.
The statistics probe used by image validation is also a native Make target.
The former Python image builder has been removed. Development test helpers in
`tests/image.py` obtain fingerprints and availability from the native utility.
`make test-native-image` builds and starts a separate tree containing no Python
files, with guards that reject Python commands. It also checks failed rebuilds
and staging cleanup.

The launcher owns a mode-0700 temporary directory and passes its absolute path
as the child process's `TMPDIR`. It reaps or terminates the child before removing
that tree; cleanup does not follow symlinks outside it. The live LAP frontend
deletes `.lm`, `.lo`, `.c`, `.h` and `.le` intermediates after loading each module,
while keeping `.so` files for checkpoint snapshots. Foreign result/error files
are removed after reading. Image-builder children use their already managed
build staging directory as `TMPDIR`. SIGKILL directed at the launcher itself and
system crashes remain outside its cleanup guarantees. `tests/check-temporary-files.py` checks
normal exit, errors, signals, live file lifetimes and preservation of unrelated
files. Its idle-start check verifies an empty private directory and direct image
module mappings in `/proc`, with no `lelisp-load.*` mappings.

## Checkpoints

A checkpoint consists of a `.core`, its `.core.json` metadata and immutable
native module generations under `.core.modules`. The runtime, port revision,
core and modules are checked before loading. Failed saves preserve the old
checkpoint. A reset restarts the runtime with only standard I/O descriptors;
old channels are not inherited. Image commands are rejected in source files.

`src/caml-session.cc` implements checkpoint fingerprints, SHA-256 checks,
JSON metadata and publication. The runtime invokes `build/caml-session`
directly, without Python or a shell. The native base-image fingerprint matches
the image builder's algorithm; the builder obtains it directly from the native
checkpoint utility. Checkpoint metadata keeps
its version-2 JSON schema with module directories relative to the core's parent;
port revisions remain bound to their source/binary
fingerprint. Unicode and Unix filename surrogate escapes are supported.
The JSON reader rejects duplicate fields, invalid syntax and excessive nesting.

Readers and writers lock the checkpoint's parent directory, including during
read-only validation. Files are flushed before publication. A failed metadata
rename rolls back the core replacement using private hard-link backups; new
module generations never overwrite older ones. This protects against reported
publication errors; the two file renames are not a single crash-atomic operation.
`build/caml-session --fingerprint` prints the current checkpoint revision;
`build/caml-session --validate FILE.core` validates a checkpoint independently
of the launcher.

Foreign C state, process pointers, open external files/sockets and X11
resources are **not checkpointable**. Loading a foreign library or obtaining
a process address disables saving, with an explicit error. Reset/restore can
return to an earlier clean checkpoint. Unbound external-call placeholders,
which contain only ML error code, may be checkpointed.

## Statistics, parsing and streams

The original `timing` and `timings` libraries are supported. `gctime` measures
GC CPU time through the existing alarm chain. `cons-count` samples free-list
consumption and carries its numeric state in a Lisp string, so counts survive
checkpoint restore. Sampling scans the free list and contributes overhead.

Explicit Lisp `freecons`/`freetree` calls invalidate the allocation observer.
Subsequent samples raise a typed Caml `failure`; GC does not invent a fresh
count. Restoring an earlier valid checkpoint recovers counting. Local LAP
normalization protects the profiler's recursion flag across sampling errors.
If both the function and its error-accounting fail, the original exception
object and payload are preserved, including interrupts and nested profiling.
The historical profiling library is not edited.

`bin/camlyacc` adapts modern Byacc tables to the eight historical Caml parser
tables, preserving embedded quotation parsing and standard reductions.
It is a shell wrapper around the native C++17 implementation in
`src/camlyacc.cc`. Token numbering, table packing, semantic actions and classic
prefix reductions preserve the previous adapter's output. Byacc runs without
a shell in a private temporary directory; the result replaces the target
atomically only after successful conversion. Invalid input and generator errors
preserve an existing target. The adapter and its native build require no Python.
The original grammar compiler and pretty-printer generator remain in use.
Input pushback grows the host channel buffer before `ml-unread`, preserving
buffered remainder data across channel switches, GC and session restore.

## C interface

`load_external` accepts ELF64/x86_64 PIC objects and shared libraries.
Objects are linked into immutable content-addressed shared libraries.
Repeated loads reuse handles and select that library for future symbol
lookups. Existing bindings retain their targets and C data. Modified loaded
files are rejected until a new session. Lookup checks exact names across the
selected libraries before the historical leading-underscore fallback.

`define_external_function` supports up to 16 arguments: historical signed
16-bit Caml `int`, `float`/C double, strings, encoded 64-bit addresses, raw
Lisp objects, unit, indirect scalar copies and vector forms. `Indirect` is
an input scalar copy, not a Caml reference. Scalar arrays use C int/double
buffers; raw object arrays use `Ptr` buffers. Aliases share a buffer and
incompatible element representations are rejected. Buffers and strings are
copied back after normal return. Their addresses must not be retained by C.
String results are copied before temporary buffers are released.

Addresses preserve `Addr_short` and `Addr_long` and add the source-visible
`Addr_wide` form containing four 16-bit words. Private C stubs are identified
by the defining ELF path, C symbol and signature, not bind order or process
addresses. Persistent callers therefore survive different binding orders.
A module can put its C declarations in `#directive` forms. Missing bindings
raise typed failures and can be installed later without reloading callers.
Old callers using sequential external-stub names must be recompiled.

## X11 and Rogloglo

`make graphics` runs the native `build/caml-graphics` tool. It builds `xlib.so`
and stages Caml modules under `build/graphics/`. `#load "x11";;` and
`#load "rogloglo";;` are public entry points. The sibling `io` module exposes
file/select/socket and XPoint adapters without opening a display. No Python is
used for compilation or source generation; Python helpers remain only in tests.

Linux source counterparts in `src/x11/caml/` replace the former build-time text
rewrites. Other modules come directly from the retained `lib/caml/X/` originals.
Loader templates use `caml_directory`, so ready-made bindings survive installation
and relocation. A source fingerprint and per-file SHA-256 inventory identify
current output. The builder publishes a staged directory under a process lock,
preserves unrelated additions on rebuild failure and supports `--check` without
writing to a read-only installation. Packaging copies only inventoried outputs.
The Le-Lisp kernel is unchanged; the adapter links the system `libX11` directly.

The original enabled Xlib stubs are supplemented with synchronization,
geometry and cleanup operations. C `int`/`short` conversions use 32/16 bits;
Linux `long` and pointers use 64 bits. `x11_sync dpy` reports pending X protocol
errors as Caml failures after C has returned. Loss of the server connection
still follows Xlib's fatal I/O behavior.

File adapters check lengths, preserve binary data and return actual transfer
counts. Descriptors use `FD_CLOEXEC`. `FD_SET`/`FD_ISSET` reject invalid indices.
`fselect` uses milliseconds: zero polls, positive waits are bounded and negative
values wait indefinitely. EINTR and OS errors are reported after C returns.
Pipe writes block and drain only their own generated SIGPIPE; global signal
handlers are not replaced. XPoint arrays have bounds checks and explicit free.

TCP clients support IPv4 addresses and hostnames. Servers bind all local IPv4
addresses, accept one connection and close the listener. Ports are validated
in host order in the range 1..65535 and converted with `htons`. Clients free
resolver lists and failed sockets; interrupted accept closes its listener.
Accepted sockets use keepalive. Calls are synchronous, as in the original API.

The basic widget package loads the original layout, button, scrollbar, text,
window-management, title, select, raw and user-info modules. Local copies use
`fixed` as the default font. Native tests verify geometry, rendered pixels,
callbacks, GC, resize, timeouts, mapping and destruction. Popup/command/select
interaction tests and the complete historical demonstration remain open.

The XImage, pattern and drawing adapters pass pixel-level integration checks.
Image headers never retain temporary FFI strings: pixels are attached only
inside one native upload call, and the data pointer is cleared before return.
Image layout, input length and source rectangles are checked; headers are
released through display cleanup, with duplicate frees rejected. Mutable
image data can be uploaded again after GC. Both 1-bit and full-depth images
are tested. Bitmap patterns check input size and release their server pixmaps.
Polylines and polygons allocate and free enough XPoints for the actual list,
removing the historical 20-point limit. The old no-op point drawing function
now calls XDrawPoint. There are 35 combined widget/graphics checks. Colors on
modern visuals and the complete historical demonstration still need work.

## Verification

The historical PDF builds are self-contained in `docs/v2/manual/` and
`docs/v2/primer/`. Their local Makefiles run latexmk/pdfLaTeX and local AWK
index/glossary helpers. Only build copies receive compatibility and wrapping
changes. Six PostScript illustrations are converted with their supplied crop
boxes; standard fonts are explicitly embedded before PDF inclusion. Direct PDF
typesetting preserves all baseline words; the interface booklet is repaginated
to 47 pages (the earlier DVI/PostScript build had 45). The reference manual and
primer remain at 497 and 80 pages. PDF QA renders all pages, checks text bounds,
glyph extraction, fonts and source checksums, and visually reviews figures,
tables, code and glossary samples.

Source/data files and shared libraries do not need execute permission. Build
rules publish helper libraries as 0644, foreign-code cache entries as 0600 and
private checkpoint modules as 0600. Commands retain 0755; existing private build
directories retain 0700. Original source modes are normalized independently of
the byte checksums. Filesystem extent/index flags are left to the filesystem;
there are no requested immutable/append-only flags, extended ACLs or special
set-ID bits in the project tree.

`make test-runtime` checks the low-level VM. `make test` checks the base image,
language, console, loader, grammar adapter and startup. `make test-session`
checks checkpoint workflows. `make test-gui` and `make test-sockets` run the
optional local X11 and network tests.

Additional development suites under `tests/` cover statistics, profiler error
paths, foreign ABI details, persistent external callers and original examples.
They include native GC/allocation probes, real deallocation invalidation,
interrupts, typed failures, binary I/O and independent TCP peers.

`python3 tests/check-native-tools.py` runs eight native-tool checks: standard
SHA-256 vectors, compatible binding keys, unusual filenames, shared-library
paths, concurrent object linking and failure cleanup. A fresh native-runtime
build runs with guards that reject any attempted Python subprocess.

`python3 tests/check-native-cache.py` runs eight compiler-cache checks covering
compatible keys and metadata, fresh literal bindings, concurrent requests,
instruction/header invalidation and failure recovery. `sh tests/check-native-loading.sh`
runs the complete persistent-loading suite with PATH guards that reject runtime
Python helper calls; only its development test harness uses an explicit Python
executable.

`python3 tests/check-yacc.py` runs twelve checks against the real Byacc automaton
and a development-only reference under `tests/`. They cover shifts, reductions,
gotos, token numbering, byte-for-byte output compatibility, large actions,
parallel generation and failures that preserve existing output and clean staging
directories. The reference is never imported by the runtime.
`sh tests/check-native-loading.sh tests/check-examples.py --skip-checkpoint`
also runs the historical examples, Lambda grammars, quotations and pretty-printers
with runtime Python PATH guards. The full `tests/check-examples.py` suite includes
a separate grammar checkpoint/restore workflow using the native metadata helper.

`make test-session` runs eleven native metadata checks and the complete Caml
checkpoint suite with runtime Python PATH guards. Native checks cover independent
fingerprint/hash comparisons, JSON compatibility, corruption, concurrent readers
and writers, read-only validation and an injected metadata-publication failure.
`sh tests/check-native-loading.sh tests/check-session-rollback.py` additionally
forces that publication failure inside a live Caml session, verifies that it
retains its current values, and resets to the previous checkpoint.

`python3 tests/check-native-launcher.py` checks historical help, option errors,
banner fidelity, batch execution from another directory and ordinary user text
that begins with `**`. The console suite also covers a real terminal, Ctrl-C,
EOF, regular-file input and a large input pipe.
`python3 tests/check-native-runtime.py` copies the source tree without any Python
files, builds native support with Python PATH guards, bootstraps Caml without a
core image, saves a checkpoint, and restores it through `-r` and `reset`.
Instruction-only compiler-cache entries are reused to shorten this check; no
absolute-address image is copied into the test tree.

Build products belong in `build/`, diagnostics in `logs/`. Adopted source
checksums are in `docs/sources.json`. V2 manual sources and PDFs are grouped in
`docs/v2/manual/` and `docs/v2/primer/`. The PDF build script and provenance are
under `docs/`; documentation builds require
no Python. See `docs/MANUAL.md` for the source/PDF distinction and version limits.

`sh tests/check-isolated.sh` copies the source tree to a fresh temporary
directory, excluding images, caches and reference material. It builds and
checks a new image and starts Caml from a different working directory.
It excludes both optional reference trees. `python3 tests/check-layout.py`
verifies the adopted source checksums, system directory values and historical
library autoloading from another working directory.
