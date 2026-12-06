# Source provenance retained after cleanup

The active sources, libraries, examples and manuals are self-contained in the
port tree. Redundant source extractions and old investigation files have been
removed. No build or runtime component depends on these provenance records.

- `original-archive.json` identifies the original `caml.tar.xz` retained in the
  workspace outside the port. Before removing the redundant `caml/` extraction,
  all 131 extracted files were checked against that archive without differences.
- `caml-3.1-original.sha256.json` preserves the checksum inventory of the original
  V3.1 tree. `../sources.json` maps adopted files to their active locations and
  records the adapted `sys.lo` checksum as well as its original checksum.
- `lelisp-source.json` is the historical preparation record for the former
  Le-Lisp inspection copy. Paths and commands in it describe that old operation;
  the copy and its former `vendor/` location no longer exist.
- `lelisp-fedora.patch` and `lelisp-LICENSE.txt` retain the installed runtime's
  source-patch context and license. They are not applied by the Caml build.

The complete original input can be recovered from the retained archive.
`caml-v2-docs.json` records the removed documentation archive, and
`caml-v2-sources.json` records checksums for the retained documentation sources
and figures. The LaTeX sources and generated PDFs are grouped under
`../v2/manual/` and `../v2/primer/`; the redundant `doc.tar.Z` was removed.

`v3-CHANGES`, `v3-BUGS_FIXES` and `v3-README.FIRST` are original V3.1 release
notes recovered from the input archive. Their checksums are recorded in
`caml-v3-release-notes.json`; they support the migration guide in `MANUAL.md`.
The older `camlman-legacy.sh` viewer is historical source material, not an
executable entry point. The active topic index and viewer are under `../../man/`.
