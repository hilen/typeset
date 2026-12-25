#pragma once
#define ts_get_char_index FT_Get_Char_Index
#define ts_select_size FT_Select_Size
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <hb.h>
#include <hb-ot.h>
#include <unicode/ubidi.h>
#include <unicode/ubrk.h>
#include <unicode/ustring.h>

static FT_Library ts_library(void) {
    FT_Library library;
    return FT_Init_FreeType(&library) ? NULL : library;
}
static hb_blob_t *ts_blob(const uint8_t *bytes, size_t count) {
    return hb_blob_create_or_fail((const char *)bytes, count, HB_MEMORY_MODE_DUPLICATE, NULL, NULL);
}
static FT_Face ts_face(FT_Library library, hb_blob_t *blob) {
    FT_Face face;
    unsigned count;
    const char *data = hb_blob_get_data(blob, &count);
    return FT_New_Memory_Face(library, (const FT_Byte *)data, count, 0, &face) ? NULL : face;
}
static void ts_close_face(FT_Face face) { FT_Done_Face(face); }
static void ts_close_library(FT_Library library) { FT_Done_FreeType(library); }
static int32_t ts_strikes(FT_Face f) { return f->num_fixed_sizes; }
static bool ts_scalable(FT_Face f) { return FT_IS_SCALABLE(f); }
static int64_t ts_ppem(FT_Face f, int32_t i) { return f->available_sizes[i].y_ppem; }
static float ts_design_ascent(FT_Face f) { return f->ascender; }
static float ts_design_descent(FT_Face f) { return f->descender; }
static float ts_units(FT_Face f) { return f->units_per_EM; }
static int32_t ts_size(FT_Face f, int32_t size) { return FT_Set_Char_Size(f, 0, size, 72, 72); }
static int64_t ts_ascent(FT_Face f) { return f->size->metrics.ascender; }
static int64_t ts_descent(FT_Face f) { return f->size->metrics.descender; }
static bool ts_color(FT_Face f) { return FT_HAS_COLOR(f); }
static int32_t ts_render(FT_Face f, uint32_t id) {
    return FT_Load_Glyph(f, id, FT_LOAD_COLOR | FT_LOAD_RENDER | FT_LOAD_NO_HINTING);
}
static int32_t ts_left(FT_Face f) { return f->glyph->bitmap_left; }
static int32_t ts_top(FT_Face f) { return f->glyph->bitmap_top; }
static int32_t ts_width(FT_Face f) { return f->glyph->bitmap.width; }
static int32_t ts_height(FT_Face f) { return f->glyph->bitmap.rows; }
static int32_t ts_mode(FT_Face f) { return f->glyph->bitmap.pixel_mode; }
static uint8_t ts_sample(FT_Face f, int64_t x, int64_t y) {
    FT_Bitmap *b = &f->glyph->bitmap;
    return b->buffer[y * b->pitch + x];
}
static uint32_t ts_script(uint32_t c) { return hb_unicode_script(hb_unicode_funcs_get_default(), c); }
static void ts_shape(hb_font_t *font, hb_buffer_t *b, bool rtl, uint32_t script) {
    hb_buffer_set_direction(b, rtl ? HB_DIRECTION_RTL : HB_DIRECTION_LTR);
    hb_buffer_set_script(b, (hb_script_t)script);
    hb_buffer_guess_segment_properties(b);
    hb_shape(font, b, NULL, 0);
}
static uint32_t ts_id(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_infos(b, NULL)[i].codepoint; }
static uint32_t ts_cluster(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_infos(b, NULL)[i].cluster; }
static int32_t ts_dx(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_positions(b, NULL)[i].x_offset; }
static int32_t ts_dy(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_positions(b, NULL)[i].y_offset; }
static int32_t ts_advance(hb_buffer_t *b, int64_t i) { return hb_buffer_get_glyph_positions(b, NULL)[i].x_advance; }

