# Typeset

Shape text, wrap lines and render glyphs. See the [public interface](export.hl).
Add font data to `Fonts` in fallback order. System font lookup searches
readable font folders. Supply font bytes for consistent output across devices.

HarfBuzz handles shaping, variable fonts, math variants and color layers.
The images package decodes embedded bitmap glyphs. SheenBidi resolves text
direction. Libunibreak finds grapheme and line boundaries. A final newline
adds an empty line. A carriage return followed by a line feed counts as one break.

Run `make typeset` to prepare the portable C and C++ sources. The build
puts dependency notices in `target/licenses`. Building a universal archive
requires Clang, LLD and llvm-objcopy.

Keep [ui](https://github.com/hilen/ui) beside this checkout for the font
fixtures. Set `HILEN_REGISTRY` to a local registry with the exact images
release from [hilen.toml](hilen.toml). Run `make test` for the outline and
layout tests. The [binary consumer](tests/portable/main.hl) also needs the
matching typeset release in that registry.
