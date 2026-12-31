#pragma once
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include <float.h>
#include <stdarg.h>

#define HB_NO_ATEXIT
#define HB_NO_BUFFER_MESSAGE
#define HB_NO_BUFFER_SERIALIZE
#define HB_NO_BUFFER_VERIFY
#define HB_NO_ERRNO
#define HB_NO_GETENV
#define HB_NO_MMAP
#define HB_NO_OPEN
#define HB_NO_SETLOCALE
#define HB_NO_OT_FETCH
#define HB_NO_PRAGMA_GCC_DIAGNOSTIC
#define HAVE_RASTER
#define HB_NO_VISIBILITY
#define HB_NO_CMAP_LEGACY_SUBTABLES
#define HB_NO_FALLBACK_SHAPE
#define HB_NO_OT_LAYOUT_BLOCKLIST
#define HB_NO_AAT_LAYOUT_BLOCKLIST
#define HB_NO_OT_SHAPE_FALLBACK
#define NDEBUG
#define assert(x) ((void)0)

extern "C" {
void *hl_alloc(size_t);
void *hl_alloc_zero(size_t, size_t);
void *hl_resize(void *, size_t);
void hl_free(void *);
}
#define malloc hl_alloc
#define calloc hl_alloc_zero
#define realloc hl_resize
#define free hl_free
#define memcpy __builtin_memcpy
#define memmove __builtin_memmove
#define memcmp __builtin_memcmp
#define memset __builtin_memset
#define memchr __builtin_memchr
#define strlen __builtin_strlen
#define strcmp __builtin_strcmp
#define strncmp ts_compare
#define strchr __builtin_strchr
#define strrchr __builtin_strrchr
#define abs __builtin_abs
#define fabs __builtin_fabs
#define fabsf __builtin_fabsf
#define sqrt __builtin_sqrt
#define sqrtf __builtin_sqrtf
#define cos __builtin_cos
#define sin ts_sine
#define atan2 __builtin_atan2
#define pow __builtin_pow
#define floor __builtin_floor
#define ceil __builtin_ceil
#define round __builtin_round
#define trunc __builtin_trunc
#define fmod __builtin_fmod
#define isnan __builtin_isnan
#define isinf __builtin_isinf
#define isfinite __builtin_isfinite
#define signbit __builtin_signbit
#define INFINITY __builtin_inff()
#define NAN __builtin_nanf("")
#define M_PI 3.14159265358979323846
#define M_PI_2 1.57079632679489661923

inline void *operator new(size_t, void *p) noexcept { return p; }
inline void *operator new[](size_t, void *p) noexcept { return p; }