#include <unicode/utext.h>
#include <unicode/utf8.h>
#include <unicode/uchar.h>
static UBreakIterator *ts_breaks(const char *text, int32_t length, bool lines) {
    UErrorCode err = U_ZERO_ERROR;
    UText t = UTEXT_INITIALIZER;
    utext_openUTF8(&t, text, length, &err);
    UBreakIterator *it = ubrk_open(lines ? UBRK_LINE : UBRK_CHARACTER, "root", NULL, 0, &err);
    if (U_SUCCESS(err)) ubrk_setUText(it, &t, &err);
    utext_close(&t);
    if (U_FAILURE(err)) { ubrk_close(it); return NULL; }
    return it;
}
static void ts_close_breaks(UBreakIterator *it) { ubrk_close(it); }
static int32_t ts_next(UBreakIterator *it) { return ubrk_next(it); }
static bool ts_hard(uint32_t code) {
    int32_t kind = u_getIntPropertyValue(code, UCHAR_LINE_BREAK);
    return kind == U_LB_MANDATORY_BREAK || kind == U_LB_CARRIAGE_RETURN ||
           kind == U_LB_LINE_FEED || kind == U_LB_NEXT_LINE;
}
static uint32_t ts_code(const char *text, int32_t i, int32_t end) {
    UChar32 code;
    U8_NEXT(text, i, end, code);
    return code;
}
static bool ts_ignored(uint32_t c) { return u_hasBinaryProperty(c, UCHAR_DEFAULT_IGNORABLE_CODE_POINT); }
static bool ts_emoji(uint32_t c) { return u_hasBinaryProperty(c, UCHAR_EMOJI_PRESENTATION); }
static bool ts_space(uint32_t c) { return u_isUWhiteSpace(c); }
static bool ts_common(uint32_t s) { return s == HB_SCRIPT_COMMON || s == HB_SCRIPT_INHERITED || s == HB_SCRIPT_UNKNOWN; }
static UChar *ts_utf16(const char *text, int32_t length) {
    UErrorCode err = U_ZERO_ERROR;
    UChar *data = malloc(sizeof(UChar) * ((size_t)length + 1));
    if (!data) return NULL;
    u_strFromUTF8(data, length + 1, NULL, text, length, &err);
    if (U_FAILURE(err)) { free(data); return NULL; }
    return data;
}
static void ts_free_text(UChar *data) { free(data); }
static UBiDi *ts_bidi(UChar *data, int32_t length) {
    UErrorCode err = U_ZERO_ERROR;
    UBiDi *b = ubidi_open();
    if (!b) return NULL;
    ubidi_setPara(b, data, length, UBIDI_DEFAULT_LTR, NULL, &err);
    if (U_FAILURE(err)) { ubidi_close(b); return NULL; }
    return b;
}
static void ts_close_bidi(UBiDi *b) { ubidi_close(b); }
static int32_t ts_level(UBiDi *b, int32_t i) { return ubidi_getLevelAt(b, i); }

#include FT_COLOR_H
#include <cairo-ft.h>
static bool ts_paint(FT_Face f, uint32_t id) {
    FT_OpaquePaint paint = {0};
    return FT_Get_Color_Glyph_Paint(f, id, FT_COLOR_INCLUDE_ROOT_TRANSFORM, &paint);
}

// Cairo can cache a scaled font beyond the lifetime of the calling font.
typedef struct {
    FT_Library library;
    FT_Face face;
    hb_blob_t *blob;
} TsBacking;
static void ts_release(void *pointer) {
    TsBacking *data = pointer;
    if (data->face) FT_Done_Face(data->face);
    if (data->library) FT_Done_FreeType(data->library);
    hb_blob_destroy(data->blob);
    free(data);
}
static bool ts_attach(hb_font_t *font, FT_Library library, FT_Face face, hb_blob_t *blob) {
    static hb_user_data_key_t key;
    TsBacking *data = malloc(sizeof(*data));
    if (!data) return false;
    *data = (TsBacking){library, face, blob};
    if (hb_font_set_user_data(font, &key, data, ts_release, false)) return true;
    free(data);
    return false;
}
static void ts_retain(hb_font_t *font) { hb_font_reference(font); }
static cairo_font_face_t *ts_cairo_face(hb_blob_t *blob) {
    static cairo_user_data_key_t key;
    TsBacking *data = calloc(1, sizeof(*data));
    if (!data) return NULL;
    data->blob = hb_blob_reference(blob);
    data->library = ts_library();
    if (data->library) data->face = ts_face(data->library, blob);
    if (!data->face) { ts_release(data); return NULL; }
    cairo_font_face_t *font = cairo_ft_font_face_create_for_ft_face(data->face, FT_LOAD_COLOR | FT_LOAD_NO_HINTING);
    if (cairo_font_face_set_user_data(font, &key, data, ts_release)) {
        cairo_font_face_destroy(font);
        ts_release(data);
        return NULL;
    }
    return font;
}
static cairo_surface_t *ts_surface(int32_t w, int32_t h) {
    return cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h);
}
static bool ts_solid_layers(cairo_t *cr, FT_Face face, uint32_t id, double x, double y) {
    FT_OpaquePaint root = {0};
    FT_COLR_Paint paint;
    FT_Palette_Data info;
    FT_Color *palette;
    if (!FT_Get_Color_Glyph_Paint(face, id, FT_COLOR_NO_ROOT_TRANSFORM, &root) ||
        !FT_Get_Paint(face, root, &paint) || paint.format != FT_COLR_PAINTFORMAT_COLR_LAYERS ||
        FT_Palette_Data_Get(face, &info) || FT_Palette_Select(face, 0, &palette) || !palette)
        return false;

    FT_LayerIterator iter = paint.u.colr_layers.layer_iterator;
    FT_OpaquePaint layer = {0};
    // Discard the partial glyph if Cairo needs to handle a transform or gradient.
    cairo_push_group(cr);
    for (unsigned i = 0; i < iter.num_layers; i++) {
        FT_COLR_Paint shape, fill;
        if (!FT_Get_Paint_Layers(face, &iter, &layer) || !FT_Get_Paint(face, layer, &shape) ||
            shape.format != FT_COLR_PAINTFORMAT_GLYPH ||
            !FT_Get_Paint(face, shape.u.glyph.paint, &fill) || fill.format != FT_COLR_PAINTFORMAT_SOLID ||
            fill.u.solid.color.palette_index >= info.num_palette_entries) {
            cairo_pattern_destroy(cairo_pop_group(cr));
            return false;
        }
        FT_Color color = palette[fill.u.solid.color.palette_index];
        cairo_glyph_t glyph = {shape.u.glyph.glyphID, x, y};
        cairo_save(cr);
        cairo_glyph_path(cr, &glyph, 1);
        cairo_clip_preserve(cr);
        // A separate group preserves both the clip and the fill coverage at the edge.
        cairo_push_group(cr);
        cairo_set_source_rgba(cr, color.red / 255., color.green / 255., color.blue / 255.,
                              color.alpha / 255. * fill.u.solid.color.alpha / 16384.);
        cairo_fill(cr);
        cairo_pop_group_to_source(cr);
        cairo_paint(cr);
        cairo_restore(cr);
    }
    cairo_pop_group_to_source(cr);
    cairo_paint(cr);
    return true;
}

