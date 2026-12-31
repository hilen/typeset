static void ts_fill_layer(hb_paint_funcs_t *funcs, void *target, hb_codepoint_t glyph, hb_font_t *font,
                          hb_bool_t foreground, hb_color_t color, void *context) {
    // Each solid color layer uses its outline for both clip and fill coverage.
    bool layer = !foreground && hb_ot_color_has_paint(hb_font_get_face(font));
    if (layer) hb_raster_paint_push_clip_glyph(funcs, target, glyph, font, context);
    hb_raster_paint_fill_glyph(funcs, target, glyph, font, foreground, color, context);
    if (layer) hb_raster_paint_pop_clip(funcs, target, context);
}
