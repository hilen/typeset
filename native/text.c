#include "sort.h"
#define SB_CONFIG_UNITY
#define SB_CONFIG_DISABLE_SCRATCH_MEMORY
#define malloc hl_alloc
#define free hl_free
#define calloc hl_alloc_zero
#define realloc hl_resize
#define memcpy __builtin_memcpy
#define memmove __builtin_memmove
#define memcmp __builtin_memcmp
#define memset __builtin_memset
#define strlen __builtin_strlen
#define strcmp __builtin_strcmp
#include "SheenBidi.c"
#include "unibreakdef.c"
#include "eastasianwidthdef.c"
#include "emojidef.c"
#include "graphemebreak.c"
#include "linebreakdef.c"
#include "linebreakdata.c"
#include "linebreak.c"

typedef struct TsRange { uint32_t first, last; } TsRange;
#include "ranges.h"
static bool ts_in(uint32_t c, const TsRange *ranges, size_t count) {
    size_t start = 0;
    while (start < count) {
        size_t mid = start + (count-start)/2;
        if (c < ranges[mid].first) count = mid;
        else if (c > ranges[mid].last) start = mid+1;
        else return true;
    }
    return false;
}
#define TS_HAS(name) bool ts_##name(uint32_t c) { return ts_in(c, ts_##name##_ranges, sizeof(ts_##name##_ranges)/sizeof(TsRange)); }
TS_HAS(ignored)
TS_HAS(emoji)
TS_HAS(space)
bool ts_hard(uint32_t c) {
    enum LineBreakClass cls = get_char_lb_class_default(c);
    return cls == LBP_BK || cls == LBP_CR || cls == LBP_LF || cls == LBP_NL;
}
bool ts_complex_break(uint32_t c) { return get_char_lb_class_default(c) == LBP_SA; }
bool ts_separator_break(uint32_t a, uint32_t b) {
    enum LineBreakClass next = get_char_lb_class_default(b);
    return get_char_lb_class_default(a) == LBP_IS && (next == LBP_PR || next == LBP_PO);
}
bool ts_wide(uint32_t c) {
    enum EastAsianWidthClass width = ub_get_char_eaw_class(c);
    return width == EAW_W || width == EAW_F;
}
uint32_t ts_code(const char *text, int32_t i, int32_t end) {
    size_t offset = i;
    return i < 0 || i >= end ? UINT32_MAX : ub_get_next_char_utf8(text, end, &offset);
}

typedef struct TsIterator { int32_t pos, length; bool lines; char points[]; } TsIterator;
void *ts_breaks(const char *text, int32_t n, bool lines) {
    TsIterator *it = malloc(sizeof(*it) + n);
    if (!it) return NULL;
    it->pos = 0;
    it->length = n;
    it->lines = lines;
    if (lines) set_linebreaks_utf8((const utf8_t *)text, n, NULL, it->points);
    else set_graphemebreaks_utf8((const utf8_t *)text, n, NULL, it->points);
    return it;
}
int32_t ts_next(void *handle) {
    TsIterator *it = handle;
    while (it->pos < it->length) {
        int kind = it->points[it->pos++];
        if (it->lines ? kind <= LINEBREAK_ALLOWBREAK : kind == GRAPHEMEBREAK_BREAK) return it->pos;
    }
    return -1;
}
void ts_close_breaks(void *it) { free(it); }
void *ts_bidi(const char *text, int32_t n) {
    SBCodepointSequence seq = {SBStringEncodingUTF8, text, n};
    SBAlgorithmRef algo = SBAlgorithmCreate(&seq);
    if (!algo) return NULL;
    SBLevel *levels = malloc(n);
    for (int32_t i = 0; levels && i < n;) {
        SBParagraphRef paragraph = SBAlgorithmCreateParagraph(algo, i, n-i, SBLevelDefaultLTR);
        size_t count = paragraph ? SBParagraphGetLength(paragraph) : 0;
        if (!count || count > (size_t)(n-i)) {
            if (paragraph) SBParagraphRelease(paragraph);
            free(levels);
            levels = NULL;
            break;
        }
        memcpy(levels+i, SBParagraphGetLevelsPtr(paragraph), count);
        i += count;
        SBParagraphRelease(paragraph);
    }
    SBAlgorithmRelease(algo);
    return levels;
}
int32_t ts_level(void *levels, int32_t i) { return ((SBLevel *)levels)[i]; }
void ts_close_bidi(void *levels) { free(levels); }