namespace std {
using ::size_t;
using nullptr_t = decltype(nullptr);
template<class T, T v> struct integral_constant {
    static constexpr T value = v;
    using type = integral_constant;
    constexpr operator T() const noexcept { return value; }
};
using true_type = integral_constant<bool, true>;
using false_type = integral_constant<bool, false>;
template<bool b, class T, class F> struct conditional { using type = T; };
template<class T, class F> struct conditional<false,T,F> { using type = F; };
template<bool b, class T = void> struct enable_if {};
template<class T> struct enable_if<true,T> { using type = T; };
template<class T> struct remove_reference { using type = __remove_reference_t(T); };
template<class T> struct remove_const { using type = __remove_const(T); };
template<class T> struct decay { using type = __decay(T); };
template<class T> using is_integral = integral_constant<bool, __is_integral(T)>;
template<class T> using is_floating_point = integral_constant<bool, __is_floating_point(T)>;
template<class T> using is_signed = integral_constant<bool, __is_signed(T)>;
template<class T> using is_reference = integral_constant<bool, __is_reference(T)>;
template<class T> using is_const = integral_constant<bool, __is_const(T)>;
template<class T, class U> using is_same = integral_constant<bool, __is_same(T,U)>;
template<class T, class U> using is_convertible = integral_constant<bool, __is_convertible(T,U)>;
template<class T, class... A> using is_constructible = integral_constant<bool, __is_constructible(T,A...)>;
template<class T, class... A> using is_trivially_constructible = integral_constant<bool, __is_trivially_constructible(T,A...)>;
template<class T> using is_copy_constructible = is_constructible<T,const T&>;
template<class T> using is_default_constructible = is_constructible<T>;
template<class T> using is_copy_assignable = integral_constant<bool, __is_assignable(T&,const T&)>;
template<class T> using is_move_assignable = integral_constant<bool, __is_assignable(T&,T&&)>;
template<class T> using is_nothrow_move_constructible = integral_constant<bool, __is_nothrow_constructible(T,T&&)>;
template<class T> using is_nothrow_move_assignable = integral_constant<bool, __is_nothrow_assignable(T&,T&&)>;
template<class T> using is_trivially_copy_constructible = is_trivially_constructible<T,const T&>;
template<class T> using is_trivially_copy_assignable = integral_constant<bool, __is_trivially_assignable(T&,const T&)>;
template<class T> using is_trivially_copyable = integral_constant<bool, __is_trivially_copyable(T)>;
template<class T> using is_trivially_destructible = integral_constant<bool, __is_trivially_destructible(T)>;
template<class T> struct numeric_limits {
    static constexpr T max() { return __is_signed(T) ? T((uint64_t(1) << (sizeof(T)*8-1))-1) : T(-1); }
    static constexpr T min() { return __is_signed(T) ? T(-max()-1) : T(0); }
};
template<class T> constexpr T *addressof(T& v) { return __builtin_addressof(v); }
template<class T> constexpr typename remove_reference<T>::type&& move(T&& v) {
    return static_cast<typename remove_reference<T>::type&&>(v);
}
template<class T> constexpr T&& forward(typename remove_reference<T>::type& v) { return static_cast<T&&>(v); }
template<class T> constexpr T&& forward(typename remove_reference<T>::type&& v) { return static_cast<T&&>(v); }
template<class T> void swap(T& x,T& y) { T v = std::move(x); x = std::move(y); y = std::move(v); }
template<class T> class initializer_list {
    const T *first;
    size_t count;
public:
    constexpr initializer_list() : first(nullptr), count(0) {}
    constexpr const T *begin() const { return first; }
    constexpr const T *end() const { return first+count; }
    constexpr size_t size() const { return count; }
};
template<class T> struct hash { size_t operator()(T n) const { return size_t(n); } };
template<class T> bool __builtin_isnan(T x) { return ::__builtin_isnan(x); }
template<class T> bool __builtin_isinf(T x) { return ::__builtin_isinf(x); }
template<class T> bool __builtin_isfinite(T x) { return ::__builtin_isfinite(x); }
template<class T> bool __builtin_signbit(T x) { return ::__builtin_signbit(x); }
enum { memory_order_relaxed=0, memory_order_acquire=2, memory_order_release=3, memory_order_acq_rel=4 };
inline void atomic_signal_fence(int order) { __atomic_signal_fence(order); }
template<class T> struct atomic {
    T value;
    constexpr atomic(T initial) : value(initial) {}
    T load(int order) const { T result; __atomic_load(&value, &result, order); return result; }
    void store(T n,int order) { __atomic_store(&value,&n,order); }
    T fetch_add(T n,int order) { return __atomic_fetch_add(&value,n,order); }
    bool compare_exchange_weak(T& old,T n,int success,int failure) {
        return __atomic_compare_exchange_n(&value,&old,n,true,success,failure);
    }
};
}
using hb_mutex_impl_t = unsigned;
#define hb_mutex_impl_init(m) (*(m) = 0)
#define hb_mutex_impl_lock(m) while (__atomic_exchange_n(m,1,2)) {}
#define hb_mutex_impl_unlock(m) __atomic_store_n(m,0,3)
#define hb_mutex_impl_finish(m) ((void)0)
#define HUGE_VAL __builtin_huge_val()
#define printf(...) 0
#define fprintf(...) 0
#define snprintf(...) (-1)
inline int atoi(const char *s) { int n=0; while (*s >= 48 && *s <= 57) n = n*10 + *s++ - 48; return n; }
#define isspace(c) ((c)==32 || unsigned((c)-9)<5)
#define ceilf(x) ((float)ts_ceil(x))
#define floorf(x) ((float)ts_floor(x))
#define cosf(x) ((float)__builtin_cos(x))
#define sinf(x) ((float)ts_sine(x))
#define tanf(x) ((float)__builtin_tan(x))
#define atanf(x) ((float)__builtin_atan(x))
#define log2 __builtin_log2
#define hypotf(x,y) ((float)__builtin_hypot(x,y))
#define strncpy ts_copy
#define strstr ts_find
inline void qsort(void *base,size_t count,size_t size,int (*cmp)(const void*, const void*)) {
    auto *data = static_cast<unsigned char *>(base);
    for (size_t gap = count / 2; gap; gap /= 2)
        for (size_t i = gap; i < count; ++i)
            for (size_t j = i; j >= gap; j -= gap) {
                auto *a = data + (j-gap)*size;
                auto *b = data + j*size;
                if (cmp(a,b) <= 0) break;
                for (size_t k = 0; k < size; k++) std::swap(a[k],b[k]);
            }
}
#define vfprintf(...) 0
#define atan2f(x,y) ((float)__builtin_atan2(x,y))
#define fmodf(x,y) ((float)ts_mod(x,y))
static __attribute__((noinline)) double ts_sine(double x) { return __builtin_sin(x); }
static __attribute__((noinline)) double ts_mod(double x,double y) { return __builtin_fmod(x,y); }
static __attribute__((noinline)) double ts_floor(double x) { return __builtin_floor(x); }
static __attribute__((noinline)) double ts_ceil(double x) { return __builtin_ceil(x); }
static int ts_compare(const char *a, const char *b, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        if (a[i] != b[i]) return static_cast<unsigned char>(a[i]) - static_cast<unsigned char>(b[i]);
        if (!a[i]) break;
    }
    return 0;
}
static const char *ts_find(const char *text, const char *part) {
    size_t n = strlen(part);
    if (!n) return text;
    for (; *text; ++text) if (!ts_compare(text,part,n)) return text;
    return nullptr;
}
static char *ts_copy(char *out, const char *text, size_t n) {
    size_t i = 0;
    for (; i < n && text[i]; ++i) out[i] = text[i];
    for (; i < n; ++i) out[i] = 0;
    return out;
}
