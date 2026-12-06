# Integrated historical sources

The primary inventory records 328 files adopted from the supplied Caml Heavy V3.1
archive. Additional release notes are recorded separately under `provenance/`.
No build or runtime component reads an external reference copy.
The archive's copyright and permission notice is preserved in `COPYRIGHT`.
`sources.json` maps each adopted file to its archive path and SHA-256 checksum.

`runtime/lelisp/` is separate from this historical Caml inventory. Its kernel
and three GELL headers are copied from the installed 64-bit `lelisp` package,
with their license and `SHA256SUMS`. The kernel is not modified or rebuilt by
the Caml build. Le-Lisp source/patch provenance remains under `provenance/`.

| Archive directory | Active directory |
|---|---|
| `lo/` | `src/caml/lap/` |
| `src/` | `src/caml/grammar/` |
| `lib/` | `lib/caml/` |
| `user_lib/` | `lib/caml/contrib/` |
| `camlisp/Xlib/` | `src/x11/` |
| `Examples/` | `examples/` |
| `man/` | `man/` |

All adopted files are byte-for-byte copies except `src/caml/lap/sys.lo`.
That module constructs the historical system directories from `caml_directory`.
Five directory constants were changed to the integrated paths; the port root is
now `caml_directory`. No other instruction or compiler behavior was changed.
The original checksum and the adapted checksum are both recorded in the manifest.
Existing source/object names and library autoload registrations are kept.

The archive provides only eight files under `src/`; it is not a complete set of
high-level compiler sources. The supplied LAP implementations remain necessary
build sources and are not interchangeable with generated native GELL objects.
Contributed libraries and their supporting material are preserved, including
historical documentation and platform dependencies; inclusion does not mean
that every optional library has been ported or verified.

The adopted V3 online-help material consists of a topic index and viewer script
under `man/`; topic texts are not installed in the active tree. The older viewer
script is retained as provenance. Current command manpages are in `man/man1/`.
Original V3.1 release notes and their checksums are under `docs/provenance/`;
`MANUAL.md` uses them to identify V2/V3 changes. No separate `docs/v3/` tree is
needed. The V2 sources and PDFs are grouped under `docs/v2/manual/` and
`docs/v2/primer/`, with all PDF build support local to those directories.
The redundant documentation tar archive has been removed.

File modes are normalized independently of content: data and sources are not
executable, runnable commands retain execution permission, and private checkpoint
files remain private. These mode changes do not alter the recorded checksums.

Redundant full source copies have been removed. The original user-supplied
`caml.tar.xz` remains in the workspace outside the port; its checksum and the
original V3.1 file inventory are recorded under `provenance/`. Old machine-specific
Le-Lisp sources and build scripts can be recovered from that archive and are not
part of the active Linux build or installation.
