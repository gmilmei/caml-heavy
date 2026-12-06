# Fedora RPM packaging

Run from the project root:

```sh
make -C rpm
```

This builds both binary and source RPMs under `build/rpm/RPMS/` and
`build/rpm/SRPMS/`. Install `rpm-build`, `redhat-rpm-config`, GCC, G++, Make,
`binutils`, `libffi-devel`, `libX11-devel`, `xz`, `byacc`, and the portable 64-bit
`lelisp` 15.26 package first.
The local Le-Lisp package must be available separately in a mock build root.
The build does not download dependencies or require Python or TeX.

Other targets:

```sh
make -C rpm srpm
make -C rpm source
make -C rpm lint       # optional; needs rpmlint
make -C rpm clean
```

`TOPDIR=/absolute/path` selects a separate RPM workspace. `RPMBUILD_FLAGS`
passes additional rpmbuild options. The workspace's private `tmp/` directory
also holds rpmbuild's temporary scripts. `SOURCE_DATE_EPOCH` sets source-archive
timestamps (zero by default). The source snapshot is refreshed on each build;
it excludes images, native binaries, caches, logs and the copied Le-Lisp kernel
and headers. The SPEC rebuilds the runtime from sources and the installed
Le-Lisp package. The existing documentation PDFs are shipped without rebuilding.
Only the PDFs are installed below `docs/v2` in the binary RPM. Manual sources,
figures and build helpers remain in the source RPM.
Development Python sources remain in the source RPM; the binary RPM contains
none and does not need Python.

The package installs commands in `/usr/bin`, the private runtime in
`/usr/libexec/caml-heavy`, documentation in `/usr/share/doc/caml-heavy`, and
manpages in `/usr/share/man/man1`. It bundles the minimal Le-Lisp runtime;
Le-Lisp is a build requirement, not a runtime requirement. X11 and Rogloglo are
built with the native graphics builder and included ready to load with
`#load "x11";;` or `#load "rogloglo";;`. Their loader paths follow the actual
installation root. The system `libX11` is a runtime requirement; an X server is
needed to open windows. No graphical Le-Lisp package is used. GCC, C development
headers and Byacc remain runtime requirements. ELF library dependencies are
generated automatically, while private modules are excluded from RPM Provides.

This follows the usual [Fedora packaging structure](https://docs.fedoraproject.org/en-US/packaging-guidelines/)
with explicit local exceptions:

- Only the currently supported x86_64 port is packaged.
- The private Le-Lisp kernel and headers are bundled and declared as
  `bundled(lelisp) = 15.26`.
- The build currently retains the project's compiler flags rather than Fedora's
  full compiler-flag policy.
- Stripping, debuginfo extraction, shebang rewriting, manpage compression and
  other content normalization are disabled: the saved image and distribution
  inventory verify the exact installed file bytes. Build-ID links are omitted.
  Rpath checks and ordinary automatic ELF dependencies remain enabled.
- Automatic hard-link deduplication is disabled for independently loaded native
  module files. The built-in modules share one library with separate descriptors
  and literal tables; later dynamically compiled instances remain independent.

The RPM check phase runs the staged commands, compiles a Caml expression and
generates a parser. An RPM update should be performed with Caml sessions stopped;
package-manager transactions do not use the standalone installer's session lease
and rollback mechanism.
