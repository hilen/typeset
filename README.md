# Typeset

Shape text, wrap lines and render glyphs. The [manifest](hilen.toml) lists the required native libraries.

Color fonts can use bitmaps or layered outlines. Each solid outline clips its own fill. Cairo handles the full glyph if it contains gradients or transforms.

The tests use fonts from [Hilen views](https://github.com/hilen/ui). Place this repo at `dev/libs/typeset` and the views repo at `dev/ui`. Run the additional layout tests with `hl test .` from the `tests` folder.

See [export.hl](export.hl) for the public interface. Run `hl test .` from the package root with the [Hilen compiler](https://github.com/hilen/hilen).
