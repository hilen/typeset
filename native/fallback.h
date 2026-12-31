#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../std/core.h"
#include "../std/hilen_sync.h"

typedef struct FallbackFace {
    size_t size;
    uint8_t bytes[];
} FallbackFace;

typedef struct FallbackFonts {
    FallbackFace **faces;
    size_t count;
    size_t scopes;
    bool disabled, explicit_fonts, emoji;
} FallbackFonts;

static void clear_fonts(void *data) {
    FallbackFonts *fonts = data;
    while (fonts->count) hl_free(fonts->faces[--fonts->count]);
    hl_free(fonts->faces);
    fonts->faces = NULL;
}

static FallbackFonts *fallback_fonts(void) {
    static char key;
    return hilen_thread_slot(&key, sizeof(FallbackFonts), clear_fonts);
}

static bool ts_store_face(const uint8_t *bytes, size_t count) {
    FallbackFonts *fonts = fallback_fonts();
    if (!count) {
        clear_fonts(fonts);
        return true;
    }
    if (count > SIZE_MAX - sizeof(FallbackFace)) return false;
    FallbackFace **faces = hl_resize(fonts->faces, sizeof(*faces) * (fonts->count + 1));
    if (!faces) return false;
    fonts->faces = faces;
    FallbackFace *face = hl_alloc(sizeof(*face) + count);
    if (!face) return false;
    face->size = count;
    __builtin_memcpy(face->bytes, bytes, count);
    fonts->faces[fonts->count++] = face;
    return true;
}

static int64_t ts_face_size(int64_t index) {
    FallbackFonts *fonts = fallback_fonts();
    return index >= 0 && (uint64_t)index < fonts->count ? fonts->faces[index]->size : 0;
}
static bool ts_read_face(int64_t index, uint8_t *out, size_t count) {
    if (!count || ts_face_size(index) != (int64_t)count) return false;
    __builtin_memcpy(out, fallback_fonts()->faces[index]->bytes, count);
    return true;
}
static void ts_system_fonts(bool enabled) {
    FallbackFonts *fonts = fallback_fonts();
    fonts->disabled = !enabled;
    fonts->explicit_fonts = true;
}
static void ts_enter_font_scope(void) { fallback_fonts()->scopes++; }
static void ts_leave_font_scope(void) {
    FallbackFonts *fonts = fallback_fonts();
    if (fonts->scopes) fonts->scopes--;
}
static void ts_color_fonts(bool enabled) { fallback_fonts()->emoji = enabled; }
static bool ts_use_color(void) { return fallback_fonts()->emoji; }
static bool ts_allow_system(void) {
    FallbackFonts *fonts = fallback_fonts();
    return !fonts->disabled && (!fonts->scopes || fonts->explicit_fonts);
}
