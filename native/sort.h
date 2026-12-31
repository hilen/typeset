static int ts_prefix(const char *a, const char *b, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (a[i] != b[i]) return (unsigned char)a[i] - (unsigned char)b[i];
        if (!a[i]) break;
    }
    return 0;
}
#define strncmp ts_prefix

static void ts_sort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *)) {
    uint8_t *bytes = base;
    for (size_t gap = count / 2; gap; gap /= 2)
        for (size_t i = gap; i < count; ++i)
            for (size_t j = i; j >= gap; j -= gap) {
                uint8_t *a = bytes + (j-gap)*size;
                uint8_t *b = bytes + j*size;
                if (compare(a, b) <= 0) break;
                for (size_t k = 0; k < size; k++) {
                    uint8_t value = a[k];
                    a[k] = b[k];
                    b[k] = value;
                }
            }
}
#define qsort ts_sort
