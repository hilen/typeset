#include "portable.hh"
#include "harfbuzz.cc"
#include "hb-raster-image.cc"
#include "hb-raster-draw.cc"
#include "hb-raster-paint.cc"

extern "C" {
bool ts_wide(uint32_t code);

hb_font_t *ts_font(const uint8_t *bytes, size_t count) {
    if (!count || count > UINT32_MAX) return nullptr;
    auto *blob = hb_blob_create_or_fail(reinterpret_cast<const char *>(bytes), count, HB_MEMORY_MODE_DUPLICATE, nullptr, nullptr);
    if (!blob) return nullptr;
    auto *face = hb_face_create(blob, 0);
    hb_blob_destroy(blob);
    auto *font = hb_face_get_glyph_count(face) ? hb_font_create(face) : nullptr;
    hb_face_destroy(face);
    if (!font || font == hb_font_get_empty()) return nullptr;
    hb_ot_font_set_funcs(font);
    return font;
}
void ts_retain(hb_font_t *font) { hb_font_reference(font); }
float ts_units(hb_font_t *font) { return hb_face_get_upem(hb_font_get_face(font)); }
uint32_t ts_get_char_index(hb_font_t *font, uint32_t code) {
    hb_codepoint_t glyph = 0;
    hb_font_get_nominal_glyph(font, code, &glyph);
    return glyph;
}
void ts_font_weight(hb_font_t *font, float weight) {
    hb_variation_t axis{HB_TAG('w','g','h','t'), weight};
    hb_font_set_variations(font, &axis, 1);
}
bool ts_color(hb_font_t *font) {
    auto *face = hb_font_get_face(font);
    return hb_ot_color_has_layers(face) || hb_ot_color_has_paint(face) || hb_ot_color_has_png(face);
}
static float metric(hb_font_t *font, hb_ot_metrics_tag_t tag) {
    int scale;
    hb_font_get_scale(font, nullptr, &scale);
    hb_position_t position = 0;
    if (!scale || !hb_ot_metrics_get_position(font, tag, &position)) return 0;
    return float(position) / scale;
}
float ts_ascent(hb_font_t *font) { return metric(font, HB_OT_METRICS_TAG_HORIZONTAL_ASCENDER); }
float ts_descent(hb_font_t *font) { return -metric(font, HB_OT_METRICS_TAG_HORIZONTAL_DESCENDER); }
float ts_x_height(hb_font_t *font) { return metric(font, HB_OT_METRICS_TAG_X_HEIGHT); }
int32_t ts_family(hb_font_t *font, uint8_t *bytes, size_t length) {
    unsigned size = length;
    hb_ot_name_get_utf8(hb_font_get_face(font), HB_OT_NAME_ID_FONT_FAMILY, HB_LANGUAGE_INVALID,
                        &size, reinterpret_cast<char *>(bytes));
    return size;
}
void ts_decoration_metrics(const uint8_t *bytes, size_t count, float size, float *values, size_t length) {
    if (length != 4) return;
    auto *font = ts_font(bytes, count);
    if (!font) return;
    values[0] = size * metric(font, HB_OT_METRICS_TAG_UNDERLINE_OFFSET);
    values[1] = size * metric(font, HB_OT_METRICS_TAG_UNDERLINE_SIZE);
    values[2] = size * metric(font, HB_OT_METRICS_TAG_STRIKEOUT_OFFSET);
    values[3] = size * metric(font, HB_OT_METRICS_TAG_STRIKEOUT_SIZE);
    hb_font_destroy(font);
}
float ts_start_bearing(const uint8_t *bytes, size_t count, uint32_t id, float size) {
    auto *font = ts_font(bytes, count);
    if (!font) return 0;
    hb_glyph_extents_t ext{};
    hb_font_get_glyph_extents(font, id, &ext);
    float value = ext.x_bearing * size / ts_units(font);
    hb_font_destroy(font);
    return value;
}
int32_t ts_glyph_edge(hb_font_t *font, uint32_t id, bool bottom) {
    hb_glyph_extents_t ext{};
    if (!hb_font_get_glyph_extents(font, id, &ext)) return 0;
    return bottom ? -ext.y_bearing - ext.height : ext.y_bearing;
}
int32_t ts_variant(hb_font_t *font, uint32_t id, bool vertical, uint32_t i, bool advance) {
    hb_ot_math_glyph_variant_t item;
    unsigned count = 1;
    hb_ot_math_get_glyph_variants(font, id, vertical ? HB_DIRECTION_TTB : HB_DIRECTION_LTR, i, &count, &item);
    if (!count) return -1;
    return advance ? item.advance : int32_t(item.glyph);
}
int32_t ts_columns(uint32_t c) {
    auto category = hb_unicode_general_category(hb_unicode_funcs_get_default(), c);
    if (category == HB_UNICODE_GENERAL_CATEGORY_NON_SPACING_MARK || category == HB_UNICODE_GENERAL_CATEGORY_ENCLOSING_MARK ||
        category == HB_UNICODE_GENERAL_CATEGORY_FORMAT || category == HB_UNICODE_GENERAL_CATEGORY_CONTROL) return 0;
    return ts_wide(c) ? 2 : 1;
}
uint32_t ts_script(uint32_t c) { return hb_unicode_script(hb_unicode_funcs_get_default(), c); }
bool ts_common(uint32_t s) { return s == HB_SCRIPT_COMMON || s == HB_SCRIPT_INHERITED || s == HB_SCRIPT_UNKNOWN; }
void ts_shape(hb_font_t *font, hb_buffer_t *b, bool rtl, uint32_t script) {
    hb_buffer_set_direction(b, rtl ? HB_DIRECTION_RTL : HB_DIRECTION_LTR);
    hb_buffer_set_script(b, static_cast<hb_script_t>(script));
    hb_buffer_guess_segment_properties(b);
    hb_shape(font, b, nullptr, 0);
}
uint32_t ts_id(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_infos(b, nullptr)[i].codepoint; }
uint32_t ts_cluster(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_infos(b, nullptr)[i].cluster; }
int32_t ts_dx(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_positions(b, nullptr)[i].x_offset; }
int32_t ts_dy(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_positions(b, nullptr)[i].y_offset; }
int32_t ts_advance(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_positions(b, nullptr)[i].x_advance; }

void ts_path_drop(hb_outline_t *path) {
    path->~hb_outline_t();
    hl_free(path);
}
hb_outline_t *ts_outline(hb_font_t *font, uint32_t id) {
    void *storage = hl_alloc(sizeof(hb_outline_t));
    if (!storage) return nullptr;
    auto *path = new (storage) hb_outline_t{};
    auto *design = hb_font_create_sub_font(font);
    int units = ts_units(font);
    hb_font_set_scale(design, units, units);
    hb_font_draw_glyph(design, id, hb_outline_recording_pen_get_funcs(), path);
    hb_font_destroy(design);
    if (path->points.in_error() || path->contours.in_error()) {
        ts_path_drop(path);
        return nullptr;
    }
    using Kind = hb_outline_point_t::type_t;
    for (unsigned i = 0; i < path->points.length; i++) {
        auto type = path->points[i].type;
        if (type == Kind::QUADRATIC_TO) ++i;
        else if (type == Kind::CUBIC_TO) i += 2;
        if (i < path->points.length) path->points[i].type = Kind::LINE_TO;
    }
    return path;
}
int32_t ts_contours(hb_outline_t *p) { return p->contours.length; }
int32_t ts_contour_end(hb_outline_t *p, int32_t i) { return p->contours[i] - 1; }
float ts_point_x(hb_outline_t *p, int32_t i) { return p->points[i].x; }
float ts_point_y(hb_outline_t *p, int32_t i) { return p->points[i].y; }
int32_t ts_point_tag(hb_outline_t *p, int32_t i) {
    using Kind = hb_outline_point_t::type_t;
    auto kind = p->points[i].type;
    return kind == Kind::QUADRATIC_TO ? 0 : kind == Kind::CUBIC_TO ? 2 : 1;
}
int64_t ts_png(hb_font_t *font, uint32_t id, uint8_t *out, size_t capacity) {
    auto *blob = hb_ot_color_glyph_reference_png(font, id);
    unsigned length = 0;
    auto *data = hb_blob_get_data(blob, &length);
    if (length && capacity >= length) memcpy(out, data, length);
    hb_blob_destroy(blob);
    return length;
}
hb_raster_image_t *ts_render(hb_font_t *font, uint32_t id, float size) {
    auto *draw = hb_raster_paint_create_or_fail();
    if (!draw) return nullptr;
    auto *scaled = hb_font_create_sub_font(font);
    int units = int(size * 64 + 0.5f);
    hb_font_set_scale(scaled, units, units);
    hb_raster_paint_set_scale_factor(draw, 64, 64);
    hb_raster_paint_set_foreground(draw, HB_COLOR(255,255,255,255));
    hb_glyph_extents_t bounds{};
    if (hb_font_get_glyph_extents(scaled, id, &bounds) && (!bounds.width || !bounds.height)) {
        hb_font_destroy(scaled);
        hb_raster_paint_destroy(draw);
        return hb_raster_image_create_or_fail();
    }
    hb_raster_paint_glyph(draw, scaled, id);
    auto *image = hb_raster_paint_render(draw);
    hb_font_destroy(scaled);
    hb_raster_paint_destroy(draw);
    return image;
}
int32_t ts_left(hb_raster_image_t *im) { return im->extents.x_origin; }
int32_t ts_top(hb_raster_image_t *im) { return im->extents.y_origin + im->extents.height; }
int32_t ts_width(hb_raster_image_t *im) { return im->extents.width; }
int32_t ts_height(hb_raster_image_t *im) { return im->extents.height; }
uint32_t ts_pixel(hb_raster_image_t *im, int32_t x, int32_t y) {
    uint32_t pixel;
    memcpy(&pixel, im->buffer.arrayZ + y * im->extents.stride + x * 4, sizeof(pixel));
    return pixel;
}
}
