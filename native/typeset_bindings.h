#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef void *TsFont;
typedef void *TsBuffer;
typedef void *TsImage;
typedef void *TsOutline;
typedef void *TsBreaks;
typedef void *TsBidi;
TsFont ts_font(const uint8_t *, size_t);
void ts_retain(TsFont);
void hb_font_destroy(TsFont);
void hb_font_set_scale(TsFont, int32_t, int32_t);
void hb_font_get_scale(TsFont, int32_t *, int32_t *);
static inline int32_t ts_vertical_scale(TsFont font) {
    int32_t scale;
    hb_font_get_scale(font, NULL, &scale);
    return scale;
}
void ts_font_weight(TsFont, float);
float ts_units(TsFont);
float ts_ascent(TsFont);
float ts_descent(TsFont);
float ts_x_height(TsFont);
bool ts_color(TsFont);
uint32_t ts_get_char_index(TsFont, uint32_t);
int32_t ts_glyph_edge(TsFont, uint32_t, bool);
int32_t ts_variant(TsFont, uint32_t, bool, uint32_t, bool);
int32_t hb_ot_math_get_constant(TsFont, int32_t);
int32_t hb_ot_math_get_glyph_italics_correction(TsFont, uint32_t);
int32_t hb_ot_math_get_glyph_top_accent_attachment(TsFont, uint32_t);
int32_t hb_font_get_glyph_h_advance(TsFont, uint32_t);

TsBuffer hb_buffer_create(void);
void hb_buffer_destroy(TsBuffer);
void hb_buffer_add_utf8(TsBuffer, const char *, int32_t, uint32_t, int32_t);
uint32_t hb_buffer_get_length(TsBuffer);
int32_t hb_buffer_allocation_successful(TsBuffer);
void ts_shape(TsFont, TsBuffer, bool, uint32_t);
uint32_t ts_id(TsBuffer, int64_t);
uint32_t ts_cluster(TsBuffer, int64_t);
int32_t ts_dx(TsBuffer, int64_t);
int32_t ts_dy(TsBuffer, int64_t);
int32_t ts_advance(TsBuffer, int64_t);

TsBreaks ts_breaks(const char *, int32_t, bool);
int32_t ts_next(TsBreaks);
void ts_close_breaks(TsBreaks);
TsBidi ts_bidi(const char *, int32_t);
void ts_close_bidi(TsBidi);
int32_t ts_level(TsBidi, int32_t);
bool ts_hard(uint32_t);
bool ts_ignored(uint32_t);
bool ts_emoji(uint32_t);
bool ts_space(uint32_t);
bool ts_common(uint32_t);
uint32_t ts_script(uint32_t);
uint32_t ts_code(const char *, int32_t, int32_t);

TsOutline ts_outline(TsFont, uint32_t);
void ts_path_drop(TsOutline);
int32_t ts_contours(TsOutline);
int32_t ts_contour_end(TsOutline, int32_t);
float ts_point_x(TsOutline, int32_t);
float ts_point_y(TsOutline, int32_t);
int32_t ts_point_tag(TsOutline, int32_t);
TsImage ts_render(TsFont, uint32_t, float);
void hb_raster_image_destroy(TsImage);
int32_t ts_left(TsImage);
int32_t ts_top(TsImage);
int32_t ts_width(TsImage);
int32_t ts_height(TsImage);
uint32_t ts_pixel(TsImage, int32_t, int32_t);
int64_t ts_png(TsFont, uint32_t, uint8_t *, size_t);
