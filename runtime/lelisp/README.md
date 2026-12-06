# Bundled Le-Lisp runtime

`make runtime-bundle` copies the portable 64-bit Le-Lisp 15.26 kernel and its
three GELL C headers from the installed `lelisp` package. The kernel is not
rebuilt or modified. `SHA256SUMS` records the copied files and license.

A current Caml image uses this kernel and these headers without reading the
installed Le-Lisp tree. Caml's source and image builds still require the
installed package's bootstrap libraries. Normal compilation also requires GCC
and the system C development headers; the native tools use the system libc,
libm, libffi and C++ runtime libraries. Optional graphics and parser generation
have their own dependencies.

The copied files are governed by `LICENSE`. Source provenance and the Linux
package patch are retained under `../../docs/provenance/`.

Keep this directory with its complete Caml tree. After stopping active sessions,
the tree can be moved without rebuilding its prepared image. Internal paths are
rebased on restore; user-supplied absolute paths are preserved.
