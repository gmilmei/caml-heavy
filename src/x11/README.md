# Native Linux X11 build inputs

The original Caml X11 and Rogloglo sources remain under `lib/caml/X/`.
Files in `caml/` are Linux counterparts for the modules that need 64-bit scalar
and pointer conversions, error handling, image ownership or portable font names.
The native builder uses these in preference to their historical counterparts;
other modules are copied directly from the originals.

`loaders/*.ml.in` contain loader templates. `build/caml-graphics` substitutes
the output-directory expression and builds the C adapter with the system X11
development files. Default loaders resolve `build/graphics/` through the Caml
installation's `caml_directory`, including after moving a prepared tree.

`make graphics` builds the complete X11/widget set without Python. The tool's
`--xlib` and `--widgets` options print their module paths; `--check` verifies
prepared output without writes. `--output DIR` selects an alternative output
directory and `--force` rebuilds managed output. Build inputs and generated files
are checksummed in `graphics.json`. Public Caml entry points are `x11` and
`rogloglo`. The Le-Lisp kernel itself is unchanged.
