/^hb_raster_paint_fill_glyph (/,/^}/ {
    /^}/r native/layer.hh
}
s/funcs, hb_raster_paint_fill_glyph,/funcs, ts_fill_layer,/