static void ts_show(cairo_t *cr, FT_Face face, uint32_t id, double x, double y) {
    if (ts_solid_layers(cr, face, id, x, y)) return;
    cairo_glyph_t glyph = {id, x, y};
    cairo_show_glyphs(cr, &glyph, 1);
}
static uint32_t ts_pixel(cairo_surface_t *s, int32_t x, int32_t y) {
    unsigned char *p = cairo_image_surface_get_data(s) + y * cairo_image_surface_get_stride(s);
    return ((uint32_t *)p)[x];
}
static bool ts_ok(cairo_t *cr) { return cairo_status(cr) == CAIRO_STATUS_SUCCESS; }

#include FT_MULTIPLE_MASTERS_H
static void ts_font_weight(FT_Face face, hb_font_t *font, float weight) {
    hb_variation_t variation = {HB_TAG('w','g','h','t'), weight};
    hb_font_set_variations(font, &variation, 1);
    FT_MM_Var *axes;
    if (FT_Get_MM_Var(face, &axes)) return;
    FT_Fixed *values = calloc(axes->num_axis, sizeof(FT_Fixed));
    if (values) {
        for (FT_UInt i = 0; i < axes->num_axis; ++i)
            values[i] = axes->axis[i].tag == variation.tag ? weight * 65536 : axes->axis[i].def;
        FT_Set_Var_Design_Coordinates(face, axes->num_axis, values);
        free(values);
    }
    FT_Done_MM_Var(face->glyph->library, axes);
}

static int32_t ts_outline(FT_Face f, uint32_t id) {
    if (FT_Load_Glyph(f, id, FT_LOAD_NO_SCALE | FT_LOAD_IGNORE_TRANSFORM)) return -1;
    return f->glyph->format == FT_GLYPH_FORMAT_OUTLINE ? f->glyph->outline.n_contours : -1;
}
static int32_t ts_contour_end(FT_Face f, int32_t i) { return f->glyph->outline.contours[i]; }
static float ts_point_x(FT_Face f, int32_t i) { return f->glyph->outline.points[i].x; }
static float ts_point_y(FT_Face f, int32_t i) { return f->glyph->outline.points[i].y; }
static int32_t ts_point_tag(FT_Face f, int32_t i) { return FT_CURVE_TAG(f->glyph->outline.tags[i]); }

#include FT_TRUETYPE_TABLES_H
static float ts_x_height(FT_Face face) {
    TT_OS2 *os = FT_Get_Sfnt_Table(face, ft_sfnt_os2);
    return os && os->version >= 2 && face->units_per_EM ? (float)os->sxHeight / face->units_per_EM : 0;
}
static int32_t ts_glyph_edge(hb_font_t *font, uint32_t id, bool bottom) {
    hb_glyph_extents_t ext;
    if (!hb_font_get_glyph_extents(font, id, &ext)) return 0;
    return bottom ? -ext.y_bearing - ext.height : ext.y_bearing;
}
static int32_t ts_variant(hb_font_t *font, uint32_t id, bool vertical, uint32_t i, bool advance) {
    hb_ot_math_glyph_variant_t item;
    unsigned count = 1;
    hb_ot_math_get_glyph_variants(font, id, vertical ? HB_DIRECTION_TTB : HB_DIRECTION_LTR, i, &count, &item);
    if (!count) return -1;
    return advance ? item.advance : (int32_t)item.glyph;
}
