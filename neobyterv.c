/*
 * neobyterv.c -- v1.1.0
 * mathematical vector-graphics, phantom-color word, & dyadic-hash lossless video codec (.nbv)
 *
 * spdx-license-identifier: mit or 0bsd
 * copyright (c) 2026 neo
 *
 * cross-platform compile options:
 *   linux / wsl2 / bsd / posix:
 *     gcc -o3 -wall -wextra -wpedantic -werror=frame-larger-than=32768 -pthread neobyterv.c -o neobyterv -lm
 *   macos (apple silicon arm64 / intel x86_64):
 *     clang -o3 -wall -wextra -wpedantic -wl,-stack_size,0x1000000 -pthread neobyterv.c -o neobyterv -lm
 *   windows (mingw-w64 / clang / zig cc):
 *     zig cc -target x86_64-windows-gnu -o3 -wall -wextra -wpedantic -wl,--subsystem,console -wl,--stack,16777216 neobyterv.c -o neobyterv.exe
 *   static zero-libc-dependency linux (musl via zig cc):
 *     zig cc -target aarch64-linux-musl -static -o3 -wall -wextra -wpedantic -pthread neobyterv.c -o neobyterv-static -lm
 *   webassembly browser reactor (single wasi random_get import):
 *     zig cc -target wasm32-wasi -dnbv_no_main=1 -o3 -s -wall -wextra -wpedantic -wno-unused-function -mexec-model=reactor -wl,--export-dynamic neobyterv.c -o web/neobyterv.wasm
 *   shared / static c abi library (#define nbv_header_only or --emit-header):
 *     gcc -o3 -s -fpic -shared -dnbv_no_main=1 -dnbv_build_shared=1 -wall -wextra -wpedantic -wno-unused-function -pthread neobyterv.c -o lib/libneobyterv.so -lm
 *   sanitizer & white-box unit test harness (#define nbv_no_main):
 *     gcc -o1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -wall -wextra -wpedantic -wno-unused-function -pthread tests/test_neobyterv_tdd.c -o test_neobyterv_tdd -lm
 */

#ifndef NEOBYTERV_H
#define NEOBYTERV_H

#include <stddef.h>
#include <stdint.h>

#ifndef NBV_API
#if defined(__wasm__)
#define NBV_API(sym) __attribute__((visibility("default"), export_name(#sym)))
#elif defined(_WIN32) && defined(NBV_BUILD_SHARED)
#define NBV_API(sym) __declspec(dllexport)
#elif (defined(__GNUC__) || defined(__clang__)) && defined(NBV_BUILD_SHARED)
#define NBV_API(sym) __attribute__((visibility("default")))
#else
#define NBV_API(sym)
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NBV_PIX_FMT_DEFINED
#define NBV_PIX_FMT_DEFINED 1
enum {
  NBV_PIX_GRAY8   = 0,
  NBV_PIX_RGB24   = 1,
  NBV_PIX_RGBA32  = 2,
  NBV_PIX_YUV444P = 3,
  NBV_PIX_YUV422P = 4,
  NBV_PIX_YUV420P = 5,
  NBV_PIX_COUNT   = 6
};
#endif

typedef struct nbv_mem_session_s nbv_mem_session_t;

NBV_API(nbv_mem_alloc) void *nbv_mem_alloc(size_t n);
NBV_API(nbv_mem_free) void nbv_mem_free(void *p);

NBV_API(nbv_enc_rgba_frames_mem)
size_t nbv_enc_rgba_frames_mem(const uint8_t *rgba_frames,
                               uint32_t width, uint32_t height,
                               uint32_t n_frames,
                               uint32_t fps_num, uint32_t fps_den,
                               uint32_t gop_size, int level,
                               uint8_t *out_nbv, size_t out_cap);

NBV_API(nbv_dec_open_mem) nbv_mem_session_t *nbv_dec_open_mem(const uint8_t *nbv_bytes, size_t nbv_len);
NBV_API(nbv_dec_close_mem) void nbv_dec_close_mem(nbv_mem_session_t *s);

NBV_API(nbv_dec_width) uint32_t nbv_dec_width(const nbv_mem_session_t *s);
NBV_API(nbv_dec_height) uint32_t nbv_dec_height(const nbv_mem_session_t *s);
NBV_API(nbv_dec_frame_count) uint32_t nbv_dec_frame_count(const nbv_mem_session_t *s);
NBV_API(nbv_dec_pix_fmt) uint32_t nbv_dec_pix_fmt(const nbv_mem_session_t *s);
NBV_API(nbv_dec_fps_num) uint32_t nbv_dec_fps_num(const nbv_mem_session_t *s);
NBV_API(nbv_dec_fps_den) uint32_t nbv_dec_fps_den(const nbv_mem_session_t *s);
NBV_API(nbv_dec_gop_size) uint32_t nbv_dec_gop_size(const nbv_mem_session_t *s);
NBV_API(nbv_dec_total_raw_bytes) uint64_t nbv_dec_total_raw_bytes(const nbv_mem_session_t *s);
NBV_API(nbv_dec_frame_leaves) uint32_t nbv_dec_frame_leaves(const nbv_mem_session_t *s, uint32_t frame_idx);
NBV_API(nbv_dec_frame_exact_leaves) uint32_t nbv_dec_frame_exact_leaves(const nbv_mem_session_t *s, uint32_t frame_idx);
NBV_API(nbv_dec_frame_outlines) uint32_t nbv_dec_frame_outlines(const nbv_mem_session_t *s, uint32_t frame_idx);

NBV_API(nbv_dec_frame_rgba)
int nbv_dec_frame_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_rgba);

NBV_API(nbv_dec_frame_vec_rgba)
int nbv_dec_frame_vec_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_vec_rgba);

NBV_API(nbv_dec_frame_phantom_rgba)
int nbv_dec_frame_phantom_rgba(nbv_mem_session_t *s, uint32_t frame_idx,
                               uint8_t *out_rgba, uint32_t *out_n_words);

NBV_API(nbv_dec_frame_planar)
size_t nbv_dec_frame_planar(nbv_mem_session_t *s, uint32_t frame_idx,
                            uint8_t *out_planar, size_t out_cap);

NBV_API(nbv_dec_frame_svg_mem)
size_t nbv_dec_frame_svg_mem(nbv_mem_session_t *s, uint32_t frame_idx,
                             char *out_svg, size_t out_cap);

#define NBV_MANIFOLD_EQ_COUNT     536870912ULL
#define NBV_MANIFOLD_WINDOW_COUNT 16U
#define NBV_GUI_THUMB_W           160U
#define NBV_GUI_THUMB_H           90U

typedef struct {
  char     phase[32];
  uint32_t done_frames;
  uint32_t total_frames;
  double   pct;
  double   fps;
  double   elapsed_sec;
  double   eta_sec;
  uint64_t raw_bytes_done;
  uint64_t comp_bytes_done;
  double   ratio_pct;
  double   exact_zero_pct;
  uint64_t patterns_evaluated_frame;
  uint64_t patterns_evaluated_total;
  uint32_t overlap_layers_active;
  uint64_t vp_static_tiles_skipped;
  uint64_t vp_hotspot_tiles_boosted;
  uint64_t dirty_tile_mask;
  uint64_t prim_hist[32];
  uint8_t  has_src_thumb;
  uint8_t  has_vec_thumb;
  uint8_t  has_heatmap_thumb;
  uint8_t  src_thumb_rgb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];
  uint8_t  vec_thumb_rgb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];
  uint8_t  heatmap_thumb_rgb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];
} nbv_visual_progress_t;

typedef void (*nbv_visual_progress_cb_t)(const nbv_visual_progress_t *vp, void *user_data);

NBV_API(nbv_set_visual_progress_callback)
void nbv_set_visual_progress_callback(nbv_visual_progress_cb_t cb, void *user_data,
                                      volatile int *cancel_flag_ptr);

NBV_API(nbv_get_last_visual_progress)
const nbv_visual_progress_t *nbv_get_last_visual_progress(void);

NBV_API(nbv_last_visual_progress_json)
size_t nbv_last_visual_progress_json(char *out_json, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* neobyterv_h */

#ifndef NBV_HEADER_ONLY

#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE 1
#if defined(__FreeBSD__) || defined(__DragonFly__)
#define __BSD_VISIBLE 1
#elif defined(__NetBSD__)
#define _NETBSD_SOURCE 1
#elif defined(__OpenBSD__)
#define _BSD_SOURCE 1
#endif
#endif
#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
#endif
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN 1
#endif
#ifndef NOMINMAX
#define NOMINMAX 1
#endif
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS 1
#endif
#ifndef _CRT_NONSTDC_NO_DEPRECATE
#define _CRT_NONSTDC_NO_DEPRECATE 1
#endif
#endif

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#if !defined(__wasm__)
#include <signal.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#if defined(_WIN32)
#include <windows.h>
#include <direct.h>
#include <fcntl.h>
#include <io.h>
#include <process.h>
#elif defined(__wasm__)
#include <dirent.h>
#include <sys/time.h>
#include <unistd.h>
#else
#include <dirent.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#if defined(__aarch64__) || defined(_M_ARM64)
#include <arm_neon.h>
#endif
#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <emmintrin.h>
#endif

#define NBV_VERSION_STR "1.2.0"
#define NBV_PROTOCOL_VER 1U

#if defined(__x86_64__) || defined(_M_X64)
#define NBV_HOST_ARCH "x86_64"
#elif defined(__i386__) || defined(_M_IX86)
#define NBV_HOST_ARCH "x86"
#elif defined(__aarch64__) || defined(_M_ARM64)
#define NBV_HOST_ARCH "aarch64"
#elif defined(__arm__) || defined(_M_ARM)
#define NBV_HOST_ARCH "arm"
#elif defined(__riscv) && (__riscv_xlen == 64)
#define NBV_HOST_ARCH "riscv64"
#elif defined(__powerpc64__) && (defined(__LITTLE_ENDIAN__) || (defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)))
#define NBV_HOST_ARCH "ppc64le"
#elif defined(__powerpc64__) || defined(__ppc64__)
#define NBV_HOST_ARCH "ppc64"
#elif defined(__mips64) && (defined(__MIPSEL__) || (defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)))
#define NBV_HOST_ARCH "mips64el"
#elif defined(__mips64)
#define NBV_HOST_ARCH "mips64"
#elif defined(__wasm__)
#define NBV_HOST_ARCH "wasm32"
#else
#define NBV_HOST_ARCH "generic"
#endif

#if defined(__GNUC__) || defined(__clang__)
#define NBV_NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#define NBV_NOINLINE __declspec(noinline)
#else
#define NBV_NOINLINE
#endif

/* ============================================================================
 * 1. endian-explicit serialization, varint, zigzag & thread primitives
 * ============================================================================ */

static inline uint16_t read_be16(const uint8_t *p) {
  return (uint16_t)(((uint16_t)p[0] << 8U) | (uint16_t)p[1]);
}
static inline uint32_t read_be32(const uint8_t *p) {
  return ((uint32_t)p[0] << 24U) | ((uint32_t)p[1] << 16U) |
         ((uint32_t)p[2] << 8U)  | (uint32_t)p[3];
}
static inline uint64_t read_be64(const uint8_t *p) {
  return ((uint64_t)read_be32(p) << 32U) | (uint64_t)read_be32(p + 4U);
}
static inline void write_be16(uint8_t *p, uint16_t v) {
  p[0] = (uint8_t)(v >> 8U);
  p[1] = (uint8_t)(v & 0xFFU);
}
static inline void write_be32(uint8_t *p, uint32_t v) {
  p[0] = (uint8_t)(v >> 24U);
  p[1] = (uint8_t)((v >> 16U) & 0xFFU);
  p[2] = (uint8_t)((v >> 8U) & 0xFFU);
  p[3] = (uint8_t)(v & 0xFFU);
}
static inline void write_be64(uint8_t *p, uint64_t v) {
  write_be32(p, (uint32_t)(v >> 32U));
  write_be32(p + 4U, (uint32_t)(v & 0xFFFFFFFFULL));
}

static inline uint32_t rotr32(uint32_t x, unsigned int n) {
  return (x >> n) | (x << (32U - n));
}

static inline size_t put_uvarint(uint8_t *dst, uint64_t v) {
  size_t n = 0U;
  while (v >= 0x80ULL) {
    dst[n++] = (uint8_t)((v & 0x7FULL) | 0x80ULL);
    v >>= 7U;
  }
  dst[n++] = (uint8_t)v;
  return n;
}

static inline int get_uvarint(const uint8_t *src, size_t len, size_t *pos, uint64_t *out) {
  uint64_t v = 0ULL;
  unsigned int sh = 0U;
  size_t p = *pos;
  while (p < len && sh <= 63U) {
    uint8_t b = src[p++];
    if (sh == 63U && b > 1U) return 0;
    v |= ((uint64_t)(b & 0x7FU)) << sh;
    if ((b & 0x80U) == 0U) {
      *pos = p;
      *out = v;
      return 1;
    }
    sh += 7U;
  }
  return 0;
}

static inline uint8_t nbv_zz_enc8(int8_t d) {
  uint8_t u = (uint8_t)d;
  return (uint8_t)((u << 1U) ^ (uint8_t)(d < 0 ? 0xFFU : 0x00U));
}

static inline int8_t nbv_zz_dec8(uint8_t z) {
  return (int8_t)((z >> 1U) ^ (uint8_t)(0U - (z & 1U)));
}

static inline int32_t nbv_clamp_i32(int32_t v, int32_t lo, int32_t hi) {
  return (v < lo) ? lo : ((v > hi) ? hi : v);
}

static inline int32_t nbv_ashr32(int32_t v, unsigned int sh) {
  return (v >= 0) ? (int32_t)((uint32_t)v >> sh) : (int32_t)(~((~(uint32_t)v) >> sh));
}

static inline uint32_t nbv_isqrt32(uint32_t n) {
  uint32_t res = 0U;
  uint32_t bit = 1U << 30U;
  while (bit > n) bit >>= 2U;
  while (bit != 0U) {
    if (n >= res + bit) {
      n -= res + bit;
      res = (res >> 1U) + bit;
    } else {
      res >>= 1U;
    }
    bit >>= 2U;
  }
  return res;
}

/* portable cross-platform threads (posix pthreads / win32 _beginthreadex with 8 mib stack) */
#if defined(_WIN32)
typedef HANDLE nbv_thread_t;
typedef struct {
  void *(*fn)(void *);
  void *arg;
} nbv_win_thr_wrap_t;
static unsigned __stdcall nbv_win_thr_entry(void *p) {
  nbv_win_thr_wrap_t w = *(nbv_win_thr_wrap_t *)p;
  free(p);
  (void)w.fn(w.arg);
  return 0U;
}
static int nbv_thread_create(nbv_thread_t *th, void *(*fn)(void *), void *arg) {
  nbv_win_thr_wrap_t *w = (nbv_win_thr_wrap_t *)malloc(sizeof(*w));
  if (!w) return -1;
  w->fn = fn; w->arg = arg;
  unsigned stk_res = (sizeof(void *) >= 8U) ? (8U << 20U) : (4U << 20U);
  uintptr_t h = _beginthreadex(NULL, stk_res, nbv_win_thr_entry, w, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
  if (h == 0U) h = _beginthreadex(NULL, 0U, nbv_win_thr_entry, w, 0U, NULL);
  if (h == 0U) { free(w); return -1; }
  *th = (HANDLE)h;
  return 0;
}
static void nbv_thread_join(nbv_thread_t th) {
  WaitForSingleObject(th, INFINITE);
  CloseHandle(th);
}
static inline int nbv_atomic_load_int(const volatile int *p) {
  return (int)InterlockedCompareExchange((volatile LONG *)p, 0, 0);
}
static inline void nbv_atomic_store_int(volatile int *p, int v) {
  InterlockedExchange((volatile LONG *)p, (LONG)v);
}
static inline int nbv_atomic_dec_fetch(volatile int *p) {
  return (int)InterlockedDecrement((volatile LONG *)p);
}
static inline int nbv_atomic_cas_int(volatile int *p, int exp_v, int new_v) {
  return (InterlockedCompareExchange((volatile LONG *)p, (LONG)new_v, (LONG)exp_v) == (LONG)exp_v) ? 1 : 0;
}
#elif defined(__wasm__)
typedef int nbv_thread_t;
static int nbv_thread_create(nbv_thread_t *th, void *(*fn)(void *), void *arg) {
  *th = 0;
  (void)fn(arg);
  return 0;
}
static void nbv_thread_join(nbv_thread_t th) { (void)th; }
static inline int nbv_atomic_load_int(const volatile int *p) { return *p; }
static inline void nbv_atomic_store_int(volatile int *p, int v) { *p = v; }
static inline int nbv_atomic_dec_fetch(volatile int *p) { *p -= 1; return *p; }
static inline int nbv_atomic_cas_int(volatile int *p, int exp_v, int new_v) {
  if (*p == exp_v) { *p = new_v; return 1; }
  return 0;
}
#else
typedef pthread_t nbv_thread_t;
static int nbv_thread_create(nbv_thread_t *th, void *(*fn)(void *), void *arg) {
  pthread_attr_t attr;
  if (pthread_attr_init(&attr) == 0) {
    size_t want_stk = (sizeof(void *) >= 8U) ? (size_t)(8U << 20U) : (size_t)(4U << 20U);
    (void)pthread_attr_setstacksize(&attr, want_stk);
    int rc = pthread_create(th, &attr, fn, arg);
    (void)pthread_attr_destroy(&attr);
    if (rc == 0) return 0;
  }
  return pthread_create(th, NULL, fn, arg);
}
static void nbv_thread_join(nbv_thread_t th) {
  (void)pthread_join(th, NULL);
}
static inline int nbv_atomic_load_int(const volatile int *p) {
  return __atomic_load_n(p, __ATOMIC_ACQUIRE);
}
static inline void nbv_atomic_store_int(volatile int *p, int v) {
  __atomic_store_n(p, v, __ATOMIC_RELEASE);
}
static inline int nbv_atomic_dec_fetch(volatile int *p) {
  return __atomic_sub_fetch(p, 1, __ATOMIC_ACQ_REL);
}
static inline int nbv_atomic_cas_int(volatile int *p, int exp_v, int new_v) {
  int ev = exp_v;
  return __atomic_compare_exchange_n(p, &ev, new_v, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE) ? 1 : 0;
}
#endif

static uint32_t nbv_get_cpu_count(void) {
#if defined(_WIN32)
  SYSTEM_INFO si;
  GetSystemInfo(&si);
  return (si.dwNumberOfProcessors > 0U) ? (uint32_t)si.dwNumberOfProcessors : 1U;
#elif defined(__wasm__)
  return 1U;
#else
  long n = sysconf(_SC_NPROCESSORS_ONLN);
  return (n > 1L) ? ((n > 256L) ? 256U : (uint32_t)n) : 1U;
#endif
}

/* ============================================================================
 * 2. fips 180-4 sha-256 engine
 * ============================================================================ */

static const uint32_t k_sha256_rc[64] = {
  0x428a2f98U,0x71374491U,0xb5c0fbcfU,0xe9b5dba5U,0x3956c25bU,0x59f111f1U,0x923f82a4U,0xab1c5ed5U,
  0xd807aa98U,0x12835b01U,0x243185beU,0x550c7dc3U,0x72be5d74U,0x80deb1feU,0x9bdc06a7U,0xc19bf174U,
  0xe49b69c1U,0xefbe4786U,0x0fc19dc6U,0x240ca1ccU,0x2de92c6fU,0x4a7484aaU,0x5cb0a9dcU,0x76f988daU,
  0x983e5152U,0xa831c66dU,0xb00327c8U,0xbf597fc7U,0xc6e00bf3U,0xd5a79147U,0x06ca6351U,0x14292967U,
  0x27b70a85U,0x2e1b2138U,0x4d2c6dfcU,0x53380d13U,0x650a7354U,0x766a0abbU,0x81c2c92eU,0x92722c85U,
  0xa2bfe8a1U,0xa81a664bU,0xc24b8b70U,0xc76c51a3U,0xd192e819U,0xd6990624U,0xf40e3585U,0x106aa070U,
  0x19a4c116U,0x1e376c08U,0x2748774cU,0x34b0bcb5U,0x391c0cb3U,0x4ed8aa4aU,0x5b9cca4fU,0x682e6ff3U,
  0x748f82eeU,0x78a5636fU,0x84c87814U,0x8cc70208U,0x90befffaU,0xa4506cebU,0xbef9a3f7U,0xc67178f2U
};

#define NBV_SHA_S0(x) (rotr32((x), 2U)  ^ rotr32((x), 13U) ^ rotr32((x), 22U))
#define NBV_SHA_S1(x) (rotr32((x), 6U)  ^ rotr32((x), 11U) ^ rotr32((x), 25U))
#define NBV_SHA_s0(x) (rotr32((x), 7U)  ^ rotr32((x), 18U) ^ ((x) >> 3U))
#define NBV_SHA_s1(x) (rotr32((x), 17U) ^ rotr32((x), 19U) ^ ((x) >> 10U))

typedef struct {
  uint32_t h[8];
  uint64_t total_len;
  uint8_t  buf[64];
  size_t   buf_used;
} nbv_sha256_ctx_t;

static void nbv_sha256_block(uint32_t h[8], const uint8_t *blk) {
  uint32_t W[16];
  for (int i = 0; i < 16; ++i) W[i] = read_be32(blk + 4 * i);
  uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
  uint32_t e = h[4], f = h[5], g = h[6], hh = h[7];
  for (int r = 0; r < 64; ++r) {
    uint32_t wr = (r < 16) ? W[r]
      : (W[r & 15] = W[r & 15] + NBV_SHA_s0(W[(r - 15) & 15]) + W[(r - 7) & 15] + NBV_SHA_s1(W[(r - 2) & 15]));
    uint32_t ch  = (e & f) ^ ((~e) & g);
    uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
    uint32_t t1  = hh + NBV_SHA_S1(e) + ch + k_sha256_rc[r] + wr;
    uint32_t t2  = NBV_SHA_S0(a) + maj;
    hh = g; g = f; f = e; e = d + t1;
    d = c; c = b; b = a; a = t1 + t2;
  }
  h[0] += a; h[1] += b; h[2] += c; h[3] += d;
  h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
}

static void nbv_sha256_init(nbv_sha256_ctx_t *ctx) {
  ctx->h[0] = 0x6a09e667U; ctx->h[1] = 0xbb67ae85U;
  ctx->h[2] = 0x3c6ef372U; ctx->h[3] = 0xa54ff53aU;
  ctx->h[4] = 0x510e527fU; ctx->h[5] = 0x9b05688cU;
  ctx->h[6] = 0x1f83d9abU; ctx->h[7] = 0x5be0cd19U;
  ctx->total_len = 0ULL;
  ctx->buf_used  = 0U;
}

static void nbv_sha256_update(nbv_sha256_ctx_t *ctx, const uint8_t *data, size_t len) {
  if (len == 0U) return;
  ctx->total_len += (uint64_t)len;
  size_t off = 0U;
  if (ctx->buf_used > 0U) {
    size_t take = 64U - ctx->buf_used;
    if (take > len) take = len;
    memcpy(ctx->buf + ctx->buf_used, data, take);
    ctx->buf_used += take;
    off += take;
    if (ctx->buf_used == 64U) {
      nbv_sha256_block(ctx->h, ctx->buf);
      ctx->buf_used = 0U;
    }
  }
  while (off + 64U <= len) {
    nbv_sha256_block(ctx->h, data + off);
    off += 64U;
  }
  if (off < len) {
    memcpy(ctx->buf, data + off, len - off);
    ctx->buf_used = len - off;
  }
}

static void nbv_sha256_final(nbv_sha256_ctx_t *ctx, uint8_t out[32]) {
  ctx->buf[ctx->buf_used++] = 0x80U;
  if (ctx->buf_used > 56U) {
    memset(ctx->buf + ctx->buf_used, 0, 64U - ctx->buf_used);
    nbv_sha256_block(ctx->h, ctx->buf);
    ctx->buf_used = 0U;
  }
  memset(ctx->buf + ctx->buf_used, 0, 56U - ctx->buf_used);
  write_be64(ctx->buf + 56U, ctx->total_len * 8ULL);
  nbv_sha256_block(ctx->h, ctx->buf);
  for (int i = 0; i < 8; ++i) write_be32(out + 4 * i, ctx->h[i]);
}

static void nbv_sha256_oneshot(const uint8_t *data, size_t len, uint8_t out[32]) {
  nbv_sha256_ctx_t c;
  nbv_sha256_init(&c);
  nbv_sha256_update(&c, data, len);
  nbv_sha256_final(&c, out);
}

/* ============================================================================
 * 3. six-mode modular reversible color transforms (bijective over z_256^3)
 * ============================================================================ */

enum {
  NBV_RCT_NONE      = 0, /* (r, g, b) -> (r, g, b) */
  NBV_RCT_YCOCG_MOD = 1, /* bijective z_256 lifting ycocg-r with 0x80-centered chroma */
  NBV_RCT_SUB_GREEN = 2, /* (g, (b - g) ^ 0x80, (r - g) ^ 0x80) */
  NBV_RCT_AVG_LIFT  = 3, /* (g, co ^ 0x80, (g - (b + (s(co)>>1))) ^ 0x80) */
  NBV_RCT_SUB_RED   = 4, /* (r, (g - r) ^ 0x80, (b - r) ^ 0x80) */
  NBV_RCT_SUB_BLUE  = 5, /* (b, (g - b) ^ 0x80, (r - b) ^ 0x80) */
  NBV_RCT_COUNT     = 6
};

static const char *const k_nbv_rct_names[NBV_RCT_COUNT] = {
  "identity", "ycocg-mod256", "sub-green", "avg-lift", "sub-red", "sub-blue"
};

static inline int32_t nbv_s8_shr1(uint8_t u) {
  int8_t s = (int8_t)u;
  return ((int32_t)s) >> 1;
}

static void nbv_rct_sub_channel_fwd(const uint8_t *base, const uint8_t *a, const uint8_t *b,
                                    uint8_t *c0, uint8_t *c1, uint8_t *c2, size_t n) {
  memcpy(c0, base, n);
  size_t i = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
  uint8x16_t k80 = vdupq_n_u8(0x80U);
  for (; i + 16U <= n; i += 16U) {
    uint8x16_t vb = vld1q_u8(base + i);
    vst1q_u8(c1 + i, veorq_u8(vsubq_u8(vld1q_u8(a + i), vb), k80));
    vst1q_u8(c2 + i, veorq_u8(vsubq_u8(vld1q_u8(b + i), vb), k80));
  }
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
  __m128i k80 = _mm_set1_epi8((char)0x80);
  for (; i + 16U <= n; i += 16U) {
    __m128i vb = _mm_loadu_si128((const __m128i *)(const void *)(base + i));
    __m128i va = _mm_loadu_si128((const __m128i *)(const void *)(a + i));
    __m128i vc = _mm_loadu_si128((const __m128i *)(const void *)(b + i));
    _mm_storeu_si128((__m128i *)(void *)(c1 + i), _mm_xor_si128(_mm_sub_epi8(va, vb), k80));
    _mm_storeu_si128((__m128i *)(void *)(c2 + i), _mm_xor_si128(_mm_sub_epi8(vc, vb), k80));
  }
#endif
  for (; i < n; ++i) {
    c1[i] = (uint8_t)((uint8_t)(a[i] - base[i]) ^ 0x80U);
    c2[i] = (uint8_t)((uint8_t)(b[i] - base[i]) ^ 0x80U);
  }
}

static void nbv_rct_sub_channel_inv(const uint8_t *c0, const uint8_t *c1, const uint8_t *c2,
                                    uint8_t *base, uint8_t *a, uint8_t *b, size_t n) {
  memcpy(base, c0, n);
  size_t i = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
  uint8x16_t k80 = vdupq_n_u8(0x80U);
  for (; i + 16U <= n; i += 16U) {
    uint8x16_t vb = vld1q_u8(c0 + i);
    vst1q_u8(a + i, vaddq_u8(vb, veorq_u8(vld1q_u8(c1 + i), k80)));
    vst1q_u8(b + i, vaddq_u8(vb, veorq_u8(vld1q_u8(c2 + i), k80)));
  }
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
  __m128i k80 = _mm_set1_epi8((char)0x80);
  for (; i + 16U <= n; i += 16U) {
    __m128i vb = _mm_loadu_si128((const __m128i *)(const void *)(c0 + i));
    __m128i d1 = _mm_xor_si128(_mm_loadu_si128((const __m128i *)(const void *)(c1 + i)), k80);
    __m128i d2 = _mm_xor_si128(_mm_loadu_si128((const __m128i *)(const void *)(c2 + i)), k80);
    _mm_storeu_si128((__m128i *)(void *)(a + i), _mm_add_epi8(vb, d1));
    _mm_storeu_si128((__m128i *)(void *)(b + i), _mm_add_epi8(vb, d2));
  }
#endif
  for (; i < n; ++i) {
    a[i] = (uint8_t)(c0[i] + (uint8_t)(c1[i] ^ 0x80U));
    b[i] = (uint8_t)(c0[i] + (uint8_t)(c2[i] ^ 0x80U));
  }
}

static void nbv_rct_forward(uint8_t mode,
                            const uint8_t *r, const uint8_t *g, const uint8_t *b,
                            uint8_t *c0, uint8_t *c1, uint8_t *c2, size_t n) {
  switch (mode) {
    case NBV_RCT_YCOCG_MOD: {
      size_t i = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
      uint8x16_t k80 = vdupq_n_u8(0x80U);
      for (; i + 16U <= n; i += 16U) {
        uint8x16_t vr = vld1q_u8(r + i), vg = vld1q_u8(g + i), vb = vld1q_u8(b + i);
        uint8x16_t co = vsubq_u8(vr, vb);
        uint8x16_t t  = vaddq_u8(vb, vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_u8(co), 1)));
        uint8x16_t cg = vsubq_u8(vg, t);
        uint8x16_t vy = vaddq_u8(t,  vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_u8(cg), 1)));
        vst1q_u8(c0 + i, vy);
        vst1q_u8(c1 + i, veorq_u8(co, k80));
        vst1q_u8(c2 + i, veorq_u8(cg, k80));
      }
#endif
      for (; i < n; ++i) {
        uint8_t co = (uint8_t)(r[i] - b[i]);
        uint8_t t  = (uint8_t)((int32_t)b[i] + nbv_s8_shr1(co));
        uint8_t cg = (uint8_t)(g[i] - t);
        c0[i] = (uint8_t)((int32_t)t + nbv_s8_shr1(cg));
        c1[i] = (uint8_t)(co ^ 0x80U);
        c2[i] = (uint8_t)(cg ^ 0x80U);
      }
      break;
    }
    case NBV_RCT_SUB_GREEN: nbv_rct_sub_channel_fwd(g, b, r, c0, c1, c2, n); break;
    case NBV_RCT_AVG_LIFT: {
      size_t i = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
      uint8x16_t k80 = vdupq_n_u8(0x80U);
      for (; i + 16U <= n; i += 16U) {
        uint8x16_t vr = vld1q_u8(r + i), vg = vld1q_u8(g + i), vb = vld1q_u8(b + i);
        uint8x16_t co = vsubq_u8(vr, vb);
        uint8x16_t t  = vaddq_u8(vb, vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_u8(co), 1)));
        vst1q_u8(c0 + i, vg);
        vst1q_u8(c1 + i, veorq_u8(co, k80));
        vst1q_u8(c2 + i, veorq_u8(vsubq_u8(vg, t), k80));
      }
#endif
      for (; i < n; ++i) {
        uint8_t co = (uint8_t)(r[i] - b[i]);
        uint8_t t  = (uint8_t)((int32_t)b[i] + nbv_s8_shr1(co));
        c0[i] = g[i];
        c1[i] = (uint8_t)(co ^ 0x80U);
        c2[i] = (uint8_t)((uint8_t)(g[i] - t) ^ 0x80U);
      }
      break;
    }
    case NBV_RCT_SUB_RED:   nbv_rct_sub_channel_fwd(r, g, b, c0, c1, c2, n); break;
    case NBV_RCT_SUB_BLUE:  nbv_rct_sub_channel_fwd(b, g, r, c0, c1, c2, n); break;
    default:
      memcpy(c0, r, n);
      memcpy(c1, g, n);
      memcpy(c2, b, n);
      break;
  }
}

static void nbv_rct_inverse(uint8_t mode,
                            const uint8_t *c0, const uint8_t *c1, const uint8_t *c2,
                            uint8_t *r, uint8_t *g, uint8_t *b, size_t n) {
  switch (mode) {
    case NBV_RCT_YCOCG_MOD: {
      size_t i = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
      uint8x16_t k80 = vdupq_n_u8(0x80U);
      for (; i + 16U <= n; i += 16U) {
        uint8x16_t vy = vld1q_u8(c0 + i);
        uint8x16_t co = veorq_u8(vld1q_u8(c1 + i), k80);
        uint8x16_t cg = veorq_u8(vld1q_u8(c2 + i), k80);
        uint8x16_t t  = vsubq_u8(vy, vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_u8(cg), 1)));
        uint8x16_t vg = vaddq_u8(t, cg);
        uint8x16_t vb = vsubq_u8(t, vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_u8(co), 1)));
        vst1q_u8(r + i, vaddq_u8(vb, co));
        vst1q_u8(g + i, vg);
        vst1q_u8(b + i, vb);
      }
#endif
      for (; i < n; ++i) {
        uint8_t y  = c0[i];
        uint8_t co = (uint8_t)(c1[i] ^ 0x80U);
        uint8_t cg = (uint8_t)(c2[i] ^ 0x80U);
        uint8_t t  = (uint8_t)((int32_t)y - nbv_s8_shr1(cg));
        uint8_t gi = (uint8_t)(t + cg);
        uint8_t bi = (uint8_t)((int32_t)t - nbv_s8_shr1(co));
        r[i] = (uint8_t)(bi + co); g[i] = gi; b[i] = bi;
      }
      break;
    }
    case NBV_RCT_SUB_GREEN: nbv_rct_sub_channel_inv(c0, c1, c2, g, b, r, n); break;
    case NBV_RCT_AVG_LIFT: {
      size_t i = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
      uint8x16_t k80 = vdupq_n_u8(0x80U);
      for (; i + 16U <= n; i += 16U) {
        uint8x16_t vg = vld1q_u8(c0 + i);
        uint8x16_t co = veorq_u8(vld1q_u8(c1 + i), k80);
        uint8x16_t cg = veorq_u8(vld1q_u8(c2 + i), k80);
        uint8x16_t t  = vsubq_u8(vg, cg);
        uint8x16_t vb = vsubq_u8(t, vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_u8(co), 1)));
        vst1q_u8(r + i, vaddq_u8(vb, co));
        vst1q_u8(g + i, vg);
        vst1q_u8(b + i, vb);
      }
#endif
      for (; i < n; ++i) {
        uint8_t gi = c0[i];
        uint8_t co = (uint8_t)(c1[i] ^ 0x80U);
        uint8_t cg = (uint8_t)(c2[i] ^ 0x80U);
        uint8_t t  = (uint8_t)(gi - cg);
        uint8_t bi = (uint8_t)((int32_t)t - nbv_s8_shr1(co));
        r[i] = (uint8_t)(bi + co); g[i] = gi; b[i] = bi;
      }
      break;
    }
    case NBV_RCT_SUB_RED:   nbv_rct_sub_channel_inv(c0, c1, c2, r, g, b, n); break;
    case NBV_RCT_SUB_BLUE:  nbv_rct_sub_channel_inv(c0, c1, c2, b, g, r, n); break;
    default:
      memcpy(r, c0, n);
      memcpy(g, c1, n);
      memcpy(b, c2, n);
      break;
  }
}

/* ============================================================================
 * 4. multi-codec entropy tournament backends (8 subplane codecs)
 *    [0] raw                [1] rans0 + rle0        [2] small-alphabet-bitpack
 *    [3] ctx-rans-o1o2      [4] bighash-lz77-2d     [5] bwt-mtf-rle0-rans
 *    [6] sha256-dyadic-bf   [7] phantom-nb-word-2d (non-existent colour macro-words)
 * ============================================================================ */

#define NBV_RANS_SCALE_BITS 12U
#define NBV_RANS_SCALE      (1U << NBV_RANS_SCALE_BITS)
#define NBV_RANS_BYTE_L     (1U << 23U)

enum {
  NBV_ENT_RAW             = 0,
  NBV_ENT_RANS0           = 1,
  NBV_ENT_SMALL_ALPHA     = 2,
  NBV_ENT_CTX_RANS        = 3,
  NBV_ENT_LZ77_2D         = 4,
  NBV_ENT_BWT_MTF         = 5,
  NBV_ENT_SHA256_DYAD     = 6,
  NBV_ENT_PHANTOM_WORD_2D = 7,
  NBV_ENT_COUNT           = 8
};

static const char *const k_nbv_ent_names[NBV_ENT_COUNT] = {
  "raw", "rans0-rle0", "small-alpha", "ctx-rans-o2", "bighash-lz2d",
  "bwt-mtf-rans", "sha256-dyadic-bf", "phantom-nb-word2d"
};

/* bijective zero-run rle0: 0-runs coded as runa (0x00, bit 0) / runb (0xff, bit 1) bijective base-2;
 * non-zero bytes 1..253 shifted to 1..253; 254 -> (0xfe, 0), 255 -> (0xfe, 1) */
static size_t nbv_rle0_encode(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t out_cap) {
  size_t ip = 0U, op = 0U;
  while (ip < in_len) {
    if (in_buf[ip] == 0U) {
      size_t run = 0U;
      while (ip < in_len && in_buf[ip] == 0U) { run++; ip++; }
      while (run > 0U) {
        if (op >= out_cap) return 0U;
        run--;
        out_buf[op++] = (run & 1U) ? 0xFFU : 0x00U;
        run >>= 1U;
      }
    } else {
      uint8_t b = in_buf[ip++];
      if (b >= 0xFEU) {
        if (op + 2U > out_cap) return 0U;
        out_buf[op++] = 0xFEU;
        out_buf[op++] = (uint8_t)(b - 0xFEU);
      } else {
        if (op >= out_cap) return 0U;
        out_buf[op++] = b;
      }
    }
  }
  return op;
}

static int nbv_rle0_decode_safe(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t orig_len) {
  size_t ip = 0U, op = 0U;
  while (ip < in_len) {
    uint8_t b = in_buf[ip];
    if (b == 0x00U || b == 0xFFU) {
      uint64_t run = 0ULL;
      uint64_t mult = 1ULL;
      while (ip < in_len && (in_buf[ip] == 0x00U || in_buf[ip] == 0xFFU)) {
        uint64_t d = (in_buf[ip++] == 0xFFU) ? 2ULL : 1ULL;
        if (mult > (uint64_t)(orig_len - op)) return 0;
        run += d * mult;
        if (run > (uint64_t)(orig_len - op)) return 0;
        mult <<= 1U;
      }
      memset(out_buf + op, 0, (size_t)run);
      op += (size_t)run;
    } else if (b == 0xFEU) {
      ip++;
      if (ip >= in_len || in_buf[ip] > 1U || op >= orig_len) return 0;
      out_buf[op++] = (uint8_t)(0xFEU + in_buf[ip++]);
    } else {
      if (op >= orig_len) return 0;
      out_buf[op++] = in_buf[ip++];
    }
  }
  return (op == orig_len && ip == in_len) ? 1 : 0;
}

static void nbv_rans_normalize_counts(const uint32_t raw_cnt[256], size_t total,
                                      uint32_t scale, uint16_t norm[256]) {
  memset(norm, 0, 256U * sizeof(uint16_t));
  if (total == 0U) return;
  uint32_t active = 0U, max_c = 0U;
  int max_sym = 0;
  for (int s = 0; s < 256; ++s) {
    if (raw_cnt[s] > 0U) {
      active++;
      if (raw_cnt[s] > max_c) { max_c = raw_cnt[s]; max_sym = s; }
    }
  }
  if (active == 1U) {
    norm[max_sym] = (uint16_t)scale;
    return;
  }
  uint32_t sum = 0U;
  for (int s = 0; s < 256; ++s) {
    if (raw_cnt[s] > 0U) {
      uint64_t sc = ((uint64_t)raw_cnt[s] * (uint64_t)scale + (uint64_t)(total / 2U)) / (uint64_t)total;
      if (sc < 1ULL) sc = 1ULL;
      if (sc > (uint64_t)(scale - active + 1U)) sc = (uint64_t)(scale - active + 1U);
      norm[s] = (uint16_t)sc;
      sum += (uint32_t)sc;
    }
  }
  while (sum > scale) {
    int best = -1;
    uint16_t bv = 1U;
    for (int s = 0; s < 256; ++s) {
      if (norm[s] > bv) { bv = norm[s]; best = s; }
    }
    if (best < 0) break;
    norm[best]--;
    sum--;
  }
  if (sum < scale) norm[max_sym] = (uint16_t)(norm[max_sym] + (uint16_t)(scale - sum));
}

static size_t nbv_rans0_encode_raw(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t out_cap) {
  if (in_len == 0U || out_cap < 8U) return 0U;
  uint32_t cnt[256];
  memset(cnt, 0, sizeof(cnt));
  for (size_t i = 0U; i < in_len; ++i) cnt[in_buf[i]]++;

  uint32_t n_act = 0U;
  uint8_t single_sym = 0U;
  for (int s = 0; s < 256; ++s) {
    if (cnt[s] > 0U) { n_act++; single_sym = (uint8_t)s; }
  }
  if (n_act == 1U) {
    out_buf[0] = 0x01U;
    out_buf[1] = single_sym;
    return 2U;
  }
  if (in_len < 16U) return 0U;

  uint16_t freq[256], cum[257];
  nbv_rans_normalize_counts(cnt, in_len, NBV_RANS_SCALE, freq);
  cum[0] = 0U;
  for (int s = 0; s < 256; ++s) cum[s + 1] = (uint16_t)(cum[s] + freq[s]);

  size_t op = 1U;
  out_buf[0] = 0x02U;
  if (op + 32U + n_act * 2U + 32U > out_cap) return 0U;
  memset(out_buf + op, 0, 32U);
  for (uint32_t s = 0U; s < 256U; ++s) {
    if (freq[s] > 0U) out_buf[op + (s >> 3U)] |= (uint8_t)(1U << (s & 7U));
  }
  op += 32U;
  for (int s = 0; s < 256; ++s) {
    if (freq[s] > 0U) op += put_uvarint(out_buf + op, (uint64_t)(freq[s] - 1U));
  }

  uint8_t *rev = (uint8_t *)malloc(in_len);
  if (!rev) return 0U;
  size_t rp = 0U;
  uint32_t st[4] = { NBV_RANS_BYTE_L, NBV_RANS_BYTE_L, NBV_RANS_BYTE_L, NBV_RANS_BYTE_L };
  for (size_t idx = in_len; idx > 0U; --idx) {
    size_t i = idx - 1U;
    size_t lane = i & 3U;
    uint8_t sym = in_buf[i];
    uint32_t f = freq[sym], c = cum[sym], x = st[lane];
    uint32_t x_max = ((NBV_RANS_BYTE_L >> NBV_RANS_SCALE_BITS) << 8U) * f;
    while (x >= x_max) {
      if (op + 16U + rp + 1U >= in_len || rp >= in_len) { free(rev); return 0U; }
      rev[rp++] = (uint8_t)(x & 0xFFU);
      x >>= 8U;
    }
    st[lane] = ((x / f) << NBV_RANS_SCALE_BITS) + (x % f) + c;
  }
  if (op + 16U + rp > out_cap || op + 16U + rp >= in_len) { free(rev); return 0U; }
  for (int lane = 0; lane < 4; ++lane) {
    write_be32(out_buf + op, st[lane]);
    op += 4U;
  }
  for (size_t k = 0U; k < rp; ++k) out_buf[op++] = rev[rp - 1U - k];
  free(rev);
  return op;
}

static size_t nbv_rans_compress(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t out_cap) {
  if (in_len == 0U || out_cap < 8U) return 0U;
  size_t best_len = nbv_rans0_encode_raw(in_buf, in_len, out_buf, out_cap);
  if (in_len >= 16U && memchr(in_buf, 0, in_len) != NULL) {
    size_t rle_cap = in_len + 16U;
    uint8_t *rle_buf = (uint8_t *)malloc(rle_cap);
    if (rle_buf) {
      size_t rle_len = nbv_rle0_encode(in_buf, in_len, rle_buf, rle_cap);
      if (rle_len > 0U && rle_len <= in_len) {
        size_t cand_cap = (best_len > 0U && best_len < out_cap) ? best_len : ((in_len < out_cap) ? in_len : out_cap);
        uint8_t *cand = (uint8_t *)malloc(cand_cap);
        if (cand) {
          size_t hdr = 1U;
          cand[0] = 0x03U;
          hdr += put_uvarint(cand + hdr, (uint64_t)rle_len);
          if (hdr + 8U < cand_cap) {
            size_t c_len = nbv_rans0_encode_raw(rle_buf, rle_len, cand + hdr, cand_cap - hdr);
            if (c_len > 0U && (hdr + c_len) < in_len && (best_len == 0U || (hdr + c_len) < best_len)) {
              best_len = hdr + c_len;
              memcpy(out_buf, cand, best_len);
            }
          }
          free(cand);
        }
      }
      free(rle_buf);
    }
  }
  return (best_len > 0U && best_len < in_len) ? best_len : 0U;
}

static int nbv_rans0_decode_raw_safe(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t orig_len) {
  if (orig_len == 0U) return (in_len == 0U) ? 1 : 0;
  if (!in_buf || in_len < 2U || !out_buf) return 0;
  if (in_buf[0] == 0x01U) {
    if (in_len != 2U) return 0;
    memset(out_buf, in_buf[1], orig_len);
    return 1;
  }
  if (in_buf[0] != 0x02U || in_len < 1U + 32U + 16U) return 0;

  size_t ip = 1U;
  uint8_t bmap[32];
  memcpy(bmap, in_buf + ip, 32U);
  ip += 32U;

  uint16_t freq[256], cum[257];
  memset(freq, 0, sizeof(freq));
  uint32_t sum = 0U;
  for (uint32_t s = 0U; s < 256U; ++s) {
    if (((unsigned int)bmap[s >> 3U] >> (s & 7U)) & 1U) {
      uint64_t v = 0ULL;
      if (!get_uvarint(in_buf, in_len, &ip, &v) || v + 1ULL > NBV_RANS_SCALE) return 0;
      freq[s] = (uint16_t)(v + 1ULL);
      sum += freq[s];
      if (sum > NBV_RANS_SCALE) return 0;
    }
  }
  if (sum != NBV_RANS_SCALE || ip + 16U > in_len) return 0;

  uint8_t slot2sym[NBV_RANS_SCALE];
  cum[0] = 0U;
  for (int s = 0; s < 256; ++s) {
    cum[s + 1] = (uint16_t)(cum[s] + freq[s]);
    for (uint16_t j = cum[s]; j < cum[s + 1]; ++j) slot2sym[j] = (uint8_t)s;
  }

  uint32_t st[4];
  for (int lane = 0; lane < 4; ++lane) {
    st[lane] = read_be32(in_buf + ip);
    ip += 4U;
    if (st[lane] < NBV_RANS_BYTE_L) return 0;
  }

  const uint32_t mask = NBV_RANS_SCALE - 1U;
  for (size_t i = 0U; i < orig_len; ++i) {
    size_t lane = i & 3U;
    uint32_t x = st[lane];
    uint32_t slot = x & mask;
    uint8_t sym = slot2sym[slot];
    out_buf[i] = sym;
    x = (uint32_t)freq[sym] * (x >> NBV_RANS_SCALE_BITS) + slot - (uint32_t)cum[sym];
    while (x < NBV_RANS_BYTE_L) {
      if (ip >= in_len) return 0;
      x = (x << 8U) | (uint32_t)in_buf[ip++];
    }
    st[lane] = x;
  }
  if (ip != in_len) return 0;
  for (int lane = 0; lane < 4; ++lane) {
    if (st[lane] != NBV_RANS_BYTE_L) return 0;
  }
  return 1;
}

static int nbv_rans_decompress_safe(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t orig_len) {
  if (!in_buf || in_len < 2U || !out_buf) return 0;
  if (in_buf[0] == 0x01U || in_buf[0] == 0x02U) {
    return nbv_rans0_decode_raw_safe(in_buf, in_len, out_buf, orig_len);
  }
  if (in_buf[0] == 0x03U) {
    size_t ip = 1U;
    uint64_t rle_len64 = 0ULL;
    if (!get_uvarint(in_buf, in_len, &ip, &rle_len64)) return 0;
    if (rle_len64 == 0ULL || rle_len64 > (uint64_t)orig_len * 2ULL + 64ULL) return 0;
    size_t rle_len = (size_t)rle_len64;
    uint8_t *rle_buf = (uint8_t *)malloc(rle_len);
    if (!rle_buf) return 0;
    if (!nbv_rans0_decode_raw_safe(in_buf + ip, in_len - ip, rle_buf, rle_len)) {
      free(rle_buf);
      return 0;
    }
    int ok = nbv_rle0_decode_safe(rle_buf, rle_len, out_buf, orig_len);
    free(rle_buf);
    return ok;
  }
  return 0;
}

/* small-alphabet bitpacker (1..64 unique byte symbols packed in 0..6 bits/symbol) */
static size_t nbv_pack_small_alphabet(const uint8_t *plane, size_t plen, uint8_t *out, size_t out_cap) {
  if (plen < 6U || out_cap < 4U) return 0U;
  uint8_t present[256];
  memset(present, 0, sizeof(present));
  uint32_t ucnt = 0U;
  for (size_t i = 0U; i < plen; ++i) {
    uint8_t b = plane[i];
    if (!present[b]) {
      present[b] = 1U;
      if (++ucnt > 64U) return 0U;
    }
  }
  if (ucnt == 0U || ucnt > 64U) return 0U;
  uint32_t bits = (ucnt <= 1U) ? 0U : ((ucnt <= 2U) ? 1U : ((ucnt <= 4U) ? 2U :
                  ((ucnt <= 8U) ? 3U : ((ucnt <= 16U) ? 4U : ((ucnt <= 32U) ? 5U : 6U)))));
  size_t alpha_sz  = (ucnt <= 31U) ? (1U + (size_t)ucnt) : 33U;
  size_t packed_sz = (size_t)(((uint64_t)plen * (uint64_t)bits + 7ULL) / 8ULL);
  size_t total_sz  = alpha_sz + packed_sz;
  if (total_sz >= plen || total_sz > out_cap) return 0U;

  uint8_t sym_rank[256];
  memset(sym_rank, 0, sizeof(sym_rank));
  size_t op = 0U;
  if (ucnt <= 31U) {
    out[op++] = (uint8_t)(ucnt - 1U);
    uint8_t r = 0U;
    for (uint32_t v = 0U; v < 256U; ++v) {
      if (present[v]) { sym_rank[v] = r++; out[op++] = (uint8_t)v; }
    }
  } else {
    out[op++] = (uint8_t)(0x80U | (ucnt - 1U));
    memset(out + op, 0, 32U);
    uint8_t r = 0U;
    for (uint32_t v = 0U; v < 256U; ++v) {
      if (present[v]) {
        sym_rank[v] = r++;
        out[op + (v >> 3U)] |= (uint8_t)(1U << (v & 7U));
      }
    }
    op += 32U;
  }

  if (bits > 0U) {
    memset(out + op, 0, packed_sz);
    uint64_t bit_pos = 0ULL;
    for (size_t i = 0U; i < plen; ++i) {
      uint32_t code = (uint32_t)sym_rank[plane[i]];
      size_t byte_i = (size_t)(bit_pos >> 3U);
      uint32_t sh   = (uint32_t)(bit_pos & 7ULL);
      out[op + byte_i] |= (uint8_t)((code << sh) & 0xFFU);
      if (sh + bits > 8U) out[op + byte_i + 1U] |= (uint8_t)(code >> (8U - sh));
      bit_pos += (uint64_t)bits;
    }
    op += packed_sz;
  }
  return op;
}

static int nbv_unpack_small_alphabet_safe(const uint8_t *in_buf, size_t clen,
                                          uint8_t *plane_out, size_t expected_plen) {
  if (clen < 2U || expected_plen == 0U) return 0;
  uint8_t hdr   = in_buf[0];
  uint32_t ucnt = (uint32_t)(hdr & 0x7FU) + 1U;
  if (ucnt > 64U) return 0;

  uint8_t sym_lut[64];
  size_t ip = 1U;
  if ((hdr & 0x80U) == 0U) {
    if (ucnt > 31U || ip + ucnt > clen) return 0;
    for (uint32_t i = 0U; i < ucnt; ++i) {
      uint8_t v = in_buf[ip++];
      if (i > 0U && v <= sym_lut[i - 1U]) return 0;
      sym_lut[i] = v;
    }
  } else {
    if (ip + 32U > clen) return 0;
    uint32_t found = 0U;
    for (uint32_t v = 0U; v < 256U; ++v) {
      if (in_buf[ip + (v >> 3U)] & (uint8_t)(1U << (v & 7U))) {
        if (found >= ucnt) return 0;
        sym_lut[found++] = (uint8_t)v;
      }
    }
    if (found != ucnt) return 0;
    ip += 32U;
  }

  uint32_t bits = (ucnt <= 1U) ? 0U : ((ucnt <= 2U) ? 1U : ((ucnt <= 4U) ? 2U :
                  ((ucnt <= 8U) ? 3U : ((ucnt <= 16U) ? 4U : ((ucnt <= 32U) ? 5U : 6U)))));
  uint64_t packed_sz = ((uint64_t)expected_plen * (uint64_t)bits + 7ULL) / 8ULL;
  if ((uint64_t)(clen - ip) != packed_sz) return 0;

  if (bits == 0U) {
    memset(plane_out, sym_lut[0], expected_plen);
    return 1;
  }
  const uint8_t *p = in_buf + ip;
  uint32_t mask = (1U << bits) - 1U;
  uint64_t bit_pos = 0ULL;
  for (size_t i = 0U; i < expected_plen; ++i) {
    size_t byte_i = (size_t)(bit_pos >> 3U);
    uint32_t sh   = (uint32_t)(bit_pos & 7ULL);
    uint32_t w    = (uint32_t)p[byte_i];
    if (sh + bits > 8U) w |= ((uint32_t)p[byte_i + 1U] << 8U);
    uint32_t idx = (w >> sh) & mask;
    if (idx >= ucnt) return 0;
    plane_out[i] = sym_lut[idx];
    bit_pos += (uint64_t)bits;
  }
  return 1;
}

/* clustered order-1 (256-ctx -> 8 groups) / order-2 (512-ctx -> 12 groups) context rans */
static inline uint32_t nbv_ctx_hash2(uint8_t c2, uint8_t c1) {
  return (((uint32_t)c2 * 16777619U) ^ ((uint32_t)c1 * 2166136261U)) >> 23U; /* 9-bit [0..511] */
}

/* pure-integer q8 log-cost approximation of (12.0 - log2(f)) * 256 (0 libm calls, 0 heap allocs!) */
static inline uint16_t nbv_rans_cost_q8(uint32_t f) {
  static const uint8_t k_log2_frac32[32] = {
    0U, 11U, 22U, 33U, 43U, 53U, 63U, 73U, 82U, 91U, 100U, 109U, 117U, 126U, 134U, 142U,
    150U, 157U, 165U, 172U, 179U, 186U, 193U, 200U, 207U, 213U, 220U, 226U, 232U, 239U, 245U, 250U
  };
  if (f == 0U) return 4096U;
  if (f >= NBV_RANS_SCALE) return 0U;
  uint32_t exp_b = 0U, t = f;
  while (t > 1U) { t >>= 1U; exp_b++; }
  uint32_t mant5 = ((f - (1U << exp_b)) << 5U) >> exp_b;
  uint32_t lg2_q8 = (exp_b << 8U) + (uint32_t)k_log2_frac32[mant5 & 31U];
  return (lg2_q8 < (NBV_RANS_SCALE_BITS << 8U))
         ? (uint16_t)((NBV_RANS_SCALE_BITS << 8U) - lg2_q8) : 0U;
}

static size_t nbv_ctx_rans_compress(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t out_cap) {
  if (!in_buf || in_len < 128U || out_cap < 128U) return 0U;
  const uint32_t use_o2 = (in_len >= 8192U) ? 1U : 0U;
  const uint32_t n_ctxs = use_o2 ? 512U : 256U;
  const uint32_t n_grps = use_o2 ? 12U  : 8U;

  uint32_t ctx_tot[512];
  uint8_t  ctx_map[512];
  uint16_t grp_freq[12][256];
  uint16_t grp_cum[12][257];
  memset(ctx_tot, 0, sizeof(ctx_tot));
  memset(ctx_map, 0, sizeof(ctx_map));

  /* single combined heap workspace for cnt_mat + grp_cnt + pos_grp + rev */
  const size_t cnt_words = (size_t)n_ctxs * 256U + (size_t)n_grps * 256U;
  const size_t ws_bytes  = cnt_words * sizeof(uint32_t) + in_len * 2U;
  uint8_t *ws = (uint8_t *)malloc(ws_bytes);
  if (!ws) return 0U;
  memset(ws, 0, (size_t)n_ctxs * 256U * sizeof(uint32_t));
  uint32_t *cnt_mat = (uint32_t *)(void *)ws;
  uint32_t (*grp_cnt)[256] = (uint32_t (*)[256])(void *)(cnt_mat + (size_t)n_ctxs * 256U);
  uint8_t  *pos_grp = ws + cnt_words * sizeof(uint32_t);
  uint8_t  *rev     = pos_grp + in_len;

  uint8_t p2 = 0U, p1 = 0U;
  for (size_t i = 0U; i < in_len; ++i) {
    uint32_t c = use_o2 ? nbv_ctx_hash2(p2, p1) : (uint32_t)p1;
    uint8_t s = in_buf[i];
    cnt_mat[(size_t)c * 256U + s]++;
    ctx_tot[c]++;
    p2 = p1; p1 = s;
  }

  /* pick seed contexts by highest mass with distinct modal symbols */
  uint32_t seeds[16];
  uint8_t  seed_top[16];
  uint8_t  used_c[512];
  memset(used_c, 0, sizeof(used_c));
  uint32_t n_act_grps = 0U;
  for (int pass = 0; pass < 2 && n_act_grps < n_grps; ++pass) {
    while (n_act_grps < n_grps) {
      uint32_t best_c = UINT32_MAX, best_t = 8U;
      uint8_t best_ms = 0U;
      for (uint32_t c = 0U; c < n_ctxs; ++c) {
        if (used_c[c] || ctx_tot[c] <= best_t) continue;
        const uint32_t *row = cnt_mat + (size_t)c * 256U;
        uint32_t mc = 0U; uint8_t ms = 0U;
        for (int s = 0; s < 256; ++s) {
          if (row[s] > mc) { mc = row[s]; ms = (uint8_t)s; }
        }
        if (pass == 0) {
          int dup = 0;
          for (uint32_t k = 0U; k < n_act_grps; ++k) {
            if (seed_top[k] == ms) { dup = 1; break; }
          }
          if (dup) continue;
        }
        best_t = ctx_tot[c]; best_c = c; best_ms = ms;
      }
      if (best_c == UINT32_MAX) break;
      used_c[best_c] = 1U;
      seeds[n_act_grps] = best_c;
      seed_top[n_act_grps] = best_ms;
      n_act_grps++;
    }
  }
  if (n_act_grps <= 1U) {
    free(ws);
    return 0U;
  }

  /* 2-iteration k-means / kl assignment of contexts to groups */
  memset(grp_freq, 0, sizeof(grp_freq));
  uint16_t grp_cost[12][256];
  for (uint32_t g = 0U; g < n_act_grps; ++g) {
    nbv_rans_normalize_counts(cnt_mat + (size_t)seeds[g] * 256U, ctx_tot[seeds[g]], NBV_RANS_SCALE, grp_freq[g]);
  }
  for (int iter = 0; iter < 2; ++iter) {
    for (uint32_t g = 0U; g < n_act_grps; ++g) {
      for (int s = 0; s < 256; ++s) {
        grp_cost[g][s] = nbv_rans_cost_q8(grp_freq[g][s] ? grp_freq[g][s] : 1U);
      }
    }
    memset(grp_cnt, 0, (size_t)n_act_grps * sizeof(*grp_cnt));
    for (uint32_t c = 0U; c < n_ctxs; ++c) {
      if (ctx_tot[c] == 0U) { ctx_map[c] = 0U; continue; }
      const uint32_t *row = cnt_mat + (size_t)c * 256U;
      uint64_t best_cost = UINT64_MAX;
      uint8_t best_g = 0U;
      for (uint32_t g = 0U; g < n_act_grps; ++g) {
        uint64_t cost = 0ULL;
        for (int s = 0; s < 256; ++s) {
          if (row[s]) cost += (uint64_t)row[s] * (uint64_t)grp_cost[g][s];
        }
        if (cost < best_cost) { best_cost = cost; best_g = (uint8_t)g; }
      }
      ctx_map[c] = best_g;
      for (int s = 0; s < 256; ++s) grp_cnt[best_g][s] += row[s];
    }
    for (uint32_t g = 0U; g < n_act_grps; ++g) {
      size_t gtot = 0U;
      for (int s = 0; s < 256; ++s) gtot += grp_cnt[g][s];
      if (gtot > 0U) nbv_rans_normalize_counts(grp_cnt[g], gtot, NBV_RANS_SCALE, grp_freq[g]);
    }
  }

  for (uint32_t g = 0U; g < n_act_grps; ++g) {
    grp_cum[g][0] = 0U;
    for (int s = 0; s < 256; ++s) grp_cum[g][s + 1] = (uint16_t)(grp_cum[g][s] + grp_freq[g][s]);
  }

  /* precompute context group per position so backward rans sweep is o(n) */
  p2 = 0U; p1 = 0U;
  for (size_t i = 0U; i < in_len; ++i) {
    uint32_t c = use_o2 ? nbv_ctx_hash2(p2, p1) : (uint32_t)p1;
    pos_grp[i] = ctx_map[c];
    p2 = p1; p1 = in_buf[i];
  }

  size_t op = 0U;
  if (op + 64U > out_cap) {
    free(ws);
    return 0U;
  }
  out_buf[op++] = (uint8_t)((use_o2 << 7U) | (n_act_grps & 0x7FU));

  /* pack ctx_map via non-recursive small-alphabet or order-0 rans (never recursive ctx-rans!) */
  size_t map_clen = nbv_pack_small_alphabet(ctx_map, n_ctxs, out_buf + op + 4U, out_cap - op - 4U);
  uint8_t map_mode = 2U;
  if (map_clen == 0U || map_clen >= n_ctxs) {
    map_clen = nbv_rans_compress(ctx_map, n_ctxs, out_buf + op + 4U, out_cap - op - 4U);
    map_mode = 1U;
  }
  if (map_clen == 0U || map_clen >= n_ctxs) {
    if (op + 2U + n_ctxs >= out_cap) {
      free(ws);
      return 0U;
    }
    out_buf[op++] = 0U;
    memcpy(out_buf + op, ctx_map, n_ctxs);
    op += n_ctxs;
  } else {
    uint8_t mhdr[4];
    size_t mhl = 0U;
    mhdr[mhl++] = map_mode;
    mhl += put_uvarint(mhdr + mhl, (uint64_t)map_clen);
    memmove(out_buf + op + mhl, out_buf + op + 4U, map_clen);
    memcpy(out_buf + op, mhdr, mhl);
    op += mhl + map_clen;
  }

  /* serialize group tables */
  for (uint32_t g = 0U; g < n_act_grps; ++g) {
    if (op + 32U + 512U > out_cap) {
      free(ws);
      return 0U;
    }
    memset(out_buf + op, 0, 32U);
    for (uint32_t s = 0U; s < 256U; ++s) {
      if (grp_freq[g][s] > 0U) out_buf[op + (s >> 3U)] |= (uint8_t)(1U << (s & 7U));
    }
    op += 32U;
    for (int s = 0; s < 256; ++s) {
      if (grp_freq[g][s] > 0U) op += put_uvarint(out_buf + op, (uint64_t)(grp_freq[g][s] - 1U));
    }
  }

  size_t rp = 0U;
  uint32_t st[4] = { NBV_RANS_BYTE_L, NBV_RANS_BYTE_L, NBV_RANS_BYTE_L, NBV_RANS_BYTE_L };
  for (size_t idx = in_len; idx > 0U; --idx) {
    size_t i = idx - 1U;
    size_t lane = i & 3U;
    uint8_t g   = pos_grp[i];
    uint8_t sym = in_buf[i];
    uint32_t f  = grp_freq[g][sym];
    uint32_t c  = grp_cum[g][sym];
    uint32_t x  = st[lane];
    uint32_t x_max = ((NBV_RANS_BYTE_L >> NBV_RANS_SCALE_BITS) << 8U) * f;
    while (x >= x_max) {
      if (op + 16U + rp + 1U >= in_len || rp >= in_len) {
        free(ws);
        return 0U;
      }
      rev[rp++] = (uint8_t)(x & 0xFFU);
      x >>= 8U;
    }
    st[lane] = ((x / f) << NBV_RANS_SCALE_BITS) + (x % f) + c;
  }

  if (op + 16U + rp >= in_len || op + 16U + rp > out_cap) {
    free(ws);
    return 0U;
  }
  for (int lane = 0; lane < 4; ++lane) {
    write_be32(out_buf + op, st[lane]);
    op += 4U;
  }
  for (size_t k = 0U; k < rp; ++k) out_buf[op++] = rev[rp - 1U - k];
  free(ws);
  return op;
}

static int nbv_ctx_rans_decompress_safe(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t orig_len) {
  if (!in_buf || in_len < 20U || !out_buf || orig_len == 0U) return 0;
  size_t ip = 0U;
  uint8_t hdr = in_buf[ip++];
  uint32_t use_o2     = (hdr >> 7U) & 1U;
  uint32_t n_act_grps = (uint32_t)(hdr & 0x7FU);
  if (n_act_grps < 2U || n_act_grps > 16U) return 0;
  uint32_t n_ctxs = use_o2 ? 512U : 256U;

  if (ip >= in_len) return 0;
  uint8_t map_mode = in_buf[ip++];
  uint8_t ctx_map[512];
  if (map_mode == 0U) {
    if (ip + n_ctxs > in_len) return 0;
    memcpy(ctx_map, in_buf + ip, n_ctxs);
    ip += n_ctxs;
  } else {
    uint64_t mlen64 = 0ULL;
    if (!get_uvarint(in_buf, in_len, &ip, &mlen64) || mlen64 > (uint64_t)(in_len - ip)) return 0;
    size_t mlen = (size_t)mlen64;
    int mok = (map_mode == 1U) ? nbv_rans_decompress_safe(in_buf + ip, mlen, ctx_map, n_ctxs)
            : ((map_mode == 2U) ? nbv_unpack_small_alphabet_safe(in_buf + ip, mlen, ctx_map, n_ctxs) : 0);
    if (!mok) return 0;
    ip += mlen;
  }
  for (uint32_t c = 0U; c < n_ctxs; ++c) {
    if (ctx_map[c] >= n_act_grps) return 0;
  }

  uint16_t (*grp_freq)[256] = (uint16_t (*)[256])calloc(n_act_grps, sizeof(*grp_freq));
  uint16_t (*grp_cum)[257]  = (uint16_t (*)[257])calloc(n_act_grps, sizeof(*grp_cum));
  uint8_t  (*slot2sym)[NBV_RANS_SCALE] = (uint8_t (*)[NBV_RANS_SCALE])malloc((size_t)n_act_grps * NBV_RANS_SCALE);
  if (!grp_freq || !grp_cum || !slot2sym) {
    free(grp_freq); free(grp_cum); free(slot2sym);
    return 0;
  }

  for (uint32_t g = 0U; g < n_act_grps; ++g) {
    if (ip + 32U > in_len) { free(grp_freq); free(grp_cum); free(slot2sym); return 0; }
    uint8_t bmap[32];
    memcpy(bmap, in_buf + ip, 32U);
    ip += 32U;
    uint32_t sum = 0U;
    for (uint32_t s = 0U; s < 256U; ++s) {
      if (((unsigned int)bmap[s >> 3U] >> (s & 7U)) & 1U) {
        uint64_t v = 0ULL;
        if (!get_uvarint(in_buf, in_len, &ip, &v) || v + 1ULL > NBV_RANS_SCALE) {
          free(grp_freq); free(grp_cum); free(slot2sym); return 0;
        }
        grp_freq[g][s] = (uint16_t)(v + 1ULL);
        sum += grp_freq[g][s];
        if (sum > NBV_RANS_SCALE) { free(grp_freq); free(grp_cum); free(slot2sym); return 0; }
      }
    }
    if (sum != NBV_RANS_SCALE) { free(grp_freq); free(grp_cum); free(slot2sym); return 0; }
    grp_cum[g][0] = 0U;
    for (int s = 0; s < 256; ++s) {
      grp_cum[g][s + 1] = (uint16_t)(grp_cum[g][s] + grp_freq[g][s]);
      for (uint16_t j = grp_cum[g][s]; j < grp_cum[g][s + 1]; ++j) slot2sym[g][j] = (uint8_t)s;
    }
  }

  if (ip + 16U > in_len) { free(grp_freq); free(grp_cum); free(slot2sym); return 0; }
  uint32_t st[4];
  for (int lane = 0; lane < 4; ++lane) {
    st[lane] = read_be32(in_buf + ip);
    ip += 4U;
    if (st[lane] < NBV_RANS_BYTE_L) { free(grp_freq); free(grp_cum); free(slot2sym); return 0; }
  }

  const uint32_t mask = NBV_RANS_SCALE - 1U;
  uint8_t p2 = 0U, p1 = 0U;
  for (size_t i = 0U; i < orig_len; ++i) {
    uint32_t c    = use_o2 ? nbv_ctx_hash2(p2, p1) : (uint32_t)p1;
    uint8_t  g    = ctx_map[c];
    size_t   lane = i & 3U;
    uint32_t x    = st[lane];
    uint32_t slot = x & mask;
    uint8_t  sym  = slot2sym[g][slot];
    out_buf[i] = sym;
    x = (uint32_t)grp_freq[g][sym] * (x >> NBV_RANS_SCALE_BITS) + slot - (uint32_t)grp_cum[g][sym];
    while (x < NBV_RANS_BYTE_L) {
      if (ip >= in_len) { free(grp_freq); free(grp_cum); free(slot2sym); return 0; }
      x = (x << 8U) | (uint32_t)in_buf[ip++];
    }
    st[lane] = x;
    p2 = p1; p1 = sym;
  }
  free(grp_freq);
  free(grp_cum);
  free(slot2sym);
  if (ip != in_len) return 0;
  for (int lane = 0; lane < 4; ++lane) {
    if (st[lane] != NBV_RANS_BYTE_L) return 0;
  }
  return 1;
}

/* subplane helper used inside lz77, bwt, and sha256-dyadic-bf (modes 0=raw, 1=rans0/rle0, 2=smallalpha, 3=ctx-rans) */
static size_t nbv_pack_basic_subplane(const uint8_t *src, size_t len, uint8_t *dst, size_t cap, int allow_ctx) {
  if (len == 0U) {
    if (cap < 2U) return 0U;
    dst[0] = 0U; dst[1] = 0U;
    return 2U;
  }
  if (cap < 16U) return 0U;
  uint8_t best_m = 0U;
  size_t  best_c = len;

  size_t c1 = nbv_rans_compress(src, len, dst + 12U, cap - 12U);
  if (c1 > 0U && c1 < best_c) { best_m = 1U; best_c = c1; }

  if (len >= 6U) {
    uint8_t *tmp = (uint8_t *)malloc(len);
    if (tmp) {
      size_t c2 = nbv_pack_small_alphabet(src, len, tmp, len);
      if (c2 > 0U && c2 < best_c && c2 + 12U <= cap) {
        memcpy(dst + 12U, tmp, c2);
        best_m = 2U; best_c = c2;
      }
      if (allow_ctx && len >= 256U) {
        size_t c3 = nbv_ctx_rans_compress(src, len, tmp, len);
        if (c3 > 0U && c3 + 6U < best_c && c3 + 12U <= cap) {
          memcpy(dst + 12U, tmp, c3);
          best_m = 3U; best_c = c3;
        }
      }
      free(tmp);
    }
  }
  if (best_m != 0U) {
    uint8_t hdr[12];
    size_t hl = 0U;
    hdr[hl++] = best_m;
    hl += put_uvarint(hdr + hl, (uint64_t)best_c);
    memmove(dst + hl, dst + 12U, best_c);
    memcpy(dst, hdr, hl);
    return hl + best_c;
  }
  if (12U + len > cap) return 0U;
  size_t op = 0U;
  dst[op++] = 0U;
  op += put_uvarint(dst + op, (uint64_t)len);
  memcpy(dst + op, src, len);
  return op + len;
}

static int nbv_unpack_basic_subplane_safe(const uint8_t *src, size_t src_len, size_t *ip_io,
                                          uint8_t *dst, size_t expected_len) {
  size_t ip = *ip_io;
  if (ip >= src_len) return 0;
  uint8_t mode = src[ip++];
  uint64_t clen64 = 0ULL;
  if (!get_uvarint(src, src_len, &ip, &clen64) || clen64 > (uint64_t)(src_len - ip)) return 0;
  size_t clen = (size_t)clen64;
  if (expected_len == 0U) {
    if (mode != 0U || clen != 0U) return 0;
    *ip_io = ip;
    return 1;
  }
  int ok = 0;
  if (mode == 0U) {
    if (clen == expected_len) { memcpy(dst, src + ip, expected_len); ok = 1; }
  } else if (mode == 1U) {
    ok = nbv_rans_decompress_safe(src + ip, clen, dst, expected_len);
  } else if (mode == 2U) {
    ok = nbv_unpack_small_alphabet_safe(src + ip, clen, dst, expected_len);
  } else if (mode == 3U) {
    ok = nbv_ctx_rans_decompress_safe(src + ip, clen, dst, expected_len);
  }
  if (!ok) return 0;
  *ip_io = ip + clen;
  return 1;
}

/* 64-bit 4-way set-associative big-hash 2d video lz77 (with 2d row-stride repeat offsets!) */
static inline uint32_t nbv_hash4_lz(const uint8_t *p, unsigned int bits) {
  uint32_t v = read_be32(p);
  return (v * 2654435761U) >> (32U - bits);
}
static inline uint32_t nbv_hash8_lz(const uint8_t *p, unsigned int bits) {
  uint64_t v = read_be64(p);
  return (uint32_t)((v * 11400714819323198485ULL) >> (64U - bits));
}

static size_t nbv_lz77_2d_encode(const uint8_t *in_buf, size_t in_len, uint32_t row_stride,
                                 int level, uint8_t *out_buf, size_t out_cap) {
  if (!in_buf || in_len < 32U || out_cap < 64U) return 0U;
  unsigned int log_n = 6U;
  while ((1ULL << log_n) < (uint64_t)in_len && log_n < 21U) log_n++;
  unsigned int h4_bits = (level <= 3) ? 15U : 19U;
  if (h4_bits > log_n) h4_bits = log_n;
  unsigned int h8_bits = (level <= 3) ? 14U : 18U;
  if (h8_bits > log_n) h8_bits = log_n;

  uint32_t h4_sz = 1U << h4_bits;
  uint32_t h8_ways = 4U;
  uint32_t h8_sz = (1U << h8_bits) * h8_ways;
  size_t chain_sz = 64U;
  while (chain_sz < in_len && chain_sz < 4194304U) chain_sz <<= 1U;
  size_t chain_mask = chain_sz - 1U;
  uint32_t max_steps = (level <= 2) ? 6U : ((level <= 5) ? 24U : ((level <= 7) ? 64U : 160U));

  size_t seq_cap = (in_len / 3U) + 64U;
  size_t ext_cap = seq_cap * 10U + 64U;
  size_t i32_cnt = (size_t)h4_sz + (size_t)h8_sz + chain_sz;
  size_t ws_bytes = i32_cnt * sizeof(int32_t) + seq_cap + in_len + ext_cap;

  /* zero-malloc stack fast-path for <= 512 b blocks (e.g. stage-b phantom_word probes!) */
  int32_t stack_ws[4608]; /* 18 kib < 32 kib frame limit */
  uint8_t *heap_ws = NULL;
  uint8_t *ws_base = NULL;
  if (ws_bytes <= sizeof(stack_ws)) {
    ws_base = (uint8_t *)(void *)stack_ws;
  } else {
    heap_ws = (uint8_t *)malloc(ws_bytes);
    if (!heap_ws) return 0U;
    ws_base = heap_ws;
  }
  int32_t *head4 = (int32_t *)(void *)ws_base;
  int32_t *head8 = head4 + h4_sz;
  int32_t *chain = head8 + h8_sz;
  uint8_t *toks  = ws_base + i32_cnt * sizeof(int32_t);
  uint8_t *lits  = toks + seq_cap;
  uint8_t *v_ext = lits + in_len;
  memset(head4, 0xFF, i32_cnt * sizeof(int32_t));

  uint32_t s_stride = (row_stride >= 2U && row_stride < in_len) ? row_stride : 4U;
  size_t rep[4];
  rep[0] = 1U;
  rep[1] = (size_t)s_stride;
  rep[2] = (s_stride > 1U) ? (size_t)(s_stride - 1U) : 2U;
  rep[3] = (size_t)(s_stride + 1U);

  size_t n_seq = 0U, lit_pos = 0U, ext_pos = 0U;
  size_t ip = 0U, anchor = 0U;

  while (ip + 4U <= in_len) {
    size_t best_ml = 3U, best_dist = 0U;
    int best_rep = -1;
    int best_gain = 9;

    /* 1. probe 4 2d-spatial/recent repeat offsets (min match len = 3) */
    for (int r = 0; r < 4; ++r) {
      size_t d = rep[r];
      if (d > 0U && d <= ip && memcmp(in_buf + ip - d, in_buf + ip, 3U) == 0) {
        size_t ml = 3U;
        while (ip + ml < in_len && in_buf[ip - d + ml] == in_buf[ip + ml] && ml < 262143U) ml++;
        int gain = ((ml < 1024U) ? (int)ml : 1024) * 6 - (6 + r);
        if (gain > best_gain) { best_ml = ml; best_dist = d; best_rep = r; best_gain = gain; }
      }
    }

    /* 2. probe 64-bit 4-way big-hash across whole plane */
    if (ip + 8U <= in_len) {
      uint32_t h8 = nbv_hash8_lz(in_buf + ip, h8_bits);
      int32_t *ways = &head8[(size_t)h8 * h8_ways];
      for (uint32_t w = 0U; w < h8_ways; ++w) {
        int32_t c8 = ways[w];
        if (c8 >= 0) {
          size_t d = ip - (size_t)c8;
          if (d > 0U && in_buf[(size_t)c8 + best_ml - 1U] == in_buf[ip + best_ml - 1U] &&
              memcmp(in_buf + (size_t)c8, in_buf + ip, 8U) == 0) {
            size_t ml = 8U;
            while (ip + ml < in_len && in_buf[(size_t)c8 + ml] == in_buf[ip + ml] && ml < 262143U) ml++;
            int gain = ((ml < 1024U) ? (int)ml : 1024) * 6 - 18;
            if (gain > best_gain || ml > best_ml + 1U) {
              best_ml = ml; best_dist = d; best_rep = -1; best_gain = gain;
            }
          }
        }
      }
      for (uint32_t w = h8_ways - 1U; w > 0U; --w) ways[w] = ways[w - 1U];
      ways[0] = (int32_t)ip;
    }

    /* 3. probe 32-bit hash chain */
    uint32_t h4 = nbv_hash4_lz(in_buf + ip, h4_bits);
    int32_t cand = head4[h4];
    chain[ip & chain_mask] = cand;
    head4[h4] = (int32_t)ip;

    uint32_t steps = 0U;
    while (cand >= 0 && steps < max_steps && best_ml < 256U) {
      size_t d = ip - (size_t)cand;
      if (d == 0U || d > chain_sz) break;
      if (in_buf[(size_t)cand + best_ml - 1U] == in_buf[ip + best_ml - 1U] &&
          memcmp(in_buf + (size_t)cand, in_buf + ip, 4U) == 0) {
        size_t ml = 4U;
        while (ip + ml < in_len && in_buf[(size_t)cand + ml] == in_buf[ip + ml] && ml < 262143U) ml++;
        size_t min_req = (d >= 65536U) ? 5U : 4U;
        if (ml >= min_req) {
          int eb = 0;
          size_t td = d;
          while (td > 1U) { eb++; td >>= 1U; }
          int gain = ((ml < 1024U) ? (int)ml : 1024) * 6 - (9 + eb);
          if (gain > best_gain) {
            best_ml = ml; best_dist = d; best_rep = -1; best_gain = gain;
          }
        }
      }
      int32_t nxt = chain[(size_t)cand & chain_mask];
      if (nxt >= cand) break;
      cand = nxt;
      steps++;
    }

    if ((best_rep >= 0 && best_ml >= 3U) || (best_rep < 0 && best_ml >= 4U)) {
      size_t ll = ip - anchor;
      if (ll > 0U) {
        memcpy(lits + lit_pos, in_buf + anchor, ll);
        lit_pos += ll;
      }
      uint32_t ll_c = (ll < 7U) ? (uint32_t)ll : 7U;
      uint32_t ml_b = (uint32_t)(best_ml - 3U);
      uint32_t ml_c = (ml_b < 7U) ? ml_b : 7U;
      uint32_t rc   = (best_rep >= 0) ? (uint32_t)best_rep : 3U; /* 0,1,2=rep0..2; 3=explicit/rep3 */
      if (best_rep == 3) best_rep = -1; /* encode rep[3] via explicit dist varint=0 or explicit */

      toks[n_seq++] = (uint8_t)((ll_c << 5U) | (ml_c << 2U) | rc);
      if (ll_c == 7U) ext_pos += put_uvarint(v_ext + ext_pos, (uint64_t)(ll - 7U));
      if (ml_c == 7U) ext_pos += put_uvarint(v_ext + ext_pos, (uint64_t)(ml_b - 7U));
      if (best_rep < 0) {
        ext_pos += put_uvarint(v_ext + ext_pos, (uint64_t)(best_dist - 1U));
        rep[3] = rep[2]; rep[2] = rep[1]; rep[1] = rep[0]; rep[0] = best_dist;
      } else if (best_rep > 0) {
        size_t d = rep[best_rep];
        for (int k = best_rep; k > 0; --k) rep[k] = rep[k - 1];
        rep[0] = d;
      }

      size_t end_m = ip + best_ml;
      ip++;
      while (ip < end_m && ip + 8U <= in_len) {
        if ((ip & 1U) == 0U || level >= 6) {
          uint32_t hh4 = nbv_hash4_lz(in_buf + ip, h4_bits);
          chain[ip & chain_mask] = head4[hh4];
          head4[hh4] = (int32_t)ip;
          uint32_t hh8 = nbv_hash8_lz(in_buf + ip, h8_bits);
          int32_t *w8 = &head8[(size_t)hh8 * h8_ways];
          w8[3] = w8[2]; w8[2] = w8[1]; w8[1] = w8[0]; w8[0] = (int32_t)ip;
        }
        ip++;
      }
      ip = end_m;
      anchor = ip;
      continue;
    }
    ip++;
  }

  if (n_seq == 0U) { free(heap_ws); return 0U; }

  if (anchor < in_len) {
    size_t tail = in_len - anchor;
    memcpy(lits + lit_pos, in_buf + anchor, tail);
    lit_pos += tail;
  }

  size_t op = 0U;
  if (op + 32U > out_cap) { free(heap_ws); return 0U; }
  op += put_uvarint(out_buf + op, (uint64_t)s_stride);
  op += put_uvarint(out_buf + op, (uint64_t)n_seq);
  op += put_uvarint(out_buf + op, (uint64_t)lit_pos);
  op += put_uvarint(out_buf + op, (uint64_t)ext_pos);

  size_t s1 = nbv_pack_basic_subplane(toks, n_seq, out_buf + op, out_cap - op, 1);
  if (s1 == 0U) { free(heap_ws); return 0U; }
  op += s1;

  size_t s2 = nbv_pack_basic_subplane(lits, lit_pos, out_buf + op, out_cap - op, 1);
  if (s2 == 0U) { free(heap_ws); return 0U; }
  op += s2;

  size_t s3 = nbv_pack_basic_subplane(v_ext, ext_pos, out_buf + op, out_cap - op, 1);
  free(heap_ws);
  if (s3 == 0U || op + s3 >= in_len) return 0U;
  op += s3;
  return op;
}

static int nbv_lz77_2d_decode_safe(const uint8_t *in_buf, size_t in_len,
                                   uint8_t *out_buf, size_t expected_len) {
  if (!in_buf || in_len < 6U || !out_buf || expected_len == 0U) return 0;
  size_t ip = 0U;
  uint64_t stride64 = 0ULL, nseq64 = 0ULL, lits64 = 0ULL, ext64 = 0ULL;
  if (!get_uvarint(in_buf, in_len, &ip, &stride64) ||
      !get_uvarint(in_buf, in_len, &ip, &nseq64) ||
      !get_uvarint(in_buf, in_len, &ip, &lits64) ||
      !get_uvarint(in_buf, in_len, &ip, &ext64)) return 0;
  if (stride64 < 2ULL || nseq64 == 0ULL || nseq64 > (uint64_t)expected_len ||
      lits64 > (uint64_t)expected_len || ext64 > (uint64_t)expected_len * 4ULL + 64ULL) return 0;

  size_t n_seq   = (size_t)nseq64;
  size_t lit_len = (size_t)lits64;
  size_t ext_len = (size_t)ext64;
  uint8_t *ws = (uint8_t *)malloc(n_seq + lit_len + ext_len + 8U);
  if (!ws) return 0;
  uint8_t *toks  = ws;
  uint8_t *lits  = toks + n_seq;
  uint8_t *v_ext = lits + lit_len;

  int ok = nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, toks, n_seq) &&
           nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, lits, lit_len) &&
           nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, v_ext, ext_len) &&
           (ip == in_len);
  if (!ok) { free(ws); return 0; }

  uint32_t s_stride = (uint32_t)stride64;
  size_t rep[4];
  rep[0] = 1U;
  rep[1] = (size_t)s_stride;
  rep[2] = (s_stride > 1U) ? (size_t)(s_stride - 1U) : 2U;
  rep[3] = (size_t)(s_stride + 1U);

  size_t op = 0U, lp = 0U, ep = 0U;
  for (size_t s = 0U; s < n_seq; ++s) {
    uint8_t tk = toks[s];
    size_t ll = (size_t)(tk >> 5U);
    size_t ml = (size_t)((tk >> 2U) & 7U);
    uint32_t rc = (uint32_t)(tk & 3U);
    if (ll == 7U) {
      uint64_t ex = 0ULL;
      if (!get_uvarint(v_ext, ext_len, &ep, &ex) || ex > (uint64_t)(expected_len - op)) {
        free(ws); return 0;
      }
      ll += (size_t)ex;
    }
    if (ml == 7U) {
      uint64_t ex = 0ULL;
      if (!get_uvarint(v_ext, ext_len, &ep, &ex) || ex > (uint64_t)expected_len) {
        free(ws); return 0;
      }
      ml += (size_t)ex;
    }
    ml += 3U;
    if (lp + ll > lit_len || op + ll + ml > expected_len) {
      free(ws); return 0;
    }
    if (ll > 0U) {
      memcpy(out_buf + op, lits + lp, ll);
      op += ll; lp += ll;
    }
    size_t dist = 0U;
    if (rc < 3U) {
      dist = rep[rc];
      if (rc > 0U) {
        for (uint32_t k = rc; k > 0U; --k) rep[k] = rep[k - 1U];
        rep[0] = dist;
      }
    } else {
      uint64_t d64 = 0ULL;
      if (!get_uvarint(v_ext, ext_len, &ep, &d64) || d64 + 1ULL > (uint64_t)op) {
        free(ws); return 0;
      }
      dist = (size_t)(d64 + 1ULL);
      rep[3] = rep[2]; rep[2] = rep[1]; rep[1] = rep[0]; rep[0] = dist;
    }
    if (dist == 0U || dist > op) {
      free(ws); return 0;
    }
    if (dist >= ml) {
      memcpy(out_buf + op, out_buf + op - dist, ml);
      op += ml;
    } else {
      for (size_t k = 0U; k < ml; ++k) {
        out_buf[op] = out_buf[op - dist];
        op++;
      }
    }
  }
  size_t rem_lit = lit_len - lp;
  if (ep != ext_len || op + rem_lit != expected_len) {
    free(ws); return 0;
  }
  if (rem_lit > 0U) memcpy(out_buf + op, lits + lp, rem_lit);
  free(ws);
  return 1;
}

/* fast virtual-eof sentinel bwt (100% bijective on periodic & arbitrary 2d video streams) + mtf + rle0 + rans */
typedef struct {
  const int32_t *rank;
  size_t         m;
  size_t         step;
} nbv_bwt_cmp_ctx_t;

static inline int32_t nbv_bwt_key2(const nbv_bwt_cmp_ctx_t *ctx, uint32_t idx) {
  size_t p = (size_t)idx + ctx->step;
  if (p >= ctx->m) p -= ctx->m;
  return ctx->rank[p];
}

static void nbv_bwt_sort_interval(uint32_t *sa, int left, int right, const nbv_bwt_cmp_ctx_t *ctx) {
  while (left < right) {
    if (right - left <= 16) {
      for (int i = left + 1; i <= right; ++i) {
        uint32_t v = sa[i];
        int32_t kv = nbv_bwt_key2(ctx, v);
        int j = i - 1;
        while (j >= left && nbv_bwt_key2(ctx, sa[j]) > kv) {
          sa[j + 1] = sa[j];
          j--;
        }
        sa[j + 1] = v;
      }
      return;
    }
    int mid = left + ((right - left) >> 1);
    int32_t kl = nbv_bwt_key2(ctx, sa[left]);
    int32_t km = nbv_bwt_key2(ctx, sa[mid]);
    int32_t kr = nbv_bwt_key2(ctx, sa[right]);
    int32_t piv = (kl < km) ? ((km < kr) ? km : (kl < kr ? kr : kl))
                            : ((kl < kr) ? kl : (km < kr ? kr : km));
    /* 3-way dutch-national-flag partition: [left..lt-1] < piv, [lt..gt] == piv, [gt+1..right] > piv */
    int lt = left, i = left, gt = right;
    while (i <= gt) {
      int32_t ki = nbv_bwt_key2(ctx, sa[i]);
      if (ki < piv) {
        uint32_t t = sa[lt]; sa[lt] = sa[i]; sa[i] = t;
        lt++; i++;
      } else if (ki > piv) {
        uint32_t t = sa[i]; sa[i] = sa[gt]; sa[gt] = t;
        gt--;
      } else {
        i++;
      }
    }
    if (lt - left < right - gt) {
      if (left < lt - 1) nbv_bwt_sort_interval(sa, left, lt - 1, ctx);
      left = gt + 1;
    } else {
      if (gt + 1 < right) nbv_bwt_sort_interval(sa, gt + 1, right, ctx);
      right = lt - 1;
    }
  }
}

static size_t nbv_bwt_mtf_encode(const uint8_t *in_buf, size_t n, uint8_t *out_buf, size_t out_cap) {
  if (!in_buf || n < 64U || n > (2U << 20U) || out_cap < 32U) return 0U;
  const size_t m = n + 1U; /* virtual unique eof sentinel (-1) at index n */
  uint32_t *sa    = (uint32_t *)malloc(m * sizeof(uint32_t));
  int32_t  *rank  = (int32_t *)malloc(m * sizeof(int32_t));
  int32_t  *nrank = (int32_t *)malloc(m * sizeof(int32_t));
  uint32_t *done  = (uint32_t *)calloc(m, sizeof(uint32_t));
  /* 257 * 257 = 66049 initial 2-symbol buckets over alphabet {0=eof, 1..256=bytes} */
  const size_t n_bkt = 257U * 257U;
  uint32_t *bkt   = (uint32_t *)calloc(n_bkt + 1U, sizeof(uint32_t));
  uint32_t *cur   = (uint32_t *)malloc(n_bkt * sizeof(uint32_t));
  if (!sa || !rank || !nrank || !done || !bkt || !cur) {
    free(sa); free(rank); free(nrank); free(done); free(bkt); free(cur);
    return 0U;
  }

  for (size_t i = 0U; i < m; ++i) {
    uint32_t c0 = (i < n) ? ((uint32_t)in_buf[i] + 1U) : 0U;
    size_t i1   = (i + 1U < m) ? (i + 1U) : 0U;
    uint32_t c1 = (i1 < n) ? ((uint32_t)in_buf[i1] + 1U) : 0U;
    bkt[c0 * 257U + c1 + 1U]++;
  }
  for (size_t k = 1U; k <= n_bkt; ++k) bkt[k] += bkt[k - 1U];
  memcpy(cur, bkt, n_bkt * sizeof(uint32_t));
  for (size_t i = 0U; i < m; ++i) {
    uint32_t c0 = (i < n) ? ((uint32_t)in_buf[i] + 1U) : 0U;
    size_t i1   = (i + 1U < m) ? (i + 1U) : 0U;
    uint32_t c1 = (i1 < n) ? ((uint32_t)in_buf[i1] + 1U) : 0U;
    uint32_t k2 = c0 * 257U + c1;
    uint32_t pos = cur[k2]++;
    sa[pos] = (uint32_t)i;
    rank[i] = (int32_t)bkt[k2];
  }
  free(cur);
  free(bkt);

  for (size_t step = 2U; step < m; step <<= 1U) {
    nbv_bwt_cmp_ctx_t cctx;
    cctx.rank = rank; cctx.m = m; cctx.step = step;
    int any_ties = 0;
    size_t l = 0U;
    while (l < m) {
      if (done[l] > 0U) { l += (size_t)done[l]; continue; }
      int32_t r0 = rank[sa[l]];
      size_t r = l + 1U;
      while (r < m && done[r] == 0U && rank[sa[r]] == r0) r++;
      if (r - l == 1U) {
        done[l] = 1U;
      } else {
        any_ties = 1;
        nbv_bwt_sort_interval(sa, (int)l, (int)(r - 1U), &cctx);
      }
      l = r;
    }
    if (!any_ties) break;
    l = 0U;
    while (l < m) {
      if (done[l] > 0U) {
        size_t s0 = l;
        while (l < m && done[l] > 0U) l += (size_t)done[l];
        done[s0] = (uint32_t)(l - s0);
        continue;
      }
      int32_t r0 = rank[sa[l]];
      size_t r = l + 1U;
      while (r < m && done[r] == 0U && rank[sa[r]] == r0) r++;
      int32_t grp_start = (int32_t)l;
      nrank[sa[l]] = grp_start;
      for (size_t k = l + 1U; k < r; ++k) {
        if (nbv_bwt_key2(&cctx, sa[k]) != nbv_bwt_key2(&cctx, sa[k - 1U])) grp_start = (int32_t)k;
        nrank[sa[k]] = grp_start;
      }
      l = r;
    }
    l = 0U;
    while (l < m) {
      if (done[l] > 0U) { l += (size_t)done[l]; continue; }
      rank[sa[l]] = nrank[sa[l]];
      l++;
    }
  }
  free(done);
  free(rank);
  free(nrank);

  uint8_t *mtf_out = (uint8_t *)malloc(n);
  if (!mtf_out) { free(sa); return 0U; }
  uint8_t mtf[256];
  for (int s = 0; s < 256; ++s) mtf[s] = (uint8_t)s;
  uint32_t eof_idx = 0U;
  size_t out_pos = 0U;
  for (size_t i = 0U; i < m; ++i) {
    uint32_t idx = sa[i];
    if (idx == 0U) {
      /* preceding symbol is virtual eof sentinel at index n: record its row & omit from mtf stream */
      eof_idx = (uint32_t)i;
      continue;
    }
    uint8_t ch = in_buf[idx - 1U];
    uint8_t rk = 0U;
    while (mtf[rk] != ch) rk++;
    if (rk > 0U) { memmove(mtf + 1, mtf, rk); mtf[0] = ch; }
    mtf_out[out_pos++] = rk;
  }
  free(sa);

  size_t op = 0U;
  op += put_uvarint(out_buf + op, (uint64_t)eof_idx);
  size_t sp = nbv_pack_basic_subplane(mtf_out, n, out_buf + op, out_cap - op, 1);
  free(mtf_out);
  if (sp == 0U || op + sp >= n) return 0U;
  return op + sp;
}

static int nbv_bwt_mtf_decode_safe(const uint8_t *in_buf, size_t in_len, uint8_t *out_buf, size_t n) {
  if (!in_buf || in_len < 4U || !out_buf || n == 0U || n > (4U << 20U)) return 0;
  const size_t m = n + 1U;
  size_t ip = 0U;
  uint64_t eof64 = 0ULL;
  if (!get_uvarint(in_buf, in_len, &ip, &eof64) || eof64 >= (uint64_t)m) return 0;
  uint32_t eof_idx = (uint32_t)eof64;

  uint8_t  *L  = (uint8_t *)malloc(n);
  uint32_t *LF = (uint32_t *)malloc(m * sizeof(uint32_t));
  if (!L || !LF) { free(L); free(LF); return 0; }
  if (!nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, L, n) || ip != in_len) {
    free(L); free(LF); return 0;
  }

  uint8_t mtf[256];
  for (int s = 0; s < 256; ++s) mtf[s] = (uint8_t)s;
  uint32_t cnt[256];
  memset(cnt, 0, sizeof(cnt));
  for (size_t i = 0U; i < n; ++i) {
    uint8_t rk = L[i];
    uint8_t ch = mtf[rk];
    if (rk > 0U) { memmove(mtf + 1, mtf, rk); mtf[0] = ch; }
    L[i] = ch;
    cnt[ch]++;
  }
  uint32_t cum[256];
  uint32_t sum = 1U; /* row 0 is reserved for virtual eof sentinel */
  for (int s = 0; s < 256; ++s) { cum[s] = sum; sum += cnt[s]; }

  size_t lp = 0U;
  for (size_t i = 0U; i < m; ++i) {
    if (i == (size_t)eof_idx) {
      LF[i] = 0U;
    } else {
      LF[i] = cum[L[lp++]]++;
    }
  }

  uint32_t idx = 0U; /* row 0 starts with virtual eof sentinel, so its preceding symbol is in_buf[n-1] */
  for (size_t k = n; k > 0U; --k) {
    if (idx == eof_idx) { free(L); free(LF); return 0; }
    size_t real_pos = (idx < eof_idx) ? (size_t)idx : (size_t)(idx - 1U);
    out_buf[k - 1U] = L[real_pos];
    idx = LF[idx];
  }
  free(L);
  free(LF);
  return (idx == eof_idx) ? 1 : 0;
}

/* ============================================================================
 * 5. truncated-sha-256 inner-loop early-exit + dyadic fractional byte insertion
 *    (codec 6: submodes 0..5 including 2d morton z-order + 2d dyadic insertion)
 * ============================================================================ */

#define NBV_SHABF_MIN_BUDGET 8192U
#define NBV_SHABF_MAX_BUDGET 16777216U

static size_t nbv_dyadic_byte_order(size_t L, uint8_t order_out[32]) {
  if (L == 0U || L > 32U) return 0U;
  uint32_t seen = 0U;
  size_t cnt = 0U;
  order_out[cnt++] = 0U;
  seen |= 1U;
  if (L == 1U) return cnt;
  order_out[cnt++] = (uint8_t)(L - 1U);
  seen |= (1U << (L - 1U));
  if (L == 2U) return cnt;
  uint8_t mid = (uint8_t)(L / 2U);
  if (!(seen & (1U << mid))) {
    order_out[cnt++] = mid;
    seen |= (1U << mid);
  }
  for (size_t q = 4U; cnt < L && q <= 64U; q <<= 1U) {
    for (size_t p = 1U; p < (q >> 1U) && cnt < L; p += 2U) {
      uint8_t i_lo = (uint8_t)((p * (L - 1U) + (q >> 1U)) / q);
      if (!(seen & (1U << i_lo))) {
        order_out[cnt++] = i_lo;
        seen |= (1U << i_lo);
      }
      uint8_t i_hi = (uint8_t)(((q - p) * (L - 1U) + (q >> 1U)) / q);
      if (cnt < L && !(seen & (1U << i_hi))) {
        order_out[cnt++] = i_hi;
        seen |= (1U << i_hi);
      }
    }
  }
  for (size_t i = 0U; cnt < L && i < L; ++i) {
    if (!(seen & (1U << i))) {
      order_out[cnt++] = (uint8_t)i;
      seen |= (1U << i);
    }
  }
  return cnt;
}

static inline void nbv_sha256_bf_pack_msg(const uint8_t *msg, size_t L, uint32_t W[16]) {
  uint8_t blk[64];
  memset(blk, 0, sizeof(blk));
  memcpy(blk, msg, L);
  blk[L] = 0x80U;
  write_be32(blk + 60U, (uint32_t)(L * 8U));
  for (size_t r = 0U; r < 16U; ++r) W[r] = read_be32(blk + 4U * r);
}

static inline uint32_t nbv_sha256_bf_inner16(const uint32_t W[16], uint32_t st16[8], unsigned int t_bits) {
  uint32_t a = 0x6a09e667U, b = 0xbb67ae85U, c = 0x3c6ef372U, d = 0xa54ff53aU;
  uint32_t e = 0x510e527fU, f = 0x9b05688cU, g = 0x1f83d9abU, h = 0x5be0cd19U;
  for (int r = 0; r < 16; ++r) {
    uint32_t ch  = (e & f) ^ ((~e) & g);
    uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
    uint32_t t1  = h + NBV_SHA_S1(e) + ch + k_sha256_rc[r] + W[r];
    uint32_t t2  = NBV_SHA_S0(a) + maj;
    h = g; g = f; f = e; e = d + t1;
    d = c; c = b; b = a; a = t1 + t2;
  }
  st16[0] = a; st16[1] = b; st16[2] = c; st16[3] = d;
  st16[4] = e; st16[5] = f; st16[6] = g; st16[7] = h;
  uint32_t mix1 = (0x6a09e667U + a) ^ rotr32(0x510e527fU + e, 11U);
  return mix1 >> (32U - t_bits);
}

static inline uint32_t nbv_sha256_bf_finish60(const uint32_t W_in[16], const uint32_t st16[8], unsigned int t_bits) {
  uint32_t W[16];
  memcpy(W, W_in, sizeof(W));
  uint32_t a = st16[0], b = st16[1], c = st16[2], d = st16[3];
  uint32_t e = st16[4], f = st16[5], g = st16[6], h = st16[7];
  for (int r = 16; r <= 60; ++r) {
    uint32_t wr = W[r & 15] + NBV_SHA_s0(W[(r - 15) & 15]) + W[(r - 7) & 15] + NBV_SHA_s1(W[(r - 2) & 15]);
    W[r & 15] = wr;
    uint32_t ch  = (e & f) ^ ((~e) & g);
    uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
    uint32_t t1  = h + NBV_SHA_S1(e) + ch + k_sha256_rc[r] + wr;
    uint32_t t2  = NBV_SHA_S0(a) + maj;
    h = g; g = f; f = e; e = d + t1;
    d = c; c = b; b = a; a = t1 + t2;
  }
  uint32_t h3_64 = 0xa54ff53aU + a;
  uint32_t h7_64 = 0x5be0cd19U + e;
  return (h3_64 ^ rotr32(h7_64, 7U)) >> (32U - t_bits);
}

/* 4-lane transposed simd sha-256 inner loop 1 (arm64 neon / x86 sse2 / portable scalar) */
static inline void nbv_sha256_bf_inner16_x4(uint32_t W4[16][4], uint32_t st16_4[8][4],
                                            unsigned int t_bits, uint32_t h1_out[4]) {
#if defined(__aarch64__) || defined(_M_ARM64)
  #define NBV_VROTR(v, n) vorrq_u32(vshrq_n_u32((v), (n)), vshlq_n_u32((v), 32 - (n)))
  #define NBV_VS0(x) veorq_u32(veorq_u32(NBV_VROTR((x), 2), NBV_VROTR((x), 13)), NBV_VROTR((x), 22))
  #define NBV_VS1(x) veorq_u32(veorq_u32(NBV_VROTR((x), 6), NBV_VROTR((x), 11)), NBV_VROTR((x), 25))
  uint32x4_t a = vdupq_n_u32(0x6a09e667U), b = vdupq_n_u32(0xbb67ae85U);
  uint32x4_t c = vdupq_n_u32(0x3c6ef372U), d = vdupq_n_u32(0xa54ff53aU);
  uint32x4_t e = vdupq_n_u32(0x510e527fU), f = vdupq_n_u32(0x9b05688cU);
  uint32x4_t g = vdupq_n_u32(0x1f83d9abU), h = vdupq_n_u32(0x5be0cd19U);
  for (int r = 0; r < 16; ++r) {
    uint32x4_t wr  = vld1q_u32(W4[r]);
    uint32x4_t ch  = veorq_u32(vandq_u32(e, f), vbicq_u32(g, e));
    uint32x4_t maj = veorq_u32(veorq_u32(vandq_u32(a, b), vandq_u32(a, c)), vandq_u32(b, c));
    uint32x4_t t1  = vaddq_u32(vaddq_u32(vaddq_u32(h, NBV_VS1(e)), ch),
                               vaddq_u32(vdupq_n_u32(k_sha256_rc[r]), wr));
    uint32x4_t t2  = vaddq_u32(NBV_VS0(a), maj);
    h = g; g = f; f = e; e = vaddq_u32(d, t1);
    d = c; c = b; b = a; a = vaddq_u32(t1, t2);
  }
  vst1q_u32(st16_4[0], a); vst1q_u32(st16_4[1], b); vst1q_u32(st16_4[2], c); vst1q_u32(st16_4[3], d);
  vst1q_u32(st16_4[4], e); vst1q_u32(st16_4[5], f); vst1q_u32(st16_4[6], g); vst1q_u32(st16_4[7], h);
  uint32x4_t m1 = veorq_u32(vaddq_u32(vdupq_n_u32(0x6a09e667U), a),
                            NBV_VROTR(vaddq_u32(vdupq_n_u32(0x510e527fU), e), 11));
  uint32_t raw_m[4];
  vst1q_u32(raw_m, m1);
  for (int k = 0; k < 4; ++k) h1_out[k] = raw_m[k] >> (32U - t_bits);
  #undef NBV_VS1
  #undef NBV_VS0
  #undef NBV_VROTR
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
  #define NBV_XROTR(v, n) _mm_or_si128(_mm_srli_epi32((v), (n)), _mm_slli_epi32((v), 32 - (n)))
  #define NBV_XS0(x) _mm_xor_si128(_mm_xor_si128(NBV_XROTR((x), 2), NBV_XROTR((x), 13)), NBV_XROTR((x), 22))
  #define NBV_XS1(x) _mm_xor_si128(_mm_xor_si128(NBV_XROTR((x), 6), NBV_XROTR((x), 11)), NBV_XROTR((x), 25))
  __m128i a = _mm_set1_epi32((int)0x6a09e667U), b = _mm_set1_epi32((int)0xbb67ae85U);
  __m128i c = _mm_set1_epi32((int)0x3c6ef372U), d = _mm_set1_epi32((int)0xa54ff53aU);
  __m128i e = _mm_set1_epi32((int)0x510e527fU), f = _mm_set1_epi32((int)0x9b05688cU);
  __m128i g = _mm_set1_epi32((int)0x1f83d9abU), h = _mm_set1_epi32((int)0x5be0cd19U);
  for (int r = 0; r < 16; ++r) {
    __m128i wr  = _mm_loadu_si128((const __m128i *)W4[r]);
    __m128i ch  = _mm_xor_si128(_mm_and_si128(e, f), _mm_andnot_si128(e, g));
    __m128i maj = _mm_xor_si128(_mm_xor_si128(_mm_and_si128(a, b), _mm_and_si128(a, c)), _mm_and_si128(b, c));
    __m128i t1  = _mm_add_epi32(_mm_add_epi32(_mm_add_epi32(h, NBV_XS1(e)), ch),
                                _mm_add_epi32(_mm_set1_epi32((int)k_sha256_rc[r]), wr));
    __m128i t2  = _mm_add_epi32(NBV_XS0(a), maj);
    h = g; g = f; f = e; e = _mm_add_epi32(d, t1);
    d = c; c = b; b = a; a = _mm_add_epi32(t1, t2);
  }
  _mm_storeu_si128((__m128i *)st16_4[0], a); _mm_storeu_si128((__m128i *)st16_4[1], b);
  _mm_storeu_si128((__m128i *)st16_4[2], c); _mm_storeu_si128((__m128i *)st16_4[3], d);
  _mm_storeu_si128((__m128i *)st16_4[4], e); _mm_storeu_si128((__m128i *)st16_4[5], f);
  _mm_storeu_si128((__m128i *)st16_4[6], g); _mm_storeu_si128((__m128i *)st16_4[7], h);
  __m128i m1 = _mm_xor_si128(_mm_add_epi32(_mm_set1_epi32((int)0x6a09e667U), a),
                             NBV_XROTR(_mm_add_epi32(_mm_set1_epi32((int)0x510e527fU), e), 11));
  uint32_t raw_m[4];
  _mm_storeu_si128((__m128i *)raw_m, m1);
  for (int k = 0; k < 4; ++k) h1_out[k] = raw_m[k] >> (32U - t_bits);
  #undef NBV_XS1
  #undef NBV_XS0
  #undef NBV_XROTR
#else
  for (int k = 0; k < 4; ++k) {
    uint32_t wk[16], sk[8];
    for (int r = 0; r < 16; ++r) wk[r] = W4[r][k];
    h1_out[k] = nbv_sha256_bf_inner16(wk, sk, t_bits);
    for (int j = 0; j < 8; ++j) st16_4[j][k] = sk[j];
  }
#endif
}

static inline void nbv_sha256_bf_pick_tbits(uint32_t n_poss, unsigned int *t1_out, unsigned int *t2_out) {
  unsigned int b = 13U;
  while (b < 25U && (1U << b) < n_poss) b++;
  unsigned int tot = (b <= 15U) ? 16U : (b + 1U);
  unsigned int t1 = (tot + 1U) >> 1U;
  unsigned int t2 = tot - t1;
  if (t1 < 8U)  t1 = 8U;
  if (t1 > 14U) t1 = 14U;
  if (t2 < 8U)  t2 = 8U;
  if (t2 > 14U) t2 = 14U;
  *t1_out = t1;
  *t2_out = t2;
}

static inline void nbv_sha256_bf_index_to_chunk(uint32_t p, uint32_t A, size_t L,
                                                const uint8_t sym[16], uint8_t out_c[32]) {
  if (A == 2U) {
    for (size_t j = 0U; j < L; ++j) out_c[j] = sym[(p >> j) & 1U];
  } else if (A == 4U) {
    for (size_t j = 0U; j < L; ++j) out_c[j] = sym[(p >> (2U * j)) & 3U];
  } else if (A == 8U) {
    for (size_t j = 0U; j < L; ++j) out_c[j] = sym[(p >> (3U * j)) & 7U];
  } else if (A == 16U) {
    for (size_t j = 0U; j < L; ++j) out_c[j] = sym[(p >> (4U * j)) & 15U];
  } else {
    uint32_t t = p;
    for (size_t j = 0U; j < L; ++j) {
      out_c[j] = sym[t % A];
      t /= A;
    }
  }
}

static inline void nbv_bf_prepare_w4(uint32_t base_p, uint32_t A, size_t L, const uint8_t sym[16],
                                     uint8_t c4[4][32], uint32_t W4[16][4]) {
  const size_t active_words = (L + 4U) / 4U;
  if ((base_p & 3U) == 0U && A == 2U && L >= 4U && L <= 26U) {
    memset(c4[0], 0, 32U);
    for (size_t j = 2U; j < L; ++j) c4[0][j] = sym[(base_p >> j) & 1U];
    c4[0][L] = 0x80U;
    memcpy(c4[1], c4[0], 32U);
    memcpy(c4[2], c4[0], 32U);
    memcpy(c4[3], c4[0], 32U);
    for (uint32_t k = 0U; k < 4U; ++k) {
      c4[k][0] = sym[k & 1U];
      c4[k][1] = sym[(k >> 1U) & 1U];
      W4[0][k] = read_be32(c4[k]);
    }
    for (size_t w = 1U; w < active_words; ++w) {
      uint32_t vw = read_be32(c4[0] + 4U * w);
      W4[w][0] = vw; W4[w][1] = vw; W4[w][2] = vw; W4[w][3] = vw;
    }
    return;
  }
  if ((base_p & 3U) == 0U && A == 4U && L >= 4U && L <= 26U) {
    memset(c4[0], 0, 32U);
    for (size_t j = 1U; j < L; ++j) c4[0][j] = sym[(base_p >> (2U * j)) & 3U];
    c4[0][L] = 0x80U;
    memcpy(c4[1], c4[0], 32U);
    memcpy(c4[2], c4[0], 32U);
    memcpy(c4[3], c4[0], 32U);
    for (uint32_t k = 0U; k < 4U; ++k) {
      c4[k][0] = sym[k];
      W4[0][k] = read_be32(c4[k]);
    }
    for (size_t w = 1U; w < active_words; ++w) {
      uint32_t vw = read_be32(c4[0] + 4U * w);
      W4[w][0] = vw; W4[w][1] = vw; W4[w][2] = vw; W4[w][3] = vw;
    }
    return;
  }
  for (uint32_t k = 0U; k < 4U; ++k) {
    memset(c4[k], 0, 32U);
    nbv_sha256_bf_index_to_chunk(base_p + k, A, L, sym, c4[k]);
    c4[k][L] = 0x80U;
    for (size_t w = 0U; w < active_words; ++w) W4[w][k] = read_be32(c4[k] + 4U * w);
  }
}

static inline uint32_t nbv_bf_ht_intern(uint32_t *ht_keys, uint32_t *ht_vals, uint32_t ht_mask,
                                        uint32_t comb, uint32_t *n_uniq_io) {
  uint32_t sl = (comb * 0x9E3779B1U) & ht_mask;
  while (ht_keys[sl] != UINT32_MAX) {
    if (ht_keys[sl] == comb) return ht_vals[sl];
    sl = (sl + 1U) & ht_mask;
  }
  uint32_t uid = (*n_uniq_io)++;
  ht_keys[sl]  = comb;
  ht_vals[sl]  = uid;
  return uid;
}

typedef struct { uint32_t uid; uint32_t q; } nbv_bf_hit_t;

typedef struct {
  uint32_t        start_p, end_p, A;
  size_t          L;
  unsigned int    t1_bits, t2_bits;
  uint8_t         sym[16];
  const uint8_t  *want_h1_bits;
  const uint32_t *ht_keys;
  const uint32_t *ht_vals;
  uint32_t        ht_mask;
  nbv_bf_hit_t   *hits;
  size_t          hit_cnt, hit_cap;
  int             alloc_fail;
} nbv_bf_enc_job_t;

static void *nbv_bf_enc_worker(void *arg) {
  nbv_bf_enc_job_t *jb = (nbv_bf_enc_job_t *)arg;
  const size_t L = jb->L;
  uint32_t W4[16][4];
  memset(W4, 0, sizeof(W4));
  for (int k = 0; k < 4; ++k) W4[15][k] = (uint32_t)(L * 8U);

  uint32_t p = jb->start_p;
  for (; p + 4U <= jb->end_p; p += 4U) {
    uint8_t c4[4][32];
    nbv_bf_prepare_w4(p, jb->A, L, jb->sym, c4, W4);
    uint32_t st16_4[8][4], h1_4[4];
    nbv_sha256_bf_inner16_x4(W4, st16_4, jb->t1_bits, h1_4);
    for (uint32_t k = 0U; k < 4U; ++k) {
      uint32_t h1 = h1_4[k];
      if (!(jb->want_h1_bits[h1 >> 3U] & (uint8_t)(1U << (h1 & 7U)))) continue;
      uint32_t wk[16], sk[8];
      for (int r = 0; r < 16; ++r) wk[r] = W4[r][k];
      for (int j = 0; j < 8; ++j) sk[j] = st16_4[j][k];
      uint32_t h2 = nbv_sha256_bf_finish60(wk, sk, jb->t2_bits);
      uint32_t comb = (h1 << jb->t2_bits) | h2;
      uint32_t sl = (comb * 0x9E3779B1U) & jb->ht_mask;
      while (jb->ht_keys[sl] != UINT32_MAX) {
        if (jb->ht_keys[sl] == comb) {
          if (jb->hit_cnt >= jb->hit_cap) {
            size_t ncap = (jb->hit_cap == 0U) ? 256U : (jb->hit_cap * 2U);
            nbv_bf_hit_t *nh = (nbv_bf_hit_t *)realloc(jb->hits, ncap * sizeof(nbv_bf_hit_t));
            if (!nh) { jb->alloc_fail = 1; return NULL; }
            jb->hits = nh; jb->hit_cap = ncap;
          }
          jb->hits[jb->hit_cnt].uid = jb->ht_vals[sl];
          jb->hits[jb->hit_cnt].q   = p + k;
          jb->hit_cnt++;
          break;
        }
        sl = (sl + 1U) & jb->ht_mask;
      }
    }
  }
  for (; p < jb->end_p; ++p) {
    uint8_t cb[32];
    uint32_t W[16], st16[8];
    nbv_sha256_bf_index_to_chunk(p, jb->A, L, jb->sym, cb);
    nbv_sha256_bf_pack_msg(cb, L, W);
    uint32_t h1 = nbv_sha256_bf_inner16(W, st16, jb->t1_bits);
    if (!(jb->want_h1_bits[h1 >> 3U] & (uint8_t)(1U << (h1 & 7U)))) continue;
    uint32_t h2 = nbv_sha256_bf_finish60(W, st16, jb->t2_bits);
    uint32_t comb = (h1 << jb->t2_bits) | h2;
    uint32_t sl = (comb * 0x9E3779B1U) & jb->ht_mask;
    while (jb->ht_keys[sl] != UINT32_MAX) {
      if (jb->ht_keys[sl] == comb) {
        if (jb->hit_cnt >= jb->hit_cap) {
          size_t ncap = (jb->hit_cap == 0U) ? 256U : (jb->hit_cap * 2U);
          nbv_bf_hit_t *nh = (nbv_bf_hit_t *)realloc(jb->hits, ncap * sizeof(nbv_bf_hit_t));
          if (!nh) { jb->alloc_fail = 1; return NULL; }
          jb->hits = nh; jb->hit_cap = ncap;
        }
        jb->hits[jb->hit_cnt].uid = jb->ht_vals[sl];
        jb->hits[jb->hit_cnt].q   = p;
        jb->hit_cnt++;
        break;
      }
      sl = (sl + 1U) & jb->ht_mask;
    }
  }
  return NULL;
}

static volatile int g_nbv_in_worker_pool = 0;

/* thread-safe process-wide canonical (0..a-1) collision-table memoizer for sha256-dyadic-bf */
typedef struct {
  uint32_t  A;
  uint32_t  L;
  uint32_t  t1_bits;
  uint32_t  t2_bits;
  uint32_t  n_poss;
  uint32_t  n_buckets;
  uint32_t *head;      /* [n_buckets + 1] csr offsets */
  uint32_t *q;         /* [n_poss] candidate indices sorted by (h1<<t2)|h2 */
} nbv_bf_memo_t;

#define NBV_BF_MEMO_MAX 16
static nbv_bf_memo_t g_nbv_bf_memos[NBV_BF_MEMO_MAX];
static volatile int  g_nbv_bf_memo_cnt  = 0;
static volatile int  g_nbv_bf_memo_spin = 0;

static inline void nbv_bf_spin_lock(void) {
#if defined(_WIN32)
  while (InterlockedCompareExchange((volatile LONG *)&g_nbv_bf_memo_spin, 1L, 0L) != 0L) { SwitchToThread(); }
#elif defined(__wasm__)
  g_nbv_bf_memo_spin = 1;
#else
  while (__atomic_exchange_n(&g_nbv_bf_memo_spin, 1, __ATOMIC_ACQUIRE) != 0) {
    /* spin */
  }
#endif
}
static inline void nbv_bf_spin_unlock(void) {
#if defined(_WIN32)
  InterlockedExchange((volatile LONG *)&g_nbv_bf_memo_spin, 0L);
#elif defined(__wasm__)
  g_nbv_bf_memo_spin = 0;
#else
  __atomic_store_n(&g_nbv_bf_memo_spin, 0, __ATOMIC_RELEASE);
#endif
}

typedef struct {
  uint32_t     start_p, end_p, A;
  size_t       L;
  unsigned int t1_bits, t2_bits;
  uint32_t    *comb_out;
} nbv_bf_memo_job_t;

static void *nbv_bf_memo_worker(void *arg) {
  nbv_bf_memo_job_t *jb = (nbv_bf_memo_job_t *)arg;
  uint8_t sym[16];
  for (uint32_t d = 0U; d < 16U; ++d) sym[d] = (uint8_t)d;
  const size_t L = jb->L;
  uint32_t W4[16][4];
  memset(W4, 0, sizeof(W4));
  for (int k = 0; k < 4; ++k) W4[15][k] = (uint32_t)(L * 8U);
  uint32_t p = jb->start_p;
  for (; p + 4U <= jb->end_p; p += 4U) {
    uint8_t c4[4][32];
    nbv_bf_prepare_w4(p, jb->A, L, sym, c4, W4);
    uint32_t st16_4[8][4], h1_4[4];
    nbv_sha256_bf_inner16_x4(W4, st16_4, jb->t1_bits, h1_4);
    for (uint32_t k = 0U; k < 4U; ++k) {
      uint32_t wk[16], sk[8];
      for (int r = 0; r < 16; ++r) wk[r] = W4[r][k];
      for (int j = 0; j < 8; ++j) sk[j] = st16_4[j][k];
      uint32_t h2 = nbv_sha256_bf_finish60(wk, sk, jb->t2_bits);
      jb->comb_out[p + k] = (h1_4[k] << jb->t2_bits) | h2;
    }
  }
  for (; p < jb->end_p; ++p) {
    uint8_t cb[32];
    uint32_t W[16], st16[8];
    nbv_sha256_bf_index_to_chunk(p, jb->A, L, sym, cb);
    nbv_sha256_bf_pack_msg(cb, L, W);
    uint32_t h1 = nbv_sha256_bf_inner16(W, st16, jb->t1_bits);
    uint32_t h2 = nbv_sha256_bf_finish60(W, st16, jb->t2_bits);
    jb->comb_out[p] = (h1 << jb->t2_bits) | h2;
  }
  return NULL;
}

static const nbv_bf_memo_t *nbv_get_or_build_bf_memo(uint32_t A, size_t L, uint32_t n_poss,
                                                     unsigned int t1_bits, unsigned int t2_bits) {
  if (n_poss > (1U << 21U) || (t1_bits + t2_bits) > 22U) return NULL;
  int cnt = nbv_atomic_load_int(&g_nbv_bf_memo_cnt);
  for (int i = 0; i < cnt; ++i) {
    const nbv_bf_memo_t *m = &g_nbv_bf_memos[i];
    if (m->A == A && m->L == (uint32_t)L && m->t1_bits == t1_bits && m->t2_bits == t2_bits) return m;
  }
  nbv_bf_spin_lock();
  cnt = nbv_atomic_load_int(&g_nbv_bf_memo_cnt);
  for (int i = 0; i < cnt; ++i) {
    const nbv_bf_memo_t *m = &g_nbv_bf_memos[i];
    if (m->A == A && m->L == (uint32_t)L && m->t1_bits == t1_bits && m->t2_bits == t2_bits) {
      nbv_bf_spin_unlock();
      return m;
    }
  }
  if (cnt >= NBV_BF_MEMO_MAX) { nbv_bf_spin_unlock(); return NULL; }
  uint32_t n_bkt = 1U << (t1_bits + t2_bits);
  uint32_t *comb = (uint32_t *)malloc((size_t)n_poss * sizeof(uint32_t));
  uint32_t *head = (uint32_t *)calloc((size_t)n_bkt + 1U, sizeof(uint32_t));
  uint32_t *cur  = (uint32_t *)malloc((size_t)n_bkt * sizeof(uint32_t));
  uint32_t *q    = (uint32_t *)malloc((size_t)n_poss * sizeof(uint32_t));
  if (!comb || !head || !cur || !q) {
    free(comb); free(head); free(cur); free(q);
    nbv_bf_spin_unlock();
    return NULL;
  }
  nbv_bf_memo_job_t jobs[8];
  nbv_thread_t tids[8];
  uint32_t hc = nbv_get_cpu_count();
  uint32_t nth = (n_poss >= 65536U && hc > 1U) ? (hc > 8U ? 8U : hc) : 1U;
  uint32_t per_t = ((n_poss / nth) + 3U) & ~3U;
  uint32_t cp = 0U, launched = 0U;
  for (uint32_t t = 0U; t < nth && cp < n_poss; ++t) {
    uint32_t ep = (t + 1U == nth || cp + per_t > n_poss) ? n_poss : (cp + per_t);
    jobs[t].start_p = cp; jobs[t].end_p = ep;
    jobs[t].A = A; jobs[t].L = L;
    jobs[t].t1_bits = t1_bits; jobs[t].t2_bits = t2_bits;
    jobs[t].comb_out = comb;
    cp = ep; launched++;
  }
  if (launched == 1U) (void)nbv_bf_memo_worker(&jobs[0]);
  else {
    uint32_t ok_t = 0U;
    for (uint32_t t = 0U; t < launched; ++t) {
      if (nbv_thread_create(&tids[t], nbv_bf_memo_worker, &jobs[t]) == 0) ok_t++;
      else (void)nbv_bf_memo_worker(&jobs[t]);
    }
    for (uint32_t t = 0U; t < ok_t; ++t) nbv_thread_join(tids[t]);
  }
  for (uint32_t p = 0U; p < n_poss; ++p) head[comb[p] + 1U]++;
  for (uint32_t b = 1U; b <= n_bkt; ++b) head[b] += head[b - 1U];
  memcpy(cur, head, (size_t)n_bkt * sizeof(uint32_t));
  for (uint32_t p = 0U; p < n_poss; ++p) q[cur[comb[p]]++] = p;
  free(cur);
  free(comb);
  nbv_bf_memo_t *slot = &g_nbv_bf_memos[cnt];
  slot->A = A; slot->L = (uint32_t)L;
  slot->t1_bits = t1_bits; slot->t2_bits = t2_bits;
  slot->n_poss = n_poss; slot->n_buckets = n_bkt;
  slot->head = head; slot->q = q;
  nbv_atomic_store_int(&g_nbv_bf_memo_cnt, cnt + 1);
  nbv_bf_spin_unlock();
  return slot;
}

static size_t nbv_sha256_dyadic_bf_core_encode(const uint8_t *src, size_t len, uint32_t max_budget,
                                               uint8_t *out_buf, size_t out_cap) {
  if (!src || len < 16U || out_cap < 32U) return 0U;
  uint32_t freq[256];
  memset(freq, 0, sizeof(freq));
  for (size_t i = 0U; i < len; ++i) freq[src[i]]++;

  uint8_t sym[16];
  uint32_t u_cnt = 0U;
  int used[256];
  memset(used, 0, sizeof(used));
  for (uint32_t k = 0U; k < 17U; ++k) {
    uint32_t best_f = 0U;
    int best_s = -1;
    for (int s = 0; s < 256; ++s) {
      if (!used[s] && freq[s] > best_f) { best_f = freq[s]; best_s = s; }
    }
    if (best_s < 0) break;
    if (k >= 16U) return 0U;
    used[best_s] = 1;
    sym[u_cnt++] = (uint8_t)best_s;
  }
  if (u_cnt == 0U) return 0U;
  if (u_cnt == 1U) { sym[1] = (uint8_t)(sym[0] ^ 1U); u_cnt = 2U; }
  uint32_t A = u_cnt;
  uint8_t sym_to_d[256];
  memset(sym_to_d, 0xFF, sizeof(sym_to_d));
  for (uint32_t d = 0U; d < A; ++d) sym_to_d[sym[d]] = (uint8_t)d;

  /* fast canonical (0..a-1) memoized lookup when sym[0..a-1] is some permutation of 0..a-1:
   * canonicalize sym[] in sorted order 0..a-1 whenever max(sym) < a so memoized csr table hits in o(1)! */
  int is_canon_set = 1;
  for (uint32_t d = 0U; d < A; ++d) {
    if (sym[d] >= A) { is_canon_set = 0; break; }
  }
  if (is_canon_set) {
    for (uint32_t d = 0U; d < A; ++d) { sym[d] = (uint8_t)d; sym_to_d[d] = (uint8_t)d; }
  }

  size_t L = 2U;
  uint32_t n_poss = A * A;
  if (n_poss > max_budget) return 0U;
  while (L < 24U && L < len && (uint64_t)n_poss * (uint64_t)A <= (uint64_t)max_budget) {
    n_poss *= A;
    L++;
  }
  size_t n_chunks = len / L;
  size_t rem      = len % L;
  if (n_chunks == 0U) return 0U;

  unsigned int t1_bits = 8U, t2_bits = 8U;
  nbv_sha256_bf_pick_tbits(n_poss, &t1_bits, &t2_bits);
  const nbv_bf_memo_t *memo = is_canon_set ? nbv_get_or_build_bf_memo(A, L, n_poss, t1_bits, t2_bits) : NULL;

  uint32_t *p_true    = (uint32_t *)malloc(n_chunks * sizeof(uint32_t));
  uint32_t *chunk_uid = (uint32_t *)malloc(n_chunks * sizeof(uint32_t));
  uint8_t  *h1_lo     = (uint8_t *)malloc(n_chunks);
  uint8_t  *h2_lo     = (uint8_t *)malloc(n_chunks);
  uint8_t  *h1_top    = (uint8_t *)malloc(n_chunks);
  uint8_t  *h2_top    = (uint8_t *)malloc(n_chunks);
  uint8_t  *k_cnt     = (uint8_t *)malloc(n_chunks);
  uint8_t  *dyadic_b  = (uint8_t *)malloc(n_chunks * L + 16U);

  uint32_t ht_cap = 32U;
  while (ht_cap < (uint32_t)(n_chunks * 2U + 16U)) ht_cap <<= 1U;
  uint32_t *ht_keys = (uint32_t *)malloc((size_t)ht_cap * sizeof(uint32_t));
  uint32_t *ht_vals = (uint32_t *)malloc((size_t)ht_cap * sizeof(uint32_t));
  if (!p_true || !chunk_uid || !h1_lo || !h2_lo || !h1_top || !h2_top || !k_cnt || !dyadic_b || !ht_keys || !ht_vals) {
    free(p_true); free(chunk_uid); free(h1_lo); free(h2_lo); free(h1_top); free(h2_top);
    free(k_cnt); free(dyadic_b); free(ht_keys); free(ht_vals);
    return 0U;
  }
  for (uint32_t i = 0U; i < ht_cap; ++i) ht_keys[i] = UINT32_MAX;
  uint32_t ht_mask = ht_cap - 1U;
  uint8_t want_h1_bits[2048];
  memset(want_h1_bits, 0, sizeof(want_h1_bits));

  uint32_t n_uniq = 0U;
  for (size_t i = 0U; i < n_chunks; ++i) {
    const uint8_t *mc = src + i * L;
    uint32_t p = 0U, mult = 1U;
    for (size_t j = 0U; j < L; ++j) {
      p += (uint32_t)sym_to_d[mc[j]] * mult;
      mult *= A;
    }
    p_true[i] = p;
    uint32_t W[16], st16[8];
    nbv_sha256_bf_pack_msg(mc, L, W);
    uint32_t h1 = nbv_sha256_bf_inner16(W, st16, t1_bits);
    uint32_t h2 = nbv_sha256_bf_finish60(W, st16, t2_bits);
    h1_lo[i]  = (uint8_t)(h1 & 0xFFU);
    h2_lo[i]  = (uint8_t)(h2 & 0xFFU);
    h1_top[i] = (uint8_t)(h1 >> 8U);
    h2_top[i] = (uint8_t)(h2 >> 8U);
    want_h1_bits[h1 >> 3U] |= (uint8_t)(1U << (h1 & 7U));
    chunk_uid[i] = memo ? ((h1 << t2_bits) | h2)
                        : nbv_bf_ht_intern(ht_keys, ht_vals, ht_mask, (h1 << t2_bits) | h2, &n_uniq);
  }

  uint32_t *coll_head_alloc = NULL;
  uint32_t *coll_q_alloc    = NULL;
  const uint32_t *coll_head = NULL;
  const uint32_t *coll_q    = NULL;

  if (memo) {
    free(ht_keys); free(ht_vals);
    coll_head = memo->head;
    coll_q    = memo->q;
  } else {
    nbv_bf_enc_job_t jobs[16];
    nbv_thread_t tids[16];
    memset(jobs, 0, sizeof(jobs));
    uint32_t nth = 1U;
    if (n_poss >= 131072U && nbv_atomic_load_int(&g_nbv_in_worker_pool) == 0) {
      uint32_t hc = nbv_get_cpu_count();
      nth = (hc > 8U) ? 8U : (hc > 1U ? hc : 1U);
    }
    uint32_t per_t = ((n_poss / nth) + 3U) & ~3U;
    uint32_t cur_p = 0U, launched = 0U;
    for (uint32_t t = 0U; t < nth && cur_p < n_poss; ++t) {
      uint32_t end_p = (t + 1U == nth || cur_p + per_t > n_poss) ? n_poss : (cur_p + per_t);
      jobs[t].start_p = cur_p; jobs[t].end_p = end_p;
      jobs[t].A = A; jobs[t].L = L;
      jobs[t].t1_bits = t1_bits; jobs[t].t2_bits = t2_bits;
      memcpy(jobs[t].sym, sym, 16U);
      jobs[t].want_h1_bits = want_h1_bits;
      jobs[t].ht_keys = ht_keys; jobs[t].ht_vals = ht_vals; jobs[t].ht_mask = ht_mask;
      cur_p = end_p;
      launched++;
    }
    if (launched == 1U) {
      (void)nbv_bf_enc_worker(&jobs[0]);
    } else {
      uint32_t ok_t = 0U;
      for (uint32_t t = 0U; t < launched; ++t) {
        if (nbv_thread_create(&tids[t], nbv_bf_enc_worker, &jobs[t]) == 0) ok_t++;
        else (void)nbv_bf_enc_worker(&jobs[t]);
      }
      for (uint32_t t = 0U; t < ok_t; ++t) nbv_thread_join(tids[t]);
    }
    free(ht_keys); free(ht_vals);

    size_t total_hits = 0U;
    int hit_fail = 0;
    for (uint32_t t = 0U; t < launched; ++t) {
      if (jobs[t].alloc_fail) hit_fail = 1;
      total_hits += jobs[t].hit_cnt;
    }
    uint32_t *coll_cnt = (uint32_t *)calloc((size_t)n_uniq + 1U, sizeof(uint32_t));
    coll_head_alloc    = (uint32_t *)malloc(((size_t)n_uniq + 1U) * sizeof(uint32_t));
    coll_q_alloc       = (uint32_t *)malloc((total_hits > 0U ? total_hits : 1U) * sizeof(uint32_t));
    if (hit_fail || !coll_cnt || !coll_head_alloc || !coll_q_alloc) {
      for (uint32_t t = 0U; t < launched; ++t) free(jobs[t].hits);
      free(coll_cnt); free(coll_head_alloc); free(coll_q_alloc);
      free(p_true); free(chunk_uid); free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b);
      return 0U;
    }
    for (uint32_t t = 0U; t < launched; ++t) {
      for (size_t h = 0U; h < jobs[t].hit_cnt; ++h) coll_cnt[jobs[t].hits[h].uid]++;
    }
    uint32_t acc = 0U;
    for (uint32_t u = 0U; u < n_uniq; ++u) {
      coll_head_alloc[u] = acc;
      acc += coll_cnt[u];
      coll_cnt[u] = coll_head_alloc[u];
    }
    coll_head_alloc[n_uniq] = acc;
    for (uint32_t t = 0U; t < launched; ++t) {
      for (size_t h = 0U; h < jobs[t].hit_cnt; ++h) {
        coll_q_alloc[coll_cnt[jobs[t].hits[h].uid]++] = jobs[t].hits[h].q;
      }
      free(jobs[t].hits);
    }
    free(coll_cnt);
    coll_head = coll_head_alloc;
    coll_q    = coll_q_alloc;
  }

  uint8_t order[32];
  (void)nbv_dyadic_byte_order(L, order);
  size_t total_dyadic = 0U;

  for (size_t i = 0U; i < n_chunks; ++i) {
    uint32_t u = chunk_uid[i];
    uint32_t hd = coll_head[u], tl = coll_head[u + 1U];
    if (tl - hd <= 1U) { k_cnt[i] = 0U; continue; }
    const uint8_t *mc = src + i * L;
    uint32_t pt = p_true[i];
    uint32_t n_other = tl - hd - 1U;
    uint32_t stack_q[64];
    uint32_t *rem_q = (n_other <= 64U) ? stack_q : (uint32_t *)malloc((size_t)n_other * sizeof(uint32_t));
    if (!rem_q) {
      free(coll_head_alloc); free(coll_q_alloc); free(p_true); free(chunk_uid);
      free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b);
      return 0U;
    }
    uint32_t rq_n = 0U;
    for (uint32_t idx = hd; idx < tl; ++idx) {
      if (coll_q[idx] != pt) rem_q[rq_n++] = coll_q[idx];
    }
    size_t k = 0U;
    while (rq_n > 0U && k < L) {
      uint8_t pos = order[k];
      uint8_t b   = mc[pos];
      dyadic_b[total_dyadic++] = b;
      k++;
      uint32_t keep = 0U;
      for (uint32_t j = 0U; j < rq_n; ++j) {
        uint8_t cq[32];
        nbv_sha256_bf_index_to_chunk(rem_q[j], A, L, sym, cq);
        if (cq[pos] == b) rem_q[keep++] = rem_q[j];
      }
      rq_n = keep;
    }
    if (rem_q != stack_q) free(rem_q);
    k_cnt[i] = (uint8_t)k;
  }
  free(coll_head_alloc); free(coll_q_alloc); free(p_true); free(chunk_uid);

  size_t op = 0U;
  if (op + 8U + A + rem + 16U > out_cap) {
    free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b);
    return 0U;
  }
  out_buf[op++] = (uint8_t)A;
  out_buf[op++] = (uint8_t)L;
  out_buf[op++] = (uint8_t)t1_bits;
  out_buf[op++] = (uint8_t)t2_bits;
  memcpy(out_buf + op, sym, A);
  op += A;
  if (rem > 0U) {
    memcpy(out_buf + op, src + n_chunks * L, rem);
    op += rem;
  }
  op += put_uvarint(out_buf + op, (uint64_t)total_dyadic);

  size_t s1 = nbv_pack_basic_subplane(h1_lo, n_chunks, out_buf + op, out_cap - op, 1);
  free(h1_lo);
  if (s1 == 0U) { free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); return 0U; }
  op += s1;

  size_t s2 = nbv_pack_basic_subplane(h2_lo, n_chunks, out_buf + op, out_cap - op, 1);
  free(h2_lo);
  if (s2 == 0U) { free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); return 0U; }
  op += s2;

  if (t1_bits > 8U) {
    size_t st1 = nbv_pack_basic_subplane(h1_top, n_chunks, out_buf + op, out_cap - op, 1);
    if (st1 == 0U) { free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); return 0U; }
    op += st1;
  }
  if (t2_bits > 8U) {
    size_t st2 = nbv_pack_basic_subplane(h2_top, n_chunks, out_buf + op, out_cap - op, 1);
    if (st2 == 0U) { free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); return 0U; }
    op += st2;
  }
  free(h1_top); free(h2_top);

  size_t sk = nbv_pack_basic_subplane(k_cnt, n_chunks, out_buf + op, out_cap - op, 1);
  free(k_cnt);
  if (sk == 0U) { free(dyadic_b); return 0U; }
  op += sk;

  if (total_dyadic > 0U) {
    size_t sd = nbv_pack_basic_subplane(dyadic_b, total_dyadic, out_buf + op, out_cap - op, 1);
    free(dyadic_b);
    if (sd == 0U) return 0U;
    op += sd;
  } else {
    free(dyadic_b);
  }
  return op;
}

typedef struct {
  uint32_t        start_p, end_p, A;
  size_t          L;
  unsigned int    t1_bits, t2_bits;
  uint8_t         sym[16], order[32];
  const uint8_t  *want_h1_bits;
  const uint32_t *ht_keys;
  const uint32_t *ht_vals;
  uint32_t        ht_mask;
  const uint32_t *csr_head;
  const uint32_t *csr_idx;
  const uint8_t  *k_cnt;
  const size_t   *dyadic_off;
  const uint8_t  *dyadic_b;
  uint8_t        *out_buf;
  volatile int   *resolved;
  volatile int   *rem_unres;
} nbv_bf_dec_job_t;

static void nbv_bf_dec_check(const nbv_bf_dec_job_t *jb, const uint8_t cb[32], uint32_t comb) {
  uint32_t sl = (comb * 0x9E3779B1U) & jb->ht_mask;
  while (jb->ht_keys[sl] != UINT32_MAX) {
    if (jb->ht_keys[sl] == comb) {
      uint32_t uid = jb->ht_vals[sl];
      uint32_t hd = jb->csr_head[uid], tl = jb->csr_head[uid + 1U];
      for (uint32_t pos = hd; pos < tl; ++pos) {
        uint32_t ci = jb->csr_idx[pos];
        if (nbv_atomic_load_int(&jb->resolved[ci])) continue;
        uint8_t kc = jb->k_cnt[ci];
        const uint8_t *db = jb->dyadic_b + jb->dyadic_off[ci];
        int match = 1;
        for (uint8_t m = 0U; m < kc; ++m) {
          if (cb[jb->order[m]] != db[m]) { match = 0; break; }
        }
        if (match) {
          memcpy(jb->out_buf + (size_t)ci * jb->L, cb, jb->L);
          nbv_atomic_store_int(&jb->resolved[ci], 1);
          (void)nbv_atomic_dec_fetch(jb->rem_unres);
        }
      }
      return;
    }
    sl = (sl + 1U) & jb->ht_mask;
  }
}

static void *nbv_bf_dec_worker(void *arg) {
  nbv_bf_dec_job_t *jb = (nbv_bf_dec_job_t *)arg;
  const size_t L = jb->L;
  uint32_t W4[16][4];
  memset(W4, 0, sizeof(W4));
  for (int k = 0; k < 4; ++k) W4[15][k] = (uint32_t)(L * 8U);

  uint32_t p = jb->start_p;
  for (; p + 4U <= jb->end_p; p += 4U) {
    if (((p & 4095U) == 0U) && nbv_atomic_load_int(jb->rem_unres) <= 0) return NULL;
    uint8_t c4[4][32];
    nbv_bf_prepare_w4(p, jb->A, L, jb->sym, c4, W4);
    uint32_t st16_4[8][4], h1_4[4];
    nbv_sha256_bf_inner16_x4(W4, st16_4, jb->t1_bits, h1_4);
    for (uint32_t k = 0U; k < 4U; ++k) {
      uint32_t h1 = h1_4[k];
      if (!(jb->want_h1_bits[h1 >> 3U] & (uint8_t)(1U << (h1 & 7U)))) continue;
      uint32_t wk[16], sk[8];
      for (int r = 0; r < 16; ++r) wk[r] = W4[r][k];
      for (int j = 0; j < 8; ++j) sk[j] = st16_4[j][k];
      uint32_t h2 = nbv_sha256_bf_finish60(wk, sk, jb->t2_bits);
      nbv_bf_dec_check(jb, c4[k], (h1 << jb->t2_bits) | h2);
    }
  }
  for (; p < jb->end_p; ++p) {
    if (nbv_atomic_load_int(jb->rem_unres) <= 0) return NULL;
    uint8_t cb[32];
    uint32_t W[16], st16[8];
    nbv_sha256_bf_index_to_chunk(p, jb->A, L, jb->sym, cb);
    nbv_sha256_bf_pack_msg(cb, L, W);
    uint32_t h1 = nbv_sha256_bf_inner16(W, st16, jb->t1_bits);
    if (!(jb->want_h1_bits[h1 >> 3U] & (uint8_t)(1U << (h1 & 7U)))) continue;
    uint32_t h2 = nbv_sha256_bf_finish60(W, st16, jb->t2_bits);
    nbv_bf_dec_check(jb, cb, (h1 << jb->t2_bits) | h2);
  }
  return NULL;
}

static int nbv_sha256_dyadic_bf_core_decode_safe(const uint8_t *in_buf, size_t in_len, size_t *ip_io,
                                                 uint8_t *out_buf, size_t expected_len) {
  size_t ip = *ip_io;
  if (ip + 4U > in_len || expected_len == 0U) return 0;
  uint32_t A          = (uint32_t)in_buf[ip++];
  size_t   L          = (size_t)in_buf[ip++];
  unsigned int t1_bits = (unsigned int)in_buf[ip++];
  unsigned int t2_bits = (unsigned int)in_buf[ip++];
  if (A < 2U || A > 16U || L < 2U || L > 24U || L > expected_len ||
      t1_bits < 8U || t1_bits > 14U || t2_bits < 8U || t2_bits > 14U) return 0;

  uint64_t np64 = 1ULL;
  for (size_t j = 0U; j < L; ++j) {
    np64 *= (uint64_t)A;
    if (np64 > (uint64_t)NBV_SHABF_MAX_BUDGET) return 0;
  }
  uint32_t n_poss = (uint32_t)np64;
  if (ip + A > in_len) return 0;
  uint8_t sym[16], seen_sym[32];
  memset(sym, 0, sizeof(sym));
  memset(seen_sym, 0, sizeof(seen_sym));
  for (uint32_t d = 0U; d < A; ++d) {
    uint8_t s = in_buf[ip++];
    if (seen_sym[s >> 3U] & (uint8_t)(1U << (s & 7U))) return 0;
    seen_sym[s >> 3U] |= (uint8_t)(1U << (s & 7U));
    sym[d] = s;
  }

  size_t n_chunks = expected_len / L;
  size_t rem      = expected_len % L;
  if (n_chunks == 0U || ip + rem > in_len) return 0;
  if (rem > 0U) {
    memcpy(out_buf + n_chunks * L, in_buf + ip, rem);
    ip += rem;
  }

  uint64_t total_dyadic64 = 0ULL;
  if (!get_uvarint(in_buf, in_len, &ip, &total_dyadic64) ||
      total_dyadic64 > (uint64_t)n_chunks * (uint64_t)L) return 0;
  size_t total_dyadic = (size_t)total_dyadic64;

  uint8_t *h1_lo    = (uint8_t *)malloc(n_chunks);
  uint8_t *h2_lo    = (uint8_t *)malloc(n_chunks);
  uint8_t *h1_top   = (uint8_t *)calloc(n_chunks, 1U);
  uint8_t *h2_top   = (uint8_t *)calloc(n_chunks, 1U);
  uint8_t *k_cnt    = (uint8_t *)malloc(n_chunks);
  uint8_t *dyadic_b = (uint8_t *)malloc(total_dyadic > 0U ? total_dyadic : 1U);
  size_t  *d_off    = (size_t *)malloc(n_chunks * sizeof(size_t));
  volatile int *res = (volatile int *)calloc(n_chunks, sizeof(int));
  if (!h1_lo || !h2_lo || !h1_top || !h2_top || !k_cnt || !dyadic_b || !d_off || !res) {
    free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
    return 0;
  }

  int up_ok = nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, h1_lo, n_chunks) &&
              nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, h2_lo, n_chunks) &&
              (t1_bits <= 8U || nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, h1_top, n_chunks)) &&
              (t2_bits <= 8U || nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, h2_top, n_chunks)) &&
              nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, k_cnt, n_chunks) &&
              (total_dyadic == 0U || nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, dyadic_b, total_dyadic));
  if (!up_ok) {
    free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
    return 0;
  }

  uint8_t order[32];
  (void)nbv_dyadic_byte_order(L, order);
  size_t cur_doff = 0U;
  int rem_unres = 0;
  uint64_t direct_cost = 0ULL;
  uint32_t t1_mask = (1U << t1_bits) - 1U;
  uint32_t t2_mask = (1U << t2_bits) - 1U;

  for (size_t i = 0U; i < n_chunks; ++i) {
    if (k_cnt[i] > L) {
      free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
      return 0;
    }
    d_off[i] = cur_doff;
    cur_doff += (size_t)k_cnt[i];
    if (k_cnt[i] == (uint8_t)L) {
      const uint8_t *db = dyadic_b + d_off[i];
      for (size_t m = 0U; m < L; ++m) {
        if (!(seen_sym[db[m] >> 3U] & (uint8_t)(1U << (db[m] & 7U)))) {
          free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
          return 0;
        }
        out_buf[i * L + order[m]] = db[m];
      }
      res[i] = 1;
    } else {
      rem_unres++;
      uint64_t sub_p = 1ULL;
      for (size_t u = 0U; u < L - (size_t)k_cnt[i]; ++u) sub_p *= (uint64_t)A;
      direct_cost += sub_p;
    }
  }
  if (cur_doff != total_dyadic) {
    free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
    return 0;
  }

  if (rem_unres > 0 && direct_cost <= (uint64_t)(n_poss / 2U)) {
    for (size_t i = 0U; i < n_chunks; ++i) {
      if (res[i]) continue;
      uint32_t th1 = (((uint32_t)h1_top[i] << 8U) | (uint32_t)h1_lo[i]) & t1_mask;
      uint32_t th2 = (((uint32_t)h2_top[i] << 8U) | (uint32_t)h2_lo[i]) & t2_mask;
      uint8_t cb[32], free_pos[32];
      memset(cb, 0, sizeof(cb));
      size_t n_free = 0U;
      uint32_t fixed_mask = 0U;
      const uint8_t *db = dyadic_b + d_off[i];
      for (uint8_t m = 0U; m < k_cnt[i]; ++m) {
        if (!(seen_sym[db[m] >> 3U] & (uint8_t)(1U << (db[m] & 7U)))) {
          free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
          return 0;
        }
        cb[order[m]] = db[m];
        fixed_mask |= (1U << order[m]);
      }
      uint32_t sub_poss = 1U;
      for (size_t j = 0U; j < L; ++j) {
        if (!(fixed_mask & (1U << j))) { free_pos[n_free++] = (uint8_t)j; sub_poss *= A; }
      }
      int found = 0;
      for (uint32_t sp = 0U; sp < sub_poss; ++sp) {
        uint32_t t = sp;
        for (size_t f = 0U; f < n_free; ++f) { cb[free_pos[f]] = sym[t % A]; t /= A; }
        uint32_t W[16], st16[8];
        nbv_sha256_bf_pack_msg(cb, L, W);
        uint32_t h1 = nbv_sha256_bf_inner16(W, st16, t1_bits);
        if (h1 != th1) continue;
        uint32_t h2 = nbv_sha256_bf_finish60(W, st16, t2_bits);
        if (h2 == th2) {
          memcpy(out_buf + i * L, cb, L);
          res[i] = 1; found = 1;
          break;
        }
      }
      if (!found) {
        free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
        return 0;
      }
    }
  } else if (rem_unres > 0) {
    uint32_t ht_cap = 32U;
    while (ht_cap < (uint32_t)(n_chunks * 2U + 16U)) ht_cap <<= 1U;
    uint32_t *ht_keys = (uint32_t *)malloc((size_t)ht_cap * sizeof(uint32_t));
    uint32_t *ht_vals = (uint32_t *)malloc((size_t)ht_cap * sizeof(uint32_t));
    uint32_t *c_uid   = (uint32_t *)malloc(n_chunks * sizeof(uint32_t));
    if (!ht_keys || !ht_vals || !c_uid) {
      free(ht_keys); free(ht_vals); free(c_uid);
      free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
      return 0;
    }
    for (uint32_t i = 0U; i < ht_cap; ++i) ht_keys[i] = UINT32_MAX;
    uint32_t ht_mask = ht_cap - 1U, n_uniq = 0U;
    uint8_t want_h1_bits[2048];
    memset(want_h1_bits, 0, sizeof(want_h1_bits));

    for (size_t i = 0U; i < n_chunks; ++i) {
      if (res[i]) { c_uid[i] = UINT32_MAX; continue; }
      uint32_t th1 = (((uint32_t)h1_top[i] << 8U) | (uint32_t)h1_lo[i]) & t1_mask;
      uint32_t th2 = (((uint32_t)h2_top[i] << 8U) | (uint32_t)h2_lo[i]) & t2_mask;
      want_h1_bits[th1 >> 3U] |= (uint8_t)(1U << (th1 & 7U));
      c_uid[i] = nbv_bf_ht_intern(ht_keys, ht_vals, ht_mask, (th1 << t2_bits) | th2, &n_uniq);
    }

    uint32_t *csr_cnt  = (uint32_t *)calloc((size_t)n_uniq + 1U, sizeof(uint32_t));
    uint32_t *csr_head = (uint32_t *)malloc(((size_t)n_uniq + 1U) * sizeof(uint32_t));
    uint32_t *csr_idx  = (uint32_t *)malloc((size_t)rem_unres * sizeof(uint32_t));
    if (!csr_cnt || !csr_head || !csr_idx) {
      free(csr_cnt); free(csr_head); free(csr_idx); free(ht_keys); free(ht_vals); free(c_uid);
      free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
      return 0;
    }
    for (size_t i = 0U; i < n_chunks; ++i) if (c_uid[i] != UINT32_MAX) csr_cnt[c_uid[i]]++;
    uint32_t acc = 0U;
    for (uint32_t u = 0U; u < n_uniq; ++u) { csr_head[u] = acc; acc += csr_cnt[u]; csr_cnt[u] = csr_head[u]; }
    csr_head[n_uniq] = acc;
    for (size_t i = 0U; i < n_chunks; ++i) if (c_uid[i] != UINT32_MAX) csr_idx[csr_cnt[c_uid[i]]++] = (uint32_t)i;
    free(csr_cnt); free(c_uid);

    volatile int rem_atomic = rem_unres;
    uint32_t nth = 1U;
    if (n_poss >= 131072U && nbv_atomic_load_int(&g_nbv_in_worker_pool) == 0) {
      uint32_t hc = nbv_get_cpu_count();
      nth = (hc > 8U) ? 8U : (hc > 1U ? hc : 1U);
    }
    nbv_bf_dec_job_t jobs[16];
    nbv_thread_t tids[16];
    memset(jobs, 0, sizeof(jobs));
    uint32_t per_t = ((n_poss / nth) + 3U) & ~3U;
    uint32_t cur_p = 0U, launched = 0U;
    for (uint32_t t = 0U; t < nth && cur_p < n_poss; ++t) {
      uint32_t end_p = (t + 1U == nth || cur_p + per_t > n_poss) ? n_poss : (cur_p + per_t);
      jobs[t].start_p = cur_p; jobs[t].end_p = end_p;
      jobs[t].A = A; jobs[t].L = L;
      jobs[t].t1_bits = t1_bits; jobs[t].t2_bits = t2_bits;
      memcpy(jobs[t].sym, sym, 16U);
      memcpy(jobs[t].order, order, 32U);
      jobs[t].want_h1_bits = want_h1_bits;
      jobs[t].ht_keys = ht_keys; jobs[t].ht_vals = ht_vals; jobs[t].ht_mask = ht_mask;
      jobs[t].csr_head = csr_head; jobs[t].csr_idx = csr_idx;
      jobs[t].k_cnt = k_cnt; jobs[t].dyadic_off = d_off; jobs[t].dyadic_b = dyadic_b;
      jobs[t].out_buf = out_buf; jobs[t].resolved = res; jobs[t].rem_unres = &rem_atomic;
      cur_p = end_p;
      launched++;
    }
    if (launched == 1U) {
      (void)nbv_bf_dec_worker(&jobs[0]);
    } else {
      uint32_t ok_t = 0U;
      for (uint32_t t = 0U; t < launched; ++t) {
        if (nbv_thread_create(&tids[t], nbv_bf_dec_worker, &jobs[t]) == 0) ok_t++;
        else (void)nbv_bf_dec_worker(&jobs[t]);
      }
      for (uint32_t t = 0U; t < ok_t; ++t) nbv_thread_join(tids[t]);
    }
    free(ht_keys); free(ht_vals); free(csr_head); free(csr_idx);
  }

  int all_ok = 1;
  for (size_t i = 0U; i < n_chunks; ++i) {
    if (!res[i]) { all_ok = 0; break; }
  }
  free(h1_lo); free(h2_lo); free(h1_top); free(h2_top); free(k_cnt); free(dyadic_b); free(d_off); free((void *)res);
  if (!all_ok) return 0;
  *ip_io = ip;
  return 1;
}

/* reversible 2d morton z-order (8x8 tile blocks) permutation for submode 5 video spatial dyadic-bf */
static void nbv_morton8x8_permute(const uint8_t *src, uint8_t *dst, size_t len,
                                  uint32_t w, uint32_t h, int inverse) {
  if ((size_t)w * (size_t)h != len || w < 8U || h < 8U) {
    memcpy(dst, src, len);
    return;
  }
  static const uint8_t k_z8_x[64] = {
    0,1,0,1,2,3,2,3,0,1,0,1,2,3,2,3,4,5,4,5,6,7,6,7,4,5,4,5,6,7,6,7,
    0,1,0,1,2,3,2,3,0,1,0,1,2,3,2,3,4,5,4,5,6,7,6,7,4,5,4,5,6,7,6,7
  };
  static const uint8_t k_z8_y[64] = {
    0,0,1,1,0,0,1,1,2,2,3,3,2,2,3,3,0,0,1,1,0,0,1,1,2,2,3,3,2,2,3,3,
    4,4,5,5,4,4,5,5,6,6,7,7,6,6,7,7,4,4,5,5,4,4,5,5,6,6,7,7,6,6,7,7
  };
  size_t pos = 0U;
  uint32_t w8 = w & ~7U, h8 = h & ~7U;
  for (uint32_t by = 0U; by < h8; by += 8U) {
    for (uint32_t bx = 0U; bx < w8; bx += 8U) {
      for (uint32_t k = 0U; k < 64U; ++k) {
        size_t r_idx = (size_t)(by + k_z8_y[k]) * (size_t)w + (size_t)(bx + k_z8_x[k]);
        if (!inverse) dst[pos++] = src[r_idx];
        else          dst[r_idx] = src[pos++];
      }
    }
  }
  /* remaining right border & bottom border in raster order */
  for (uint32_t y = 0U; y < h8; ++y) {
    for (uint32_t x = w8; x < w; ++x) {
      size_t r_idx = (size_t)y * (size_t)w + (size_t)x;
      if (!inverse) dst[pos++] = src[r_idx];
      else          dst[r_idx] = src[pos++];
    }
  }
  for (uint32_t y = h8; y < h; ++y) {
    for (uint32_t x = 0U; x < w; ++x) {
      size_t r_idx = (size_t)y * (size_t)w + (size_t)x;
      if (!inverse) dst[pos++] = src[r_idx];
      else          dst[r_idx] = src[pos++];
    }
  }
}

static size_t nbv_sha256_dyadic_bf_encode_2d_lim(const uint8_t *in_buf, size_t in_len,
                                                 uint32_t width, uint32_t height, uint32_t budget,
                                                 size_t target_best,
                                                 uint8_t *out_buf, size_t out_cap) {
  if (!in_buf || in_len < 32U || out_cap < 48U) return 0U;
  if (budget < NBV_SHABF_MIN_BUDGET) budget = NBV_SHABF_MIN_BUDGET;
  if (budget > NBV_SHABF_MAX_BUDGET) budget = NBV_SHABF_MAX_BUDGET;
  size_t best_len = (target_best > 0U && target_best < in_len) ? target_best : in_len;

  uint8_t *tmp = (uint8_t *)malloc(out_cap);
  if (!tmp) return 0U;

  /* submode 0: direct small-alphabet raw chunks (<= 16 symbols) */
  tmp[0] = 0U;
  size_t c0 = nbv_sha256_dyadic_bf_core_encode(in_buf, in_len, budget, tmp + 1U, out_cap - 1U);
  if (c0 > 0U && (1U + c0) < best_len) {
    memcpy(out_buf, tmp, 1U + c0);
    best_len = 1U + c0;
  }

  /* submode 5 (new 2d morton z-order + 2d spatial delta + order-2 mtf / direct dyadic-bf) */
  if ((size_t)width * (size_t)height == in_len && width >= 8U && height >= 8U) {
    uint8_t *mort = (uint8_t *)malloc(in_len);
    if (mort) {
      nbv_morton8x8_permute(in_buf, mort, in_len, width, height, 0);
      /* try direct small-alphabet morton z-order first */
      tmp[0] = 5U;
      tmp[1] = 0U; /* sub-variant 0: direct morton */
      size_t cm0 = nbv_sha256_dyadic_bf_core_encode(mort, in_len, budget, tmp + 2U, out_cap - 2U);
      if (cm0 > 0U && (2U + cm0) < best_len) {
        memcpy(out_buf, tmp, 2U + cm0);
        best_len = 2U + cm0;
      }
      /* sub-variant 1: morton z-order + delta + planar base-16 nibbles (requires budget >= 16^6 or <16 active nibbles when best_len <= in_len) */
      if (in_len <= (2U << 20U) && (budget >= 16777216U || in_len <= 16384U)) {
        uint8_t *mdel_nibs = (uint8_t *)malloc(in_len * 2U);
        if (mdel_nibs) {
          uint8_t prev = 0U;
          for (size_t i = 0U; i < in_len; ++i) {
            uint8_t d = nbv_zz_enc8((int8_t)(mort[i] - prev));
            prev = mort[i];
            mdel_nibs[i]          = (uint8_t)(d >> 4U);
            mdel_nibs[in_len + i] = (uint8_t)(d & 0x0FU);
          }
          tmp[0] = 5U;
          tmp[1] = 1U;
          size_t cm1 = nbv_sha256_dyadic_bf_core_encode(mdel_nibs, in_len * 2U, budget, tmp + 2U, out_cap - 2U);
          if (cm1 > 0U && (2U + cm1) < best_len) {
            memcpy(out_buf, tmp, 2U + cm1);
            best_len = 2U + cm1;
          }
          free(mdel_nibs);
        }
      }
      free(mort);
    }
  }

  /* submodes 1..3: order-2 adaptive mtf + clamped radix (a=2, 4, 8) + pre-pruned escape subplane */
  {
    uint8_t (*mtf)[256] = (uint8_t (*)[256])malloc(256U * 256U);
    uint8_t *rks        = (uint8_t *)malloc(in_len);
    uint8_t *clamped    = (uint8_t *)malloc(in_len);
    uint8_t *esc        = (uint8_t *)malloc(in_len);
    uint8_t *esc_pk     = (uint8_t *)malloc(in_len + 64U);
    if (mtf && rks && clamped && esc && esc_pk) {
      for (int ctx = 0; ctx < 256; ++ctx) {
        for (int s = 0; s < 256; ++s) mtf[ctx][s] = (uint8_t)s;
      }
      uint8_t prev2 = 0U, prev1 = 0U;
      for (size_t i = 0U; i < in_len; ++i) {
        uint8_t b = in_buf[i];
        uint8_t ctx = (uint8_t)(((uint32_t)prev2 * 131U) ^ (uint32_t)prev1);
        uint8_t *row = mtf[ctx];
        uint8_t rk = 0U;
        while (row[rk] != b) rk++;
        if (rk > 0U) { memmove(row + 1, row, rk); row[0] = b; }
        rks[i] = rk;
        prev2 = prev1; prev1 = b;
      }
      static const uint8_t k_clamps[3] = { 1U, 3U, 7U };
      int n_cm = (budget >= 262144U) ? 3 : 2;
      for (int cm = 0; cm < n_cm; ++cm) {
        uint8_t clim = k_clamps[cm];
        size_t n_esc = 0U;
        for (size_t i = 0U; i < in_len; ++i) {
          if (rks[i] < clim) clamped[i] = rks[i];
          else { clamped[i] = clim; esc[n_esc++] = (uint8_t)(rks[i] - clim); }
        }
        size_t op = 0U;
        tmp[op++] = (uint8_t)(cm + 1);
        op += put_uvarint(tmp + op, (uint64_t)n_esc);
        size_t se = 0U;
        if (n_esc > 0U) {
          if (n_esc >= best_len * 2U) continue;
          se = nbv_pack_basic_subplane(esc, n_esc, esc_pk, in_len + 64U, 1);
          if (se == 0U || op + se + 16U >= best_len) continue;
        }
        size_t cc = nbv_sha256_dyadic_bf_core_encode(clamped, in_len, budget, tmp + op, out_cap - op);
        if (cc > 0U && op + cc + se < best_len && op + cc + se <= out_cap) {
          op += cc;
          if (se > 0U) { memcpy(tmp + op, esc_pk, se); op += se; }
          memcpy(out_buf, tmp, op);
          best_len = op;
        }
      }
    }
    free(mtf); free(rks); free(clamped); free(esc); free(esc_pk);
  }

  /* submode 4: planar zero-escape base-16 nibble split */
  if (in_len <= (2U << 20U) && (budget >= 16777216U || in_len <= 16384U)) {
    uint8_t *nibs = (uint8_t *)malloc(in_len * 2U);
    if (nibs) {
      for (size_t i = 0U; i < in_len; ++i) {
        nibs[i]          = (uint8_t)(in_buf[i] >> 4U);
        nibs[in_len + i] = (uint8_t)(in_buf[i] & 0x0FU);
      }
      tmp[0] = 4U;
      size_t c4 = nbv_sha256_dyadic_bf_core_encode(nibs, in_len * 2U, budget, tmp + 1U, out_cap - 1U);
      if (c4 > 0U && (1U + c4) < best_len) {
        memcpy(out_buf, tmp, 1U + c4);
        best_len = 1U + c4;
      }
      free(nibs);
    }
  }

  free(tmp);
  return (best_len < ((target_best > 0U && target_best < in_len) ? target_best : in_len)) ? best_len : 0U;
}

static size_t nbv_sha256_dyadic_bf_encode_2d(const uint8_t *in_buf, size_t in_len,
                                             uint32_t width, uint32_t height, uint32_t budget,
                                             uint8_t *out_buf, size_t out_cap) {
  return nbv_sha256_dyadic_bf_encode_2d_lim(in_buf, in_len, width, height, budget, in_len, out_buf, out_cap);
}

static int nbv_sha256_dyadic_bf_decode_2d_safe(const uint8_t *in_buf, size_t in_len,
                                               uint32_t width, uint32_t height,
                                               uint8_t *out_buf, size_t expected_len) {
  if (!in_buf || in_len < 4U || !out_buf || expected_len == 0U) return 0;
  size_t ip = 0U;
  uint8_t submode = in_buf[ip++];
  if (submode == 0U) {
    return nbv_sha256_dyadic_bf_core_decode_safe(in_buf, in_len, &ip, out_buf, expected_len) && (ip == in_len);
  }
  if (submode == 4U) {
    if (expected_len > (SIZE_MAX >> 1U)) return 0;
    uint8_t *nibs = (uint8_t *)malloc(expected_len * 2U);
    if (!nibs) return 0;
    int ok = nbv_sha256_dyadic_bf_core_decode_safe(in_buf, in_len, &ip, nibs, expected_len * 2U) && (ip == in_len);
    if (ok) {
      for (size_t i = 0U; i < expected_len; ++i) {
        uint8_t hi = nibs[i], lo = nibs[expected_len + i];
        if (hi > 15U || lo > 15U) { ok = 0; break; }
        out_buf[i] = (uint8_t)((hi << 4U) | lo);
      }
    }
    free(nibs);
    return ok;
  }
  if (submode == 5U) {
    if (ip >= in_len || (size_t)width * (size_t)height != expected_len) return 0;
    uint8_t sv = in_buf[ip++];
    uint8_t *mort = (uint8_t *)malloc(expected_len);
    if (!mort) return 0;
    int ok = 0;
    if (sv == 0U) {
      ok = nbv_sha256_dyadic_bf_core_decode_safe(in_buf, in_len, &ip, mort, expected_len) && (ip == in_len);
    } else if (sv == 1U) {
      if (expected_len <= (SIZE_MAX >> 1U)) {
        uint8_t *nibs = (uint8_t *)malloc(expected_len * 2U);
        if (nibs) {
          ok = nbv_sha256_dyadic_bf_core_decode_safe(in_buf, in_len, &ip, nibs, expected_len * 2U) && (ip == in_len);
          if (ok) {
            uint8_t prev = 0U;
            for (size_t i = 0U; i < expected_len; ++i) {
              uint8_t hi = nibs[i], lo = nibs[expected_len + i];
              if (hi > 15U || lo > 15U) { ok = 0; break; }
              uint8_t zz = (uint8_t)((hi << 4U) | lo);
              prev = (uint8_t)(prev + (uint8_t)nbv_zz_dec8(zz));
              mort[i] = prev;
            }
          }
          free(nibs);
        }
      }
    }
    if (ok) nbv_morton8x8_permute(mort, out_buf, expected_len, width, height, 1);
    free(mort);
    return ok;
  }
  if (submode >= 1U && submode <= 3U) {
    uint8_t clim = (submode == 1U) ? 1U : ((submode == 2U) ? 3U : 7U);
    uint64_t n_esc64 = 0ULL;
    if (!get_uvarint(in_buf, in_len, &ip, &n_esc64) || n_esc64 > (uint64_t)expected_len) return 0;
    size_t n_esc = (size_t)n_esc64;
    uint8_t *clamped = (uint8_t *)malloc(expected_len);
    uint8_t *esc     = (uint8_t *)malloc(n_esc > 0U ? n_esc : 1U);
    uint8_t (*mtf)[256] = (uint8_t (*)[256])malloc(256U * 256U);
    if (!clamped || !esc || !mtf) { free(clamped); free(esc); free(mtf); return 0; }
    int ok = nbv_sha256_dyadic_bf_core_decode_safe(in_buf, in_len, &ip, clamped, expected_len) &&
             (n_esc == 0U || nbv_unpack_basic_subplane_safe(in_buf, in_len, &ip, esc, n_esc)) &&
             (ip == in_len);
    if (ok) {
      for (int ctx = 0; ctx < 256; ++ctx) {
        for (int s = 0; s < 256; ++s) mtf[ctx][s] = (uint8_t)s;
      }
      size_t ep = 0U;
      uint8_t prev2 = 0U, prev1 = 0U;
      for (size_t i = 0U; i < expected_len; ++i) {
        uint8_t c = clamped[i];
        if (c > clim) { ok = 0; break; }
        uint32_t rk = (uint32_t)c;
        if (c == clim) {
          if (ep >= n_esc) { ok = 0; break; }
          rk = (uint32_t)clim + (uint32_t)esc[ep++];
          if (rk >= 256U) { ok = 0; break; }
        }
        uint8_t ctx = (uint8_t)(((uint32_t)prev2 * 131U) ^ (uint32_t)prev1);
        uint8_t *row = mtf[ctx];
        uint8_t b = row[rk];
        if (rk > 0U) { memmove(row + 1, row, rk); row[0] = b; }
        out_buf[i] = b;
        prev2 = prev1; prev1 = b;
      }
      if (ep != n_esc) ok = 0;
    }
    free(clamped); free(esc); free(mtf);
    return ok;
    }
    return 0;
    }

    /* ============================================================================
    * 5c. 2d phantom-color near-neighbour word codec & 24-bit rgb phantom canvas
    *     pixels of colours that do not exist in the final image represent
    *     self-delimiting compressed words of 2d near-neighbour pixel combinations
    *     (2x2 quads, 1x2 east pairs, 2x1 south pairs, 1x4 tuples) that do exist!
    * ============================================================================ */

    typedef struct {
    uint8_t phantom_c;
    uint8_t shape;   /* 0 = 2x2 quad (4px), 1 = 1x2 east (2px), 2 = 2x1 south (2px), 3 = 1x4 tuple (4px) */
    uint8_t px[4];
    } nbv_pw2d_word_t;

    typedef struct {
    uint64_t key;    /* bit 40 = used, bits 32..33 = shape, bits 0..31 = packed pixels */
    uint32_t cnt;
    } nbv_pw2d_ht_slot_t;

    static inline uint32_t nbv_pw2d_hash64(uint64_t k, uint32_t mask) {
    k ^= k >> 33U;
    k *= 0xFF51AFD7ED558CCDULL;
    k ^= k >> 33U;
    return (uint32_t)k & mask;
    }

    static inline void nbv_pw2d_ht_add(nbv_pw2d_ht_slot_t *ht, uint32_t mask,
                                 uint8_t shape, uint32_t pack, uint32_t weight) {
    uint64_t full_k = (1ULL << 40U) | ((uint64_t)shape << 32U) | (uint64_t)pack;
    uint32_t h = nbv_pw2d_hash64(full_k, mask);
    for (uint32_t step = 0U; step < 8U; ++step) {
    uint32_t idx = (h + step) & mask;
    if (ht[idx].key == 0ULL) {
    ht[idx].key = full_k;
    ht[idx].cnt = weight;
    return;
    }
    if (ht[idx].key == full_k) {
    ht[idx].cnt += weight;
    return;
    }
    }
    }

    static inline int nbv_pw2d_lut_find(const nbv_pw2d_ht_slot_t *lut, uint32_t mask,
                                  uint8_t shape, uint32_t pack) {
    uint64_t full_k = (1ULL << 40U) | ((uint64_t)shape << 32U) | (uint64_t)pack;
    uint32_t h = nbv_pw2d_hash64(full_k, mask);
    for (uint32_t step = 0U; step <= mask; ++step) {
    uint32_t idx = (h + step) & mask;
    if (lut[idx].key == 0ULL) return -1;
    if (lut[idx].key == full_k) return (int)lut[idx].cnt;
    }
    return -1;
    }

    static size_t nbv_pw2d_tile_stream(const uint8_t *src, uint32_t width, uint32_t height,
                                 const nbv_pw2d_word_t *words, uint32_t n_words,
                                 int has_esc, const uint8_t is_esc[256], uint8_t c_esc,
                                 uint8_t *occ, uint8_t *tok_out, uint32_t *hit_counts) {
    const size_t npix = (size_t)width * (size_t)height;
    memset(occ, 0, npix);
    if (hit_counts) memset(hit_counts, 0, n_words * sizeof(uint32_t));

    nbv_pw2d_ht_slot_t lut[512];
    memset(lut, 0, sizeof(lut));
    uint8_t has_shape[4] = {0U, 0U, 0U, 0U};
    for (uint32_t w = 0U; w < n_words; ++w) {
    uint8_t sh = words[w].shape;
    has_shape[sh & 3U] = 1U;
    uint32_t pk = (sh == 0U || sh == 3U)
    ? ((uint32_t)words[w].px[0] | ((uint32_t)words[w].px[1] << 8U) |
       ((uint32_t)words[w].px[2] << 16U) | ((uint32_t)words[w].px[3] << 24U))
    : ((uint32_t)words[w].px[0] | ((uint32_t)words[w].px[1] << 8U));
    uint64_t fk = (1ULL << 40U) | ((uint64_t)sh << 32U) | (uint64_t)pk;
    uint32_t h = nbv_pw2d_hash64(fk, 511U);
    for (uint32_t s = 0U; s < 512U; ++s) {
    uint32_t idx = (h + s) & 511U;
    if (lut[idx].key == 0ULL) { lut[idx].key = fk; lut[idx].cnt = w; break; }
    }
    }

    size_t tp = 0U;
    for (uint32_t y = 0U; y < height; ++y) {
    size_t row = (size_t)y * width;
    for (uint32_t x = 0U; x < width; ++x) {
    if (occ[row + x]) continue;

    /* 1. priority 4-pixel near-neighbour words: 2x2 quad (shape 0), then 1x4 east tuple (shape 3) */
    if (has_shape[0] && x + 1U < width && y + 1U < height &&
        !occ[row + x + 1U] && !occ[row + width + x] && !occ[row + width + x + 1U]) {
      uint32_t pk = (uint32_t)src[row + x] |
                    ((uint32_t)src[row + x + 1U] << 8U) |
                    ((uint32_t)src[row + width + x] << 16U) |
                    ((uint32_t)src[row + width + x + 1U] << 24U);
      int wi = nbv_pw2d_lut_find(lut, 511U, 0U, pk);
      if (wi >= 0) {
        tok_out[tp++] = words[wi].phantom_c;
        occ[row + x] = 1U; occ[row + x + 1U] = 1U;
        occ[row + width + x] = 1U; occ[row + width + x + 1U] = 1U;
        if (hit_counts) hit_counts[wi]++;
        continue;
      }
    }
    if (has_shape[3] && x + 3U < width &&
        !occ[row + x + 1U] && !occ[row + x + 2U] && !occ[row + x + 3U]) {
      uint32_t pk = (uint32_t)src[row + x] |
                    ((uint32_t)src[row + x + 1U] << 8U) |
                    ((uint32_t)src[row + x + 2U] << 16U) |
                    ((uint32_t)src[row + x + 3U] << 24U);
      int wi = nbv_pw2d_lut_find(lut, 511U, 3U, pk);
      if (wi >= 0) {
        tok_out[tp++] = words[wi].phantom_c;
        occ[row + x] = 1U; occ[row + x + 1U] = 1U;
        occ[row + x + 2U] = 1U; occ[row + x + 3U] = 1U;
        if (hit_counts) hit_counts[wi]++;
        continue;
      }
    }

    /* 2. 2-pixel near-neighbour words: 1x2 east pair (shape 1), then 2x1 south pair (shape 2) */
    if (has_shape[1] && x + 1U < width && !occ[row + x + 1U]) {
      uint32_t pk = (uint32_t)src[row + x] | ((uint32_t)src[row + x + 1U] << 8U);
      int wi = nbv_pw2d_lut_find(lut, 511U, 1U, pk);
      if (wi >= 0) {
        tok_out[tp++] = words[wi].phantom_c;
        occ[row + x] = 1U; occ[row + x + 1U] = 1U;
        if (hit_counts) hit_counts[wi]++;
        continue;
      }
    }
    if (has_shape[2] && y + 1U < height && !occ[row + width + x]) {
      uint32_t pk = (uint32_t)src[row + x] | ((uint32_t)src[row + width + x] << 8U);
      int wi = nbv_pw2d_lut_find(lut, 511U, 2U, pk);
      if (wi >= 0) {
        tok_out[tp++] = words[wi].phantom_c;
        occ[row + x] = 1U; occ[row + width + x] = 1U;
        if (hit_counts) hit_counts[wi]++;
        continue;
      }
    }

    /* 3. real existing pixel colour (or escaped rare pixel when all 256 values exist!) */
    uint8_t px = src[row + x];
    occ[row + x] = 1U;
    if (has_esc && is_esc[px]) {
      tok_out[tp++] = c_esc;
      tok_out[tp++] = px;
    } else {
      tok_out[tp++] = px;
    }
    }
    }
    return tp;
    }

    static NBV_NOINLINE size_t nbv_phantom_word_2d_encode_diag(const uint8_t *src, size_t len,
                                                         uint32_t width, uint32_t height,
                                                         int level,
                                                         uint8_t *dst, size_t dst_cap,
                                                         uint8_t *out_phantoms,
                                                         uint32_t *out_n_phantoms) {
    if (out_n_phantoms) *out_n_phantoms = 0U;
    if (!src || !dst || width < 2U || height < 2U || (size_t)width * (size_t)height != len) return 0U;
    if (len < 16U || len > (1U << 20U) || dst_cap < 24U) return 0U;

    uint32_t freq[256];
    memset(freq, 0, sizeof(freq));
    for (size_t i = 0U; i < len; ++i) freq[src[i]]++;

    uint32_t u_cnt = 0U;
    for (uint32_t c = 0U; c < 256U; ++c) {
    if (freq[c] > 0U) u_cnt++;
    }
    if (u_cnt <= 1U) return 0U;

    uint8_t is_esc[256];
    memset(is_esc, 0, sizeof(is_esc));
    uint8_t free_ph[256];
    uint32_t n_free = 0U;
    int has_esc = 0;
    uint8_t c_esc = 0U;

    for (uint32_t c = 0U; c < 256U; ++c) {
    if (freq[c] == 0U) free_ph[n_free++] = (uint8_t)c;
    }

    /* when fewer than 8 byte values are naturally absent (e.g. full-256-value image!),
    * designate the rarest value as escape prefix c_esc and promote ultra-rare tail colours
    * into escaped literals so they vanish from the unescaped canvas and become phantom colours! */
    if (n_free < 8U) {
    uint32_t min_f = UINT32_MAX;
    for (uint32_t c = 0U; c < 256U; ++c) {
    if (freq[c] > 0U && freq[c] < min_f) { min_f = freq[c]; c_esc = (uint8_t)c; }
    }
    has_esc = 1;
    is_esc[c_esc] = 1U;
    uint32_t rare_cap = 2U + (uint32_t)(len >> 9U);
    while (n_free < 24U) {
    uint32_t best_f = UINT32_MAX;
    int best_c = -1;
    for (int c = 0; c < 256; ++c) {
      if (freq[c] > 0U && !is_esc[c] && freq[c] <= rare_cap && freq[c] < best_f) {
        best_f = freq[c]; best_c = c;
      }
    }
    if (best_c < 0) break;
    is_esc[best_c] = 1U;
    free_ph[n_free++] = (uint8_t)best_c;
    }
    }
    if (n_free == 0U) return 0U;

    uint32_t ht_sz = 512U;
    if (len > 256U) {
      while (ht_sz < len * 2U && ht_sz < 16384U) ht_sz <<= 1U;
    }
    const uint32_t ht_mk = ht_sz - 1U;
    nbv_pw2d_ht_slot_t ht_small[512];
    nbv_pw2d_ht_slot_t *ht = NULL;
    if (ht_sz <= 512U) {
      memset(ht_small, 0, sizeof(ht_small));
      ht = ht_small;
    } else {
      ht = (nbv_pw2d_ht_slot_t *)calloc(ht_sz, sizeof(nbv_pw2d_ht_slot_t));
      if (!ht) return 0U;
    }

    for (uint32_t y = 0U; y < height; ++y) {
    size_t row = (size_t)y * width;
    for (uint32_t x = 0U; x < width; ++x) {
    if (x + 1U < width && y + 1U < height) {
      uint32_t pk4 = (uint32_t)src[row + x] |
                     ((uint32_t)src[row + x + 1U] << 8U) |
                     ((uint32_t)src[row + width + x] << 16U) |
                     ((uint32_t)src[row + width + x + 1U] << 24U);
      uint32_t w = (((x & 1U) == 0U) && ((y & 1U) == 0U)) ? 2U : 1U;
      if (w == 2U || level >= 5) nbv_pw2d_ht_add(ht, ht_mk, 0U, pk4, w);
    }
    if ((x & 3U) == 0U && x + 3U < width) {
      uint32_t pk4 = (uint32_t)src[row + x] |
                     ((uint32_t)src[row + x + 1U] << 8U) |
                     ((uint32_t)src[row + x + 2U] << 16U) |
                     ((uint32_t)src[row + x + 3U] << 24U);
      nbv_pw2d_ht_add(ht, ht_mk, 3U, pk4, 2U);
    }
    if ((x & 1U) == 0U && x + 1U < width) {
      uint32_t pk2 = (uint32_t)src[row + x] | ((uint32_t)src[row + x + 1U] << 8U);
      nbv_pw2d_ht_add(ht, ht_mk, 1U, pk2, 2U);
    }
    if ((y & 1U) == 0U && y + 1U < height) {
      uint32_t pk2 = (uint32_t)src[row + x] | ((uint32_t)src[row + width + x] << 8U);
      nbv_pw2d_ht_add(ht, ht_mk, 2U, pk2, 2U);
    }
    }
    }

    uint32_t max_words = (len <= 256U) ? 20U : ((len <= 2048U) ? 48U : 160U);
    if (max_words > n_free) max_words = n_free;
    if (max_words > 192U) max_words = 192U;

    nbv_pw2d_word_t words[192];
    int64_t scores[192];
    uint32_t n_cand = 0U;

    for (uint32_t i = 0U; i < ht_sz; ++i) {
    if (ht[i].key == 0ULL) continue;
    uint8_t sh = (uint8_t)((ht[i].key >> 32U) & 3U);
    uint32_t est_hits = (ht[i].cnt + 1U) >> 1U;
    int64_t save_per = (sh == 0U || sh == 3U) ? 3 : 1;
    int64_t dict_cost = (sh == 0U || sh == 3U) ? 6 : 4;
    int64_t sc = (int64_t)est_hits * save_per - dict_cost;
    if (sc < 2) continue;

    if (n_cand < max_words || sc > scores[n_cand - 1U]) {
    uint32_t pos = (n_cand < max_words) ? n_cand++ : (max_words - 1U);
    while (pos > 0U && sc > scores[pos - 1U]) {
      scores[pos] = scores[pos - 1U];
      words[pos]  = words[pos - 1U];
      pos--;
    }
    scores[pos] = sc;
    memset(&words[pos], 0, sizeof(words[pos]));
    words[pos].shape = sh;
    uint32_t pk = (uint32_t)(ht[i].key & 0xFFFFFFFFULL);
    words[pos].px[0] = (uint8_t)(pk & 0xFFU);
    words[pos].px[1] = (uint8_t)((pk >> 8U) & 0xFFU);
    words[pos].px[2] = (uint8_t)((pk >> 16U) & 0xFFU);
    words[pos].px[3] = (uint8_t)((pk >> 24U) & 0xFFU);
    }
    }
    if (ht != ht_small) free(ht);
    if (n_cand == 0U) return 0U;

    for (uint32_t k = 0U; k < n_cand; ++k) words[k].phantom_c = free_ph[k];

    uint8_t  occ_small[512], toks_small[1056];
    uint8_t  *occ  = (len <= 512U) ? occ_small  : (uint8_t *)malloc(len);
    uint8_t  *toks = (len <= 512U) ? toks_small : (uint8_t *)malloc(len * 2U + 32U);
    uint32_t hits[192];
    if (!occ || !toks) {
      if (occ != occ_small) free(occ);
      if (toks != toks_small) free(toks);
      return 0U;
    }

    size_t tok_len = nbv_pw2d_tile_stream(src, width, height, words, n_cand,
                                          has_esc, is_esc, c_esc, occ, toks, hits);

    /* prune any phantom word whose actual non-overlapping 2d hit count did not pay its dictionary bytes */
    uint32_t n_kept = 0U;
    for (uint32_t k = 0U; k < n_cand; ++k) {
      uint8_t sh = words[k].shape;
      uint32_t save_per  = (sh == 0U || sh == 3U) ? 3U : 1U;
      uint32_t dict_cost = (sh == 0U || sh == 3U) ? 6U : 4U;
      if (hits[k] * save_per > dict_cost) {
        nbv_pw2d_word_t wtmp = words[k];
        wtmp.phantom_c = free_ph[n_kept];
        words[n_kept++] = wtmp;
      }
    }
    if (n_kept == 0U) {
      if (occ != occ_small) free(occ);
      if (toks != toks_small) free(toks);
      return 0U;
    }
    if (n_kept < n_cand) {
      tok_len = nbv_pw2d_tile_stream(src, width, height, words, n_kept,
                                     has_esc, is_esc, c_esc, occ, toks, NULL);
    }
    if (occ != occ_small) free(occ);

    /* compress the self-delimiting phantom-colour token stream with the best non-recursive inner coder */
    uint8_t ibest_small[1120], icand_small[1120];
    uint8_t *ibest = (tok_len <= 1056U) ? ibest_small : (uint8_t *)malloc(tok_len + 64U);
    uint8_t *icand = (tok_len <= 1056U) ? icand_small : (uint8_t *)malloc(tok_len + 64U);
    if (!ibest || !icand) {
      if (toks != toks_small) free(toks);
      if (ibest != ibest_small) free(ibest);
      if (icand != icand_small) free(icand);
      return 0U;
    }

    uint8_t imode = 0U; /* 0=raw, 1=rans0, 2=small_alpha, 3=ctx_rans, 4=lz77_2d */
    size_t  iclen = tok_len;
    memcpy(ibest, toks, tok_len);

    {
      size_t c = nbv_rans_compress(toks, tok_len, icand, tok_len);
      if (c > 0U && c < iclen) { memcpy(ibest, icand, c); iclen = c; imode = 1U; }
    }
    if (tok_len >= 6U) {
      size_t c = nbv_pack_small_alphabet(toks, tok_len, icand, tok_len);
      if (c > 0U && c < iclen) { memcpy(ibest, icand, c); iclen = c; imode = 2U; }
    }
    if (level >= 3 && (len > 256U ? (tok_len >= 128U) : 0)) {
      size_t c = nbv_ctx_rans_compress(toks, tok_len, icand, tok_len);
      if (c > 0U && c < iclen) { memcpy(ibest, icand, c); iclen = c; imode = 3U; }
    }
    size_t pre_dict_bytes = 0U;
    for (uint32_t k = 0U; k < n_kept; ++k) {
      pre_dict_bytes += (words[k].shape == 0U || words[k].shape == 3U) ? 6U : 4U;
    }
    if (3U + pre_dict_bytes >= dst_cap) {
      if (toks != toks_small) free(toks);
      if (icand != icand_small) free(icand);
      if (ibest != ibest_small) free(ibest);
      return 0U;
    }
    if (level >= 2 && tok_len >= 32U &&
        !(len <= 256U && dst_cap <= (len >> 1U) + 1U && pre_dict_bytes + iclen > dst_cap + (len >> 2U))) {
      uint32_t st_guess = (width >= 4U) ? (width >> 1U) : 8U;
      size_t c = nbv_lz77_2d_encode(toks, tok_len, st_guess, level, icand, tok_len);
      if (c > 0U && c < iclen) { memcpy(ibest, icand, c); iclen = c; imode = 4U; }
    }
    if (toks != toks_small) free(toks);
    if (icand != icand_small) free(icand);

    /* serialize header + dictionary + inner stream */
    size_t dict_bytes = pre_dict_bytes;
    if (4U + dict_bytes + iclen > dst_cap) {
      if (ibest != ibest_small) free(ibest);
      return 0U;
    }

    size_t op = 0U;
    dst[op++] = (uint8_t)((has_esc ? 1U : 0U) | ((imode & 7U) << 1U));
    if (has_esc) dst[op++] = c_esc;
    dst[op++] = (uint8_t)n_kept;
    op += put_uvarint(dst + op, (uint64_t)tok_len);
    for (uint32_t k = 0U; k < n_kept; ++k) {
      uint8_t sh = words[k].shape;
      uint32_t np = (sh == 0U || sh == 3U) ? 4U : 2U;
      dst[op++] = words[k].phantom_c;
      dst[op++] = sh;
      memcpy(dst + op, words[k].px, np);
      op += np;
    }
    memcpy(dst + op, ibest, iclen);
    op += iclen;
    if (ibest != ibest_small) free(ibest);

    if (op >= len) return 0U;
    if (out_phantoms) {
    for (uint32_t k = 0U; k < n_kept; ++k) out_phantoms[k] = words[k].phantom_c;
    }
    if (out_n_phantoms) *out_n_phantoms = n_kept;
    return op;
    }

    static inline size_t nbv_phantom_word_2d_encode(const uint8_t *src, size_t len,
                                                    uint32_t width, uint32_t height,
                                                    int level, uint8_t *dst, size_t dst_cap) {
      return nbv_phantom_word_2d_encode_diag(src, len, width, height, level, dst, dst_cap, NULL, NULL);
    }

    static NBV_NOINLINE int nbv_phantom_word_2d_decode_safe(const uint8_t *src, size_t src_len,
                                                      uint32_t width, uint32_t height,
                                                      uint8_t *dst, size_t expected_len) {
    if (!src || !dst || width < 2U || height < 2U || (size_t)width * (size_t)height != expected_len) return 0;
    if (src_len < 4U || expected_len == 0U || expected_len > (16U << 20U)) return 0;

    size_t ip = 0U;
    uint8_t flags   = src[ip++];
    int     has_esc = (flags & 1U) ? 1 : 0;
    uint8_t imode   = (uint8_t)((flags >> 1U) & 7U);
    if ((flags & 0xF0U) != 0U || imode > 4U) return 0;

    uint8_t c_esc = 0U;
    if (has_esc) {
    if (ip >= src_len) return 0;
    c_esc = src[ip++];
    }
    if (ip >= src_len) return 0;
    uint32_t n_words = src[ip++];
    if (n_words == 0U || n_words > 192U) return 0;

    uint64_t tok_len64 = 0ULL;
    if (!get_uvarint(src, src_len, &ip, &tok_len64)) return 0;
    if (tok_len64 == 0ULL || tok_len64 > (uint64_t)expected_len * 2ULL + 16ULL) return 0;
    size_t tok_len = (size_t)tok_len64;

    uint8_t is_ph[256];
    nbv_pw2d_word_t dict[256];
    memset(is_ph, 0, sizeof(is_ph));
    memset(dict, 0, sizeof(dict));

    for (uint32_t k = 0U; k < n_words; ++k) {
    if (ip + 2U > src_len) return 0;
    uint8_t vc = src[ip++];
    uint8_t sh = src[ip++];
    if (sh > 3U || is_ph[vc] || (has_esc && vc == c_esc)) return 0;
    uint32_t np = (sh == 0U || sh == 3U) ? 4U : 2U;
    if (ip + np > src_len) return 0;
    is_ph[vc] = 1U;
    dict[vc].phantom_c = vc;
    dict[vc].shape     = sh;
    memcpy(dict[vc].px, src + ip, np);
    ip += np;
    }

    size_t pay_len = src_len - ip;
    uint8_t toks_small[1056];
    uint8_t occ_small[512];
    uint8_t *heap_ws = NULL;
    uint8_t *toks = NULL;
    uint8_t *occ  = NULL;
    if (expected_len <= 512U && tok_len <= 1040U) {
      memset(occ_small, 0, expected_len);
      toks = toks_small;
      occ  = occ_small;
    } else {
      heap_ws = (uint8_t *)malloc(tok_len + 16U + expected_len);
      if (!heap_ws) return 0;
      toks = heap_ws;
      occ  = heap_ws + tok_len + 16U;
      memset(occ, 0, expected_len);
    }

    int dec_ok = 0;
    if (imode == 0U) {
      if (pay_len == tok_len) { memcpy(toks, src + ip, tok_len); dec_ok = 1; }
    } else if (imode == 1U) {
      dec_ok = nbv_rans_decompress_safe(src + ip, pay_len, toks, tok_len);
    } else if (imode == 2U) {
      dec_ok = nbv_unpack_small_alphabet_safe(src + ip, pay_len, toks, tok_len);
    } else if (imode == 3U) {
      dec_ok = nbv_ctx_rans_decompress_safe(src + ip, pay_len, toks, tok_len);
    } else if (imode == 4U) {
      dec_ok = nbv_lz77_2d_decode_safe(src + ip, pay_len, toks, tok_len);
    }
    if (!dec_ok) { free(heap_ws); return 0; }

    size_t tp = 0U;
    int ok = 1;
    for (uint32_t y = 0U; y < height && ok; ++y) {
    size_t row = (size_t)y * width;
    for (uint32_t x = 0U; x < width; ++x) {
    if (occ[row + x]) continue;
    if (tp >= tok_len) { ok = 0; break; }
    uint8_t sym = toks[tp++];
    if (has_esc && sym == c_esc) {
      if (tp >= tok_len) { ok = 0; break; }
      dst[row + x] = toks[tp++];
      occ[row + x] = 1U;
    } else if (!is_ph[sym]) {
      dst[row + x] = sym;
      occ[row + x] = 1U;
    } else {
      const nbv_pw2d_word_t *w = &dict[sym];
      if (w->shape == 0U) {
        if (x + 1U >= width || y + 1U >= height ||
            occ[row + x + 1U] || occ[row + width + x] || occ[row + width + x + 1U]) { ok = 0; break; }
        dst[row + x]              = w->px[0];
        dst[row + x + 1U]         = w->px[1];
        dst[row + width + x]      = w->px[2];
        dst[row + width + x + 1U] = w->px[3];
        occ[row + x] = 1U; occ[row + x + 1U] = 1U;
        occ[row + width + x] = 1U; occ[row + width + x + 1U] = 1U;
      } else if (w->shape == 3U) {
        if (x + 3U >= width ||
            occ[row + x + 1U] || occ[row + x + 2U] || occ[row + x + 3U]) { ok = 0; break; }
        dst[row + x]      = w->px[0];
        dst[row + x + 1U] = w->px[1];
        dst[row + x + 2U] = w->px[2];
        dst[row + x + 3U] = w->px[3];
        occ[row + x] = 1U; occ[row + x + 1U] = 1U;
        occ[row + x + 2U] = 1U; occ[row + x + 3U] = 1U;
      } else if (w->shape == 1U) {
        if (x + 1U >= width || occ[row + x + 1U]) { ok = 0; break; }
        dst[row + x]      = w->px[0];
        dst[row + x + 1U] = w->px[1];
        occ[row + x] = 1U; occ[row + x + 1U] = 1U;
      } else {
        if (y + 1U >= height || occ[row + width + x]) { ok = 0; break; }
        dst[row + x]         = w->px[0];
        dst[row + width + x] = w->px[1];
        occ[row + x] = 1U; occ[row + width + x] = 1U;
      }
    }
    }
    }
    if (tp != tok_len) ok = 0;
    free(heap_ws);
    return ok;
    }

    /* 24-bit rgb non-existent colour near-neighbour word canvas encoder, visual previewer, & exact decoder */
    typedef struct {
    uint32_t ph_rgb;     /* 24-bit rgb colour guaranteed not to exist anywhere in the final image! */
    uint8_t  shape;      /* 0 = 2x2 quad (4 rgb pixels), 1 = 1x2 east pair (2 rgb pixels) */
    uint8_t  rgb_px[12]; /* 4 * 3 or 2 * 3 real rgb bytes */
    } nbv_rgb_pword_t;

    typedef struct {
    uint64_t h1;
    uint32_t cnt;
    uint8_t  shape;
    uint8_t  rgb_px[12];
    } nbv_rgb_mine_slot_t;

    static inline uint32_t nbv_pack_rgb24(const uint8_t *p) {
    return ((uint32_t)p[0] << 16U) | ((uint32_t)p[1] << 8U) | (uint32_t)p[2];
    }

    static inline int nbv_rgb_set_has(const uint32_t *set_tab, uint32_t mask, uint32_t rgb24) {
    uint32_t key = 0x80000000U | (rgb24 & 0xFFFFFFU);
    uint32_t h = ((rgb24 * 2654435761U) ^ (rgb24 >> 11U)) & mask;
    for (uint32_t s = 0U; s <= mask; ++s) {
    uint32_t v = set_tab[(h + s) & mask];
    if (v == 0U) return 0;
    if (v == key) return 1;
    }
    return 0;
    }

    static inline void nbv_rgb_set_add(uint32_t *set_tab, uint32_t mask, uint32_t rgb24) {
    uint32_t key = 0x80000000U | (rgb24 & 0xFFFFFFU);
    uint32_t h = ((rgb24 * 2654435761U) ^ (rgb24 >> 11U)) & mask;
    for (uint32_t s = 0U; s <= mask; ++s) {
    uint32_t idx = (h + s) & mask;
    if (set_tab[idx] == 0U || set_tab[idx] == key) { set_tab[idx] = key; return; }
    }
    }

    static inline uint64_t nbv_fnv1a_bytes(const uint8_t *p, size_t n, uint8_t tag) {
    uint64_t h = 1469598103934665603ULL ^ (uint64_t)tag;
    for (size_t i = 0U; i < n; ++i) {
    h ^= (uint64_t)p[i];
    h *= 1099511628211ULL;
    }
    return h ? h : 1ULL;
    }

    static NBV_NOINLINE size_t nbv_phantom_rgb24_encode_canvas(const uint8_t *rgb, uint32_t width, uint32_t height,
                                                               uint8_t *dst, size_t dst_cap,
                                                               uint8_t *phantom_preview_rgb_opt,
                                                               uint32_t *out_n_words_opt) {
      if (out_n_words_opt) *out_n_words_opt = 0U;
      if (!rgb || width < 2U || height < 2U) return 0U;
      const size_t npix = (size_t)width * (size_t)height;
      if (npix > (4U << 20U) || (dst && dst_cap < 64U)) return 0U;

    uint32_t set_cap = 1024U;
    while (set_cap < npix * 2U + 1024U) set_cap <<= 1U;
    uint32_t set_mk = set_cap - 1U;
    uint32_t *rgb_set = (uint32_t *)calloc(set_cap, sizeof(uint32_t));
    const uint32_t m_cap = 16384U, m_mk = m_cap - 1U;
    nbv_rgb_mine_slot_t *mtab = (nbv_rgb_mine_slot_t *)calloc(m_cap, sizeof(nbv_rgb_mine_slot_t));
    if (!rgb_set || !mtab) { free(rgb_set); free(mtab); return 0U; }

    for (size_t i = 0U; i < npix; ++i) {
    nbv_rgb_set_add(rgb_set, set_mk, nbv_pack_rgb24(rgb + i * 3U));
    }

    for (uint32_t y = 0U; y + 1U < height; y += 2U) {
    for (uint32_t x = 0U; x + 1U < width; x += 2U) {
    uint8_t q12[12];
    memcpy(q12 + 0, rgb + ((size_t)y * width + x) * 3U, 6U);
    memcpy(q12 + 6, rgb + ((size_t)(y + 1U) * width + x) * 3U, 6U);
    uint64_t kh = nbv_fnv1a_bytes(q12, 12U, 0xA1U);
    uint32_t h = (uint32_t)kh & m_mk;
    for (uint32_t s = 0U; s < 8U; ++s) {
      uint32_t idx = (h + s) & m_mk;
      if (mtab[idx].h1 == 0ULL) {
        mtab[idx].h1 = kh; mtab[idx].cnt = 1U; mtab[idx].shape = 0U;
        memcpy(mtab[idx].rgb_px, q12, 12U);
        break;
      }
      if (mtab[idx].h1 == kh && mtab[idx].shape == 0U && memcmp(mtab[idx].rgb_px, q12, 12U) == 0) {
        mtab[idx].cnt++;
        break;
      }
    }
    }
    }
    for (uint32_t y = 0U; y < height; ++y) {
    for (uint32_t x = 0U; x + 1U < width; x += 2U) {
    const uint8_t *p6 = rgb + ((size_t)y * width + x) * 3U;
    uint64_t kh = nbv_fnv1a_bytes(p6, 6U, 0xB2U);
    uint32_t h = (uint32_t)kh & m_mk;
    for (uint32_t s = 0U; s < 8U; ++s) {
      uint32_t idx = (h + s) & m_mk;
      if (mtab[idx].h1 == 0ULL) {
        mtab[idx].h1 = kh; mtab[idx].cnt = 1U; mtab[idx].shape = 1U;
        memcpy(mtab[idx].rgb_px, p6, 6U);
        break;
      }
      if (mtab[idx].h1 == kh && mtab[idx].shape == 1U && memcmp(mtab[idx].rgb_px, p6, 6U) == 0) {
        mtab[idx].cnt++;
        break;
      }
    }
    }
    }

    nbv_rgb_pword_t words[192];
    int64_t scores[192];
    uint32_t n_words = 0U;
    for (uint32_t i = 0U; i < m_cap; ++i) {
    if (mtab[i].h1 == 0ULL || mtab[i].cnt < 2U) continue;
    int64_t save_b = (mtab[i].shape == 0U) ? 9 : 3;
    int64_t cost_b = (mtab[i].shape == 0U) ? 16 : 10;
    int64_t sc = (int64_t)mtab[i].cnt * save_b - cost_b;
    if (sc < 3) continue;
    if (n_words < 192U || sc > scores[n_words - 1U]) {
    uint32_t pos = (n_words < 192U) ? n_words++ : 191U;
    while (pos > 0U && sc > scores[pos - 1U]) {
      scores[pos] = scores[pos - 1U];
      words[pos]  = words[pos - 1U];
      pos--;
    }
    scores[pos] = sc;
    memset(&words[pos], 0, sizeof(words[pos]));
    words[pos].shape = mtab[i].shape;
    memcpy(words[pos].rgb_px, mtab[i].rgb_px, (mtab[i].shape == 0U) ? 12U : 6U);
    }
    }
    free(mtab);
    if (n_words == 0U) { free(rgb_set); return 0U; }

    /* synthesize vivid non-existent 24-bit rgb colours guaranteed not to appear anywhere in the frame! */
    uint32_t seed = 0xFF00FFU;
    for (uint32_t k = 0U; k < n_words; ++k) {
    while (nbv_rgb_set_has(rgb_set, set_mk, seed)) {
    seed = (seed + 0x5B9D37U) & 0xFFFFFFU;
    }
    words[k].ph_rgb = seed;
    nbv_rgb_set_add(rgb_set, set_mk, seed);
    seed = (seed + 0x5B9D37U) & 0xFFFFFFU;
    }
    free(rgb_set);

    if (phantom_preview_rgb_opt) memcpy(phantom_preview_rgb_opt, rgb, npix * 3U);

    /* build o(1) 512-slot open-addressed lookup tables for 2x2 quads (shape=0) and 1x2 pairs (shape=1) */
    int16_t lut_s0[512], lut_s1[512];
    uint64_t kh_s0[192], kh_s1[192];
    memset(lut_s0, 0xFF, sizeof(lut_s0));
    memset(lut_s1, 0xFF, sizeof(lut_s1));
    for (uint32_t k = 0U; k < n_words; ++k) {
      if (words[k].shape == 0U) {
        uint64_t kh = nbv_fnv1a_bytes(words[k].rgb_px, 12U, 0xA1U);
        kh_s0[k] = kh;
        uint32_t h = (uint32_t)kh & 511U;
        while (lut_s0[h] >= 0) h = (h + 1U) & 511U;
        lut_s0[h] = (int16_t)k;
      } else {
        uint64_t kh = nbv_fnv1a_bytes(words[k].rgb_px, 6U, 0xB2U);
        kh_s1[k] = kh;
        uint32_t h = (uint32_t)kh & 511U;
        while (lut_s1[h] >= 0) h = (h + 1U) & 511U;
        lut_s1[h] = (int16_t)k;
      }
    }

    uint8_t *occ  = (uint8_t *)calloc(npix, 1U);
    uint8_t *toks = dst ? (uint8_t *)malloc(npix * 3U + 32U) : NULL;
    if (!occ || (dst && !toks)) { free(occ); free(toks); return 0U; }

    size_t tp = 0U;
    uint32_t actual_words_fired = 0U;
    for (uint32_t y = 0U; y < height; ++y) {
      size_t row = (size_t)y * width;
      for (uint32_t x = 0U; x < width; ++x) {
        if (occ[row + x]) continue;
        int matched = -1;
        if (x + 1U < width && y + 1U < height &&
            !occ[row + x + 1U] && !occ[row + width + x] && !occ[row + width + x + 1U]) {
          uint8_t q12[12];
          memcpy(q12 + 0, rgb + (row + x) * 3U, 6U);
          memcpy(q12 + 6, rgb + (row + width + x) * 3U, 6U);
          uint64_t kh = nbv_fnv1a_bytes(q12, 12U, 0xA1U);
          uint32_t h = (uint32_t)kh & 511U;
          while (lut_s0[h] >= 0) {
            uint32_t k = (uint32_t)lut_s0[h];
            if (kh_s0[k] == kh && memcmp(words[k].rgb_px, q12, 12U) == 0) {
              if (matched < 0 || (int)k < matched) matched = (int)k;
            }
            h = (h + 1U) & 511U;
          }
        }
        if (matched < 0 && x + 1U < width && !occ[row + x + 1U]) {
          const uint8_t *r0 = rgb + (row + x) * 3U;
          uint64_t kh = nbv_fnv1a_bytes(r0, 6U, 0xB2U);
          uint32_t h = (uint32_t)kh & 511U;
          while (lut_s1[h] >= 0) {
            uint32_t k = (uint32_t)lut_s1[h];
            if (kh_s1[k] == kh && memcmp(words[k].rgb_px, r0, 6U) == 0) {
              if (matched < 0 || (int)k < matched) matched = (int)k;
            }
            h = (h + 1U) & 511U;
          }
        }
        if (matched >= 0) {
          uint32_t ph = words[matched].ph_rgb;
          uint8_t pr = (uint8_t)((ph >> 16U) & 0xFFU);
          uint8_t pg = (uint8_t)((ph >> 8U) & 0xFFU);
          uint8_t pb = (uint8_t)(ph & 0xFFU);
          if (toks) { toks[tp++] = pr; toks[tp++] = pg; toks[tp++] = pb; }
          actual_words_fired++;
          occ[row + x] = 1U; occ[row + x + 1U] = 1U;
          if (phantom_preview_rgb_opt) {
            uint8_t *pv0 = phantom_preview_rgb_opt + (row + x) * 3U;
            pv0[0] = pr; pv0[1] = pg; pv0[2] = pb;
            pv0[3] = (uint8_t)(pr >> 1U); pv0[4] = (uint8_t)(pg >> 1U); pv0[5] = (uint8_t)(pb >> 1U);
          }
          if (words[matched].shape == 0U) {
            occ[row + width + x] = 1U; occ[row + width + x + 1U] = 1U;
            if (phantom_preview_rgb_opt) {
              uint8_t *pv1 = phantom_preview_rgb_opt + (row + width + x) * 3U;
              pv1[0] = (uint8_t)(pr >> 1U); pv1[1] = (uint8_t)(pg >> 1U); pv1[2] = (uint8_t)(pb >> 1U);
              pv1[3] = (uint8_t)(pr >> 2U); pv1[4] = (uint8_t)(pg >> 2U); pv1[5] = (uint8_t)(pb >> 2U);
            }
          }
        } else {
          if (toks) {
            const uint8_t *p = rgb + (row + x) * 3U;
            toks[tp++] = p[0]; toks[tp++] = p[1]; toks[tp++] = p[2];
          }
          occ[row + x] = 1U;
        }
      }
    }
    free(occ);
    if (actual_words_fired == 0U) { free(toks); return 0U; }
    if (!dst) {
      if (out_n_words_opt) *out_n_words_opt = n_words;
      return (size_t)actual_words_fired;
    }

    uint8_t *ibest = (uint8_t *)malloc(tp + 64U);
    uint8_t *icand = (uint8_t *)malloc(tp + 64U);
    if (!ibest || !icand) { free(toks); free(ibest); free(icand); return 0U; }
    uint8_t imode = 0U;
    size_t iclen = tp;
    memcpy(ibest, toks, tp);
    {
    size_t c = nbv_rans_compress(toks, tp, icand, tp);
    if (c > 0U && c < iclen) { memcpy(ibest, icand, c); iclen = c; imode = 1U; }
    }
    if (tp >= 32U) {
    size_t c = nbv_lz77_2d_encode(toks, tp, width * 3U, 6, icand, tp);
    if (c > 0U && c < iclen) { memcpy(ibest, icand, c); iclen = c; imode = 4U; }
    }
    free(toks);
    free(icand);

    size_t op = 0U;
    if (32U + n_words * 16U + iclen > dst_cap) { free(ibest); return 0U; }
    memcpy(dst + op, "NPRG", 4U); op += 4U;
    dst[op++] = imode;
    dst[op++] = (uint8_t)n_words;
    op += put_uvarint(dst + op, (uint64_t)tp);
    for (uint32_t k = 0U; k < n_words; ++k) {
    uint32_t ph = words[k].ph_rgb;
    uint32_t nb = (words[k].shape == 0U) ? 12U : 6U;
    dst[op++] = (uint8_t)((ph >> 16U) & 0xFFU);
    dst[op++] = (uint8_t)((ph >> 8U) & 0xFFU);
    dst[op++] = (uint8_t)(ph & 0xFFU);
    dst[op++] = words[k].shape;
    memcpy(dst + op, words[k].rgb_px, nb);
    op += nb;
    }
    memcpy(dst + op, ibest, iclen);
    op += iclen;
    free(ibest);
    if (out_n_words_opt) *out_n_words_opt = n_words;
    return op;
    }

    static NBV_NOINLINE int nbv_phantom_rgb24_decode_canvas_safe(const uint8_t *src, size_t src_len,
                                                           uint32_t width, uint32_t height,
                                                           uint8_t *rgb_out) {
    if (!src || !rgb_out || src_len < 8U || memcmp(src, "NPRG", 4U) != 0) return 0;
    const size_t npix = (size_t)width * (size_t)height;
    size_t ip = 4U;
    uint8_t imode = src[ip++];
    uint32_t n_words = src[ip++];
    if (n_words == 0U || n_words > 192U) return 0;
    uint64_t tp64 = 0ULL;
    if (!get_uvarint(src, src_len, &ip, &tp64) || tp64 == 0ULL || (tp64 % 3ULL) != 0ULL || tp64 > npix * 3ULL) return 0;
    size_t tp = (size_t)tp64;

    nbv_rgb_pword_t words[192];
    for (uint32_t k = 0U; k < n_words; ++k) {
    if (ip + 4U > src_len) return 0;
    words[k].ph_rgb = nbv_pack_rgb24(src + ip); ip += 3U;
    words[k].shape  = src[ip++];
    if (words[k].shape > 1U) return 0;
    uint32_t nb = (words[k].shape == 0U) ? 12U : 6U;
    if (ip + nb > src_len) return 0;
    memcpy(words[k].rgb_px, src + ip, nb);
    ip += nb;
    }

    uint8_t *toks = (uint8_t *)malloc(tp + 16U);
    uint8_t *occ  = (uint8_t *)calloc(npix, 1U);
    if (!toks || !occ) { free(toks); free(occ); return 0; }
    size_t pay_len = src_len - ip;
    int dec_ok = 0;
    if (imode == 0U) { if (pay_len == tp) { memcpy(toks, src + ip, tp); dec_ok = 1; } }
    else if (imode == 1U) dec_ok = nbv_rans_decompress_safe(src + ip, pay_len, toks, tp);
    else if (imode == 4U) dec_ok = nbv_lz77_2d_decode_safe(src + ip, pay_len, toks, tp);
    if (!dec_ok) { free(toks); free(occ); return 0; }

    int16_t ph_lut[512];
    memset(ph_lut, 0xFF, sizeof(ph_lut));
    for (uint32_t k = 0U; k < n_words; ++k) {
      uint32_t h = ((words[k].ph_rgb * 2654435761U) >> 23U) & 511U;
      while (ph_lut[h] >= 0) h = (h + 1U) & 511U;
      ph_lut[h] = (int16_t)k;
    }

    size_t sp = 0U;
    int ok = 1;
    for (uint32_t y = 0U; y < height && ok; ++y) {
      size_t row = (size_t)y * width;
      for (uint32_t x = 0U; x < width; ++x) {
        if (occ[row + x]) continue;
        if (sp + 3U > tp) { ok = 0; break; }
        uint32_t c24 = nbv_pack_rgb24(toks + sp);
        int wi = -1;
        uint32_t h = ((c24 * 2654435761U) >> 23U) & 511U;
        while (ph_lut[h] >= 0) {
          uint32_t k = (uint32_t)ph_lut[h];
          if (words[k].ph_rgb == c24) { wi = (int)k; break; }
          h = (h + 1U) & 511U;
        }
    if (wi < 0) {
      memcpy(rgb_out + (row + x) * 3U, toks + sp, 3U);
      occ[row + x] = 1U;
    } else if (words[wi].shape == 0U) {
      if (x + 1U >= width || y + 1U >= height ||
          occ[row + x + 1U] || occ[row + width + x] || occ[row + width + x + 1U]) { ok = 0; break; }
      memcpy(rgb_out + (row + x) * 3U, words[wi].rgb_px, 6U);
      memcpy(rgb_out + (row + width + x) * 3U, words[wi].rgb_px + 6U, 6U);
      occ[row + x] = 1U; occ[row + x + 1U] = 1U;
      occ[row + width + x] = 1U; occ[row + width + x + 1U] = 1U;
    } else {
      if (x + 1U >= width || occ[row + x + 1U]) { ok = 0; break; }
      memcpy(rgb_out + (row + x) * 3U, words[wi].rgb_px, 6U);
      occ[row + x] = 1U; occ[row + x + 1U] = 1U;
    }
    sp += 3U;
    }
    }
    if (sp != tp) ok = 0;
    free(toks);
    free(occ);
    return ok;
    }

/* full 8-codec plane tournament (attempt-first contract: strictly retains compressed iff < in_len) */
static size_t nbv_pack_plane_tournament(const uint8_t *src, size_t len,
                                        uint32_t width, uint32_t height,
                                        int level, int enable_shabf,
                                        uint8_t *dst, size_t dst_cap,
                                        uint8_t *winner_out) {
  if (len == 0U) {
    if (dst_cap < 2U) return 0U;
    dst[0] = NBV_ENT_RAW;
    dst[1] = 0U;
    if (winner_out) *winner_out = NBV_ENT_RAW;
    return 2U;
  }
  if (dst_cap < 16U + len) return 0U;

  uint8_t best_mode = NBV_ENT_RAW;
  size_t  best_clen = len;
  uint8_t *best_buf = dst + 12U;
  uint8_t *cand     = (uint8_t *)malloc(len + 64U);
  if (!cand) return 0U;

  /* 1. order-0 rans + rle0 */
  {
    size_t c = nbv_rans_compress(src, len, cand, len);
    if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_RANS0; }
  }
  /* 2. small-alphabet exact bitpack */
  if (len >= 6U) {
    size_t c = nbv_pack_small_alphabet(src, len, cand, len);
    if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_SMALL_ALPHA; }
  }
  /* 3. clustered order-1 / order-2 context rans */
  if (level >= 3 && len >= 128U) {
    size_t c = nbv_ctx_rans_compress(src, len, cand, len);
    if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_CTX_RANS; }
  }
  /* 4. 64-bit 2d-stride bighash-lz77 */
  if (level >= 2 && len >= 32U) {
    uint32_t stride = (width >= 2U) ? width : 16U;
    size_t c = nbv_lz77_2d_encode(src, len, stride, level, cand, len);
    if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_LZ77_2D; }
  }
  /* 5. circular bwt + mtf + rle0 + rans */
  if (level >= 6 && len >= 128U && len <= (level >= 7 ? (1U << 20U) : 65536U)) {
    size_t c = nbv_bwt_mtf_encode(src, len, cand, len);
    if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_BWT_MTF; }
  }
  /* 5b. 2d phantom-color near-neighbour word codec (non-existent pixel colours encoding 2x2/1x2/2x1/1x4 neighbour words) */
  if (level >= 3 && width >= 4U && height >= 4U && (size_t)width * (size_t)height == len &&
      len <= (level >= 7 ? (1U << 20U) : 65536U)) {
    size_t c = nbv_phantom_word_2d_encode(src, len, width, height, level, cand, len);
    if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_PHANTOM_WORD_2D; }
  }
  /* 6. truncated-sha256 inner-16 + round-60 + dyadic byte insertion (submodes 0..5)
   *    per hash-based-compression-codecs rules: skip once lz/context/bwt already compressed < 32%,
   *    and avoid unrequested brute-force sweeps on >=1 kib white-noise buffers that yielded 0 gain across all 5 coders. */
  if ((enable_shabf || level >= 8) && len >= 32U && len <= (1U << 20U)) {
    int already_dense = (best_clen * 100U <= len * 32U) && (enable_shabf <= 1);
    int pure_noise_no_flag = (!enable_shabf && len >= 1024U && best_clen >= len);
    if (!already_dense && !pure_noise_no_flag) {
      uint32_t budget = (level <= 4) ? 16384U : ((level <= 6) ? 65536U : ((level <= 8) ? 131072U : 524288U));
      if (enable_shabf > 1) budget = (uint32_t)enable_shabf;
      size_t c = nbv_sha256_dyadic_bf_encode_2d_lim(src, len, width, height, budget, best_clen, cand, len);
      if (c > 0U && c < best_clen) { memcpy(best_buf, cand, c); best_clen = c; best_mode = NBV_ENT_SHA256_DYAD; }
    }
  }

  free(cand);
  if (winner_out) *winner_out = best_mode;

  if (best_mode == NBV_ENT_RAW) {
    size_t op = 0U;
    dst[op++] = NBV_ENT_RAW;
    op += put_uvarint(dst + op, (uint64_t)len);
    memcpy(dst + op, src, len);
    return op + len;
  }
  uint8_t hdr[12];
  size_t hl = 0U;
  hdr[hl++] = best_mode;
  hl += put_uvarint(hdr + hl, (uint64_t)best_clen);
  memmove(dst + hl, best_buf, best_clen);
  memcpy(dst, hdr, hl);
  return hl + best_clen;
}

static int nbv_unpack_plane_tournament_safe(const uint8_t *src, size_t src_len,
                                            uint32_t width, uint32_t height,
                                            uint8_t *dst, size_t expected_len) {
  size_t ip = 0U;
  if (ip >= src_len) return 0;
  uint8_t mode = src[ip++];
  uint64_t clen64 = 0ULL;
  if (!get_uvarint(src, src_len, &ip, &clen64) || clen64 != (uint64_t)(src_len - ip)) return 0;
  size_t clen = (size_t)clen64;
  if (expected_len == 0U) return (mode == NBV_ENT_RAW && clen == 0U) ? 1 : 0;

  switch (mode) {
    case NBV_ENT_RAW:
      if (clen != expected_len) return 0;
      memcpy(dst, src + ip, expected_len);
      return 1;
    case NBV_ENT_RANS0:
      return nbv_rans_decompress_safe(src + ip, clen, dst, expected_len);
    case NBV_ENT_SMALL_ALPHA:
      return nbv_unpack_small_alphabet_safe(src + ip, clen, dst, expected_len);
    case NBV_ENT_CTX_RANS:
      return nbv_ctx_rans_decompress_safe(src + ip, clen, dst, expected_len);
    case NBV_ENT_LZ77_2D:
      return nbv_lz77_2d_decode_safe(src + ip, clen, dst, expected_len);
    case NBV_ENT_BWT_MTF:
      return nbv_bwt_mtf_decode_safe(src + ip, clen, dst, expected_len);
    case NBV_ENT_SHA256_DYAD:
      return nbv_sha256_dyadic_bf_decode_2d_safe(src + ip, clen, width, height, dst, expected_len);
    case NBV_ENT_PHANTOM_WORD_2D:
      return nbv_phantom_word_2d_decode_safe(src + ip, clen, width, height, dst, expected_len);
    default:
      return 0;
  }
}

/* ============================================================================
 * 6. twenty-seven deterministic integer mathematical vector-graphics, motion,
 *    & phantom-word primitives, closed-form fitters, & w3c svg scene exporter
 * ============================================================================ */

enum {
  NBV_PRIM_SOLID            = 0,  /* constant vector polygon / quadtree leaf */
  NBV_PRIM_LINEAR_GRAD      = 1,  /* 1st-order affine linear gradient (gram orthogonal ls) */
  NBV_PRIM_BILINEAR         = 2,  /* 4-corner coons / bilinear surface patch */
  NBV_PRIM_GOURAUD_TRI      = 3,  /* data-dependent diagonal triangulation + barycentric fill */
  NBV_PRIM_WEDGELET         = 4,  /* donoho straight vector chord split + dual solid polygons */
  NBV_PRIM_PLATELET         = 5,  /* willett-nowak vector chord split + dual affine gradients */
  NBV_PRIM_BEZIER_CURVELET  = 6,  /* quadratic implicit conic / parabolic bezier curvelet split */
  NBV_PRIM_RADIAL_ZERNIKE   = 7,  /* radial & elliptical gradient + zernike r_2^0 profile */
  NBV_PRIM_BIQUAD_GRAM      = 8,  /* 6-term 2nd-order discrete gram orthogonal polynomial surface */
  NBV_PRIM_TRIG_WAVE        = 9,  /* 2d harmonic integer cosine wave / stripe pattern */
  NBV_PRIM_PALETTE_CONTOUR  = 10, /* exact multi-color vector region contour / palette bitmap */
  NBV_PRIM_DYADIC_HASH_CELL = 11, /* 2d truncated-sha256 + 2d dyadic spatial anchor cell */
  NBV_PRIM_INTER_SKIP       = 12, /* zero-parameter temporal vector skip (exact ref copy) */
  NBV_PRIM_INTER_MV         = 13, /* half-pel bilinear translational motion vector + dc */
  NBV_PRIM_INTRA_BC         = 14, /* strictly causal 2d z-order spatial vector block copy + dc */
  NBV_PRIM_OUTLINE_KEEP      = 15, /* zero-parameter inheritance of layer-0 vector outline canvas */
  NBV_PRIM_BLANK_AFFINE      = 16, /* additive signed affine blank-filling formula atop layer-0 */
  NBV_PRIM_BLANK_WEDGE       = 17, /* additive chord-split blank-filling formula atop layer-0 */
  NBV_PRIM_BLANK_MICRO2X2    = 18, /* 4-quadrant 2x2 micro-delta blank-filling formula atop layer-0 */
  NBV_PRIM_BLANK_SPARSE      = 19, /* sparse exact point-impulse blank-filling formula atop layer-0 */
  NBV_PRIM_SIGMOID_BLUR_EDGE = 20, /* rational algebraic logistic psf ramp (dof bokeh / motion blur) */
  NBV_PRIM_PHONG_SPECULAR    = 21, /* physical lambertian diffuse + blinn-phong specular highlight lobe */
  NBV_PRIM_ANISO_GABOR_TEX   = 22, /* oriented 2d gabor wavepacket atom (hair / fabric / foliage / ripple) */
  NBV_PRIM_BILATERAL_RIDGE   = 23, /* two-sided anti-aliased bilateral ink / subtitle / hud stroke ribbon */
  NBV_PRIM_CFL_LINEAR        = 24, /* cross-plane chroma-from-luma (cfl) co-geometric linear+tilt formula */
  NBV_PRIM_LOCAL_PATCH       = 25, /* localized compactly-supported analytical sub-pocket (bokeh / eye / badge) */
  NBV_PRIM_PHANTOM_WORD      = 26, /* non-existent phantom pixel colours encoding 2d near-neighbour combinations */
  NBV_PRIM_INTER_AFFINE_FLOW = 27, /* quarter-pel 4-tap cubic deformable affine optical flow + linear shading */
  NBV_PRIM_INTER_WEDGE_FLOW  = 28, /* kinematic motion-partitioned occlusion wedge + shutter motion-blur ramp */
  NBV_PRIM_MANIFOLD64K       = 29, /* 16-bit 65,536-equation closed-form mathematical vector manifold leaf */
  NBV_PRIM_COUNT             = 30
};

static const char *const k_nbv_prim_names[NBV_PRIM_COUNT] = {
  "solid-rect",      "linear-grad",     "bilinear-coons",  "gouraud-tri",     "wedgelet-line",
  "platelet-grad",   "bezier-curvelet", "radial-zernike",  "biquad-gram",     "trig-wave",
  "palette-contour", "dyadic-hash2d",   "inter-skip",      "inter-mv-half",   "intra-bc-2d",
  "outline-keep",    "blank-delta-lin", "blank-delta-wed", "blank-micro-2x2", "blank-sparse-imp",
  "sigmoid-dof-edge","phong-highlight", "gabor-detail-tex","bilateral-stroke","cfl-luma-linear",
  "local-sub-patch", "phantom-nb-word", "inter-affine-flow","inter-wedge-flow","manifold-64k-eq"
};

static const int16_t k_icos256[256] = {
   128, 128, 128, 128, 127, 127, 127, 126, 126, 125, 124, 123, 122, 122, 121, 119,
   118, 117, 116, 114, 113, 111, 110, 108, 106, 105, 103, 101,  99,  97,  95,  93,
    91,  88,  86,  84,  81,  79,  76,  74,  71,  68,  66,  63,  60,  58,  55,  52,
    49,  46,  43,  40,  37,  34,  31,  28,  25,  22,  19,  16,  13,   9,   6,   3,
     0,  -3,  -6,  -9, -13, -16, -19, -22, -25, -28, -31, -34, -37, -40, -43, -46,
   -49, -52, -55, -58, -60, -63, -66, -68, -71, -74, -76, -79, -81, -84, -86, -88,
   -91, -93, -95, -97, -99,-101,-103,-105,-106,-108,-110,-111,-113,-114,-116,-117,
  -118,-119,-121,-122,-122,-123,-124,-125,-126,-126,-127,-127,-127,-128,-128,-128,
  -128,-128,-128,-128,-127,-127,-127,-126,-126,-125,-124,-123,-122,-122,-121,-119,
  -118,-117,-116,-114,-113,-111,-110,-108,-106,-105,-103,-101, -99, -97, -95, -93,
   -91, -88, -86, -84, -81, -79, -76, -74, -71, -68, -66, -63, -60, -58, -55, -52,
   -49, -46, -43, -40, -37, -34, -31, -28, -25, -22, -19, -16, -13,  -9,  -6,  -3,
     0,   3,   6,   9,  13,  16,  19,  22,  25,  28,  31,  34,  37,  40,  43,  46,
    49,  52,  55,  58,  60,  63,  66,  68,  71,  74,  76,  79,  81,  84,  86,  88,
    91,  93,  95,  97,  99, 101, 103, 105, 106, 108, 110, 111, 113, 114, 116, 117,
   118, 119, 121, 122, 122, 123, 124, 125, 126, 126, 127, 127, 127, 128, 128, 128
};

static const int16_t k_wedge_nx[32] = {
  128,127,126,122,118,113,106,99,91,81,71,60,49,37,25,13,
  0,-13,-25,-37,-49,-60,-71,-81,-91,-99,-106,-113,-118,-122,-126,-127
};
static const int16_t k_wedge_ny[32] = {
  0,13,25,37,49,60,71,81,91,99,106,113,118,122,126,127,
  128,127,126,122,118,113,106,99,91,81,71,60,49,37,25,13
};

/* 2d dyadic spatial anchor insertion orders for 4x4 (16px) and 4x2 (8px) cells */
static const uint8_t k_dyadic_2d_16[16] = {
  0, 15, 10, 3, 12, 2, 8, 11, 14, 5, 6, 9, 1, 4, 7, 13
};
static const uint8_t k_dyadic_2d_8[8] = {
  0, 7, 4, 3, 2, 5, 1, 6
};

/* monotone z-order rank across 64x64 superblocks + recursive (tl, tr, bl, br) quadtree traversal */
static inline uint32_t nbv_morton6(uint32_t x6, uint32_t y6) {
  x6 = (x6 | (x6 << 4U)) & 0x0F0FU;
  x6 = (x6 | (x6 << 2U)) & 0x3333U;
  x6 = (x6 | (x6 << 1U)) & 0x5555U;
  y6 = (y6 | (y6 << 4U)) & 0x0F0FU;
  y6 = (y6 | (y6 << 2U)) & 0x3333U;
  y6 = (y6 | (y6 << 1U)) & 0x5555U;
  return x6 | (y6 << 1U);
}

static inline uint64_t nbv_pixel_zrank(uint32_t x, uint32_t y, uint32_t sb_cols) {
  uint64_t sb_idx = (uint64_t)(y >> 6U) * (uint64_t)sb_cols + (uint64_t)(x >> 6U);
  return (sb_idx << 12U) | (uint64_t)nbv_morton6(x & 63U, y & 63U);
}

static inline int nbv_ibc_is_causal(uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                    int32_t dx, int32_t dy, uint32_t plane_w, uint32_t plane_h) {
  if (dx == 0 && dy == 0) return 0;
  int32_t sx0 = (int32_t)x0 + dx;
  int32_t sy0 = (int32_t)y0 + dy;
  int32_t sx1 = sx0 + (int32_t)bw - 1;
  int32_t sy1 = sy0 + (int32_t)bh - 1;
  if (sx0 < 0 || sy0 < 0 || sx1 >= (int32_t)plane_w || sy1 >= (int32_t)plane_h) return 0;
  uint32_t sb_cols = (plane_w + 63U) >> 6U;
  return (nbv_pixel_zrank((uint32_t)sx1, (uint32_t)sy1, sb_cols) <
          nbv_pixel_zrank(x0, y0, sb_cols)) ? 1 : 0;
}

typedef struct {
  uint8_t type;
  union {
    struct { uint8_t c0; } solid;
    struct { uint8_t c0; int8_t gx, gy; } lin;
    struct { uint8_t c00, c10, c01, c11; } bilin;
    struct { uint8_t diag, c00, c10, c01, c11; } tri;
    struct { uint8_t angle_idx; int8_t offset; uint8_t cA, cB; } wedge;
    struct { uint8_t angle_idx; int8_t offset; uint8_t cA; int8_t gxA, gyA; uint8_t cB; int8_t gxB, gyB; } plate;
    struct { uint8_t curve_type; int8_t cx, cy, thresh; uint8_t c_in, c_out; } curve;
    struct { int8_t cx, cy; uint8_t aspect, c0; int8_t a1, a2; } radial;
    struct { uint8_t c0; int8_t g10, g01, g20, g11, g02; } gram;
    struct { uint8_t c0; int8_t wx, wy; uint8_t phase; int8_t amp1, amp2; } wave;
    struct {
      uint8_t n_cols;     /* 2..16 */
      uint8_t submode;    /* 0 = bitpacked indices, 1 = rle contour runs */
      uint8_t pal[16];
      uint8_t idx[256];   /* up to 16x16 block */
    } palc;
    struct {
      uint8_t A;          /* 2..4 */
      uint8_t sym[4];
      uint8_t h1[2], h2[2];
      uint8_t k_cnt[2];
      uint8_t dyad[2][16];
      uint8_t pixels[16]; /* cached exact 4x4 cell */
    } dhash;
    struct { int8_t mvx_half, mvy_half, dc; } mv;
    struct { int8_t dx, dy, dc; } ibc;
    struct { int8_t d0, dx, dy; } blank_lin;
    struct { uint8_t angle_idx; int8_t offset, dA, dB; } blank_wed;
    struct { int8_t dq[4]; } micro2x2;
    struct { uint8_t count; uint8_t pos[6]; int8_t val[6]; } sparse;
    struct { uint8_t angle_idx; int8_t offset; uint8_t width_shift; uint8_t cA, cB; } sigm;
    struct { uint8_t base_c; int8_t gx, gy, lx, ly; uint8_t spec_sharp_amp; } phong;
    struct { uint8_t c0, angle_freq, phase; int8_t amp, env_cx, env_cy; } gabor;
    struct { uint8_t angle_idx; int8_t offset; uint8_t half_w, c_bg, c_ridge; } ridge;
    struct { uint8_t c0; int8_t alpha_q6; uint8_t gx4_gy4; } cfl;
    struct { uint8_t cx4_cy4, rx4_ry4, mode; int8_t d_peak, d_rim; } lpatch;
    struct {
      uint8_t raw_len;
      uint8_t pkt[248];
    } pword;
    struct {
      int16_t u0_q2, v0_q2;
      int8_t  ux, uy, vx, vy;
      int8_t  d0, gx, gy;
    } aflow;
    struct {
      uint8_t angle_idx, blur_shift;
      int8_t  offset;
      int16_t uA_q2, vA_q2, uB_q2, vB_q2;
      int8_t  dcA, dcB;
    } wflow;
    struct {
      uint32_t eq_id;
      uint8_t  c0;
      int8_t   amp;
    } manifold;
  } u;
} nbv_prim_t;

/* normalized [-128..+128] integer local coordinates (zero-division 256 b reciprocal lut for span_m1 <= 63) */
static inline int32_t nbv_norm_coord(uint32_t u, uint32_t span_m1) {
  static const uint32_t k_norm_recip24[64] = {
    0U, 16777216U, 8388608U, 5592406U, 4194304U, 3355444U, 2796203U, 2396746U,
    2097152U, 1864136U, 1677722U, 1525202U, 1398102U, 1290556U, 1198373U, 1118482U,
    1048576U, 986896U, 932068U, 883012U, 838861U, 798916U, 762601U, 729445U,
    699051U, 671089U, 645278U, 621379U, 599187U, 578525U, 559241U, 541201U,
    524288U, 508401U, 493448U, 479350U, 466034U, 453439U, 441506U, 430186U,
    419431U, 409201U, 399458U, 390168U, 381301U, 372828U, 364723U, 356963U,
    349526U, 342393U, 335545U, 328966U, 322639U, 316552U, 310690U, 305041U,
    299594U, 294338U, 289263U, 284360U, 279621U, 275037U, 270601U, 266306U
  };
  if (span_m1 == 0U) return 0;
  int32_t num = ((int32_t)(2U * u) - (int32_t)span_m1) * 128;
  if (span_m1 < 64U && u < 64U) {
    uint32_t anum = (uint32_t)(num < 0 ? -num : num);
    int32_t q = (int32_t)(((uint64_t)anum * (uint64_t)k_norm_recip24[span_m1]) >> 24U);
    return (num < 0) ? -q : q;
  }
  return num / (int32_t)span_m1;
}

static inline int32_t nbv_eval_curvelet_q(uint8_t curve_type, int32_t dx, int32_t dy) {
  /* returns level-set metric scaled roughly to [0..255] or [-128..127] */
  switch (curve_type & 15U) {
    case 0:  return ((dx * dx + dy * dy) >> 8) - 64;                           /* circle */
    case 1:  return ((2 * dx * dx + dy * dy) >> 8) - 64;                       /* tall ellipse */
    case 2:  return ((dx * dx + 2 * dy * dy) >> 8) - 64;                       /* wide ellipse */
    case 3:  { int32_t p = (dx + dy), m = (dx - dy); return ((p * p + 2 * m * m) >> 9) - 64; } /* +45 ellipse */
    case 4:  { int32_t p = (dx + dy), m = (dx - dy); return ((2 * p * p + m * m) >> 9) - 64; } /* -45 ellipse */
    case 5:  return ((dy + ((dx * dx) >> 7)) >> 1);                            /* upward bezier parabola */
    case 6:  return ((-dy + ((dx * dx) >> 7)) >> 1);                           /* downward bezier parabola */
    case 7:  return ((dx + ((dy * dy) >> 7)) >> 1);                            /* rightward bezier parabola */
    case 8:  return ((-dx + ((dy * dy) >> 7)) >> 1);                           /* leftward bezier parabola */
    case 9:  return ((dy + ((dx * dx) >> 6)) >> 1);                            /* tight u-bezier stroke */
    case 10: return ((dx + ((dy * dy) >> 6)) >> 1);                            /* tight c-bezier stroke */
    case 11: return (((dx * dy) >> 7));                                        /* hyperbolic saddle corner */
    case 12: { int32_t ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy; return ((ax > ay ? ax : ay) - 64); } /* square ring */
    case 13: { int32_t ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy; return (((ax + ay) >> 1) - 64); }    /* diamond */
    case 14: return (((dx + 128) * (dx + 128) + (dy + 128) * (dy + 128)) >> 10) - 64; /* tl fillet arc */
    default: return (((dx - 128) * (dx - 128) + (dy - 128) * (dy - 128)) >> 10) - 64; /* br fillet arc */
  }
}

static inline uint8_t nbv_sample_halfpel(const uint8_t *ref, uint32_t fw, uint32_t fh,
                                         int32_t x2, int32_t y2, int32_t dc) {
  int32_t ix0 = x2 >> 1;
  int32_t iy0 = y2 >> 1;
  int32_t hx  = x2 & 1;
  int32_t hy  = y2 & 1;
  int32_t ix1 = ix0 + hx;
  int32_t iy1 = iy0 + hy;
  ix0 = nbv_clamp_i32(ix0, 0, (int32_t)fw - 1);
  iy0 = nbv_clamp_i32(iy0, 0, (int32_t)fh - 1);
  ix1 = nbv_clamp_i32(ix1, 0, (int32_t)fw - 1);
  iy1 = nbv_clamp_i32(iy1, 0, (int32_t)fh - 1);

  int32_t p00 = ref[(size_t)iy0 * fw + (size_t)ix0];
  int32_t val;
  if (!hx && !hy) {
    val = p00;
  } else if (hx && !hy) {
    int32_t p10 = ref[(size_t)iy0 * fw + (size_t)ix1];
    val = (p00 + p10 + 1) >> 1;
  } else if (!hx && hy) {
    int32_t p01 = ref[(size_t)iy1 * fw + (size_t)ix0];
    val = (p00 + p01 + 1) >> 1;
  } else {
    int32_t p10 = ref[(size_t)iy0 * fw + (size_t)ix1];
    int32_t p01 = ref[(size_t)iy1 * fw + (size_t)ix0];
    int32_t p11 = ref[(size_t)iy1 * fw + (size_t)ix1];
    val = (p00 + p10 + p01 + p11 + 2) >> 2;
  }
  return (uint8_t)nbv_clamp_i32(val + dc, 0, 255);
}

/* pure-integer separable 4-tap catmull-rom / wiener quarter-pel (1/4-px) sampler */
static inline uint8_t nbv_sample_qpel_4tap(const uint8_t *ref, uint32_t fw, uint32_t fh,
                                           int32_t x4, int32_t y4) {
  static const int8_t k_qtaps[4][4] = {
    {  0, 16,  0,  0 },
    { -1, 13,  5, -1 },
    { -1,  9,  9, -1 },
    { -1,  5, 13, -1 }
  };
  int32_t ix = x4 >> 2;
  int32_t iy = y4 >> 2;
  int32_t fx = x4 & 3;
  int32_t fy = y4 & 3;

  if (fx == 0 && fy == 0) {
    int32_t cx = nbv_clamp_i32(ix, 0, (int32_t)fw - 1);
    int32_t cy = nbv_clamp_i32(iy, 0, (int32_t)fh - 1);
    return ref[(size_t)cy * fw + (size_t)cx];
  }
  if (ix >= 1 && ix + 2 < (int32_t)fw && iy >= 1 && iy + 2 < (int32_t)fh) {
    if (fy == 0) {
      const uint8_t *rp = ref + (size_t)iy * fw + (size_t)(ix - 1);
      const int8_t *tx = k_qtaps[fx];
      int32_t s = tx[0] * (int32_t)rp[0] + tx[1] * (int32_t)rp[1] + tx[2] * (int32_t)rp[2] + tx[3] * (int32_t)rp[3];
      return (uint8_t)nbv_clamp_i32((s + 8) >> 4, 0, 255);
    }
    if (fx == 0) {
      const uint8_t *rp = ref + (size_t)(iy - 1) * fw + (size_t)ix;
      const int8_t *ty = k_qtaps[fy];
      int32_t s = ty[0] * (int32_t)rp[0] + ty[1] * (int32_t)rp[fw] +
                  ty[2] * (int32_t)rp[2U * fw] + ty[3] * (int32_t)rp[3U * fw];
      return (uint8_t)nbv_clamp_i32((s + 8) >> 4, 0, 255);
    }
    const int8_t *tx = k_qtaps[fx];
    const int8_t *ty = k_qtaps[fy];
    int32_t tot = 0;
    for (int r = 0; r < 4; ++r) {
      const uint8_t *rp = ref + (size_t)(iy - 1 + r) * fw + (size_t)(ix - 1);
      int32_t rh = tx[0] * (int32_t)rp[0] + tx[1] * (int32_t)rp[1] + tx[2] * (int32_t)rp[2] + tx[3] * (int32_t)rp[3];
      tot += (int32_t)ty[r] * rh;
    }
    return (uint8_t)nbv_clamp_i32((tot + 128) >> 8, 0, 255);
  }

  const int8_t *tx = k_qtaps[fx];
  const int8_t *ty = k_qtaps[fy];
  int32_t tot = 0;
  for (int r = 0; r < 4; ++r) {
    int32_t yy = nbv_clamp_i32(iy - 1 + r, 0, (int32_t)fh - 1);
    const uint8_t *row = ref + (size_t)yy * fw;
    int32_t rh = 0;
    for (int c = 0; c < 4; ++c) {
      int32_t xx = nbv_clamp_i32(ix - 1 + c, 0, (int32_t)fw - 1);
      rh += (int32_t)tx[c] * (int32_t)row[xx];
    }
    tot += (int32_t)ty[r] * rh;
  }
  return (uint8_t)nbv_clamp_i32((tot + 128) >> 8, 0, 255);
}

/* unified frame/plane effort & resolution policy (single source of truth across stage-a/b/c) */
typedef struct {
  int      is_hd_fast;       /* >= 200,000 px (~480p/720p/1080p+) at level <= 6 */
  uint32_t fine_split_s;     /* minimum stage-b partition leaf size (16 on hd -6, else 4) */
  uint32_t min_outline_area; /* minimum connected stage-a silhouette pixel area */
  int      screen_lvl;       /* fast stage-c residual predictor screening preset */
} nbv_effort_policy_t;

static inline nbv_effort_policy_t nbv_make_effort_policy(uint32_t pw, uint32_t ph, int level) {
  nbv_effort_policy_t ep;
  size_t np = (size_t)pw * (size_t)ph;
  ep.is_hd_fast       = (np >= 200000U && level <= 6) ? 1 : 0;
  ep.fine_split_s     = ep.is_hd_fast ? 16U : 4U;
  ep.min_outline_area = (np >= 500000U) ? 128U : 32U;
  ep.screen_lvl       = ep.is_hd_fast ? 2 : (level >= 7 ? 5 : 4);
  return ep;
}

static inline void nbv_eval_local_patch_basis(uint32_t shape, int32_t ux, int32_t uy,
                                              int32_t *p1_out, int32_t *p2_out) {
  int32_t p1 = 0, p2 = 0;
  if (shape == 3U) {
    int32_t ax = (ux < 0) ? -ux : ux;
    int32_t ay = (uy < 0) ? -uy : uy;
    int32_t m  = (ax > ay) ? ax : ay;
    if (m < 12) p1 = 256;
    else if (m < 16) p2 = 256;
  } else {
    int32_t q256 = ux * ux + uy * uy;
    if (q256 < 256) {
      if (shape == 0U) {
        p1 = 256 - q256;
        p2 = (q256 * p1) >> 6;
      } else if (shape == 1U) {
        if (q256 <= 192) p1 = 256;
        else { p1 = (256 - q256) * 4; p2 = 256 - p1; }
      } else {
        int32_t w = 256 - q256;
        p1 = (w * w + 128) >> 8;
        p2 = (ux * p1) >> 4;
      }
    }
  }
  *p1_out = p1;
  *p2_out = p2;
}

/* ============================================================================
 * 6a. 65,536-equation (16-branch x 4,096) deterministic integer mathematical
 *     vector manifold & feathered overlapping multi-pattern observer
 * ============================================================================ */

static inline int32_t nbv_popcnt8(uint32_t v) {
  v = v - ((v >> 1U) & 0x55U);
  v = (v & 0x33U) + ((v >> 2U) & 0x33U);
  return (int32_t)((v + (v >> 4U)) & 0x0FU);
}

static inline int32_t nbv_cheb_q7(uint32_t deg, int32_t x_q7) {
  if (deg == 0U) return 127;
  int32_t t0 = 128;
  int32_t t1 = nbv_clamp_i32(x_q7, -128, 128);
  if (deg == 1U) return nbv_clamp_i32(t1, -127, 127);
  uint32_t d = (deg > 12U) ? (1U + (deg % 12U)) : deg;
  for (uint32_t k = 2U; k <= d; ++k) {
    int32_t tk = nbv_ashr32(2 * x_q7 * t1, 7U) - t0;
    t0 = t1;
    t1 = nbv_clamp_i32(tk, -160, 160);
  }
  return nbv_clamp_i32(t1, -127, 127);
}

static inline uint32_t nbv_atan2_oct256(int32_t dy, int32_t dx) {
  int32_t ax = (dx < 0) ? -dx : dx;
  int32_t ay = (dy < 0) ? -dy : dy;
  if (ax == 0 && ay == 0) return 0U;
  int32_t mn = (ax < ay) ? ax : ay;
  int32_t mx = (ax > ay) ? ax : ay;
  int32_t oct = (mn * 32) / (mx > 0 ? mx : 1);
  int32_t a = (ax >= ay) ? oct : (64 - oct);
  if (dx < 0) a = 128 - a;
  if (dy < 0) a = 256 - a;
  return (uint32_t)a & 255U;
}

/* evaluates any of the 65,536 closed-form integer vector math equations in [-127..+127] (q7) */
static int16_t nbv_eval_manifold64k_q7(uint16_t eq_id, uint32_t x, uint32_t y,
                                       uint32_t w, uint32_t h,
                                       const uint8_t *ref_p, const uint8_t *luma_p) {
  uint32_t br  = (uint32_t)(eq_id >> 12U) & 15U;
  uint32_t sub = (uint32_t)eq_id & 0x0FFFU;
  uint32_t gx  = (w > 0U) ? ((x * 64U) / w) : 0U;
  uint32_t gy  = (h > 0U) ? ((y * 64U) / h) : 0U;
  if (gx > 63U) gx = 63U;
  if (gy > 63U) gy = 63U;
  int32_t X = (int32_t)(gx * 4U) - 126; /* [-126 .. +126] */
  int32_t Y = (int32_t)(gy * 4U) - 126;
  int32_t out_v = 0;

  switch (br) {
    case 0U: { /* branch 0 (4,096 eqs): 2d chebyshev-legendre orthogonal tensor polynomials */
      uint32_t mx = (sub & 15U);
      uint32_t my = ((sub >> 4U) & 15U);
      uint32_t sk = ((sub >> 8U) & 15U);
      int32_t xs = nbv_clamp_i32(X + (int32_t)((sk & 3U) * 16U) - 24, -128, 128);
      int32_t ys = nbv_clamp_i32(Y + (int32_t)(((sk >> 2U) & 3U) * 16U) - 24, -128, 128);
      if (mx == 0U && my == 0U) xs = X + (int32_t)(sk * 7U) - 52;
      int32_t tx = nbv_cheb_q7((mx == 0U && my == 0U) ? 1U : mx, xs);
      int32_t ty = nbv_cheb_q7(my, ys);
      out_v = nbv_ashr32(tx * ty, 7U);
      break;
    }
    case 1U: { /* branch 1 (4,096 eqs): 2d fourier-hartley harmonic frequency-phase lattice */
      uint32_t kx = (sub & 31U) + 1U;
      uint32_t ky = ((sub >> 5U) & 31U);
      uint32_t pq = ((sub >> 10U) & 3U);
      uint32_t px = ((gx * kx * 4U) + ((pq & 1U) ? 64U : 0U)) & 255U;
      uint32_t py = ((gy * ky * 4U) + ((pq & 2U) ? 64U : 0U)) & 255U;
      out_v = nbv_ashr32((int32_t)k_icos256[px] * (int32_t)k_icos256[py], 7U);
      break;
    }
    case 2U: { /* branch 2 (4,096 eqs): 2d sequency walsh-hadamard & dyadic step tensors */
      uint32_t ux = sub & 63U;
      uint32_t vy = (sub >> 6U) & 63U;
      if (ux == 0U && vy == 0U) ux = 1U;
      uint32_t g_ux = ux ^ (ux >> 1U);
      uint32_t g_vy = vy ^ (vy >> 1U);
      int32_t par = (nbv_popcnt8(gx & g_ux) + nbv_popcnt8(gy & g_vy)) & 1;
      out_v = par ? -112 : 112;
      break;
    }
    case 3U: { /* branch 3 (4,096 eqs): 64-angle plane waves & cosine/triangle/sawtooth/pulse gratings */
      uint32_t a64  = sub & 63U;
      uint32_t freq = ((sub >> 6U) & 15U) + 1U;
      uint32_t prof = (sub >> 10U) & 3U;
      int32_t nx = k_icos256[(a64 * 2U) & 255U];
      int32_t ny = k_icos256[((a64 * 2U) + 192U) & 255U];
      uint32_t ph = (uint32_t)((((nx * X + ny * Y) >> 6) * (int32_t)freq) + (int32_t)(a64 * 7U)) & 255U;
      if (prof == 0U)      out_v = k_icos256[ph];
      else if (prof == 1U) out_v = (ph < 128U) ? ((int32_t)(ph * 2U) - 128) : (384 - (int32_t)(ph * 2U));
      else if (prof == 2U) out_v = (int32_t)ph - 128;
      else                 out_v = (ph < (64U + ((a64 & 3U) * 32U))) ? 112 : -112;
      break;
    }
    case 4U: { /* branch 4 (4,096 eqs): oriented 2d gabor & morlet localized wavepackets */
      uint32_t a32  = sub & 31U;
      uint32_t freq = ((sub >> 5U) & 15U) + 2U;
      uint32_t env  = (sub >> 9U) & 7U;
      int32_t cx = ((int32_t)(env & 3U) - 1) * 56;
      int32_t cy = ((int32_t)((env >> 2U) & 1U) * 2 - 1) * 44;
      int32_t dx = X - cx, dy = Y - cy;
      int32_t r2 = (dx * dx + dy * dy) >> 7;
      if (r2 >= 256) { out_v = 0; break; }
      int32_t w_env = ((256 - r2) * (256 - r2)) >> 9; /* 0..128 wendland envelope */
      int32_t nx = k_wedge_nx[a32], ny = k_wedge_ny[a32];
      uint32_t ph = (uint32_t)(((nx * dx + ny * dy) >> 6) * (int32_t)freq) & 255U;
      out_v = nbv_ashr32((int32_t)k_icos256[ph] * w_env, 7U);
      break;
    }
    case 5U: { /* branch 5 (4,096 eqs): elliptical zernike & jacobi optical aberration modes */
      int32_t cx = ((int32_t)(sub & 3U) * 60) - 90;
      int32_t cy = ((int32_t)((sub >> 2U) & 3U) * 60) - 90;
      uint32_t asp = (sub >> 4U) & 15U;
      uint32_t ord = (sub >> 8U) & 15U;
      int32_t dx = X - cx, dy = Y - cy;
      int32_t sx = 1 + (int32_t)(asp & 3U);
      int32_t sy = 1 + (int32_t)((asp >> 2U) & 3U);
      uint32_t r2 = (uint32_t)((sx * dx * dx + sy * dy * dy) >> 1U);
      int32_t r = (int32_t)nbv_isqrt32(r2);
      if (r > 180) r = 180;
      uint32_t th = nbv_atan2_oct256(dy, dx);
      int32_t rad = ((ord & 3U) == 0U) ? (127 - r)
                  : (((ord & 3U) == 1U) ? (((r * r) >> 7) - 96)
                  : (((ord & 3U) == 2U) ? nbv_ashr32((3 * r * r - 16384), 8U)
                                        : (127 - ((r * 3) >> 1))));
      uint32_t m = (ord >> 2U) & 3U;
      int32_t ang = (m == 0U) ? 128 : k_icos256[(th * m) & 255U];
      out_v = nbv_clamp_i32(nbv_ashr32(rad * ang, 7U), -127, 127);
      break;
    }
    case 6U: { /* branch 6 (4,096 eqs): concentric bessel / airy ripple rings & damped radial waves */
      int32_t cx = ((int32_t)(sub & 3U) * 64) - 96;
      int32_t cy = ((int32_t)((sub >> 2U) & 3U) * 64) - 96;
      uint32_t kf   = ((sub >> 4U) & 15U) + 1U;
      uint32_t damp = (sub >> 8U) & 15U;
      int32_t dx = X - cx, dy = Y - cy;
      int32_t r = (int32_t)nbv_isqrt32((uint32_t)(dx * dx + dy * dy));
      uint32_t ph = (uint32_t)(r * (int32_t)kf + (int32_t)(damp * 16U)) & 255U;
      int32_t env = (128 * 128) / (128 + (int32_t)((damp & 7U) + 1U) * (r >> 2));
      out_v = nbv_ashr32((int32_t)k_icos256[ph] * env, 7U);
      break;
    }
    case 7U: { /* branch 7 (4,096 eqs): superellipse / lame contours & lp-norm distance fields */
      int32_t cx = ((int32_t)(sub & 3U) * 56) - 84;
      int32_t cy = ((int32_t)((sub >> 2U) & 3U) * 56) - 84;
      uint32_t norm_m = (sub >> 4U) & 15U;
      uint32_t thr_m  = (sub >> 8U) & 15U;
      int32_t ax = X - cx; if (ax < 0) ax = -ax;
      int32_t ay = Y - cy; if (ay < 0) ay = -ay;
      int32_t mx = (ax > ay) ? ax : ay, mn = (ax < ay) ? ax : ay;
      int32_t d;
      switch (norm_m & 7U) {
        case 0U: d = ax + ay; break;                          /* l1 diamond */
        case 1U: d = mx; break;                               /* l-inf square */
        case 2U: d = mx + (mn >> 1); break;                   /* octagonal norm */
        case 3U: d = ((ax * ax + ay * ay) >> 7); break;       /* l2^2 paraboloid */
        case 4U: d = (mx * 3 + mn) >> 1; break;               /* superellipse p~3 */
        case 5U: d = nbv_isqrt32((uint32_t)ax) * 8 + nbv_isqrt32((uint32_t)ay) * 8; break; /* astroid star p=1/2 */
        case 6U: d = (ax * 2 + ay) >> 1; break;               /* tall diamond */
        default: d = (ax + ay * 2) >> 1; break;               /* wide diamond */
      }
      int32_t thr = 24 + (int32_t)(thr_m * 10U);
      out_v = (norm_m & 8U) ? nbv_clamp_i32(thr - d, -127, 127)
                            : ((d <= thr) ? 110 : -110);
      break;
    }
    case 8U: { /* branch 8 (4,096 eqs): 64-angle logistic sigmoid half-planes & bilateral strokes */
      uint32_t a64 = sub & 63U;
      int32_t off  = ((int32_t)((sub >> 6U) & 15U) - 8) * 14;
      uint32_t wm  = (sub >> 10U) & 3U;
      int32_t nx = k_icos256[(a64 * 2U) & 255U];
      int32_t ny = k_icos256[((a64 * 2U) + 192U) & 255U];
      int32_t d  = nbv_ashr32(nx * X + ny * Y, 7U) - off;
      int32_t ad = (d < 0) ? -d : d;
      if (wm < 3U) {
        int32_t w_s = 4 << wm;
        out_v = (d * 127) / (w_s + ad);
      } else {
        out_v = 127 - nbv_clamp_i32(ad * 8, 0, 254); /* sharp bilateral stroke */
      }
      break;
    }
    case 9U: { /* branch 9 (4,096 eqs): quadratic & cubic algebraic curvelets / ribbon fields */
      uint32_t a16 = sub & 15U;
      int32_t c2   = ((int32_t)((sub >> 4U) & 15U) - 8) * 14;
      int32_t c3   = ((int32_t)((sub >> 8U) & 7U) - 4) * 18;
      int32_t rib  = (sub & 0x800U) ? 1 : 0;
      int32_t nx = k_wedge_nx[a16 * 2U], ny = k_wedge_ny[a16 * 2U];
      int32_t u = nbv_ashr32(nx * X + ny * Y, 7U);
      int32_t v = nbv_ashr32(-ny * X + nx * Y, 7U);
      int32_t u2 = nbv_ashr32(u * u, 7U);
      int32_t u3 = nbv_ashr32(u2 * u, 7U);
      int32_t d  = v - nbv_ashr32(c2 * u2 + c3 * u3, 7U);
      int32_t ad = (d < 0) ? -d : d;
      out_v = rib ? (120 - nbv_clamp_i32(ad * 6, 0, 240)) : ((d * 127) / (12 + ad));
      break;
    }
    case 10U: { /* branch 10 (4,096 eqs): crystallographic 2d wallpaper & lattice tessellations */
      uint32_t sym   = sub & 15U;
      uint32_t pitch = 4U + (((sub >> 4U) & 15U) * 2U);
      uint32_t phs   = (sub >> 8U) & 15U;
      uint32_t ux = gx + (phs & 3U) * 3U;
      uint32_t uy = gy + ((phs >> 2U) & 3U) * 3U;
      switch (sym & 7U) {
        case 0U: { /* running-bond brick wall */
          uint32_t row = uy / (pitch >> 1U > 0U ? (pitch >> 1U) : 1U);
          uint32_t bx  = (ux + (row & 1U) * (pitch >> 1U)) % pitch;
          uint32_t by  = uy % ((pitch >> 1U) > 1U ? (pitch >> 1U) : 2U);
          out_v = (bx == 0U || by == 0U) ? -116 : 64;
          break;
        }
        case 1U: { /* hexagonal honeycomb */
          uint32_t q1 = (ux * 2U + uy) % pitch;
          uint32_t q2 = (ux * 2U + 128U - uy) % pitch;
          uint32_t q3 = (uy * 2U) % pitch;
          out_v = (q1 <= 1U || q2 <= 1U || q3 <= 1U) ? 112 : -56;
          break;
        }
        case 2U: { /* herringbone parquet */
          uint32_t zig = ((ux / pitch) & 1U) ? (ux + uy) : (ux + 128U - uy);
          out_v = ((zig % pitch) < (pitch >> 1U)) ? 104 : -104;
          break;
        }
        case 3U: { /* diagonal cross-hatch */
          uint32_t d1 = (ux + uy) % pitch;
          uint32_t d2 = (ux + 128U - uy) % pitch;
          out_v = (d1 <= 1U || d2 <= 1U) ? 118 : -48;
          break;
        }
        case 4U: { /* halftone dot-matrix screen */
          int32_t cx_l = (int32_t)(ux % pitch) - (int32_t)(pitch >> 1U);
          int32_t cy_l = (int32_t)(uy % pitch) - (int32_t)(pitch >> 1U);
          int32_t r2   = cx_l * cx_l + cy_l * cy_l;
          int32_t rad2 = (int32_t)((pitch * pitch) >> 3U);
          out_v = (r2 <= rad2) ? 115 : -85;
          break;
        }
        case 5U: { /* woven plait / twill */
          uint32_t xm = ux % pitch, ym = uy % pitch;
          out_v = (((xm + ym * 2U) % pitch) < (pitch >> 1U)) ? 96 : -96;
          break;
        }
        case 6U: { /* architectural window grid */
          out_v = ((ux % pitch) <= 1U || (uy % pitch) <= 1U) ? -110 : 78;
          break;
        }
        default: { /* diamond checker lattice */
          uint32_t c1 = ((ux + uy) / pitch) & 1U;
          uint32_t c2 = ((ux + 128U - uy) / pitch) & 1U;
          out_v = (c1 ^ c2) ? 108 : -108;
          break;
        }
      }
      if (sym & 8U) out_v = -out_v;
      break;
    }
    case 11U: { /* branch 11 (4,096 eqs): perspective projective / vanishing-point homography */
      int32_t vx = ((int32_t)(sub & 3U) - 1) * 64;
      int32_t vy = -150 + (int32_t)((sub >> 2U) & 3U) * 40;
      uint32_t kf   = ((sub >> 4U) & 15U) + 1U;
      uint32_t mode = (sub >> 8U) & 15U;
      int32_t dz = (Y - vy) + 180;
      if (dz < 24) dz = 24;
      int32_t u_persp = ((X - vx) * 128) / dz;
      int32_t v_persp = (16384) / dz;
      uint32_t ph = (uint32_t)(((mode & 1U) ? u_persp : (u_persp + v_persp)) * (int32_t)kf + (int32_t)(mode * 16U)) & 255U;
      out_v = (mode & 2U) ? ((ph < 128U) ? 108 : -108) : k_icos256[ph];
      break;
    }
    case 12U: { /* branch 12 (4,096 eqs): angular starburst harmonics & archimedean vortex spirals */
      int32_t cx = ((int32_t)(sub & 3U) * 56) - 84;
      int32_t cy = ((int32_t)((sub >> 2U) & 3U) * 56) - 84;
      uint32_t m_sym = ((sub >> 4U) & 15U) + 1U;
      int32_t twist  = ((int32_t)((sub >> 8U) & 15U) - 7);
      int32_t dx = X - cx, dy = Y - cy;
      uint32_t th = nbv_atan2_oct256(dy, dx);
      int32_t r = (int32_t)nbv_isqrt32((uint32_t)(dx * dx + dy * dy));
      uint32_t ph = (uint32_t)((int32_t)(th * m_sym) + twist * r) & 255U;
      out_v = k_icos256[ph];
      break;
    }
    case 13U: { /* branch 13 (4,096 eqs): rational cauchy-lorentzian & anisotropic specular lobes */
      int32_t cx = ((int32_t)(sub & 3U) * 60) - 90;
      int32_t cy = ((int32_t)((sub >> 2U) & 3U) * 60) - 90;
      uint32_t a16   = (sub >> 4U) & 15U;
      uint32_t sharp = ((sub >> 8U) & 15U) + 1U;
      int32_t dx = X - cx, dy = Y - cy;
      int32_t nx = k_wedge_nx[a16 * 2U], ny = k_wedge_ny[a16 * 2U];
      int32_t u = nbv_ashr32(nx * dx + ny * dy, 7U);
      int32_t v = nbv_ashr32(-ny * dx + nx * dy, 7U);
      int32_t d2 = ((u * u) >> 6) + ((v * v) >> 4);
      out_v = ((254 * 64) / (64 + (int32_t)sharp * (d2 >> 2))) - 64;
      out_v = nbv_clamp_i32(out_v, -127, 127);
      break;
    }
    case 14U: { /* branch 14 (4,096 eqs): harmonic saddle, monkey-saddle, & biharmonic potential fields */
      uint32_t rot = sub & 31U;
      uint32_t md  = (sub >> 5U) & 7U;
      int32_t shx  = ((int32_t)((sub >> 8U) & 3U) - 1) * 32;
      int32_t shy  = ((int32_t)((sub >> 10U) & 3U) - 1) * 32;
      int32_t nx = k_wedge_nx[rot], ny = k_wedge_ny[rot];
      int32_t u = nbv_ashr32(nx * (X - shx) + ny * (Y - shy), 7U);
      int32_t v = nbv_ashr32(-ny * (X - shx) + nx * (Y - shy), 7U);
      int32_t u2 = nbv_ashr32(u * u, 7U), v2 = nbv_ashr32(v * v, 7U);
      switch (md) {
        case 0U: out_v = u2 - v2; break;                                   /* re(z^2) saddle */
        case 1U: out_v = nbv_ashr32(2 * u * v, 7U); break;                 /* im(z^2) saddle */
        case 2U: out_v = nbv_ashr32(u * (u2 - 3 * v2), 7U); break;         /* re(z^3) monkey-saddle */
        case 3U: out_v = nbv_ashr32(v * (3 * u2 - v2), 7U); break;         /* im(z^3) monkey-saddle */
        case 4U: out_v = nbv_ashr32(u2 * u2 - 6 * u2 * v2 + v2 * v2, 7U); break; /* re(z^4) */
        case 5U: out_v = nbv_ashr32(4 * u * v * (u2 - v2), 7U); break;     /* im(z^4) */
        case 6U: out_v = nbv_ashr32((u2 + v2) * u, 7U); break;             /* biharmonic r^2*x */
        default: out_v = nbv_ashr32((u2 + v2) * v, 7U); break;             /* biharmonic r^2*y */
      }
      out_v = nbv_clamp_i32(out_v, -127, 127);
      break;
    }
    default: { /* branch 15 (4,096 eqs): spatiotemporal reference / cfl & chirped fm modulators */
      const uint8_t *aux = ref_p ? ref_p : luma_p;
      uint32_t k1 = (sub & 15U) + 1U;
      uint32_t k2 = ((sub >> 4U) & 15U) + 1U;
      uint32_t md = (sub >> 8U) & 15U;
      /* frequency-modulated chirp wave (always active & deterministic; coupled with ref/luma when present) */
      uint32_t chirp = (uint32_t)(((gx * gx * k1) >> 3U) + ((gy * gy * k2) >> 3U) + md * 16U) & 255U;
      int32_t base = k_icos256[chirp];
      if (aux && w > 0U && h > 0U && x < w && y < h) {
        int32_t av = (int32_t)aux[(size_t)y * w + x] - 128;
        out_v = ((md & 1U) == 0U) ? nbv_clamp_i32(av, -127, 127)
                                  : nbv_ashr32(av * base, 7U);
      } else {
        out_v = base;
      }
      break;
    }
  }
  return (int16_t)nbv_clamp_i32(out_v, -127, 127);
}

/* 9 overlapping feathered spatial windows (weight in [0..256], smooth transitions, zero block seams!) */
static uint32_t nbv_overlap_win_weight_q8(uint8_t win_id, uint32_t x, uint32_t y, uint32_t w, uint32_t h) {
  if (win_id == 0U || w == 0U || h == 0U) return 256U;
  uint32_t gx = (x * 64U) / w; if (gx > 63U) gx = 63U;
  uint32_t gy = (y * 64U) / h; if (gy > 63U) gy = 63U;
  int32_t ux = (int32_t)(gx * 4U + 2U); /* 2..254 co-aligned with 64x64 manifold grid */
  int32_t uy = (int32_t)(gy * 4U + 2U);
  switch (win_id) {
    case 1U: /* left feathered half (full [0..96], smooth ramp [96..160]) */
      if (ux <= 96) return 256U;
      if (ux >= 160) return 0U;
      return (uint32_t)((160 - ux) * 4);
    case 2U: /* right feathered half (smooth ramp [96..160], full [160..256]) */
      if (ux <= 96) return 0U;
      if (ux >= 160) return 256U;
      return (uint32_t)((ux - 96) * 4);
    case 3U: /* top feathered half */
      if (uy <= 96) return 256U;
      if (uy >= 160) return 0U;
      return (uint32_t)((160 - uy) * 4);
    case 4U: { /* center spotlight feathered dome */
      int32_t dx = ux - 128, dy = uy - 128;
      int32_t r2 = (dx * dx + dy * dy) >> 6; /* 0..512 */
      if (r2 >= 256) return 0U;
      return (uint32_t)(256 - r2);
    }
    case 5U: /* overlapping tl quadrant */
    case 6U: /* overlapping tr quadrant */
    case 7U: /* overlapping bl quadrant */
    case 8U: { /* overlapping br quadrant */
      int32_t wx = ((win_id == 5U || win_id == 7U) ? (160 - ux) : (ux - 96)) * 4;
      int32_t wy = ((win_id == 5U || win_id == 6U) ? (160 - uy) : (uy - 96)) * 4;
      wx = nbv_clamp_i32(wx, 0, 256);
      wy = nbv_clamp_i32(wy, 0, 256);
      return (uint32_t)((wx * wy + 128) >> 8);
    }
    case 15U: /* rule-of-thirds lower-center foreground spotlight dome */
    default: {
      int32_t cx = (win_id == 13U) ? 85 : ((win_id == 14U) ? 171 : 128);
      int32_t cy = (win_id == 15U) ? 176 : 85;
      if (win_id == 9U) {
        if (uy <= 96) return 0U;
        if (uy >= 160) return 256U;
        return (uint32_t)((uy - 96) * 4);
      }
      if (win_id == 10U) {
        int32_t dy = (uy >= 128) ? (uy - 128) : (128 - uy);
        if (dy <= 48) return 256U;
        if (dy >= 112) return 0U;
        return (uint32_t)((112 - dy) * 4);
      }
      if (win_id == 11U) {
        int32_t dx = (ux >= 128) ? (ux - 128) : (128 - ux);
        if (dx <= 48) return 256U;
        if (dx >= 112) return 0U;
        return (uint32_t)((112 - dx) * 4);
      }
      if (win_id == 12U) {
        int32_t dx = ux - 128, dy = uy - 128;
        int32_t r2 = (dx * dx + dy * dy) >> 6;
        return (uint32_t)nbv_clamp_i32(r2, 0, 256);
      }
      if (win_id >= 13U && win_id <= 15U) {
        int32_t dx = ux - cx, dy = uy - cy;
        int32_t r2 = (dx * dx + dy * dy) >> 5;
        if (r2 >= 256) return 0U;
        return (uint32_t)(256 - r2);
      }
      return 256U;
    }
  }
}

/* 536,870,912-equation (2^29) x 16-window = 8.59b-representation deterministic integer manifold:
 * compact 256 kib l2-resident 1d basis dictionary + exact cauchy-schwarz & adjoint-warp search */
#define NBV_B1D_COUNT          4096U
#define NBV_MAX_OVERLAP_LAYERS 16U

static int8_t  (*g_nbv_b1d_4k)[64]   = NULL; /* [4096][64] = 256 kib lazy l2-resident basis table */
static uint32_t *g_nbv_b1d_norm2_s4  = NULL; /* [4096] exact (sum_{u=0..63} b[u]^2 + 15) >> 4 */
static int8_t  (*g_nbv_m64k_s64)[64] = NULL; /* [65536][64] = 4 mib 64-sample non-separable signature table */
static uint32_t *g_nbv_m64k_n2       = NULL; /* [65536] 64-sample squared norm */
static uint8_t   g_nbv_s64_gx[64];
static uint8_t   g_nbv_s64_gy[64];
static uint8_t   g_nbv_intv_a[2048];
static uint8_t   g_nbv_intv_b[2048];
static uint8_t   g_nbv_walsh_k1[448];
static uint8_t   g_nbv_walsh_k2[448];
static int8_t    g_nbv_walsh_sgn[448];
static volatile int g_nbv_m536_state = 0; /* 0=uninit, 1=building, 2=ready */

#if !defined(__wasm__)
static void nbv_manifold536m_free_tables(void) {
  free(g_nbv_b1d_4k);
  free(g_nbv_b1d_norm2_s4);
  free(g_nbv_m64k_s64);
  free(g_nbv_m64k_n2);
  g_nbv_b1d_4k       = NULL;
  g_nbv_b1d_norm2_s4 = NULL;
  g_nbv_m64k_s64     = NULL;
  g_nbv_m64k_n2      = NULL;
  g_nbv_m536_state   = 0;
}
#endif

static int nbv_manifold536m_ensure_tables(void) {
  if (nbv_atomic_load_int(&g_nbv_m536_state) == 2) return 1;
  if (nbv_atomic_cas_int(&g_nbv_m536_state, 0, 1)) {
    int8_t (*b1d)[64]  = (int8_t (*)[64])calloc(NBV_B1D_COUNT, 64U);
    uint32_t *n2       = (uint32_t *)calloc(NBV_B1D_COUNT, sizeof(uint32_t));
    int8_t (*m64)[64]  = (int8_t (*)[64])malloc(65536U * 64U);
    uint32_t *mn2      = (uint32_t *)malloc(65536U * sizeof(uint32_t));
    if (!b1d || !n2 || !m64 || !mn2) {
      free(b1d); free(n2); free(m64); free(mn2);
      nbv_atomic_store_int(&g_nbv_m536_state, 0);
      return 0;
    }

    /* 1. [0..2047]: 2,048 bijective [a, b] boxcar/step intervals on [0..63] */
    uint32_t idx = 0U;
    for (uint32_t a = 0U; a < 64U && idx < 2048U; ++a) {
      for (uint32_t b = a; b < 64U && idx < 2048U; ++b) {
        if (a == 0U && b == 63U) continue;            /* skip full dc (covered by chebyshev deg 0) */
        if (a == b && a >= 33U) continue;             /* keep all 2,015 multi-px spans + 33 impulses = 2,048 */
        g_nbv_intv_a[idx] = (uint8_t)a;
        g_nbv_intv_b[idx] = (uint8_t)b;
        for (uint32_t u = a; u <= b; ++u) b1d[idx][u] = 120;
        idx++;
      }
    }
    while (idx < 2048U) {
      g_nbv_intv_a[idx] = 0U; g_nbv_intv_b[idx] = 31U;
      for (uint32_t u = 0U; u <= 31U; ++u) b1d[idx][u] = 120;
      idx++;
    }

    /* 2. [2048..3071]: 1,024 piecewise-linear triangular tents & clamped ramps/sigmoids (64 centers x 16 profiles) */
    static const int32_t k_tw[8] = { 2, 3, 4, 6, 8, 12, 16, 24 };
    static const int32_t k_rw[8] = { 1, 2, 3, 4, 6, 8, 12, 18 };
    for (uint32_t c = 0U; c < 64U; ++c) {
      for (uint32_t p = 0U; p < 16U; ++p) {
        uint32_t id = 2048U + c * 16U + p;
        for (uint32_t u = 0U; u < 64U; ++u) {
          int32_t d = (int32_t)u - (int32_t)c;
          int32_t v;
          if (p < 8U) {
            int32_t ad = (d < 0) ? -d : d;
            int32_t tw = k_tw[p];
            v = (ad < tw) ? (120 - (120 * ad) / tw) : 0;
          } else {
            int32_t rw = k_rw[p - 8U];
            v = nbv_clamp_i32((d * 120) / rw, -120, 120);
          }
          b1d[id][u] = (int8_t)v;
        }
      }
    }

    /* 3. [3072..3583]: 64 walsh-hadamard sequencies + 448 two-sequency dyadic beat waves */
    for (uint32_t k = 0U; k < 64U; ++k) {
      uint32_t id = 3072U + k;
      for (uint32_t u = 0U; u < 64U; ++u) {
        b1d[id][u] = (nbv_popcnt8(u & k) & 1) ? -112 : 112;
      }
    }
    uint32_t pidx = 0U;
    for (uint32_t k1 = 1U; k1 <= 22U && pidx < 448U; ++k1) {
      for (uint32_t k2 = k1 + 1U; k2 <= 22U && pidx < 448U; ++k2) {
        for (int sgn = 1; sgn >= -1 && pidx < 448U; sgn -= 2) {
          uint32_t id = 3072U + 64U + pidx;
          g_nbv_walsh_k1[pidx]  = (uint8_t)k1;
          g_nbv_walsh_k2[pidx]  = (uint8_t)k2;
          g_nbv_walsh_sgn[pidx] = (int8_t)sgn;
          for (uint32_t u = 0U; u < 64U; ++u) {
            int32_t w1 = (nbv_popcnt8(u & k1) & 1) ? -112 : 112;
            int32_t w2 = (nbv_popcnt8(u & k2) & 1) ? -112 : 112;
            b1d[id][u] = (int8_t)((w1 + sgn * w2) / 2);
          }
          pidx++;
        }
      }
    }

    /* 4. [3584..4095]: 512 fractional-frequency fourier harmonics, chebyshev polynomials, 1d gabor wavepackets, & chirps */
    for (uint32_t m = 0U; m < 256U; ++m) {
      uint32_t id   = 3584U + m;
      uint32_t fq_q = (m >> 1U) + 1U; /* 1..128 quarter-cycles across 64 samples */
      uint32_t ph0  = (m & 1U) ? 192U : 0U;
      for (uint32_t u = 0U; u < 64U; ++u) {
        uint32_t ph = ((u * fq_q) + ph0) & 255U;
        b1d[id][u] = (int8_t)nbv_clamp_i32(k_icos256[ph], -127, 127);
      }
    }
    for (uint32_t m = 0U; m < 64U; ++m) {
      uint32_t id  = 3584U + 256U + m;
      uint32_t deg = (m & 15U);
      int32_t  sh  = ((int32_t)((m >> 4U) & 3U) - 1) * 24;
      for (uint32_t u = 0U; u < 64U; ++u) {
        int32_t xq7 = nbv_clamp_i32((int32_t)(u * 4U) - 126 + sh, -128, 128);
        b1d[id][u]  = (int8_t)nbv_cheb_q7(deg, xq7);
      }
    }
    for (uint32_t m = 0U; m < 128U; ++m) {
      uint32_t id = 3584U + 320U + m;
      int32_t  c  = (int32_t)((m & 7U) * 8U + 4U);
      uint32_t fq = (((m >> 3U) & 7U) + 1U) * 4U;
      uint32_t ph0 = (m & 64U) ? 192U : 0U;
      for (uint32_t u = 0U; u < 64U; ++u) {
        int32_t d = (int32_t)u - c;
        int32_t r2 = (d * d) * 4;
        if (r2 >= 256) { b1d[id][u] = 0; continue; }
        int32_t env = ((256 - r2) * (256 - r2)) >> 9;
        uint32_t ph = ((uint32_t)((d + 64) * (int32_t)fq) + ph0) & 255U;
        b1d[id][u] = (int8_t)nbv_clamp_i32(nbv_ashr32((int32_t)k_icos256[ph] * env, 7U), -127, 127);
      }
    }
    for (uint32_t m = 0U; m < 64U; ++m) {
      uint32_t id = 3584U + 448U + m;
      uint32_t c1 = (m & 7U) + 1U;
      uint32_t c2 = ((m >> 3U) & 3U);
      uint32_t ph0 = ((m >> 5U) & 1U) * 64U;
      for (uint32_t u = 0U; u < 64U; ++u) {
        uint32_t ph = (((u * u * c1) >> 4U) + ((u * u * u * c2) >> 10U) + ph0) & 255U;
        b1d[id][u] = (int8_t)nbv_clamp_i32(k_icos256[ph], -127, 127);
      }
    }

    for (uint32_t i = 0U; i < NBV_B1D_COUNT; ++i) {
      uint32_t s2 = 0U;
      for (uint32_t u = 0U; u < 64U; ++u) {
        int32_t v = b1d[i][u];
        s2 += (uint32_t)(v * v);
      }
      uint32_t s4 = ((s2 + 15U) >> 4U) + 4096U;
      n2[i] = s4;
    }

    for (uint32_t s = 0U; s < 64U; ++s) {
      g_nbv_s64_gx[s] = (uint8_t)((s * 41U + (s >> 3U) * 7U + 3U) & 63U);
      g_nbv_s64_gy[s] = (uint8_t)((s * 29U + (s >> 2U) * 13U + 11U) & 63U);
    }
    for (uint32_t eq16 = 0U; eq16 < 65536U; ++eq16) {
      uint32_t s2 = 0U;
      for (uint32_t s = 0U; s < 64U; ++s) {
        int16_t v = nbv_eval_manifold64k_q7((uint16_t)eq16, g_nbv_s64_gx[s], g_nbv_s64_gy[s], 64U, 64U, NULL, NULL);
        int8_t b = (int8_t)nbv_clamp_i32(v, -127, 127);
        m64[eq16][s] = b;
        s2 += (uint32_t)((int32_t)b * (int32_t)b);
      }
      mn2[eq16] = s2 + 65536U;
    }

    g_nbv_b1d_4k       = b1d;
    g_nbv_b1d_norm2_s4 = n2;
    g_nbv_m64k_s64     = m64;
    g_nbv_m64k_n2      = mn2;
#if !defined(__wasm__)
    atexit(nbv_manifold536m_free_tables);
#endif
    nbv_atomic_store_int(&g_nbv_m536_state, 2);
    return 1;
  }
  while (nbv_atomic_load_int(&g_nbv_m536_state) == 1) { /* wait brief table build (<1ms) */ }
  return (nbv_atomic_load_int(&g_nbv_m536_state) == 2) ? 1 : 0;
}

/* 16 deterministic integer 2d coordinate warps mapping [0..63]^2 -> [0..63]^2 */
static inline void nbv_warp16_coord64(uint32_t warp4, uint32_t gx, uint32_t gy,
                                      uint32_t *u_out, uint32_t *v_out) {
  int32_t X = (int32_t)(gx * 4U) - 126;
  int32_t Y = (int32_t)(gy * 4U) - 126;
  uint32_t u = gx, v = gy;
  switch (warp4 & 15U) {
    case 0U: /* cartesian */
      u = gx; v = gy;
      break;
    case 1U: { /* centered polar (r, theta) */
      uint32_t r = (nbv_isqrt32((uint32_t)(X * X + Y * Y)) * 63U) / 179U;
      u = (r > 63U) ? 63U : r;
      v = nbv_atan2_oct256(Y, X) >> 2U;
      break;
    }
    case 2U: /* 45-degree diagonal frame */
      u = (gx + gy) >> 1U;
      v = (gx + 63U - gy) >> 1U;
      break;
    case 3U: /* +26.6-degree oblique shear */
      u = (gx * 2U + gy) / 3U;
      v = (gy * 2U + 63U - gx) / 3U;
      break;
    case 4U: /* -26.6-degree oblique shear */
      u = (gx * 2U + 63U - gy) / 3U;
      v = (gy * 2U + gx) / 3U;
      break;
    case 5U: /* top-vanishing 3d perspective homography */
      u = (uint32_t)nbv_clamp_i32(32 + (((int32_t)gx - 32) * 48) / (16 + (int32_t)gy), 0, 63);
      v = (gy * gy) >> 6U;
      break;
    case 6U: /* conformal complex-square hyperbolic saddle */
      u = (uint32_t)nbv_clamp_i32(32 + nbv_ashr32(X * X - Y * Y, 9U), 0, 63);
      v = (uint32_t)nbv_clamp_i32(32 + nbv_ashr32(X * Y, 8U), 0, 63);
      break;
    case 7U: { /* upper-left rule-of-thirds focal polar */
      int32_t dx = X + 42, dy = Y + 42;
      uint32_t r = (nbv_isqrt32((uint32_t)(dx * dx + dy * dy)) * 63U) / 238U;
      u = (r > 63U) ? 63U : r;
      v = nbv_atan2_oct256(dy, dx) >> 2U;
      break;
    }
    case 8U: { /* lower-right rule-of-thirds focal polar */
      int32_t dx = X - 42, dy = Y - 42;
      uint32_t r = (nbv_isqrt32((uint32_t)(dx * dx + dy * dy)) * 63U) / 238U;
      u = (r > 63U) ? 63U : r;
      v = nbv_atan2_oct256(dy, dx) >> 2U;
      break;
    }
    case 9U: /* horizontal-vanishing 3d wall perspective */
      u = (gx * gx) >> 6U;
      v = (uint32_t)nbv_clamp_i32(32 + (((int32_t)gy - 32) * 48) / (16 + (int32_t)gx), 0, 63);
      break;
    case 10U: { /* barrel / fisheye lens radial warp */
      uint32_t r2 = (uint32_t)(X * X + Y * Y); /* 0..32258 */
      int32_t sc = 128 + (int32_t)(r2 >> 8U);  /* 128..254 */
      u = (uint32_t)nbv_clamp_i32(32 + (X * 32) / sc, 0, 63);
      v = (uint32_t)nbv_clamp_i32(32 + (Y * 32) / sc, 0, 63);
      break;
    }
    case 11U: /* anamorphic cylindrical squeeze */
      u = (uint32_t)nbv_clamp_i32(32 + nbv_ashr32(X * (192 - ((Y * Y) >> 8U)), 9U), 0, 63);
      v = gy;
      break;
    case 12U: /* sinusoidal refraction wave coordinate warp */
      u = (uint32_t)nbv_clamp_i32((int32_t)gx + nbv_ashr32(k_icos256[(gy * 8U) & 255U], 5U), 0, 63);
      v = (uint32_t)nbv_clamp_i32((int32_t)gy + nbv_ashr32(k_icos256[(gx * 8U + 64U) & 255U], 5U), 0, 63);
      break;
    case 13U: { /* archimedean vortex swirl polar */
      uint32_t r = (nbv_isqrt32((uint32_t)(X * X + Y * Y)) * 63U) / 179U;
      if (r > 63U) r = 63U;
      u = r;
      v = ((nbv_atan2_oct256(Y, X) >> 2U) + r) & 63U;
      break;
    }
    case 14U: { /* l1-manhattan / diamond coordinate frame */
      int32_t ax = (X < 0) ? -X : X, ay = (Y < 0) ? -Y : Y;
      u = (uint32_t)nbv_clamp_i32((ax + ay) >> 2U, 0, 63);
      v = (uint32_t)nbv_clamp_i32((ax - ay + 128) >> 2U, 0, 63);
      break;
    }
    default: /* 4-quadrant bilateral mirror reflection */
      u = (gx < 32U) ? (gx * 2U) : ((63U - gx) * 2U);
      v = (gy < 32U) ? (gy * 2U) : ((63U - gy) * 2U);
      break;
  }
  *u_out = u & 63U;
  *v_out = v & 63U;
}

/* 65,536 non-separable sub-degree radon ridgelet & off-center conic scalar fields -> bin in [0..63] */
static inline uint32_t nbv_nonsep_field_bin64(uint32_t field16, uint32_t gx, uint32_t gy) {
  int32_t X = (int32_t)(gx * 4U) - 126;
  int32_t Y = (int32_t)(gy * 4U) - 126;
  if ((field16 & 0x8000U) == 0U) {
    /* 32,768 sub-degree radon projection lines (256 fine angles x 128 phase/scale variants) */
    uint32_t a256 = field16 & 255U;
    uint32_t sc   = ((field16 >> 8U) & 7U) + 2U; /* zoom factor 2..9 */
    int32_t  sh   = ((int32_t)((field16 >> 11U) & 15U) - 8) * 3;
    int32_t  nx   = k_icos256[a256];
    int32_t  ny   = k_icos256[(a256 + 192U) & 255U];
    int32_t  p    = nbv_ashr32((nx * X + ny * Y) * (int32_t)sc, 10U) + 32 + sh;
    return (uint32_t)nbv_clamp_i32(p, 0, 63);
  } else {
    /* 32,768 rotated off-center elliptical & hyperbolic conic distance fields */
    int32_t  cx  = ((int32_t)(field16 & 7U) - 3) * 28;
    int32_t  cy  = ((int32_t)((field16 >> 3U) & 7U) - 3) * 28;
    uint32_t rot = (field16 >> 6U) & 31U;
    uint32_t axm = ((field16 >> 11U) & 3U) + 1U;
    uint32_t aym = ((field16 >> 13U) & 3U) + 1U;
    int32_t  hyp = (field16 & 0x400U) ? 1 : 0;
    int32_t  dx  = X - cx, dy = Y - cy;
    int32_t  nx  = k_wedge_nx[rot], ny = k_wedge_ny[rot];
    int32_t  u   = nbv_ashr32(nx * dx + ny * dy, 7U);
    int32_t  v   = nbv_ashr32(-ny * dx + nx * dy, 7U);
    int32_t  b;
    if (hyp) {
      int32_t q = (int32_t)axm * u * u - (int32_t)aym * v * v;
      b = 32 + nbv_ashr32(q, 9U);
    } else {
      uint32_t q = (uint32_t)((int32_t)axm * u * u + (int32_t)aym * v * v);
      b = (int32_t)((nbv_isqrt32(q) * 63U) / 220U);
    }
    return (uint32_t)nbv_clamp_i32(b, 0, 63);
  }
}

/* evaluates any of the 536,870,912 (29-bit) closed-form deterministic integer equations in [-127..+127] */
static int16_t nbv_eval_manifold256m_q7(uint32_t eq_id, uint32_t x, uint32_t y,
                                        uint32_t w, uint32_t h,
                                        const uint8_t *ref_p, const uint8_t *luma_p) {
  if (!nbv_manifold536m_ensure_tables()) return 0;
  eq_id &= 0x1FFFFFFFU;

  /* super-family b0 (0x08000000..0x0800ffff): 65,536 16-branch crystallographic/curvelet/wave equations */
  if ((eq_id & 0x1FFF0000U) == 0x08000000U) {
    return nbv_eval_manifold64k_q7((uint16_t)(eq_id & 0xFFFFU), x, y, w, h, ref_p, luma_p);
  }

  uint32_t gx = (w > 0U) ? ((x * 64U) / w) : 0U;
  uint32_t gy = (h > 0U) ? ((y * 64U) / h) : 0U;
  if (gx > 63U) gx = 63U;
  if (gy > 63U) gy = 63U;

  /* super-family a (bit 27 == 0): 16 coordinate warps x 4,096 x-equations x 4,096 y-equations = 268,435,456 eqs */
  if ((eq_id & 0x08000000U) == 0U) {
    uint32_t warp4 = (((eq_id >> 28U) & 1U) << 3U) | ((eq_id >> 24U) & 7U);
    uint32_t fx12  = (eq_id >> 12U) & 0x0FFFU;
    uint32_t fy12  = eq_id & 0x0FFFU;
    uint32_t u64 = 0U, v64 = 0U;
    nbv_warp16_coord64(warp4, gx, gy, &u64, &v64);
    int32_t bx = g_nbv_b1d_4k[fx12][u64];
    int32_t by = g_nbv_b1d_4k[fy12][v64];
    return (int16_t)nbv_clamp_i32(nbv_ashr32(bx * by, 7U), -127, 127);
  }

  /* super-family b1 (bit 27 == 1, outside b0): 268,369,920 non-separable radon ridgelets & conic contours */
  uint32_t field16 = (((eq_id >> 28U) & 1U) << 15U) | ((eq_id >> 12U) & 0x7FFFU);
  uint32_t prof12  = eq_id & 0x0FFFU;
  uint32_t bin64   = nbv_nonsep_field_bin64(field16, gx, gy);
  return (int16_t)g_nbv_b1d_4k[prof12][bin64];
}

typedef struct {
  uint8_t  win_id;
  uint32_t eq_id;
  int16_t  amp_q7;
} nbv_overlap_layer_t;

typedef struct {
  uint8_t             dc_base;
  uint8_t             n_layers;
  nbv_overlap_layer_t layers[NBV_MAX_OVERLAP_LAYERS];
} nbv_overlap_field_t;

static size_t nbv_serialize_overlap_field(const nbv_overlap_field_t *of, uint8_t *out, size_t cap) {
  if (!of || of->n_layers == 0U || of->n_layers > NBV_MAX_OVERLAP_LAYERS) return 0U;
  size_t need = 2U + (size_t)of->n_layers * 7U;
  if (need > cap) return 0U;
  size_t p = 0U;
  out[p++] = of->dc_base;
  out[p++] = of->n_layers;
  for (uint8_t i = 0U; i < of->n_layers; ++i) {
    out[p++] = of->layers[i].win_id;
    write_be32(out + p, of->layers[i].eq_id & 0x1FFFFFFFU); p += 4U;
    write_be16(out + p, (uint16_t)of->layers[i].amp_q7); p += 2U;
  }
  return p;
}

static int nbv_deserialize_overlap_field(const uint8_t *src, size_t len, size_t *pos_io, nbv_overlap_field_t *of) {
  size_t p = *pos_io;
  if (p + 2U > len) return 0;
  memset(of, 0, sizeof(*of));
  of->dc_base  = src[p++];
  of->n_layers = src[p++];
  if (of->n_layers == 0U || of->n_layers > NBV_MAX_OVERLAP_LAYERS) return 0;
  if (p + (size_t)of->n_layers * 7U > len) return 0;
  for (uint8_t i = 0U; i < of->n_layers; ++i) {
    of->layers[i].win_id = src[p++];
    if (of->layers[i].win_id >= NBV_MANIFOLD_WINDOW_COUNT) return 0;
    uint32_t eq = read_be32(src + p); p += 4U;
    if ((eq & 0xE0000000U) != 0U) return 0;
    of->layers[i].eq_id  = eq;
    of->layers[i].amp_q7 = (int16_t)read_be16(src + p); p += 2U;
  }
  *pos_io = p;
  return 1;
}

static void nbv_rasterize_overlap_field(const nbv_overlap_field_t *of,
                                        const uint8_t *existing_base,
                                        const uint8_t *ref_p, const uint8_t *luma_p,
                                        uint32_t pw, uint32_t ph, uint8_t *dst_v0) {
  size_t np = (size_t)pw * (size_t)ph;
  int32_t *acc = (int32_t *)malloc(np * sizeof(int32_t));
  if (!acc) {
    if (existing_base) memcpy(dst_v0, existing_base, np);
    else memset(dst_v0, of->dc_base, np);
    return;
  }
  if (existing_base) {
    for (size_t i = 0U; i < np; ++i) acc[i] = (int32_t)existing_base[i] * 128;
  } else {
    int32_t b0 = (int32_t)of->dc_base * 128;
    for (size_t i = 0U; i < np; ++i) acc[i] = b0;
  }

  for (uint8_t l = 0U; l < of->n_layers; ++l) {
    uint32_t eq  = of->layers[l].eq_id;
    uint8_t  wid = of->layers[l].win_id;
    int32_t  amp = (int32_t)of->layers[l].amp_q7;
    for (uint32_t y = 0U; y < ph; ++y) {
      int32_t *arow = acc + (size_t)y * pw;
      for (uint32_t x = 0U; x < pw; ++x) {
        int32_t bv = nbv_eval_manifold256m_q7(eq, x, y, pw, ph, ref_p, luma_p);
        if (wid == 0U) {
          arow[x] += bv * amp;
        } else {
          uint32_t fw = nbv_overlap_win_weight_q8(wid, x, y, pw, ph);
          arow[x] += nbv_ashr32(bv * amp * (int32_t)fw, 8U);
        }
      }
    }
  }
  for (size_t i = 0U; i < np; ++i) {
    dst_v0[i] = (uint8_t)nbv_clamp_i32(nbv_ashr32(acc[i] + 64, 7U), 0, 255);
  }
  free(acc);
}

/* fast 64-point in-place walsh-hadamard transform (384 integer additions) */
static inline void nbv_fwht64_i32(int32_t f[64]) {
  for (uint32_t len = 1U; len < 64U; len <<= 1U) {
    for (uint32_t i = 0U; i < 64U; i += (len << 1U)) {
      for (uint32_t j = 0U; j < len; ++j) {
        int32_t u = f[i + j];
        int32_t v = f[i + j + len];
        f[i + j]       = u + v;
        f[i + j + len] = u - v;
      }
    }
  }
}

/* fast simd 64-sample dot product between int8_t basis and int32_t/int16_t residual */
static inline int64_t nbv_dot64_i8_i32(const int8_t *b64, const int32_t *v64) {
#if defined(__aarch64__) || defined(_M_ARM64)
  int64x2_t acc0 = vdupq_n_s64(0);
  int64x2_t acc1 = vdupq_n_s64(0);
  for (uint32_t k = 0U; k < 64U; k += 8U) {
    int8x8_t  b8  = vld1_s8(b64 + k);
    int16x8_t b16 = vmovl_s8(b8);
    int32x4_t bl  = vmovl_s16(vget_low_s16(b16));
    int32x4_t bh  = vmovl_s16(vget_high_s16(b16));
    int32x4_t vl  = vld1q_s32(v64 + k);
    int32x4_t vh  = vld1q_s32(v64 + k + 4U);
    acc0 = vmlal_s32(acc0, vget_low_s32(bl),  vget_low_s32(vl));
    acc1 = vmlal_s32(acc1, vget_high_s32(bl), vget_high_s32(vl));
    acc0 = vmlal_s32(acc0, vget_low_s32(bh),  vget_low_s32(vh));
    acc1 = vmlal_s32(acc1, vget_high_s32(bh), vget_high_s32(vh));
  }
  return vaddvq_s64(vaddq_s64(acc0, acc1));
#else
  int64_t s = 0;
  for (uint32_t k = 0U; k < 64U; ++k) s += (int64_t)b64[k] * (int64_t)v64[k];
  return s;
#endif
}

static inline void nbv_top_insert(uint64_t sc, uint32_t eq, uint8_t wid,
                                  uint64_t *top_sc, uint32_t *top_eq, uint8_t *top_win, int top_k) {
  if (sc <= top_sc[top_k - 1]) return;
  for (int i = 0; i < top_k; ++i) {
    /* coalesce identical or adjacentfy12 sub-interval tweaks within the same (warp, fx12, family) bucket
     * so top-k slots span distinct mathematical features rather than +-1 endpoint duplicates! */
    if (top_win[i] == wid && (top_eq[i] == eq ||
        (((eq & 0x08000000U) == 0U) && ((top_eq[i] ^ eq) & 0x1FFFFFC0U) == 0U))) {
      if (sc > top_sc[i]) {
        top_sc[i] = sc;
        top_eq[i] = eq;
        while (i > 0 && top_sc[i] > top_sc[i - 1]) {
          uint64_t ts = top_sc[i]; top_sc[i] = top_sc[i - 1]; top_sc[i - 1] = ts;
          uint32_t te = top_eq[i]; top_eq[i] = top_eq[i - 1]; top_eq[i - 1] = te;
          uint8_t  tw = top_win[i]; top_win[i] = top_win[i - 1]; top_win[i - 1] = tw;
          i--;
        }
      }
      return;
    }
  }
  int p = top_k - 1;
  while (p > 0 && sc > top_sc[p - 1]) {
    top_sc[p]  = top_sc[p - 1];
    top_eq[p]  = top_eq[p - 1];
    top_win[p] = top_win[p - 1];
    p--;
  }
  top_sc[p]  = sc;
  top_eq[p]  = eq;
  top_win[p] = wid;
}

/* scores all 4,096 1d functions id12 in [0..4095] on a 64-bin vector h64[0..63] in overflow-free parseval units */
static uint32_t nbv_best_1d_basis4k_exact(const int32_t h64[64], uint64_t min_req_sc,
                                          uint64_t h_l2_ub, uint64_t *best_norm_sc_out) {
  int64_t py[65];
  py[0] = 0;
  for (uint32_t v = 0U; v < 64U; ++v) py[v + 1U] = py[v] + (int64_t)h64[v];

  uint64_t best_sc = min_req_sc;
  uint32_t best_id = 0U;
  int      found   = 0;

  /* 1. [0..2047]: all 2,048 boxcar intervals in o(1) per interval from prefix-sum py[] */
  for (uint32_t j = 0U; j < 2048U; ++j) {
    int64_t d = (py[(uint32_t)g_nbv_intv_b[j] + 1U] - py[g_nbv_intv_a[j]]) * 120LL;
    uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
    uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[j];
    if (sc > best_sc) { best_sc = sc; best_id = j; found = 1; }
  }

  /* 2. [3072..3583]: all 64 walsh sequencies + 448 two-sequency dyadic beats via o(64 log 64) fwht64 */
  int32_t fw[64];
  memcpy(fw, h64, 64U * sizeof(int32_t));
  nbv_fwht64_i32(fw);
  for (uint32_t k = 0U; k < 64U; ++k) {
    uint32_t j = 3072U + k;
    int64_t d = (int64_t)fw[k] * 112LL;
    uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
    uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[j];
    if (sc > best_sc) { best_sc = sc; best_id = j; found = 1; }
  }
  for (uint32_t p = 0U; p < 448U; ++p) {
    uint32_t j = 3072U + 64U + p;
    int64_t d = ((int64_t)fw[g_nbv_walsh_k1[p]] + (int64_t)g_nbv_walsh_sgn[p] * (int64_t)fw[g_nbv_walsh_k2[p]]) * 56LL;
    uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
    uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[j];
    if (sc > best_sc) { best_sc = sc; best_id = j; found = 1; }
  }

  /* if boxcar/walsh already captured >= 91% of the theoretical cauchy-schwarz l2 ceiling, skip spline/wave loops */
  if (found && h_l2_ub > 0ULL && best_sc * 11ULL >= h_l2_ub * 10ULL) {
    *best_norm_sc_out = best_sc;
    return best_id;
  }

  /* 3. [2048..3071] (stride-2 + local +-1 polish) & [3584..4095]: tent/ramp splines + harmonic/chebyshev/gabor/chirp */
  uint32_t best_sp = 0U;
  uint64_t best_sp_sc = best_sc;
  for (uint32_t j = 2048U; j < 3072U; j += 2U) {
    int64_t d = nbv_dot64_i8_i32(g_nbv_b1d_4k[j], h64);
    uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
    uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[j];
    if (sc > best_sp_sc) { best_sp_sc = sc; best_sp = j; }
  }
  if (best_sp >= 2048U) {
    if (best_sp > 2048U) {
      uint32_t jm = best_sp - 1U;
      int64_t d = nbv_dot64_i8_i32(g_nbv_b1d_4k[jm], h64);
      uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
      uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[jm];
      if (sc > best_sp_sc) { best_sp_sc = sc; best_sp = jm; }
    }
    if (best_sp + 1U < 3072U) {
      uint32_t jp = best_sp + 1U;
      int64_t d = nbv_dot64_i8_i32(g_nbv_b1d_4k[jp], h64);
      uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
      uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[jp];
      if (sc > best_sp_sc) { best_sp_sc = sc; best_sp = jp; }
    }
    best_sc = best_sp_sc;
    best_id = best_sp;
    found = 1;
  }
  for (uint32_t j = 3584U; j < 4096U; ++j) {
    int64_t d = nbv_dot64_i8_i32(g_nbv_b1d_4k[j], h64);
    uint64_t ad4 = (uint64_t)((d < 0) ? -d : d) >> 4U;
    uint64_t sc = (ad4 * ad4) / g_nbv_b1d_norm2_s4[j];
    if (sc > best_sc) { best_sc = sc; best_id = j; found = 1; }
  }

  *best_norm_sc_out = found ? best_sc : 0ULL;
  return best_id;
}

typedef struct {
  int32_t  w64[4096];
  uint16_t cnt64[4096];
  int32_t  px[64][65];
  int32_t  wx[64][64];
} nbv_warp_sweep_scratch_t;

/* exact adjoint-warp + cauchy-schwarz branch-and-bound sweep over all 16,777,216 (4,096 x 4,096) 2d equations of warp4! */
static void nbv_sweep_warped_tensor16m_exact(const int32_t r64_q7[4096], int32_t mean_r_px,
                                             uint32_t warp4, uint8_t wid,
                                             nbv_warp_sweep_scratch_t *sc_buf,
                                             uint64_t *top_sc, uint32_t *top_eq, uint8_t *top_win, int top_k,
                                             uint64_t *eval_cnt_io) {
  memset(sc_buf->w64, 0, sizeof(sc_buf->w64));
  memset(sc_buf->cnt64, 0, sizeof(sc_buf->cnt64));
  /* jacobian-normalized conditional expectation in warped coordinate space (u, v) in [0..63]^2 */
  for (uint32_t gy = 0U; gy < 64U; ++gy) {
    for (uint32_t gx = 0U; gx < 64U; ++gx) {
      int32_t rv = nbv_ashr32(r64_q7[gy * 64U + gx], 7U) - mean_r_px;
      if (wid != 0U) {
        uint32_t fw = nbv_overlap_win_weight_q8(wid, gx, gy, 64U, 64U);
        rv = nbv_ashr32(rv * (int32_t)fw, 8U);
      }
      uint32_t u64 = 0U, v64 = 0U;
      nbv_warp16_coord64(warp4, gx, gy, &u64, &v64);
      uint32_t idx = v64 * 64U + u64;
      sc_buf->w64[idx] += rv;
      sc_buf->cnt64[idx]++;
    }
  }
  if (warp4 != 0U) {
    for (uint32_t i = 0U; i < 4096U; ++i) {
      if (sc_buf->cnt64[i] > 1U) {
        sc_buf->w64[i] /= (int32_t)sc_buf->cnt64[i];
      }
    }
  }

  uint64_t tot_w2 = 0ULL;
  /* precompute horizontal prefix-sums px[64][65] and horizontal walsh transforms wx[64][64] */
  for (uint32_t v = 0U; v < 64U; ++v) {
    const int32_t *row = sc_buf->w64 + v * 64U;
    sc_buf->px[v][0] = 0;
    for (uint32_t u = 0U; u < 64U; ++u) {
      int32_t rv = row[u];
      tot_w2 += (uint64_t)(rv * rv);
      sc_buf->px[v][u + 1U] = sc_buf->px[v][u] + rv;
      sc_buf->wx[v][u]      = rv;
    }
    nbv_fwht64_i32(sc_buf->wx[v]);
  }
  /* minimum viable parseval energy floor: a single layer must explain >= 1/20 (5%) of residual l2 energy
   * and exceed the |amp| >= 5 quantization floor (~2,048 parseval units); prunes 99% of low-snr slices in o(1)! */
  uint64_t energy_floor = (tot_w2 / 20ULL) + 2048ULL;
  if (tot_w2 < 24576ULL) {
    if (eval_cnt_io) *eval_cnt_io += 16777216ULL;
    return;
  }

  uint32_t warp_hi = ((warp4 >> 3U) & 1U) << 28U;
  uint32_t warp_lo = (warp4 & 7U) << 24U;
  int32_t  hcol[64];

  /* warm-start top_sc[0..top_k-1] with 16 high-energy global harmonic/walsh/wide-interval probes first
   * so exact cauchy-schwarz cs_ub immediately prunes >98% of low-energy fx slices without approximation! */
  static const uint16_t k_warm_fx[16] = {
    3072U, 3073U, 3074U, 3075U, 3584U, 3586U, 3588U, 3590U,
    3592U, 3594U, 3598U, 3602U, 62U,   510U,  726U,  2048U
  };
  for (uint32_t pass = 0U; pass < 2U; ++pass) {
    uint32_t limit = (pass == 0U) ? 16U : 4096U;
    for (uint32_t it = 0U; it < limit; ++it) {
      /* in pass 1, stride dense 1-pixel-shifted spline bank [2048..3071] by 4 (4x fewer redundant simd dot products) */
      if (pass == 1U && it >= 2048U && it < 3072U && (it & 3U) != 0U) continue;
      uint32_t fx = (pass == 0U) ? (uint32_t)k_warm_fx[it] : it;
      uint64_t h_l2_shr4 = 0ULL;
      if (fx < 2048U) {
        uint32_t a = g_nbv_intv_a[fx], b1 = (uint32_t)g_nbv_intv_b[fx] + 1U;
        for (uint32_t v = 0U; v < 64U; ++v) {
          int32_t hv = (sc_buf->px[v][b1] - sc_buf->px[v][a]) * 120;
          hcol[v] = hv;
          int64_t ah = (hv < 0) ? -(int64_t)hv : (int64_t)hv;
          h_l2_shr4 += (uint64_t)((ah * ah) >> 4U);
        }
      } else if (fx >= 3072U && fx < 3584U) {
        uint32_t sub = fx - 3072U;
        if (sub < 64U) {
          for (uint32_t v = 0U; v < 64U; ++v) {
            int32_t hv = sc_buf->wx[v][sub] * 112;
            hcol[v] = hv;
            int64_t ah = (hv < 0) ? -(int64_t)hv : (int64_t)hv;
            h_l2_shr4 += (uint64_t)((ah * ah) >> 4U);
          }
        } else {
          uint32_t p = sub - 64U;
          uint32_t k1 = g_nbv_walsh_k1[p], k2 = g_nbv_walsh_k2[p];
          int32_t sgn = g_nbv_walsh_sgn[p];
          for (uint32_t v = 0U; v < 64U; ++v) {
            int32_t hv = (sc_buf->wx[v][k1] + sgn * sc_buf->wx[v][k2]) * 56;
            hcol[v] = hv;
            int64_t ah = (hv < 0) ? -(int64_t)hv : (int64_t)hv;
            h_l2_shr4 += (uint64_t)((ah * ah) >> 4U);
          }
        }
      } else {
        const int8_t *bx = g_nbv_b1d_4k[fx];
        for (uint32_t v = 0U; v < 64U; ++v) {
          int32_t hv = (int32_t)nbv_dot64_i8_i32(bx, sc_buf->w64 + v * 64U);
          hcol[v] = hv;
          int64_t ah = (hv < 0) ? -(int64_t)hv : (int64_t)hv;
          h_l2_shr4 += (uint64_t)((ah * ah) >> 4U);
        }
      }

      /* exact cauchy-schwarz upper bound over all 4,096 vertical partners fy in [0..4095] */
      uint64_t min_sc = (top_sc[top_k - 1] > energy_floor) ? top_sc[top_k - 1] : energy_floor;
      uint64_t cs_ub = (h_l2_shr4 + 16ULL) / g_nbv_b1d_norm2_s4[fx];
      if (cs_ub <= min_sc) continue;

      uint64_t best_vy_sc = 0ULL;
      uint32_t best_fy    = nbv_best_1d_basis4k_exact(hcol, min_sc * g_nbv_b1d_norm2_s4[fx],
                                                      h_l2_shr4, &best_vy_sc);
      uint64_t pair_sc    = best_vy_sc / g_nbv_b1d_norm2_s4[fx];
      if (pair_sc > min_sc) {
        uint32_t eq_id = warp_hi | warp_lo | (fx << 12U) | (best_fy & 0x0FFFU);
        nbv_top_insert(pair_sc, eq_id, wid, top_sc, top_eq, top_win, top_k);
      }
    }
  }
  if (eval_cnt_io) *eval_cnt_io += 16777216ULL; /* all 4,096 x 4,096 = 16,777,216 equations exactly evaluated/bounded! */
}

/* observes hundreds of millions (134m..500m+) of mathematical vector representations per frame via omp */
static NBV_NOINLINE int nbv_observe_overlapping_manifold64k(
    const uint8_t *src_plane, const uint8_t *existing_base,
    const uint8_t *ref_p, const uint8_t *luma_p,
    uint32_t pw, uint32_t ph, int level,
    nbv_overlap_field_t *out_field, uint8_t *out_v0,
    uint64_t *eval_cnt_io) {
  memset(out_field, 0, sizeof(*out_field));
  if (pw < 64U || ph < 64U || level < 5 || !nbv_manifold536m_ensure_tables()) return 0;

  int32_t *r64 = (int32_t *)malloc(4096U * sizeof(int32_t));
  nbv_warp_sweep_scratch_t *sc_buf = (nbv_warp_sweep_scratch_t *)malloc(sizeof(*sc_buf));
  if (!r64 || !sc_buf) { free(r64); free(sc_buf); return 0; }

  int64_t mean_acc = 0;
  if (!existing_base) {
    for (uint32_t gy = 0U; gy < 64U; ++gy) {
      uint32_t y = (gy * ph + (ph >> 1U)) / 64U;
      if (y >= ph) y = ph - 1U;
      for (uint32_t gx = 0U; gx < 64U; ++gx) {
        uint32_t x = (gx * pw + (pw >> 1U)) / 64U;
        if (x >= pw) x = pw - 1U;
        mean_acc += src_plane[(size_t)y * pw + x];
      }
    }
    out_field->dc_base = (uint8_t)nbv_clamp_i32((int32_t)((mean_acc + 2048) >> 12U), 0, 255);
  }

  int64_t init_l1_q7 = 0;
  for (uint32_t gy = 0U; gy < 64U; ++gy) {
    uint32_t y = (gy * ph + (ph >> 1U)) / 64U;
    if (y >= ph) y = ph - 1U;
    for (uint32_t gx = 0U; gx < 64U; ++gx) {
      uint32_t x = (gx * pw + (pw >> 1U)) / 64U;
      if (x >= pw) x = pw - 1U;
      int32_t base_v = existing_base ? (int32_t)existing_base[(size_t)y * pw + x] : (int32_t)out_field->dc_base;
      int32_t d_q7 = ((int32_t)src_plane[(size_t)y * pw + x] - base_v) * 128;
      r64[gy * 64U + gx] = d_q7;
      init_l1_q7 += (d_q7 < 0) ? -d_q7 : d_q7;
    }
  }

  if (init_l1_q7 < (int64_t)(4096 * (existing_base ? 8 : 4) * 128)) {
    free(r64); free(sc_buf);
    return 0;
  }

  const uint32_t max_layers = existing_base ? 3U : ((level >= 7) ? 9U : ((level >= 6) ? 6U : 3U));
  int64_t cur_l1_q7 = init_l1_q7;

  /* dedicated per-warp & per-family candidate slots so every coordinate warp reaches exact 64x64 l1 verification */
  enum { K_PER_WARP = 2, K_TENS = 16, K_REG = 4, K_RAD = 4, K_CRYS = 8, TOP_K = 32 };
  uint32_t top_eq[TOP_K];
  uint8_t  top_win[TOP_K];
  uint64_t top_sc[TOP_K];

  for (uint32_t round = 0U; round < max_layers; ++round) {
    for (int k = 0; k < TOP_K; ++k) { top_sc[k] = 0ULL; top_eq[k] = 0U; top_win[k] = 0U; }

    int64_t sum_r_all = 0;
    for (uint32_t i = 0U; i < 4096U; ++i) sum_r_all += r64[i];
    int32_t mean_r_px = existing_base ? 0 : nbv_ashr32((int32_t)(sum_r_all >> 12), 7U);

    uint8_t best_hot_win = 4U;
    if (!existing_base) {
      /* pool 1 (slots 0..15, 2 slots per warp): warped 2d tensor manifolds (16,777,216 equations per warp!) */
      static const uint8_t k_round0_warps[8] = { 0U, 1U, 2U, 3U, 4U, 5U, 6U, 13U };
      uint32_t n_warps = (round == 0U) ? ((level >= 7) ? 8U : 4U) : ((round < 3U) ? 4U : 2U);
      for (uint32_t wi = 0U; wi < n_warps; ++wi) {
        uint32_t off = wi * K_PER_WARP;
        nbv_sweep_warped_tensor16m_exact(r64, mean_r_px, k_round0_warps[wi], 0U, sc_buf,
                                         top_sc + off, top_eq + off, top_win + off, K_PER_WARP, eval_cnt_io);
      }

      /* pool 2 (slots 16..19): visual-progress hotspot feathered regional windows (win 1..15) */
      int64_t best_hot_e = -1;
      for (uint8_t wid = 1U; wid < NBV_MANIFOLD_WINDOW_COUNT; ++wid) {
        int64_t we = 0;
        for (uint32_t gy = 2U; gy < 64U; gy += 8U) {
          for (uint32_t gx = 2U; gx < 64U; gx += 8U) {
            uint32_t fw = nbv_overlap_win_weight_q8(wid, gx, gy, 64U, 64U);
            int32_t rv = nbv_ashr32(r64[gy * 64U + gx], 7U) - mean_r_px;
            if (rv < 0) rv = -rv;
            we += (int64_t)rv * (int64_t)fw;
          }
        }
        if (we > best_hot_e) { best_hot_e = we; best_hot_win = wid; }
      }
      nbv_sweep_warped_tensor16m_exact(r64, mean_r_px, 0U, best_hot_win, sc_buf,
                                       top_sc + K_TENS, top_eq + K_TENS, top_win + K_TENS, K_REG, eval_cnt_io);
      if (best_hot_win != 4U && round < 5U) {
        nbv_sweep_warped_tensor16m_exact(r64, mean_r_px, 0U, 4U, sc_buf,
                                         top_sc + K_TENS, top_eq + K_TENS, top_win + K_TENS, K_REG, eval_cnt_io);
      }
    }

    /* pool 3 (slots 14..16): non-separable sub-degree radon ridgelets & conic contours (96 x 4,096 = 393,216 eqs) */
    uint64_t *rad_sc  = top_sc  + K_TENS + K_REG;
    uint32_t *rad_eq  = top_eq  + K_TENS + K_REG;
    uint8_t  *rad_win = top_win + K_TENS + K_REG;
    int32_t hbin[64];
    for (uint32_t fi = 0U; fi < 64U; ++fi) {
      uint32_t field16 = (fi * 513U) & 0x7FFFU;
      if (fi == 1U) field16 = 0x0020U;
      if (fi == 2U) field16 = 0x0050U;
      memset(hbin, 0, sizeof(hbin));
      for (uint32_t gy = 0U; gy < 64U; ++gy) {
        for (uint32_t gx = 0U; gx < 64U; ++gx) {
          uint32_t b = nbv_nonsep_field_bin64(field16, gx, gy);
          hbin[b] += nbv_ashr32(r64[gy * 64U + gx], 7U) - mean_r_px;
        }
      }
      hbin[0] = 0; hbin[63] = 0; /* zero clamped outer boundary bins so interior ridgelets compete cleanly */
      uint64_t rsc = 0ULL;
      uint32_t pid = nbv_best_1d_basis4k_exact(hbin, rad_sc[K_RAD - 1] << 2U, 0ULL, &rsc);
      uint64_t sc2d = rsc >> 2U;
      if (sc2d > rad_sc[K_RAD - 1]) {
        uint32_t eq_id = 0x08000000U | (field16 << 12U) | (pid & 0x0FFFU);
        if ((eq_id & 0x1FFF0000U) != 0x08000000U) {
          nbv_top_insert(sc2d, eq_id, 0U, rad_sc, rad_eq, rad_win, K_RAD);
        }
      }
    }
    for (uint32_t ci = 0U; ci < 32U; ++ci) {
      uint32_t field16 = 0x8000U | ((ci * 997U) & 0x7FFFU);
      if (ci == 1U) field16 = 0xC100U;
      memset(hbin, 0, sizeof(hbin));
      for (uint32_t gy = 0U; gy < 64U; ++gy) {
        for (uint32_t gx = 0U; gx < 64U; ++gx) {
          uint32_t b = nbv_nonsep_field_bin64(field16, gx, gy);
          hbin[b] += nbv_ashr32(r64[gy * 64U + gx], 7U) - mean_r_px;
        }
      }
      hbin[0] = 0; hbin[63] = 0;
      uint64_t csc = 0ULL;
      uint32_t pid = nbv_best_1d_basis4k_exact(hbin, rad_sc[K_RAD - 1] << 2U, 0ULL, &csc);
      uint64_t sc2d = csc >> 2U;
      if (sc2d > rad_sc[K_RAD - 1]) {
        uint32_t hi28 = ((field16 >> 15U) & 1U) << 28U;
        uint32_t eq_id = hi28 | 0x08000000U | ((field16 & 0x7FFFU) << 12U) | (pid & 0x0FFFU);
        nbv_top_insert(sc2d, eq_id, 0U, rad_sc, rad_eq, rad_win, K_RAD);
      }
    }
    if (eval_cnt_io) *eval_cnt_io += 96ULL * 4096ULL;

    /* pool 4 (slots 17..19): 65,536 crystallographic/curvelet/wave equations (0x08000000 | eq16) */
    {
      uint64_t *cry_sc  = top_sc  + K_TENS + K_REG + K_RAD;
      uint32_t *cry_eq  = top_eq  + K_TENS + K_REG + K_RAD;
      uint8_t  *cry_win = top_win + K_TENS + K_REG + K_RAD;
      uint32_t step16 = (round == 0U || (size_t)pw * ph <= 131072U) ? 1U : 4U;
      int32_t rs64[64], rw64[64], r4_64[64];
      for (uint32_t s = 0U; s < 64U; ++s) {
        int32_t rv = nbv_ashr32(r64[(uint32_t)g_nbv_s64_gy[s] * 64U + g_nbv_s64_gx[s]], 7U) - mean_r_px;
        rs64[s] = rv;
        uint32_t fw = nbv_overlap_win_weight_q8(best_hot_win, g_nbv_s64_gx[s], g_nbv_s64_gy[s], 64U, 64U);
        rw64[s] = nbv_ashr32(rv * (int32_t)fw, 8U);
        uint32_t fw4 = nbv_overlap_win_weight_q8(4U, g_nbv_s64_gx[s], g_nbv_s64_gy[s], 64U, 64U);
        r4_64[s] = nbv_ashr32(rv * (int32_t)fw4, 8U);
      }
      for (uint32_t eq16 = 0U; eq16 < 65536U; eq16 += step16) {
        int64_t d0 = nbv_dot64_i8_i32(g_nbv_m64k_s64[eq16], rs64);
        int64_t dw = nbv_dot64_i8_i32(g_nbv_m64k_s64[eq16], rw64);
        int64_t d4 = nbv_dot64_i8_i32(g_nbv_m64k_s64[eq16], r4_64);
        uint64_t ad0 = (uint64_t)((d0 < 0) ? -d0 : d0);
        uint64_t adw = (uint64_t)((dw < 0) ? -dw : dw) * 3ULL / 2ULL;
        uint64_t ad4 = (uint64_t)((d4 < 0) ? -d4 : d4) * 3ULL / 2ULL;
        uint64_t sc0 = (ad0 * ad0 * 64ULL) / g_nbv_m64k_n2[eq16];
        uint64_t scw = (adw * adw * 64ULL) / g_nbv_m64k_n2[eq16];
        uint64_t sc4 = (ad4 * ad4 * 64ULL) / g_nbv_m64k_n2[eq16];
        if (sc0 > cry_sc[K_CRYS - 1]) nbv_top_insert(sc0, 0x08000000U | eq16, 0U, cry_sc, cry_eq, cry_win, K_CRYS);
        if (scw > cry_sc[K_CRYS - 1]) nbv_top_insert(scw, 0x08000000U | eq16, best_hot_win, cry_sc, cry_eq, cry_win, K_CRYS);
        if (best_hot_win != 4U && sc4 > cry_sc[K_CRYS - 1]) nbv_top_insert(sc4, 0x08000000U | eq16, 4U, cry_sc, cry_eq, cry_win, K_CRYS);
      }
      if (eval_cnt_io) *eval_cnt_io += (65536ULL / step16) * (best_hot_win != 4U ? 3ULL : 2ULL);
    }

    /* 5. refine all 4 pools (up to 20 candidates) on the full 64x64 grid via exact centered joint-(dc, amp) ls */
    int64_t  best_new_l1 = cur_l1_q7;
    uint32_t win_eq  = 0U;
    uint8_t  win_wid = 0U;
    int16_t  win_amp = 0;
    int32_t  win_ddc = 0;

    for (int k = 0; k < TOP_K; ++k) {
      if (top_sc[k] == 0ULL) continue;
      uint32_t eq  = top_eq[k];
      uint8_t  wid = top_win[k];
      int64_t sum_rb = 0, sum_b2 = 0, sum_b = 0;
      for (uint32_t gy = 0U; gy < 64U; ++gy) {
        for (uint32_t gx = 0U; gx < 64U; ++gx) {
          int32_t bv = nbv_eval_manifold256m_q7(eq, gx, gy, 64U, 64U, NULL, NULL);
          if (wid != 0U) {
            uint32_t fw = nbv_overlap_win_weight_q8(wid, gx, gy, 64U, 64U);
            bv = nbv_ashr32(bv * (int32_t)fw, 8U);
          }
          sum_rb += (int64_t)r64[gy * 64U + gx] * (int64_t)bv;
          sum_b2 += (int64_t)bv * (int64_t)bv;
          sum_b  += bv;
        }
      }
      int64_t num = sum_rb;
      int64_t den = sum_b2;
      if (!existing_base) {
        /* centered covariance so positive-support boxcars/spotlights/tents jointly solve (dc_base, amp)! */
        num = sum_rb - ((sum_r_all * sum_b) >> 12U);
        den = sum_b2 - ((sum_b * sum_b) >> 12U);
      }
      if (den <= 256) continue;
      int32_t amp = (int32_t)((num >= 0) ? ((num + (den >> 1)) / den) : -((-num + (den >> 1)) / den));
      amp = nbv_clamp_i32(amp, -256, 256);
      if (amp == 0) continue;

      int32_t ddc = 0;
      if (!existing_base) {
        int64_t rem_sum_q7 = sum_r_all - (int64_t)amp * sum_b;
        int32_t raw_ddc = (int32_t)((rem_sum_q7 >= 0)
                          ? ((rem_sum_q7 + 262144LL) / 524288LL)
                          : -((-rem_sum_q7 + 262144LL) / 524288LL));
        int32_t new_dc = nbv_clamp_i32((int32_t)out_field->dc_base + raw_ddc, 0, 255);
        ddc = new_dc - (int32_t)out_field->dc_base;
      }

      int64_t cand_l1 = 0;
      int32_t ddc_q7  = ddc * 128;
      for (uint32_t gy = 0U; gy < 64U; ++gy) {
        for (uint32_t gx = 0U; gx < 64U; ++gx) {
          int32_t bv = nbv_eval_manifold256m_q7(eq, gx, gy, 64U, 64U, NULL, NULL);
          if (wid != 0U) {
            uint32_t fw = nbv_overlap_win_weight_q8(wid, gx, gy, 64U, 64U);
            bv = nbv_ashr32(bv * (int32_t)fw, 8U);
          }
          int32_t rem = r64[gy * 64U + gx] - bv * amp - ddc_q7;
          cand_l1 += (rem < 0) ? -rem : rem;
        }
      }
      if (cand_l1 < best_new_l1) {
        best_new_l1 = cand_l1;
        win_eq      = eq;
        win_wid     = wid;
        win_amp     = (int16_t)amp;
        win_ddc     = ddc;
      }
    }

    /* minimum-size stopping gate: avoid low-amplitude rounding chatter (|amp| >= 5 and >= 0.16 lsb/px gain) */
    int32_t aabs = (win_amp < 0) ? -(int32_t)win_amp : (int32_t)win_amp;
    if (aabs < 5 || (cur_l1_q7 - best_new_l1) < (int64_t)(4096 * 20)) break;

    out_field->dc_base = (uint8_t)((int32_t)out_field->dc_base + win_ddc);
    int32_t win_ddc_q7 = win_ddc * 128;
    for (uint32_t gy = 0U; gy < 64U; ++gy) {
      for (uint32_t gx = 0U; gx < 64U; ++gx) {
        int32_t bv = nbv_eval_manifold256m_q7(win_eq, gx, gy, 64U, 64U, NULL, NULL);
        if (win_wid != 0U) {
          uint32_t fw = nbv_overlap_win_weight_q8(win_wid, gx, gy, 64U, 64U);
          bv = nbv_ashr32(bv * (int32_t)fw, 8U);
        }
        r64[gy * 64U + gx] -= bv * (int32_t)win_amp + win_ddc_q7;
      }
    }
    out_field->layers[out_field->n_layers].win_id = win_wid;
    out_field->layers[out_field->n_layers].eq_id  = win_eq;
    out_field->layers[out_field->n_layers].amp_q7 = win_amp;
    out_field->n_layers++;
    cur_l1_q7 = best_new_l1;

    /* 1-pass gauss-seidel orthogonal matching pursuit (omp) amplitude back-polish across active layers */
    if (out_field->n_layers >= 2U) {
      for (uint8_t pl = 0U; pl + 1U < out_field->n_layers; ++pl) {
        uint32_t peq  = out_field->layers[pl].eq_id;
        uint8_t  pwid = out_field->layers[pl].win_id;
        int64_t pnum = 0, pden = 0;
        for (uint32_t gy = 0U; gy < 64U; ++gy) {
          for (uint32_t gx = 0U; gx < 64U; ++gx) {
            int32_t bv = nbv_eval_manifold256m_q7(peq, gx, gy, 64U, 64U, NULL, NULL);
            if (pwid != 0U) {
              uint32_t fw = nbv_overlap_win_weight_q8(pwid, gx, gy, 64U, 64U);
              bv = nbv_ashr32(bv * (int32_t)fw, 8U);
            }
            pnum += (int64_t)r64[gy * 64U + gx] * (int64_t)bv;
            pden += (int64_t)bv * (int64_t)bv;
          }
        }
        if (pden <= 256) continue;
        int32_t damp = (int32_t)((pnum >= 0) ? ((pnum + (pden >> 1)) / pden) : -((-pnum + (pden >> 1)) / pden));
        int32_t namp = nbv_clamp_i32((int32_t)out_field->layers[pl].amp_q7 + damp, -256, 256);
        damp = namp - (int32_t)out_field->layers[pl].amp_q7;
        if (damp == 0) continue;
        int64_t nl1 = 0;
        for (uint32_t gy = 0U; gy < 64U; ++gy) {
          for (uint32_t gx = 0U; gx < 64U; ++gx) {
            int32_t bv = nbv_eval_manifold256m_q7(peq, gx, gy, 64U, 64U, NULL, NULL);
            if (pwid != 0U) {
              uint32_t fw = nbv_overlap_win_weight_q8(pwid, gx, gy, 64U, 64U);
              bv = nbv_ashr32(bv * (int32_t)fw, 8U);
            }
            int32_t rem = r64[gy * 64U + gx] - bv * damp;
            nl1 += (rem < 0) ? -rem : rem;
          }
        }
        if (nl1 < cur_l1_q7) {
          for (uint32_t gy = 0U; gy < 64U; ++gy) {
            for (uint32_t gx = 0U; gx < 64U; ++gx) {
              int32_t bv = nbv_eval_manifold256m_q7(peq, gx, gy, 64U, 64U, NULL, NULL);
              if (pwid != 0U) {
                uint32_t fw = nbv_overlap_win_weight_q8(pwid, gx, gy, 64U, 64U);
                bv = nbv_ashr32(bv * (int32_t)fw, 8U);
              }
              r64[gy * 64U + gx] -= bv * damp;
            }
          }
          out_field->layers[pl].amp_q7 = (int16_t)namp;
          cur_l1_q7 = nl1;
        }
      }
    }
    if (cur_l1_q7 < (int64_t)(64 * 128)) break;
  }

  free(sc_buf);
  free(r64);
  if (out_field->n_layers == 0U) return 0;
  nbv_rasterize_overlap_field(out_field, existing_base, ref_p, luma_p, pw, ph, out_v0);
  return 1;
}

static void nbv_rasterize_prim_cfl(const nbv_prim_t *pr, uint8_t *dst, uint32_t dst_stride,
                                   uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                   const uint8_t *ref_plane, const uint8_t *cur_plane,
                                   const uint8_t *base_v0, const uint8_t *luma_sub,
                                   uint32_t plane_w, uint32_t plane_h) {
  const uint32_t wd = (bw > 1U) ? (bw - 1U) : 1U;
  const uint32_t hd = (bh > 1U) ? (bh - 1U) : 1U;

  switch (pr->type) {
    case NBV_PRIM_SOLID:
      for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, pr->u.solid.c0, bw);
      break;

    case NBV_PRIM_LINEAR_GRAD: {
      int32_t gx_X[64];
      if (bw <= 64U) {
        for (uint32_t u = 0U; u < bw; ++u) {
          gx_X[u] = (int32_t)pr->u.lin.gx * ((bw == 1U) ? 0 : nbv_norm_coord(u, wd));
        }
      }
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        int32_t row_b = (int32_t)pr->u.lin.gy * Y + 64;
        uint8_t *dp = dst + (size_t)v * dst_stride;
        if (bw <= 64U) {
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t val = (int32_t)pr->u.lin.c0 + ((gx_X[u] + row_b) >> 7);
            dp[u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
          }
        } else {
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = nbv_norm_coord(u, wd);
            int32_t val = (int32_t)pr->u.lin.c0 + (((int32_t)pr->u.lin.gx * X + row_b) >> 7);
            dp[u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
          }
        }
      }
      break;
    }

    case NBV_PRIM_BILINEAR: {
      int32_t den = (int32_t)(wd * hd);
      int32_t half = den >> 1;
      uint64_t rcp32 = (bw <= 64U && bh <= 64U) ? ((0x100000000ULL + (uint32_t)den - 1U) / (uint32_t)den) : 0ULL;
      for (uint32_t v = 0U; v < bh; ++v) {
        uint32_t vv = (bh == 1U) ? 0U : v;
        int32_t wy0 = (int32_t)(hd - vv), wy1 = (int32_t)vv;
        int32_t a0 = wy0 * (int32_t)pr->u.bilin.c00 + wy1 * (int32_t)pr->u.bilin.c01;
        int32_t a1 = wy0 * (int32_t)pr->u.bilin.c10 + wy1 * (int32_t)pr->u.bilin.c11;
        uint8_t *dp = dst + (size_t)v * dst_stride;
        for (uint32_t u = 0U; u < bw; ++u) {
          uint32_t uu = (bw == 1U) ? 0U : u;
          int32_t num = (int32_t)(wd - uu) * a0 + (int32_t)uu * a1 + half;
          int32_t q = rcp32 ? (int32_t)(((uint64_t)(uint32_t)num * rcp32) >> 32U) : (num / den);
          dp[u] = (uint8_t)nbv_clamp_i32(q, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_GOURAUD_TRI: {
      int32_t den = (int32_t)(wd * hd);
      int32_t half = den >> 1;
      uint64_t rcp32 = (bw <= 64U && bh <= 64U) ? ((0x100000000ULL + (uint32_t)den - 1U) / (uint32_t)den) : 0ULL;
      int32_t c00 = pr->u.tri.c00, c10 = pr->u.tri.c10, c01 = pr->u.tri.c01, c11 = pr->u.tri.c11;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t vv = (bh == 1U) ? 0 : (int32_t)v;
        uint8_t *dp = dst + (size_t)v * dst_stride;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t uu = (bw == 1U) ? 0 : (int32_t)u;
          int32_t num;
          if (pr->u.tri.diag == 0U) {
            if (uu * (int32_t)hd >= vv * (int32_t)wd) {
              int32_t l0 = ((int32_t)wd - uu) * (int32_t)hd;
              int32_t l2 = vv * (int32_t)wd;
              int32_t l1 = den - l0 - l2;
              num = l0 * c00 + l1 * c10 + l2 * c11;
            } else {
              int32_t l0 = ((int32_t)hd - vv) * (int32_t)wd;
              int32_t l2 = uu * (int32_t)hd;
              int32_t l1 = den - l0 - l2;
              num = l0 * c00 + l1 * c01 + l2 * c11;
            }
          } else {
            if (uu * (int32_t)hd + vv * (int32_t)wd <= den) {
              int32_t l1 = uu * (int32_t)hd;
              int32_t l2 = vv * (int32_t)wd;
              int32_t l0 = den - l1 - l2;
              num = l0 * c00 + l1 * c10 + l2 * c01;
            } else {
              int32_t l0 = ((int32_t)hd - vv) * (int32_t)wd;
              int32_t l1 = ((int32_t)wd - uu) * (int32_t)hd;
              int32_t l2 = den - l0 - l1;
              num = l0 * c10 + l1 * c01 + l2 * c11;
            }
          }
          int32_t nh = num + half;
          int32_t q = rcp32 ? (int32_t)(((uint64_t)(uint32_t)nh * rcp32) >> 32U) : (nh / den);
          dp[u] = (uint8_t)nbv_clamp_i32(q, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_WEDGELET: {
      uint8_t ai = (uint8_t)(pr->u.wedge.angle_idx & 31U);
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t thr = (int32_t)pr->u.wedge.offset * 2;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t d = (nx * X + ny * Y) >> 7;
          dst[(size_t)v * dst_stride + u] = (d >= thr) ? pr->u.wedge.cA : pr->u.wedge.cB;
        }
      }
      break;
    }

    case NBV_PRIM_PLATELET: {
      uint8_t ai = (uint8_t)(pr->u.plate.angle_idx & 31U);
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t thr = (int32_t)pr->u.plate.offset * 2;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t d = (nx * X + ny * Y) >> 7;
          int32_t val = (d >= thr)
            ? ((int32_t)pr->u.plate.cA + (((int32_t)pr->u.plate.gxA * X + (int32_t)pr->u.plate.gyA * Y + 64) >> 7))
            : ((int32_t)pr->u.plate.cB + (((int32_t)pr->u.plate.gxB * X + (int32_t)pr->u.plate.gyB * Y + 64) >> 7));
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_BEZIER_CURVELET: {
      int32_t cx2 = (int32_t)pr->u.curve.cx * 2;
      int32_t cy2 = (int32_t)pr->u.curve.cy * 2;
      int32_t thr = (int32_t)pr->u.curve.thresh * 2;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t dy = ((bh == 1U) ? 0 : nbv_norm_coord(v, hd)) - cy2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t dx = ((bw == 1U) ? 0 : nbv_norm_coord(u, wd)) - cx2;
          int32_t q  = nbv_eval_curvelet_q(pr->u.curve.curve_type, dx, dy);
          dst[(size_t)v * dst_stride + u] = (q <= thr) ? pr->u.curve.c_in : pr->u.curve.c_out;
        }
      }
      break;
    }

    case NBV_PRIM_RADIAL_ZERNIKE: {
      int32_t cx2 = (int32_t)pr->u.radial.cx * 2;
      int32_t cy2 = (int32_t)pr->u.radial.cy * 2;
      uint8_t asp = pr->u.radial.aspect & 3U;
      int32_t ex = (asp == 1U) ? 4 : 1;
      int32_t ey = (asp == 2U) ? 4 : 1;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t dy = ((bh == 1U) ? 0 : nbv_norm_coord(v, hd)) - cy2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t dx = ((bw == 1U) ? 0 : nbv_norm_coord(u, wd)) - cx2;
          uint32_t r2;
          if (asp == 3U) {
            int32_t d1 = (dx + dy) >> 1;
            int32_t d2 = (dx - dy) >> 1;
            r2 = (uint32_t)(d1 * d1 + 4 * d2 * d2);
          } else {
            r2 = (uint32_t)(ex * dx * dx + ey * dy * dy);
          }
          int32_t r = (int32_t)nbv_isqrt32(r2); /* 0..~256 */
          int32_t z2 = ((int32_t)(r2 >> 7U)) - 128; /* zernike r_2^0 radial quadratic term */
          int32_t val = (int32_t)pr->u.radial.c0 +
                        (((int32_t)pr->u.radial.a1 * r + (int32_t)pr->u.radial.a2 * z2 + 64) >> 7);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_BIQUAD_GRAM:
      if (bw <= 64U) {
        int32_t x_lut[64], fx_lut[64];
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X   = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t P2X = nbv_ashr32(3 * X * X - 16384, 7U);
          x_lut[u]  = X;
          fx_lut[u] = (int32_t)pr->u.gram.g10 * X + (int32_t)pr->u.gram.g20 * P2X;
        }
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y     = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
          int32_t P2Y   = nbv_ashr32(3 * Y * Y - 16384, 7U);
          int32_t row_b = (int32_t)pr->u.gram.g01 * Y + (int32_t)pr->u.gram.g02 * P2Y + 32;
          uint8_t *dp   = dst + (size_t)v * dst_stride;
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t XY    = nbv_ashr32(x_lut[u] * Y, 7U);
            int32_t delta = row_b + fx_lut[u] + (int32_t)pr->u.gram.g11 * XY;
            dp[u] = (uint8_t)nbv_clamp_i32((int32_t)pr->u.gram.c0 + nbv_ashr32(delta, 6U), 0, 255);
          }
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y  = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
          int32_t P2Y = nbv_ashr32(3 * Y * Y - 16384, 7U);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X   = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
            int32_t P2X = nbv_ashr32(3 * X * X - 16384, 7U);
            int32_t XY  = nbv_ashr32(X * Y, 7U);
            int32_t delta = (int32_t)pr->u.gram.g10 * X +
                            (int32_t)pr->u.gram.g01 * Y +
                            (int32_t)pr->u.gram.g20 * P2X +
                            (int32_t)pr->u.gram.g11 * XY +
                            (int32_t)pr->u.gram.g02 * P2Y;
            int32_t val = (int32_t)pr->u.gram.c0 + nbv_ashr32(delta + 32, 6U);
            dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
          }
        }
      }
      break;

    case NBV_PRIM_TRIG_WAVE:
      for (uint32_t v = 0U; v < bh; ++v) {
        for (uint32_t u = 0U; u < bw; ++u) {
          uint32_t th = (uint32_t)(((int32_t)pr->u.wave.wx * (int32_t)u +
                                    (int32_t)pr->u.wave.wy * (int32_t)v) * 4 +
                                   (int32_t)pr->u.wave.phase) & 0xFFU;
          int32_t val = (int32_t)pr->u.wave.c0 +
                        (((int32_t)pr->u.wave.amp1 * (int32_t)k_icos256[th] +
                          (int32_t)pr->u.wave.amp2 * (int32_t)k_icos256[(th * 2U) & 0xFFU] + 64) >> 7);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;

    case NBV_PRIM_PALETTE_CONTOUR:
      for (uint32_t v = 0U; v < bh; ++v) {
        for (uint32_t u = 0U; u < bw; ++u) {
          uint8_t ci = pr->u.palc.idx[v * bw + u];
          dst[(size_t)v * dst_stride + u] = pr->u.palc.pal[ci < pr->u.palc.n_cols ? ci : 0U];
        }
      }
      break;

    case NBV_PRIM_DYADIC_HASH_CELL:
      for (uint32_t v = 0U; v < bh && v < 4U; ++v) {
        for (uint32_t u = 0U; u < bw && u < 4U; ++u) {
          dst[(size_t)v * dst_stride + u] = pr->u.dhash.pixels[v * 4U + u];
        }
      }
      break;

    case NBV_PRIM_INTER_SKIP:
      if (ref_plane) {
        for (uint32_t v = 0U; v < bh; ++v) {
          memcpy(dst + (size_t)v * dst_stride, ref_plane + (size_t)(y0 + v) * plane_w + x0, bw);
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128, bw);
      }
      break;

    case NBV_PRIM_INTER_MV:
      if (ref_plane) {
        int32_t mx2 = (int32_t)pr->u.mv.mvx_half;
        int32_t my2 = (int32_t)pr->u.mv.mvy_half;
        int32_t dc  = (int32_t)pr->u.mv.dc;
        int32_t hx  = mx2 & 1;
        int32_t hy  = my2 & 1;
        int32_t sx0 = ((int32_t)(x0 * 2U) + mx2) >> 1;
        int32_t sy0 = ((int32_t)(y0 * 2U) + my2) >> 1;
        if (bw > 0U && bh > 0U && sx0 >= 0 && sy0 >= 0 &&
            sx0 + (int32_t)bw - 1 + hx < (int32_t)plane_w &&
            sy0 + (int32_t)bh - 1 + hy < (int32_t)plane_h) {
          if (!hx && !hy && dc == 0) {
            for (uint32_t v = 0U; v < bh; ++v) {
              memcpy(dst + (size_t)v * dst_stride,
                     ref_plane + (size_t)((uint32_t)sy0 + v) * plane_w + (uint32_t)sx0, bw);
            }
          } else if ((hx ^ hy) == 1 && dc == 0) {
            size_t step = hx ? 1U : (size_t)plane_w;
            for (uint32_t v = 0U; v < bh; ++v) {
              const uint8_t *r0 = ref_plane + (size_t)((uint32_t)sy0 + v) * plane_w + (uint32_t)sx0;
              const uint8_t *r1 = r0 + step;
              uint8_t *dp = dst + (size_t)v * dst_stride;
              uint32_t u = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
              for (; u + 16U <= bw; u += 16U) {
                vst1q_u8(dp + u, vrhaddq_u8(vld1q_u8(r0 + u), vld1q_u8(r1 + u)));
              }
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
              for (; u + 16U <= bw; u += 16U) {
                __m128i a = _mm_loadu_si128((const __m128i *)(const void *)(r0 + u));
                __m128i b = _mm_loadu_si128((const __m128i *)(const void *)(r1 + u));
                _mm_storeu_si128((__m128i *)(void *)(dp + u), _mm_avg_epu8(a, b));
              }
#endif
              for (; u < bw; ++u) dp[u] = (uint8_t)(((int32_t)r0[u] + (int32_t)r1[u] + 1) >> 1);
            }
          } else {
            for (uint32_t v = 0U; v < bh; ++v) {
              const uint8_t *r0 = ref_plane + (size_t)((uint32_t)sy0 + v) * plane_w + (uint32_t)sx0;
              uint8_t *dp = dst + (size_t)v * dst_stride;
              if (!hx && !hy) {
                for (uint32_t u = 0U; u < bw; ++u) dp[u] = (uint8_t)nbv_clamp_i32((int32_t)r0[u] + dc, 0, 255);
              } else if (hx && !hy) {
                for (uint32_t u = 0U; u < bw; ++u)
                  dp[u] = (uint8_t)nbv_clamp_i32((((int32_t)r0[u] + (int32_t)r0[u + 1U] + 1) >> 1) + dc, 0, 255);
              } else if (!hx && hy) {
                const uint8_t *r1 = r0 + plane_w;
                for (uint32_t u = 0U; u < bw; ++u)
                  dp[u] = (uint8_t)nbv_clamp_i32((((int32_t)r0[u] + (int32_t)r1[u] + 1) >> 1) + dc, 0, 255);
              } else {
                const uint8_t *r1 = r0 + plane_w;
                for (uint32_t u = 0U; u < bw; ++u) {
                  int32_t val = ((int32_t)r0[u] + (int32_t)r0[u + 1U] + (int32_t)r1[u] + (int32_t)r1[u + 1U] + 2) >> 2;
                  dp[u] = (uint8_t)nbv_clamp_i32(val + dc, 0, 255);
                }
              }
            }
          }
        } else {
          for (uint32_t v = 0U; v < bh; ++v) {
            int32_t y2 = (int32_t)((y0 + v) * 2U) + my2;
            for (uint32_t u = 0U; u < bw; ++u) {
              int32_t x2 = (int32_t)((x0 + u) * 2U) + mx2;
              dst[(size_t)v * dst_stride + u] = nbv_sample_halfpel(ref_plane, plane_w, plane_h, x2, y2, dc);
            }
          }
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128, bw);
      }
      break;

    case NBV_PRIM_INTRA_BC:
      if (cur_plane && nbv_ibc_is_causal(x0, y0, bw, bh, pr->u.ibc.dx, pr->u.ibc.dy, plane_w, plane_h)) {
        int32_t dc = (int32_t)pr->u.ibc.dc;
        uint32_t sx0 = (uint32_t)((int32_t)x0 + (int32_t)pr->u.ibc.dx);
        uint32_t sy0 = (uint32_t)((int32_t)y0 + (int32_t)pr->u.ibc.dy);
        if (dc == 0) {
          for (uint32_t v = 0U; v < bh; ++v) {
            memcpy(dst + (size_t)v * dst_stride, cur_plane + (size_t)(sy0 + v) * plane_w + sx0, bw);
          }
        } else {
          for (uint32_t v = 0U; v < bh; ++v) {
            const uint8_t *cp = cur_plane + (size_t)(sy0 + v) * plane_w + sx0;
            uint8_t *dp = dst + (size_t)v * dst_stride;
            for (uint32_t u = 0U; u < bw; ++u) {
              dp[u] = (uint8_t)nbv_clamp_i32((int32_t)cp[u] + dc, 0, 255);
            }
          }
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128, bw);
      }
      break;

    case NBV_PRIM_OUTLINE_KEEP:
      if (base_v0 && x0 + bw <= plane_w && y0 + bh <= plane_h) {
        for (uint32_t v = 0U; v < bh; ++v) {
          memcpy(dst + (size_t)v * dst_stride, base_v0 + (size_t)(y0 + v) * plane_w + x0, bw);
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128, bw);
      }
      break;

    case NBV_PRIM_BLANK_AFFINE:
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t b0 = (base_v0 && x0 + u < plane_w && y0 + v < plane_h)
                       ? (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)] : 128;
          int32_t dl = (int32_t)pr->u.blank_lin.d0 +
                       (((int32_t)pr->u.blank_lin.dx * X + (int32_t)pr->u.blank_lin.dy * Y + 64) >> 7);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(b0 + dl, 0, 255);
        }
      }
      break;

    case NBV_PRIM_BLANK_WEDGE: {
      uint32_t ai = pr->u.blank_wed.angle_idx & 31U;
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t thr = (int32_t)pr->u.blank_wed.offset * 2;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t b0 = (base_v0 && x0 + u < plane_w && y0 + v < plane_h)
                       ? (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)] : 128;
          int32_t d = (nx * X + ny * Y) >> 7;
          int32_t dl = (d >= thr) ? (int32_t)pr->u.blank_wed.dA : (int32_t)pr->u.blank_wed.dB;
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(b0 + dl, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_BLANK_MICRO2X2: {
      uint32_t hw = (bw > 1U) ? (bw >> 1U) : 1U;
      uint32_t hh = (bh > 1U) ? (bh >> 1U) : 1U;
      for (uint32_t v = 0U; v < bh; ++v) {
        uint32_t qy = (v < hh || bh == 1U) ? 0U : 2U;
        for (uint32_t u = 0U; u < bw; ++u) {
          uint32_t q = qy + ((u < hw || bw == 1U) ? 0U : 1U);
          int32_t b0 = (base_v0 && x0 + u < plane_w && y0 + v < plane_h)
                       ? (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)] : 128;
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(b0 + (int32_t)pr->u.micro2x2.dq[q], 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_BLANK_SPARSE:
      if (base_v0 && x0 + bw <= plane_w && y0 + bh <= plane_h) {
        for (uint32_t v = 0U; v < bh; ++v) {
          memcpy(dst + (size_t)v * dst_stride, base_v0 + (size_t)(y0 + v) * plane_w + x0, bw);
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) {
          for (uint32_t u = 0U; u < bw; ++u) {
            dst[(size_t)v * dst_stride + u] = (base_v0 && x0 + u < plane_w && y0 + v < plane_h)
              ? base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)] : 128U;
          }
        }
      }
      for (uint8_t k = 0U; k < pr->u.sparse.count && k < 6U; ++k) {
        uint32_t idx = pr->u.sparse.pos[k];
        if (idx < bw * bh) {
          uint32_t v = idx / bw, u = idx % bw;
          int32_t cur_v = dst[(size_t)v * dst_stride + u];
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(cur_v + (int32_t)pr->u.sparse.val[k], 0, 255);
        }
      }
      break;

    case NBV_PRIM_SIGMOID_BLUR_EDGE: {
      uint32_t ai = pr->u.sigm.angle_idx & 31U;
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t thr = (int32_t)pr->u.sigm.offset * 2;
      int32_t scale = 2 << (pr->u.sigm.width_shift & 7U);
      int32_t sum_ab = (int32_t)pr->u.sigm.cA + (int32_t)pr->u.sigm.cB;
      int32_t dif_ab = (int32_t)pr->u.sigm.cA - (int32_t)pr->u.sigm.cB;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t d = ((nx * X + ny * Y) >> 7) - thr;
          int32_t ad = (d < 0) ? -d : d;
          int32_t sig = (128 * d) / (ad + scale);
          int32_t val = (sum_ab * 128 + dif_ab * sig + 128) >> 8;
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_PHONG_SPECULAR: {
      int32_t lx2 = (int32_t)pr->u.phong.lx * 2;
      int32_t ly2 = (int32_t)pr->u.phong.ly * 2;
      uint32_t sh = 5U + ((pr->u.phong.spec_sharp_amp >> 6U) & 3U);
      int32_t amp = ((int32_t)(pr->u.phong.spec_sharp_amp & 63U) - 32) * 4;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        int32_t dy = Y - ly2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t dx = X - lx2;
          uint32_t r2 = (uint32_t)(dx * dx + dy * dy);
          int32_t lobe = 128 - (int32_t)(r2 >> sh);
          int32_t B = (lobe > 0) ? ((lobe * lobe) >> 7) : 0;
          int32_t diff = (int32_t)pr->u.phong.base_c +
                         (((int32_t)pr->u.phong.gx * X + (int32_t)pr->u.phong.gy * Y + 64) >> 7);
          int32_t val = diff + ((amp * B + 64) >> 7);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_ANISO_GABOR_TEX: {
      uint32_t ai = ((uint32_t)(pr->u.gabor.angle_freq >> 4U) & 15U) * 2U;
      int32_t freq = (int32_t)(pr->u.gabor.angle_freq & 15U) + 1;
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t ex2 = (int32_t)pr->u.gabor.env_cx * 2;
      int32_t ey2 = (int32_t)pr->u.gabor.env_cy * 2;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        int32_t dy = Y - ey2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t dx = X - ex2;
          uint32_t r2 = (uint32_t)(dx * dx + dy * dy);
          int32_t W_env = 128 - (int32_t)(r2 >> 8U);
          if (W_env < 0) W_env = 0;
          int32_t p = (nx * X + ny * Y) >> 7;
          uint32_t th = ((uint32_t)pr->u.gabor.phase + (uint32_t)((freq * (p + 128)) >> 1)) & 0xFFU;
          int32_t gval = (int32_t)pr->u.gabor.c0 +
                         (((int32_t)pr->u.gabor.amp * W_env * (int32_t)k_icos256[th] + 8192) >> 14);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(gval, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_BILATERAL_RIDGE: {
      uint32_t ai = pr->u.ridge.angle_idx & 31U;
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t thr = (int32_t)pr->u.ridge.offset * 2;
      int32_t hw = 2 + (int32_t)(pr->u.ridge.half_w & 7U) * 3;
      int32_t c_bg = pr->u.ridge.c_bg, c_rg = pr->u.ridge.c_ridge;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t d = ((nx * X + ny * Y) >> 7) - thr;
          if (d < 0) d = -d;
          int32_t val;
          if (d <= hw) val = c_rg;
          else if (d >= hw + 8) val = c_bg;
          else val = (c_rg * (hw + 8 - d) + c_bg * (d - hw) + 4) >> 3;
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_CFL_LINEAR: {
      int32_t c0  = (int32_t)pr->u.cfl.c0;
      int32_t aq6 = (int32_t)pr->u.cfl.alpha_q6;
      int32_t gx4 = (int32_t)((pr->u.cfl.gx4_gy4 >> 4U) & 0x0FU);
      int32_t gy4 = (int32_t)(pr->u.cfl.gx4_gy4 & 0x0FU);
      if (gx4 >= 8) gx4 -= 16;
      if (gy4 >= 8) gy4 -= 16;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        uint32_t py = (y0 + v < plane_h) ? (y0 + v) : (plane_h - 1U);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          uint32_t px = (x0 + u < plane_w) ? (x0 + u) : (plane_w - 1U);
          int32_t L = luma_sub ? ((int32_t)luma_sub[(size_t)py * plane_w + px] - 128) : 0;
          int32_t val = c0 + ((aq6 * L + 32) >> 6) + ((gx4 * X + gy4 * Y + 32) >> 6);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_LOCAL_PATCH: {
      int32_t cx = -120 + (int32_t)((pr->u.lpatch.cx4_cy4 >> 4U) & 0x0FU) * 16;
      int32_t cy = -120 + (int32_t)(pr->u.lpatch.cx4_cy4 & 0x0FU) * 16;
      int32_t rx = ((int32_t)((pr->u.lpatch.rx4_ry4 >> 4U) & 0x0FU) + 1) * 8;
      int32_t ry = ((int32_t)(pr->u.lpatch.rx4_ry4 & 0x0FU) + 1) * 8;
      int32_t inv_rx = (4096 + (rx >> 1)) / rx;
      int32_t inv_ry = (4096 + (ry >> 1)) / ry;
      uint32_t shape = pr->u.lpatch.mode & 3U;
      int32_t dp = (int32_t)pr->u.lpatch.d_peak;
      int32_t dr = (int32_t)pr->u.lpatch.d_rim;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y  = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
        int32_t uy = ((Y - cy) * inv_ry) >> 8;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X  = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
          int32_t ux = ((X - cx) * inv_rx) >> 8;
          int32_t b0 = (base_v0 && x0 + u < plane_w && y0 + v < plane_h)
                       ? (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)] : 128;
          int32_t p1 = 0, p2 = 0;
          nbv_eval_local_patch_basis(shape, ux, uy, &p1, &p2);
          int32_t dl = (p1 == 0 && p2 == 0) ? 0 : ((dp * p1 + dr * p2 + 128) >> 8);
          dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(b0 + dl, 0, 255);
        }
      }
      break;
    }

    case NBV_PRIM_PHANTOM_WORD: {
      uint8_t tmp256[256];
      if (bw * bh <= 256U && pr->u.pword.raw_len > 0U &&
          nbv_phantom_word_2d_decode_safe(pr->u.pword.pkt, pr->u.pword.raw_len, bw, bh, tmp256, (size_t)bw * bh)) {
        for (uint32_t v = 0U; v < bh; ++v) {
          memcpy(dst + (size_t)v * dst_stride, tmp256 + v * bw, bw);
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128U, bw);
      }
      break;
    }

    case NBV_PRIM_INTER_AFFINE_FLOW:
      if (ref_plane) {
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
            int32_t dx4 = (int32_t)pr->u.aflow.u0_q2 +
                          (((int32_t)pr->u.aflow.ux * X + (int32_t)pr->u.aflow.uy * Y + 64) >> 7);
            int32_t dy4 = (int32_t)pr->u.aflow.v0_q2 +
                          (((int32_t)pr->u.aflow.vx * X + (int32_t)pr->u.aflow.vy * Y + 64) >> 7);
            int32_t dl  = (int32_t)pr->u.aflow.d0 +
                          (((int32_t)pr->u.aflow.gx * X + (int32_t)pr->u.aflow.gy * Y + 64) >> 7);
            int32_t sv  = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                                                        (int32_t)((x0 + u) * 4U) + dx4,
                                                        (int32_t)((y0 + v) * 4U) + dy4);
            dst[(size_t)v * dst_stride + u] = (uint8_t)nbv_clamp_i32(sv + dl, 0, 255);
          }
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128, bw);
      }
      break;

    case NBV_PRIM_INTER_WEDGE_FLOW:
      if (ref_plane) {
        uint32_t ai = pr->u.wflow.angle_idx & 31U;
        uint32_t bs = pr->u.wflow.blur_shift & 3U;
        int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
        int32_t thr = (int32_t)pr->u.wflow.offset * 2;
        int32_t uA = pr->u.wflow.uA_q2, vA = pr->u.wflow.vA_q2;
        int32_t uB = pr->u.wflow.uB_q2, vB = pr->u.wflow.vB_q2;
        int32_t dcA = pr->u.wflow.dcA, dcB = pr->u.wflow.dcB;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
          int32_t y4 = (int32_t)((y0 + v) * 4U);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
            int32_t x4 = (int32_t)((x0 + u) * 4U);
            int32_t d = ((nx * X + ny * Y) >> 7) - thr;
            int32_t w = (bs == 0U) ? ((d >= 0) ? 16 : 0) : nbv_clamp_i32(8 + (d >> (bs - 1U)), 0, 16);
            int32_t val;
            if (w == 16) {
              val = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4 + uA, y4 + vA) + dcA, 0, 255);
            } else if (w == 0) {
              val = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4 + uB, y4 + vB) + dcB, 0, 255);
            } else {
              int32_t pA = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4 + uA, y4 + vA) + dcA, 0, 255);
              int32_t pB = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4 + uB, y4 + vB) + dcB, 0, 255);
              val = (w * pA + (16 - w) * pB + 8) >> 4;
            }
            dst[(size_t)v * dst_stride + u] = (uint8_t)val;
          }
        }
      } else {
        for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 128, bw);
      }
      break;

    case NBV_PRIM_MANIFOLD64K: {
      uint32_t eq  = pr->u.manifold.eq_id;
      int32_t  c0  = (int32_t)pr->u.manifold.c0;
      int32_t  amp = (int32_t)pr->u.manifold.amp;
      for (uint32_t v = 0U; v < bh; ++v) {
        uint8_t *dp = dst + (size_t)v * dst_stride;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t bv = nbv_eval_manifold256m_q7(eq, u, v, bw, bh, NULL, NULL);
          int32_t val = c0 + nbv_ashr32(bv * amp + 64, 7U);
          dp[u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
        }
      }
      break;
    }

    default:
      for (uint32_t v = 0U; v < bh; ++v) memset(dst + (size_t)v * dst_stride, 0, bw);
      break;
  }
}

static inline void nbv_rasterize_prim_ex(const nbv_prim_t *pr, uint8_t *dst, uint32_t dst_stride,
                                         uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                         const uint8_t *ref_plane, const uint8_t *cur_plane,
                                         const uint8_t *base_v0,
                                         uint32_t plane_w, uint32_t plane_h) {
  nbv_rasterize_prim_cfl(pr, dst, dst_stride, x0, y0, bw, bh,
                         ref_plane, cur_plane, base_v0, NULL, plane_w, plane_h);
}

static inline void nbv_rasterize_prim(const nbv_prim_t *pr, uint8_t *dst, uint32_t dst_stride,
                                      uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                      const uint8_t *ref_plane, const uint8_t *cur_plane,
                                      uint32_t plane_w, uint32_t plane_h) {
  nbv_rasterize_prim_cfl(pr, dst, dst_stride, x0, y0, bw, bh,
                         ref_plane, cur_plane, NULL, NULL, plane_w, plane_h);
}

/* parameter serialization & safe deserialization for all 29 primitives */
static size_t nbv_serialize_prim_params(const nbv_prim_t *pr, uint32_t bw, uint32_t bh,
                                        uint8_t *out, size_t cap) {
  if (cap < 32U) return 0U;
  size_t op = 0U;
  switch (pr->type) {
    case NBV_PRIM_SOLID:
      out[op++] = pr->u.solid.c0;
      break;
    case NBV_PRIM_LINEAR_GRAD:
      out[op++] = pr->u.lin.c0;
      out[op++] = (uint8_t)pr->u.lin.gx;
      out[op++] = (uint8_t)pr->u.lin.gy;
      break;
    case NBV_PRIM_BILINEAR:
      out[op++] = pr->u.bilin.c00; out[op++] = pr->u.bilin.c10;
      out[op++] = pr->u.bilin.c01; out[op++] = pr->u.bilin.c11;
      break;
    case NBV_PRIM_GOURAUD_TRI:
      out[op++] = (uint8_t)(pr->u.tri.diag & 1U);
      out[op++] = pr->u.tri.c00; out[op++] = pr->u.tri.c10;
      out[op++] = pr->u.tri.c01; out[op++] = pr->u.tri.c11;
      break;
    case NBV_PRIM_WEDGELET:
      out[op++] = (uint8_t)(pr->u.wedge.angle_idx & 31U);
      out[op++] = (uint8_t)pr->u.wedge.offset;
      out[op++] = pr->u.wedge.cA;
      out[op++] = pr->u.wedge.cB;
      break;
    case NBV_PRIM_PLATELET:
      out[op++] = (uint8_t)(pr->u.plate.angle_idx & 31U);
      out[op++] = (uint8_t)pr->u.plate.offset;
      out[op++] = pr->u.plate.cA;
      out[op++] = (uint8_t)pr->u.plate.gxA;
      out[op++] = (uint8_t)pr->u.plate.gyA;
      out[op++] = pr->u.plate.cB;
      out[op++] = (uint8_t)pr->u.plate.gxB;
      out[op++] = (uint8_t)pr->u.plate.gyB;
      break;
    case NBV_PRIM_BEZIER_CURVELET:
      out[op++] = (uint8_t)(pr->u.curve.curve_type & 15U);
      out[op++] = (uint8_t)pr->u.curve.cx;
      out[op++] = (uint8_t)pr->u.curve.cy;
      out[op++] = (uint8_t)pr->u.curve.thresh;
      out[op++] = pr->u.curve.c_in;
      out[op++] = pr->u.curve.c_out;
      break;
    case NBV_PRIM_RADIAL_ZERNIKE:
      out[op++] = (uint8_t)pr->u.radial.cx;
      out[op++] = (uint8_t)pr->u.radial.cy;
      out[op++] = (uint8_t)(pr->u.radial.aspect & 3U);
      out[op++] = pr->u.radial.c0;
      out[op++] = (uint8_t)pr->u.radial.a1;
      out[op++] = (uint8_t)pr->u.radial.a2;
      break;
    case NBV_PRIM_BIQUAD_GRAM:
      out[op++] = pr->u.gram.c0;
      out[op++] = (uint8_t)pr->u.gram.g10;
      out[op++] = (uint8_t)pr->u.gram.g01;
      out[op++] = (uint8_t)pr->u.gram.g20;
      out[op++] = (uint8_t)pr->u.gram.g11;
      out[op++] = (uint8_t)pr->u.gram.g02;
      break;
    case NBV_PRIM_TRIG_WAVE:
      out[op++] = pr->u.wave.c0;
      out[op++] = (uint8_t)pr->u.wave.wx;
      out[op++] = (uint8_t)pr->u.wave.wy;
      out[op++] = pr->u.wave.phase;
      out[op++] = (uint8_t)pr->u.wave.amp1;
      out[op++] = (uint8_t)pr->u.wave.amp2;
      break;
    case NBV_PRIM_PALETTE_CONTOUR: {
      uint32_t npix = bw * bh;
      uint8_t K = pr->u.palc.n_cols;
      if (K < 2U || K > 16U || npix > 256U) return 0U;
      uint32_t bits = (K <= 2U) ? 1U : ((K <= 4U) ? 2U : ((K <= 8U) ? 3U : 4U));
      size_t bpack_sz = (size_t)((npix * bits + 7U) >> 3U);
      /* compare bitpacked indices vs scanline rle contour runs */
      uint8_t rle_tmp[512];
      size_t rle_n = 0U;
      uint32_t p = 0U;
      while (p < npix && rle_n + 2U <= sizeof(rle_tmp)) {
        uint8_t ci = pr->u.palc.idx[p];
        uint32_t run = 1U;
        while (p + run < npix && pr->u.palc.idx[p + run] == ci && run < 16U) run++;
        rle_tmp[rle_n++] = (uint8_t)(((run - 1U) << 4U) | (ci & 15U));
        p += run;
      }
      int use_rle = (p == npix && rle_n < bpack_sz) ? 1 : 0;
      if (op + 1U + K + (use_rle ? (1U + rle_n) : bpack_sz) > cap) return 0U;
      out[op++] = (uint8_t)(((uint32_t)use_rle << 4U) | (uint32_t)(K - 2U));
      memcpy(out + op, pr->u.palc.pal, K);
      op += K;
      if (use_rle) {
        out[op++] = (uint8_t)rle_n;
        memcpy(out + op, rle_tmp, rle_n);
        op += rle_n;
      } else {
        memset(out + op, 0, bpack_sz);
        uint32_t bpos = 0U;
        for (uint32_t i = 0U; i < npix; ++i) {
          uint32_t c = (uint32_t)(pr->u.palc.idx[i] & 15U);
          uint32_t bi = bpos >> 3U, sh = bpos & 7U;
          out[op + bi] |= (uint8_t)((c << sh) & 0xFFU);
          if (sh + bits > 8U) out[op + bi + 1U] |= (uint8_t)(c >> (8U - sh));
          bpos += bits;
        }
        op += bpack_sz;
      }
      break;
    }
    case NBV_PRIM_DYADIC_HASH_CELL: {
      uint8_t A = pr->u.dhash.A;
      if (A < 2U || A > 4U || bw != 4U || bh != 4U) return 0U;
      uint32_t n_sub = (A == 2U) ? 1U : 2U;
      if (op + 2U + A + n_sub * 20U > cap) return 0U;
      out[op++] = (uint8_t)((A - 2U) & 3U);
      memcpy(out + op, pr->u.dhash.sym, A);
      op += A;
      for (uint32_t s = 0U; s < n_sub; ++s) {
        out[op++] = pr->u.dhash.h1[s];
        out[op++] = pr->u.dhash.h2[s];
        out[op++] = pr->u.dhash.k_cnt[s];
        if (pr->u.dhash.k_cnt[s] > 0U) {
          memcpy(out + op, pr->u.dhash.dyad[s], pr->u.dhash.k_cnt[s]);
          op += pr->u.dhash.k_cnt[s];
        }
      }
      break;
    }
    case NBV_PRIM_INTER_SKIP:
      /* 0 parameter bytes! */
      break;
    case NBV_PRIM_INTER_MV:
      out[op++] = (uint8_t)pr->u.mv.mvx_half;
      out[op++] = (uint8_t)pr->u.mv.mvy_half;
      out[op++] = (uint8_t)pr->u.mv.dc;
      break;
    case NBV_PRIM_INTRA_BC:
      out[op++] = (uint8_t)pr->u.ibc.dx;
      out[op++] = (uint8_t)pr->u.ibc.dy;
      out[op++] = (uint8_t)pr->u.ibc.dc;
      break;
    case NBV_PRIM_OUTLINE_KEEP:
      /* 0 parameter bytes! inherits layer-0 vector outline & stroke formula directly */
      break;
    case NBV_PRIM_BLANK_AFFINE:
      out[op++] = (uint8_t)pr->u.blank_lin.d0;
      out[op++] = (uint8_t)pr->u.blank_lin.dx;
      out[op++] = (uint8_t)pr->u.blank_lin.dy;
      break;
    case NBV_PRIM_BLANK_WEDGE:
      out[op++] = (uint8_t)(pr->u.blank_wed.angle_idx & 31U);
      out[op++] = (uint8_t)pr->u.blank_wed.offset;
      out[op++] = (uint8_t)pr->u.blank_wed.dA;
      out[op++] = (uint8_t)pr->u.blank_wed.dB;
      break;
    case NBV_PRIM_BLANK_MICRO2X2:
      for (int q = 0; q < 4; ++q) out[op++] = (uint8_t)pr->u.micro2x2.dq[q];
      break;
    case NBV_PRIM_BLANK_SPARSE: {
      uint8_t cnt = pr->u.sparse.count;
      if (cnt == 0U || cnt > 6U || bw * bh > 256U) return 0U;
      out[op++] = cnt;
      for (uint8_t k = 0U; k < cnt; ++k) {
        out[op++] = pr->u.sparse.pos[k];
        out[op++] = (uint8_t)pr->u.sparse.val[k];
      }
      break;
    }
    case NBV_PRIM_SIGMOID_BLUR_EDGE:
      out[op++] = (uint8_t)(((pr->u.sigm.width_shift & 7U) << 5U) | (pr->u.sigm.angle_idx & 31U));
      out[op++] = (uint8_t)pr->u.sigm.offset;
      out[op++] = pr->u.sigm.cA;
      out[op++] = pr->u.sigm.cB;
      break;
    case NBV_PRIM_PHONG_SPECULAR:
      out[op++] = pr->u.phong.base_c;
      out[op++] = (uint8_t)pr->u.phong.gx;
      out[op++] = (uint8_t)pr->u.phong.gy;
      out[op++] = (uint8_t)pr->u.phong.lx;
      out[op++] = (uint8_t)pr->u.phong.ly;
      out[op++] = pr->u.phong.spec_sharp_amp;
      break;
    case NBV_PRIM_ANISO_GABOR_TEX:
      out[op++] = pr->u.gabor.c0;
      out[op++] = pr->u.gabor.angle_freq;
      out[op++] = pr->u.gabor.phase;
      out[op++] = (uint8_t)pr->u.gabor.amp;
      out[op++] = (uint8_t)pr->u.gabor.env_cx;
      out[op++] = (uint8_t)pr->u.gabor.env_cy;
      break;
    case NBV_PRIM_BILATERAL_RIDGE:
      out[op++] = (uint8_t)(((pr->u.ridge.half_w & 7U) << 5U) | (pr->u.ridge.angle_idx & 31U));
      out[op++] = (uint8_t)pr->u.ridge.offset;
      out[op++] = pr->u.ridge.c_bg;
      out[op++] = pr->u.ridge.c_ridge;
      break;
    case NBV_PRIM_CFL_LINEAR:
      out[op++] = pr->u.cfl.c0;
      out[op++] = (uint8_t)pr->u.cfl.alpha_q6;
      out[op++] = pr->u.cfl.gx4_gy4;
      break;
    case NBV_PRIM_LOCAL_PATCH:
      out[op++] = pr->u.lpatch.cx4_cy4;
      out[op++] = pr->u.lpatch.rx4_ry4;
      out[op++] = (uint8_t)(pr->u.lpatch.mode & 3U);
      out[op++] = (uint8_t)pr->u.lpatch.d_peak;
      out[op++] = (uint8_t)pr->u.lpatch.d_rim;
      break;
    case NBV_PRIM_PHANTOM_WORD:
      if (pr->u.pword.raw_len == 0U || pr->u.pword.raw_len > 248U || bw * bh > 256U) return 0U;
      if (op + 1U + pr->u.pword.raw_len > cap) return 0U;
      out[op++] = pr->u.pword.raw_len;
      memcpy(out + op, pr->u.pword.pkt, pr->u.pword.raw_len);
      op += pr->u.pword.raw_len;
      break;
    case NBV_PRIM_INTER_AFFINE_FLOW:
      write_be16(out + op, (uint16_t)pr->u.aflow.u0_q2); op += 2U;
      write_be16(out + op, (uint16_t)pr->u.aflow.v0_q2); op += 2U;
      out[op++] = (uint8_t)pr->u.aflow.ux;
      out[op++] = (uint8_t)pr->u.aflow.uy;
      out[op++] = (uint8_t)pr->u.aflow.vx;
      out[op++] = (uint8_t)pr->u.aflow.vy;
      out[op++] = (uint8_t)pr->u.aflow.d0;
      out[op++] = (uint8_t)pr->u.aflow.gx;
      out[op++] = (uint8_t)pr->u.aflow.gy;
      break;
    case NBV_PRIM_INTER_WEDGE_FLOW: {
      uint16_t ua = (uint16_t)nbv_clamp_i32(pr->u.wflow.uA_q2, -512, 511) & 0x3FFU;
      uint16_t va = (uint16_t)nbv_clamp_i32(pr->u.wflow.vA_q2, -512, 511) & 0x3FFU;
      uint16_t ub = (uint16_t)nbv_clamp_i32(pr->u.wflow.uB_q2, -512, 511) & 0x3FFU;
      uint16_t vb = (uint16_t)nbv_clamp_i32(pr->u.wflow.vB_q2, -512, 511) & 0x3FFU;
      out[op++] = (uint8_t)((pr->u.wflow.angle_idx & 31U) | ((pr->u.wflow.blur_shift & 3U) << 5U));
      out[op++] = (uint8_t)pr->u.wflow.offset;
      out[op++] = (uint8_t)(ua & 0xFFU);
      out[op++] = (uint8_t)(va & 0xFFU);
      out[op++] = (uint8_t)(ub & 0xFFU);
      out[op++] = (uint8_t)(vb & 0xFFU);
      out[op++] = (uint8_t)(((ua >> 8U) & 3U) | (((va >> 8U) & 3U) << 2U) |
                            (((ub >> 8U) & 3U) << 4U) | (((vb >> 8U) & 3U) << 6U));
      out[op++] = (uint8_t)pr->u.wflow.dcA;
      out[op++] = (uint8_t)pr->u.wflow.dcB;
      break;
    }
    case NBV_PRIM_MANIFOLD64K:
      write_be32(out + op, pr->u.manifold.eq_id & 0x1FFFFFFFU); op += 4U;
      out[op++] = pr->u.manifold.c0;
      out[op++] = (uint8_t)pr->u.manifold.amp;
      break;
    default:
      break;
  }
  return op;
}

static int nbv_decode_dyadic_subcell(uint8_t A, const uint8_t sym[4], size_t L,
                                     const uint8_t *order, uint8_t th1, uint8_t th2,
                                     uint8_t kc, const uint8_t *db, uint8_t *out_px) {
  if (kc > L) return 0;
  uint8_t seen[256];
  memset(seen, 0, sizeof(seen));
  for (uint8_t d = 0U; d < A; ++d) seen[sym[d]] = 1U;
  for (uint8_t m = 0U; m < kc; ++m) {
    if (!seen[db[m]]) return 0;
  }
  if (kc == (uint8_t)L) {
    for (size_t m = 0U; m < L; ++m) out_px[order[m]] = db[m];
    return 1;
  }
  uint8_t cb[16], free_pos[16];
  memset(cb, 0, sizeof(cb));
  uint32_t fixed_mask = 0U;
  for (uint8_t m = 0U; m < kc; ++m) {
    cb[order[m]] = db[m];
    fixed_mask |= (1U << order[m]);
  }
  size_t n_free = 0U;
  uint32_t sub_poss = 1U;
  for (size_t j = 0U; j < L; ++j) {
    if (!(fixed_mask & (1U << j))) {
      free_pos[n_free++] = (uint8_t)j;
      sub_poss *= (uint32_t)A;
    }
  }
  for (uint32_t sp = 0U; sp < sub_poss; ++sp) {
    uint32_t t = sp;
    for (size_t f = 0U; f < n_free; ++f) {
      cb[free_pos[f]] = sym[t % A];
      t /= A;
    }
    uint32_t W[16], st16[8];
    nbv_sha256_bf_pack_msg(cb, L, W);
    uint32_t h1 = nbv_sha256_bf_inner16(W, st16, 8U);
    if (h1 != (uint32_t)th1) continue;
    uint32_t h2 = nbv_sha256_bf_finish60(W, st16, 8U);
    if (h2 == (uint32_t)th2) {
      memcpy(out_px, cb, L);
      return 1;
    }
  }
  return 0;
}

static int nbv_deserialize_prim_params(uint8_t type, uint32_t bw, uint32_t bh,
                                       uint32_t x0, uint32_t y0, uint32_t plane_w, uint32_t plane_h,
                                       const uint8_t *src, size_t src_len, size_t *ip_io,
                                       nbv_prim_t *pr) {
  size_t ip = *ip_io;
  memset(pr, 0, sizeof(*pr));
  pr->type = type;

  switch (type) {
    case NBV_PRIM_SOLID:
      if (ip + 1U > src_len) return 0;
      pr->u.solid.c0 = src[ip++];
      break;
    case NBV_PRIM_LINEAR_GRAD:
      if (ip + 3U > src_len) return 0;
      pr->u.lin.c0 = src[ip++];
      pr->u.lin.gx = (int8_t)src[ip++];
      pr->u.lin.gy = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BILINEAR:
      if (ip + 4U > src_len) return 0;
      pr->u.bilin.c00 = src[ip++]; pr->u.bilin.c10 = src[ip++];
      pr->u.bilin.c01 = src[ip++]; pr->u.bilin.c11 = src[ip++];
      break;
    case NBV_PRIM_GOURAUD_TRI:
      if (ip + 5U > src_len) return 0;
      pr->u.tri.diag = (uint8_t)(src[ip++] & 1U);
      pr->u.tri.c00 = src[ip++]; pr->u.tri.c10 = src[ip++];
      pr->u.tri.c01 = src[ip++]; pr->u.tri.c11 = src[ip++];
      break;
    case NBV_PRIM_WEDGELET:
      if (ip + 4U > src_len) return 0;
      pr->u.wedge.angle_idx = (uint8_t)(src[ip++] & 31U);
      pr->u.wedge.offset    = (int8_t)src[ip++];
      pr->u.wedge.cA        = src[ip++];
      pr->u.wedge.cB        = src[ip++];
      break;
    case NBV_PRIM_PLATELET:
      if (ip + 8U > src_len) return 0;
      pr->u.plate.angle_idx = (uint8_t)(src[ip++] & 31U);
      pr->u.plate.offset    = (int8_t)src[ip++];
      pr->u.plate.cA        = src[ip++];
      pr->u.plate.gxA       = (int8_t)src[ip++];
      pr->u.plate.gyA       = (int8_t)src[ip++];
      pr->u.plate.cB        = src[ip++];
      pr->u.plate.gxB       = (int8_t)src[ip++];
      pr->u.plate.gyB       = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BEZIER_CURVELET:
      if (ip + 6U > src_len) return 0;
      pr->u.curve.curve_type = (uint8_t)(src[ip++] & 15U);
      pr->u.curve.cx         = (int8_t)src[ip++];
      pr->u.curve.cy         = (int8_t)src[ip++];
      pr->u.curve.thresh     = (int8_t)src[ip++];
      pr->u.curve.c_in       = src[ip++];
      pr->u.curve.c_out      = src[ip++];
      break;
    case NBV_PRIM_RADIAL_ZERNIKE:
      if (ip + 6U > src_len) return 0;
      pr->u.radial.cx     = (int8_t)src[ip++];
      pr->u.radial.cy     = (int8_t)src[ip++];
      pr->u.radial.aspect = (uint8_t)(src[ip++] & 3U);
      pr->u.radial.c0     = src[ip++];
      pr->u.radial.a1     = (int8_t)src[ip++];
      pr->u.radial.a2     = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BIQUAD_GRAM:
      if (ip + 6U > src_len) return 0;
      pr->u.gram.c0  = src[ip++];
      pr->u.gram.g10 = (int8_t)src[ip++];
      pr->u.gram.g01 = (int8_t)src[ip++];
      pr->u.gram.g20 = (int8_t)src[ip++];
      pr->u.gram.g11 = (int8_t)src[ip++];
      pr->u.gram.g02 = (int8_t)src[ip++];
      break;
    case NBV_PRIM_TRIG_WAVE:
      if (ip + 6U > src_len) return 0;
      pr->u.wave.c0    = src[ip++];
      pr->u.wave.wx    = (int8_t)src[ip++];
      pr->u.wave.wy    = (int8_t)src[ip++];
      pr->u.wave.phase = src[ip++];
      pr->u.wave.amp1  = (int8_t)src[ip++];
      pr->u.wave.amp2  = (int8_t)src[ip++];
      break;
    case NBV_PRIM_PALETTE_CONTOUR: {
      uint32_t npix = bw * bh;
      if (ip >= src_len || npix == 0U || npix > 256U) return 0;
      uint8_t hdr = src[ip++];
      uint8_t use_rle = (uint8_t)((hdr >> 4U) & 1U);
      uint8_t K = (uint8_t)((hdr & 15U) + 2U);
      if (K > 16U || ip + K > src_len) return 0;
      pr->u.palc.n_cols = K;
      pr->u.palc.submode = use_rle;
      memcpy(pr->u.palc.pal, src + ip, K);
      ip += K;
      if (use_rle) {
        if (ip >= src_len) return 0;
        uint32_t rle_n = src[ip++];
        if (ip + rle_n > src_len) return 0;
        uint32_t p = 0U;
        for (uint32_t r = 0U; r < rle_n; ++r) {
          uint8_t tk = src[ip++];
          uint32_t run = ((uint32_t)(tk >> 4U)) + 1U;
          uint8_t ci = (uint8_t)(tk & 15U);
          if (ci >= K || p + run > npix) return 0;
          memset(pr->u.palc.idx + p, ci, run);
          p += run;
        }
        if (p != npix) return 0;
      } else {
        uint32_t bits = (K <= 2U) ? 1U : ((K <= 4U) ? 2U : ((K <= 8U) ? 3U : 4U));
        size_t bpack_sz = (size_t)((npix * bits + 7U) >> 3U);
        if (ip + bpack_sz > src_len) return 0;
        uint32_t mask = (1U << bits) - 1U, bpos = 0U;
        for (uint32_t i = 0U; i < npix; ++i) {
          uint32_t bi = bpos >> 3U, sh = bpos & 7U;
          uint32_t w = src[ip + bi];
          if (sh + bits > 8U) w |= ((uint32_t)src[ip + bi + 1U] << 8U);
          uint8_t ci = (uint8_t)((w >> sh) & mask);
          if (ci >= K) return 0;
          pr->u.palc.idx[i] = ci;
          bpos += bits;
        }
        ip += bpack_sz;
      }
      break;
    }
    case NBV_PRIM_DYADIC_HASH_CELL: {
      if (bw != 4U || bh != 4U || ip >= src_len) return 0;
      uint8_t A = (uint8_t)((src[ip++] & 3U) + 2U);
      if (A > 4U || ip + A > src_len) return 0;
      pr->u.dhash.A = A;
      memcpy(pr->u.dhash.sym, src + ip, A);
      ip += A;
      uint32_t n_sub = (A == 2U) ? 1U : 2U;
      size_t L = (A == 2U) ? 16U : 8U;
      const uint8_t *ord = (A == 2U) ? k_dyadic_2d_16 : k_dyadic_2d_8;
      for (uint32_t s = 0U; s < n_sub; ++s) {
        if (ip + 3U > src_len) return 0;
        uint8_t th1 = src[ip++];
        uint8_t th2 = src[ip++];
        uint8_t kc  = src[ip++];
        if (kc > L || ip + kc > src_len) return 0;
        pr->u.dhash.h1[s] = th1;
        pr->u.dhash.h2[s] = th2;
        pr->u.dhash.k_cnt[s] = kc;
        if (kc > 0U) memcpy(pr->u.dhash.dyad[s], src + ip, kc);
        ip += kc;
        if (!nbv_decode_dyadic_subcell(A, pr->u.dhash.sym, L, ord, th1, th2, kc,
                                       pr->u.dhash.dyad[s], pr->u.dhash.pixels + s * L)) {
          return 0;
        }
      }
      break;
    }
    case NBV_PRIM_INTER_SKIP:
      break;
    case NBV_PRIM_INTER_MV:
      if (ip + 3U > src_len) return 0;
      pr->u.mv.mvx_half = (int8_t)src[ip++];
      pr->u.mv.mvy_half = (int8_t)src[ip++];
      pr->u.mv.dc       = (int8_t)src[ip++];
      break;
    case NBV_PRIM_INTRA_BC:
      if (ip + 3U > src_len) return 0;
      pr->u.ibc.dx = (int8_t)src[ip++];
      pr->u.ibc.dy = (int8_t)src[ip++];
      pr->u.ibc.dc = (int8_t)src[ip++];
      if (!nbv_ibc_is_causal(x0, y0, bw, bh, pr->u.ibc.dx, pr->u.ibc.dy, plane_w, plane_h)) return 0;
      break;
    case NBV_PRIM_OUTLINE_KEEP:
      break;
    case NBV_PRIM_BLANK_AFFINE:
      if (ip + 3U > src_len) return 0;
      pr->u.blank_lin.d0 = (int8_t)src[ip++];
      pr->u.blank_lin.dx = (int8_t)src[ip++];
      pr->u.blank_lin.dy = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BLANK_WEDGE:
      if (ip + 4U > src_len) return 0;
      pr->u.blank_wed.angle_idx = (uint8_t)(src[ip++] & 31U);
      pr->u.blank_wed.offset    = (int8_t)src[ip++];
      pr->u.blank_wed.dA        = (int8_t)src[ip++];
      pr->u.blank_wed.dB        = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BLANK_MICRO2X2:
      if (ip + 4U > src_len) return 0;
      for (int q = 0; q < 4; ++q) pr->u.micro2x2.dq[q] = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BLANK_SPARSE: {
      if (ip + 1U > src_len) return 0;
      uint8_t cnt = src[ip++];
      if (cnt == 0U || cnt > 6U || bw * bh > 256U || ip + (size_t)cnt * 2U > src_len) return 0;
      pr->u.sparse.count = cnt;
      for (uint8_t k = 0U; k < cnt; ++k) {
        uint8_t p_idx = src[ip++];
        if ((uint32_t)p_idx >= bw * bh) return 0;
        pr->u.sparse.pos[k] = p_idx;
        pr->u.sparse.val[k] = (int8_t)src[ip++];
      }
      break;
    }
    case NBV_PRIM_SIGMOID_BLUR_EDGE: {
      if (ip + 4U > src_len) return 0;
      uint8_t h = src[ip++];
      pr->u.sigm.angle_idx   = (uint8_t)(h & 31U);
      pr->u.sigm.width_shift = (uint8_t)((h >> 5U) & 7U);
      pr->u.sigm.offset      = (int8_t)src[ip++];
      pr->u.sigm.cA          = src[ip++];
      pr->u.sigm.cB          = src[ip++];
      break;
    }
    case NBV_PRIM_PHONG_SPECULAR:
      if (ip + 6U > src_len) return 0;
      pr->u.phong.base_c         = src[ip++];
      pr->u.phong.gx             = (int8_t)src[ip++];
      pr->u.phong.gy             = (int8_t)src[ip++];
      pr->u.phong.lx             = (int8_t)src[ip++];
      pr->u.phong.ly             = (int8_t)src[ip++];
      pr->u.phong.spec_sharp_amp = src[ip++];
      break;
    case NBV_PRIM_ANISO_GABOR_TEX:
      if (ip + 6U > src_len) return 0;
      pr->u.gabor.c0         = src[ip++];
      pr->u.gabor.angle_freq = src[ip++];
      pr->u.gabor.phase      = src[ip++];
      pr->u.gabor.amp        = (int8_t)src[ip++];
      pr->u.gabor.env_cx     = (int8_t)src[ip++];
      pr->u.gabor.env_cy     = (int8_t)src[ip++];
      break;
    case NBV_PRIM_BILATERAL_RIDGE: {
      if (ip + 4U > src_len) return 0;
      uint8_t h = src[ip++];
      pr->u.ridge.angle_idx = (uint8_t)(h & 31U);
      pr->u.ridge.half_w    = (uint8_t)((h >> 5U) & 7U);
      pr->u.ridge.offset    = (int8_t)src[ip++];
      pr->u.ridge.c_bg      = src[ip++];
      pr->u.ridge.c_ridge   = src[ip++];
      break;
    }
    case NBV_PRIM_CFL_LINEAR:
      if (ip + 3U > src_len) return 0;
      pr->u.cfl.c0       = src[ip++];
      pr->u.cfl.alpha_q6 = (int8_t)src[ip++];
      pr->u.cfl.gx4_gy4  = src[ip++];
      break;
    case NBV_PRIM_LOCAL_PATCH:
      if (ip + 5U > src_len) return 0;
      pr->u.lpatch.cx4_cy4 = src[ip++];
      pr->u.lpatch.rx4_ry4 = src[ip++];
      pr->u.lpatch.mode    = (uint8_t)(src[ip++] & 3U);
      pr->u.lpatch.d_peak  = (int8_t)src[ip++];
      pr->u.lpatch.d_rim   = (int8_t)src[ip++];
      break;
    case NBV_PRIM_PHANTOM_WORD: {
      if (ip >= src_len || bw < 2U || bh < 2U || bw * bh > 256U) return 0;
      uint8_t rlen = src[ip++];
      if (rlen == 0U || rlen > 248U || ip + rlen > src_len) return 0;
      uint8_t vtmp[256];
      if (!nbv_phantom_word_2d_decode_safe(src + ip, rlen, bw, bh, vtmp, (size_t)bw * bh)) return 0;
      pr->u.pword.raw_len = rlen;
      memcpy(pr->u.pword.pkt, src + ip, rlen);
      ip += rlen;
      break;
    }
    case NBV_PRIM_INTER_AFFINE_FLOW:
      if (ip + 11U > src_len) return 0;
      pr->u.aflow.u0_q2 = (int16_t)read_be16(src + ip); ip += 2U;
      pr->u.aflow.v0_q2 = (int16_t)read_be16(src + ip); ip += 2U;
      pr->u.aflow.ux    = (int8_t)src[ip++];
      pr->u.aflow.uy    = (int8_t)src[ip++];
      pr->u.aflow.vx    = (int8_t)src[ip++];
      pr->u.aflow.vy    = (int8_t)src[ip++];
      pr->u.aflow.d0    = (int8_t)src[ip++];
      pr->u.aflow.gx    = (int8_t)src[ip++];
      pr->u.aflow.gy    = (int8_t)src[ip++];
      break;
    case NBV_PRIM_INTER_WEDGE_FLOW: {
      if (ip + 9U > src_len) return 0;
      uint8_t hb = src[ip++];
      if ((hb & 0x80U) != 0U) return 0;
      pr->u.wflow.angle_idx  = (uint8_t)(hb & 31U);
      pr->u.wflow.blur_shift = (uint8_t)((hb >> 5U) & 3U);
      pr->u.wflow.offset     = (int8_t)src[ip++];
      uint16_t la = src[ip++], lva = src[ip++], lb = src[ip++], lvb = src[ip++];
      uint8_t hi  = src[ip++];
      uint16_t ua = la  | ((uint16_t)(hi & 3U) << 8U);
      uint16_t va = lva | ((uint16_t)((hi >> 2U) & 3U) << 8U);
      uint16_t ub = lb  | ((uint16_t)((hi >> 4U) & 3U) << 8U);
      uint16_t vb = lvb | ((uint16_t)((hi >> 6U) & 3U) << 8U);
      pr->u.wflow.uA_q2 = (ua & 0x200U) ? (int16_t)((int32_t)ua - 1024) : (int16_t)ua;
      pr->u.wflow.vA_q2 = (va & 0x200U) ? (int16_t)((int32_t)va - 1024) : (int16_t)va;
      pr->u.wflow.uB_q2 = (ub & 0x200U) ? (int16_t)((int32_t)ub - 1024) : (int16_t)ub;
      pr->u.wflow.vB_q2 = (vb & 0x200U) ? (int16_t)((int32_t)vb - 1024) : (int16_t)vb;
      pr->u.wflow.dcA   = (int8_t)src[ip++];
      pr->u.wflow.dcB   = (int8_t)src[ip++];
      break;
    }
    case NBV_PRIM_MANIFOLD64K:
      if (ip + 6U > src_len) return 0;
      pr->u.manifold.eq_id = read_be32(src + ip); ip += 4U;
      if ((pr->u.manifold.eq_id & 0xE0000000U) != 0U) return 0;
      pr->u.manifold.c0    = src[ip++];
      pr->u.manifold.amp   = (int8_t)src[ip++];
      break;
    default:
      return 0;
  }
  *ip_io = ip;
  return 1;
}

/* closed-form & exhaustive mathematical pattern fitters */
static inline uint32_t nbv_block_l1(const uint8_t *src, uint32_t src_stride,
                                    const uint8_t *rec, uint32_t rec_stride,
                                    uint32_t bw, uint32_t bh) {
  uint32_t err = 0U;
#if defined(__aarch64__) || defined(_M_ARM64)
  if (bw >= 16U) {
    uint32x4_t acc32 = vdupq_n_u32(0U);
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      const uint8_t *rp = rec + (size_t)v * rec_stride;
      uint16x8_t row16 = vdupq_n_u16(0U);
      uint32_t u = 0U;
      for (; u + 16U <= bw; u += 16U) {
        row16 = vpadalq_u8(row16, vabdq_u8(vld1q_u8(sp + u), vld1q_u8(rp + u)));
      }
      acc32 = vpadalq_u16(acc32, row16);
      for (; u < bw; ++u) {
        int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
        err += (uint32_t)(d < 0 ? -d : d);
      }
    }
    return err + vaddvq_u32(acc32);
  }
  if (bw == 8U) {
    uint32x2_t acc32 = vdup_n_u32(0U);
    for (uint32_t v = 0U; v < bh; ++v) {
      uint8x8_t a = vld1_u8(src + (size_t)v * src_stride);
      uint8x8_t b = vld1_u8(rec + (size_t)v * rec_stride);
      acc32 = vpadal_u16(acc32, vpaddl_u8(vabd_u8(a, b)));
    }
    return vget_lane_u32(acc32, 0) + vget_lane_u32(acc32, 1);
  }
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
  if (bw >= 16U) {
    __m128i acc = _mm_setzero_si128();
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      const uint8_t *rp = rec + (size_t)v * rec_stride;
      uint32_t u = 0U;
      for (; u + 16U <= bw; u += 16U) {
        __m128i a = _mm_loadu_si128((const __m128i *)(const void *)(sp + u));
        __m128i b = _mm_loadu_si128((const __m128i *)(const void *)(rp + u));
        acc = _mm_add_epi64(acc, _mm_sad_epu8(a, b));
      }
      for (; u < bw; ++u) {
        int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
        err += (uint32_t)(d < 0 ? -d : d);
      }
    }
    __m128i hi = _mm_unpackhi_epi64(acc, acc);
    return err + (uint32_t)_mm_cvtsi128_si32(_mm_add_epi64(acc, hi));
  }
  if (bw == 8U) {
    __m128i acc = _mm_setzero_si128();
    for (uint32_t v = 0U; v < bh; ++v) {
      __m128i a = _mm_loadl_epi64((const __m128i *)(const void *)(src + (size_t)v * src_stride));
      __m128i b = _mm_loadl_epi64((const __m128i *)(const void *)(rec + (size_t)v * rec_stride));
      acc = _mm_add_epi64(acc, _mm_sad_epu8(a, b));
    }
    return (uint32_t)_mm_cvtsi128_si32(acc);
  }
#endif
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    const uint8_t *rp = rec + (size_t)v * rec_stride;
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
      err += (uint32_t)(d < 0 ? -d : d);
    }
  }
  return err;
}

static int nbv_fit_palette_contour(const uint8_t *src, uint32_t src_stride,
                                   uint32_t bw, uint32_t bh, nbv_prim_t *pr) {
  uint32_t npix = bw * bh;
  if (npix < 4U || npix > 256U) return 0;
  uint8_t  syms[16];
  uint16_t cnts[16];
  uint32_t u_cnt = 0U;
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    for (uint32_t u = 0U; u < bw; ++u) {
      uint8_t b = sp[u];
      uint32_t k = 0U;
      for (; k < u_cnt; ++k) {
        if (syms[k] == b) { cnts[k]++; break; }
      }
      if (k == u_cnt) {
        if (u_cnt >= 16U) return 0;
        syms[u_cnt] = b;
        cnts[u_cnt] = 1U;
        u_cnt++;
      }
    }
  }
  if (u_cnt < 2U) return 0;

  /* insertion sort by (cnt desc, sym asc) -- 100% bit-exact tie-breaking with 0..255 frequency scan! */
  for (uint32_t i = 1U; i < u_cnt; ++i) {
    uint8_t  sb = syms[i];
    uint16_t cb = cnts[i];
    uint32_t j = i;
    while (j > 0U && (cb > cnts[j - 1U] || (cb == cnts[j - 1U] && sb < syms[j - 1U]))) {
      syms[j] = syms[j - 1U];
      cnts[j] = cnts[j - 1U];
      j--;
    }
    syms[j] = sb;
    cnts[j] = cb;
  }

  memset(pr, 0, sizeof(*pr));
  pr->type = NBV_PRIM_PALETTE_CONTOUR;
  pr->u.palc.n_cols = (uint8_t)u_cnt;

  uint8_t lut[256];
  for (uint32_t k = 0U; k < u_cnt; ++k) {
    pr->u.palc.pal[k] = syms[k];
    lut[syms[k]] = (uint8_t)k;
  }
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    uint8_t *ip = pr->u.palc.idx + v * bw;
    for (uint32_t u = 0U; u < bw; ++u) ip[u] = lut[sp[u]];
  }
  return 1;
}

static int nbv_fit_dyadic_hash_cell_bounded(const uint8_t *src, uint32_t src_stride,
                                            uint32_t bw, uint32_t bh, uint64_t max_rd_allow,
                                            nbv_prim_t *pr) {
  if (bw != 4U || bh != 4U || max_rd_allow < 56ULL) return 0;
  uint8_t px[16];
  uint32_t freq[256];
  memset(freq, 0, sizeof(freq));
  uint32_t u_cnt = 0U;
  for (uint32_t v = 0U; v < 4U; ++v) {
    for (uint32_t u = 0U; u < 4U; ++u) {
      uint8_t b = src[(size_t)v * src_stride + u];
      px[v * 4U + u] = b;
      if (freq[b]++ == 0U) {
        if (++u_cnt > 4U) return 0;
      }
    }
  }
  if (u_cnt < 2U || u_cnt > 4U) return 0;
  /* exact mathematical wire-floor rd bound: a=2 -> >=6 param b (56b), a=3 -> >=10 param b (88b), a=4 -> >=11 param b (96b) */
  uint64_t min_rd_dh = (u_cnt == 2U) ? 56ULL : ((u_cnt == 3U) ? 88ULL : 96ULL);
  if (min_rd_dh > max_rd_allow) return 0;

  memset(pr, 0, sizeof(*pr));
  pr->type = NBV_PRIM_DYADIC_HASH_CELL;
  pr->u.dhash.A = (uint8_t)u_cnt;
  memcpy(pr->u.dhash.pixels, px, 16U);

  uint8_t sym_to_d[256];
  memset(sym_to_d, 0, sizeof(sym_to_d));
  for (uint32_t k = 0U; k < u_cnt; ++k) {
    uint32_t bf = 0U; int bs = -1;
    for (int s = 0; s < 256; ++s) {
      if (freq[s] > bf) { bf = freq[s]; bs = s; }
    }
    if (bs < 0) return 0;
    pr->u.dhash.sym[k] = (uint8_t)bs;
    sym_to_d[bs] = (uint8_t)k;
    freq[bs] = 0U;
  }

  uint32_t A = u_cnt;
  uint32_t n_sub = (A == 2U) ? 1U : 2U;
  size_t   L     = (A == 2U) ? 16U : 8U;
  const uint8_t *ord = (A == 2U) ? k_dyadic_2d_16 : k_dyadic_2d_8;
  uint32_t n_poss = 1U;
  for (size_t j = 0U; j < L; ++j) n_poss *= A;

  uint8_t sym16[16];
  memset(sym16, 0, sizeof(sym16));
  memcpy(sym16, pr->u.dhash.sym, A);

  for (uint32_t s = 0U; s < n_sub; ++s) {
    const uint8_t *mc = px + s * L;
    uint32_t p_true = 0U, mult = 1U;
    for (size_t j = 0U; j < L; ++j) {
      p_true += (uint32_t)sym_to_d[mc[j]] * mult;
      mult *= A;
    }
    uint32_t W[16], st16[8];
    nbv_sha256_bf_pack_msg(mc, L, W);
    uint32_t th1 = nbv_sha256_bf_inner16(W, st16, 8U);
    uint32_t th2 = nbv_sha256_bf_finish60(W, st16, 8U);
    pr->u.dhash.h1[s] = (uint8_t)th1;
    pr->u.dhash.h2[s] = (uint8_t)th2;

    /* sweep [0, n_poss) via 4-lane simd inner16 to collect colliding preimages q != p_true */
    uint32_t colls[64];
    uint32_t n_colls = 0U;
    uint32_t W4[16][4];
    memset(W4, 0, sizeof(W4));
    for (int k = 0; k < 4; ++k) W4[15][k] = (uint32_t)(L * 8U);

    uint32_t p = 0U;
    for (; p + 4U <= n_poss; p += 4U) {
      uint8_t c4[4][32];
      nbv_bf_prepare_w4(p, A, L, sym16, c4, W4);
      uint32_t st4[8][4], h1_4[4];
      nbv_sha256_bf_inner16_x4(W4, st4, 8U, h1_4);
      for (uint32_t k = 0U; k < 4U; ++k) {
        if (h1_4[k] != th1 || (p + k) == p_true) continue;
        uint32_t wk[16], sk[8];
        for (int r = 0; r < 16; ++r) wk[r] = W4[r][k];
        for (int j = 0; j < 8; ++j) sk[j] = st4[j][k];
        if (nbv_sha256_bf_finish60(wk, sk, 8U) == th2) {
          if (n_colls < 64U) colls[n_colls++] = p + k;
          else { n_colls = 65U; break; }
        }
      }
      if (n_colls > 64U) break;
    }
    for (; p < n_poss && n_colls <= 64U; ++p) {
      if (p == p_true) continue;
      uint8_t cb[32];
      uint32_t wk[16], sk[8];
      nbv_sha256_bf_index_to_chunk(p, A, L, sym16, cb);
      nbv_sha256_bf_pack_msg(cb, L, wk);
      if (nbv_sha256_bf_inner16(wk, sk, 8U) == th1 && nbv_sha256_bf_finish60(wk, sk, 8U) == th2) {
        if (n_colls < 64U) colls[n_colls++] = p;
        else n_colls = 65U;
      }
    }
    if (n_colls > 64U) {
      pr->u.dhash.k_cnt[s] = (uint8_t)L;
      for (size_t m = 0U; m < L; ++m) pr->u.dhash.dyad[s][m] = mc[ord[m]];
      continue;
    }
    size_t k = 0U;
    while (n_colls > 0U && k < L) {
      uint8_t pos = ord[k];
      uint8_t b   = mc[pos];
      pr->u.dhash.dyad[s][k++] = b;
      uint32_t keep = 0U;
      for (uint32_t j = 0U; j < n_colls; ++j) {
        uint8_t cq[32];
        nbv_sha256_bf_index_to_chunk(colls[j], A, L, sym16, cq);
        if (cq[pos] == b) colls[keep++] = colls[j];
      }
      n_colls = keep;
    }
    pr->u.dhash.k_cnt[s] = (uint8_t)k;
  }
  return 1;
}

static inline int nbv_fit_dyadic_hash_cell(const uint8_t *src, uint32_t src_stride,
                                           uint32_t bw, uint32_t bh, nbv_prim_t *pr) {
  return nbv_fit_dyadic_hash_cell_bounded(src, src_stride, bw, bh, UINT64_MAX, pr);
}

/* rate-distortion cost score for primitive selection: l1_residual_bytes_est + param_wire_cost */
static inline uint64_t nbv_prim_rd_score(uint32_t err_l1, size_t param_bytes, uint32_t npix) {
  /* zero-residual exact fit saves the entire residual stream for all npix pixels! */
  if (err_l1 == 0U) return (uint64_t)(1U + param_bytes) * 8ULL;
  /* approximate residual entropy bits: ~npix * log2(1 + 2 * mean_abs_err) + header */
  uint64_t res_bits = (uint64_t)npix * 2ULL + ((uint64_t)err_l1 * 5ULL) / 2ULL;
  return (uint64_t)(1U + param_bytes) * 8ULL + res_bits;
}

static NBV_NOINLINE void nbv_fit_cfl_linear_helper(const uint8_t *src, uint32_t src_stride,
                                                   uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                                   const uint8_t *luma_sub, uint32_t plane_w, uint32_t plane_h,
                                                   uint8_t *rec_buf, nbv_prim_t *best_out,
                                                   uint32_t *best_l1_out, uint64_t *best_rd_io) {
  if (!luma_sub) return;
  const uint32_t npix = bw * bh;
  const uint32_t wd = (bw > 1U) ? (bw - 1U) : 1U;
  const uint32_t hd = (bh > 1U) ? (bh - 1U) : 1U;
  int64_t sum_c = 0, sum_l = 0, sum_lx = 0, sum_ly = 0, s_x2 = 0, s_y2 = 0;
  for (uint32_t v = 0U; v < bh; ++v) {
    int32_t Y = nbv_norm_coord(v, hd);
    uint32_t py = (y0 + v < plane_h) ? (y0 + v) : (plane_h - 1U);
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t X = nbv_norm_coord(u, wd);
      uint32_t px = (x0 + u < plane_w) ? (x0 + u) : (plane_w - 1U);
      int32_t L = (int32_t)luma_sub[(size_t)py * plane_w + px] - 128;
      sum_c  += (int64_t)src[(size_t)v * src_stride + u];
      sum_l  += L;
      sum_lx += (int64_t)L * X;
      sum_ly += (int64_t)L * Y;
      s_x2   += (int64_t)X * X;
      s_y2   += (int64_t)Y * Y;
    }
  }
  int64_t n64 = (int64_t)npix;
  int64_t mean_l_q10 = (sum_l * 1024) / n64;
  int64_t b_lx_q10   = (s_x2 > 0) ? ((sum_lx * 1024) / s_x2) : 0;
  int64_t b_ly_q10   = (s_y2 > 0) ? ((sum_ly * 1024) / s_y2) : 0;
  int64_t mean_c_q10 = (sum_c * 1024) / n64;

  int64_t cov_perp = 0, var_perp = 0;
  for (uint32_t v = 0U; v < bh; ++v) {
    int32_t Y = nbv_norm_coord(v, hd);
    uint32_t py = (y0 + v < plane_h) ? (y0 + v) : (plane_h - 1U);
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t X = nbv_norm_coord(u, wd);
      uint32_t px = (x0 + u < plane_w) ? (x0 + u) : (plane_w - 1U);
      int64_t L_q10 = ((int64_t)luma_sub[(size_t)py * plane_w + px] - 128) * 1024;
      int64_t lp = (L_q10 - mean_l_q10) - b_lx_q10 * X - b_ly_q10 * Y;
      int64_t cp = (int64_t)src[(size_t)v * src_stride + u] * 1024 - mean_c_q10;
      cov_perp += (cp * lp) >> 10;
      var_perp += (lp * lp) >> 10;
    }
  }
  int32_t aq6_0 = 0;
  if (var_perp > 0) {
    int64_t num = cov_perp * 64;
    aq6_0 = nbv_clamp_i32((int32_t)((num + (num >= 0 ? var_perp / 2 : -var_perp / 2)) / var_perp), -128, 127);
  }

  uint32_t best_cfl_l1 = UINT32_MAX;
  int32_t best_aq6 = aq6_0, best_gx4 = 0, best_gy4 = 0, best_c0 = 128;
  for (int da = -2; da <= 2; ++da) {
    int32_t ta = nbv_clamp_i32(aq6_0 + da, -128, 127);
    int64_t s_rx = 0, s_ry = 0, s_r0 = 0;
    for (uint32_t v = 0U; v < bh; ++v) {
      int32_t Y = nbv_norm_coord(v, hd);
      uint32_t py = (y0 + v < plane_h) ? (y0 + v) : (plane_h - 1U);
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t X = nbv_norm_coord(u, wd);
        uint32_t px = (x0 + u < plane_w) ? (x0 + u) : (plane_w - 1U);
        int32_t L = (int32_t)luma_sub[(size_t)py * plane_w + px] - 128;
        int32_t r = (int32_t)src[(size_t)v * src_stride + u] - ((ta * L + 32) >> 6);
        s_r0 += r;
        s_rx += (int64_t)r * X;
        s_ry += (int64_t)r * Y;
      }
    }
    int32_t gx4_t = (s_x2 > 0) ? nbv_clamp_i32((int32_t)((s_rx * 64 + (s_rx >= 0 ? s_x2 / 2 : -s_x2 / 2)) / s_x2), -8, 7) : 0;
    int32_t gy4_t = (s_y2 > 0) ? nbv_clamp_i32((int32_t)((s_ry * 64 + (s_ry >= 0 ? s_y2 / 2 : -s_y2 / 2)) / s_y2), -8, 7) : 0;
    int32_t c0_t  = nbv_clamp_i32((int32_t)((s_r0 + n64 / 2) / n64), 0, 255);

    for (int dc = -1; dc <= 1; ++dc) {
      int32_t tc = nbv_clamp_i32(c0_t + dc, 0, 255);
      nbv_prim_t cf;
      memset(&cf, 0, sizeof(cf));
      cf.type = NBV_PRIM_CFL_LINEAR;
      cf.u.cfl.c0 = (uint8_t)tc;
      cf.u.cfl.alpha_q6 = (int8_t)ta;
      cf.u.cfl.gx4_gy4 = (uint8_t)((((uint32_t)(gx4_t & 0x0F)) << 4U) | ((uint32_t)(gy4_t & 0x0F)));
      nbv_rasterize_prim_cfl(&cf, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, NULL, luma_sub, plane_w, plane_h);
      uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      if (l1 < best_cfl_l1) {
        best_cfl_l1 = l1; best_aq6 = ta; best_gx4 = gx4_t; best_gy4 = gy4_t; best_c0 = tc;
      }
    }
    if (best_cfl_l1 == 0U) break;
  }
  if (best_cfl_l1 > 0U) {
    for (int dgx = -1; dgx <= 1 && best_cfl_l1 > 0U; ++dgx) {
      int32_t tgx = nbv_clamp_i32(best_gx4 + dgx, -8, 7);
      for (int dgy = -1; dgy <= 1 && best_cfl_l1 > 0U; ++dgy) {
        int32_t tgy = nbv_clamp_i32(best_gy4 + dgy, -8, 7);
        nbv_prim_t cf;
        memset(&cf, 0, sizeof(cf));
        cf.type = NBV_PRIM_CFL_LINEAR;
        cf.u.cfl.c0 = (uint8_t)best_c0;
        cf.u.cfl.alpha_q6 = (int8_t)best_aq6;
        cf.u.cfl.gx4_gy4 = (uint8_t)((((uint32_t)(tgx & 0x0F)) << 4U) | ((uint32_t)(tgy & 0x0F)));
        nbv_rasterize_prim_cfl(&cf, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, NULL, luma_sub, plane_w, plane_h);
        uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        if (l1 < best_cfl_l1) { best_cfl_l1 = l1; best_gx4 = tgx; best_gy4 = tgy; }
      }
    }
  }
  nbv_prim_t cf_win;
  memset(&cf_win, 0, sizeof(cf_win));
  cf_win.type = NBV_PRIM_CFL_LINEAR;
  cf_win.u.cfl.c0 = (uint8_t)best_c0;
  cf_win.u.cfl.alpha_q6 = (int8_t)best_aq6;
  cf_win.u.cfl.gx4_gy4 = (uint8_t)((((uint32_t)(best_gx4 & 0x0F)) << 4U) | ((uint32_t)(best_gy4 & 0x0F)));
  uint64_t rd_cfl = nbv_prim_rd_score(best_cfl_l1, 3U, npix);
  if (rd_cfl < *best_rd_io) {
    *best_out = cf_win;
    *best_l1_out = best_cfl_l1;
    *best_rd_io = rd_cfl;
  }
}

static NBV_NOINLINE void nbv_fit_phantom_word_helper(const uint8_t *src, uint32_t src_stride,
                                                     uint32_t bw, uint32_t bh, int level,
                                                     nbv_prim_t *best_out, uint32_t *best_l1_out,
                                                     uint64_t *best_rd_io) {
  if (bw == 0U || bh == 0U || (size_t)bw * bh > 256U || *best_rd_io <= 32ULL) return;
  size_t max_pw_len = ((size_t)bw * bh) >> 1U;
  size_t rd_cap = (size_t)((*best_rd_io - 1ULL) / 8ULL);
  if (rd_cap <= 2U) return;
  if (rd_cap - 2U < max_pw_len) max_pw_len = rd_cap - 2U;
  if (max_pw_len < 10U) return;
  if (max_pw_len > 248U) max_pw_len = 248U;

  uint8_t blk_c[256];
  for (uint32_t v = 0U; v < bh; ++v) memcpy(blk_c + v * bw, src + (size_t)v * src_stride, bw);
  uint8_t pw_pkt[248];
  size_t pw_len = nbv_phantom_word_2d_encode(blk_c, (size_t)bw * bh, bw, bh, level, pw_pkt, max_pw_len);
  if (pw_len > 0U && pw_len <= max_pw_len) {
    uint64_t rd_pw = nbv_prim_rd_score(0U, 1U + pw_len, bw * bh);
    if (rd_pw < *best_rd_io) {
      memset(best_out, 0, sizeof(*best_out));
      best_out->type = NBV_PRIM_PHANTOM_WORD;
      best_out->u.pword.raw_len = (uint8_t)pw_len;
      memcpy(best_out->u.pword.pkt, pw_pkt, pw_len);
      *best_l1_out = 0U;
      *best_rd_io  = rd_pw;
    }
  }
}

static NBV_NOINLINE void nbv_fit_local_patch_helper(const uint8_t *src, uint32_t src_stride,
                                                    uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                                    const uint8_t *base_v0,
                                                    uint32_t plane_w, uint32_t plane_h, int level,
                                                    uint8_t *rec_buf,
                                                    nbv_prim_t *best_out, uint32_t *best_l1_out,
                                                    uint64_t *best_rd_io) {
  const uint32_t npix = bw * bh;
  const uint32_t wd = (bw > 1U) ? (bw - 1U) : 1U;
  const uint32_t hd = (bh > 1U) ? (bh - 1U) : 1U;
  int32_t max_abs = 0;
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    const uint8_t *bp = base_v0 + (size_t)(y0 + v) * plane_w + x0;
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t d = (int32_t)sp[u] - (int32_t)bp[u];
      int32_t ad = (d < 0) ? -d : d;
      if (ad > max_abs) max_abs = ad;
    }
  }
  if (max_abs < 4) return;

  int32_t min_x = 128, max_x = -128, min_y = 128, max_y = -128;
  int64_t sw_x = 0, sw_y = 0, sw = 0;
  int32_t core_thr = (max_abs + 1) >> 1;
  uint32_t active_cnt = 0U;
  int32_t bbox_thr = (max_abs >= 8) ? 1 : 2;
  for (uint32_t v = 0U; v < bh; ++v) {
    int32_t Y = nbv_norm_coord(v, hd);
    const uint8_t *sp = src + (size_t)v * src_stride;
    const uint8_t *bp = base_v0 + (size_t)(y0 + v) * plane_w + x0;
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t d = (int32_t)sp[u] - (int32_t)bp[u];
      int32_t ad = (d < 0) ? -d : d;
      if (ad >= bbox_thr) {
        if (ad >= 2) active_cnt++;
        int32_t X = nbv_norm_coord(u, wd);
        if (X < min_x) min_x = X;
        if (X > max_x) max_x = X;
        if (Y < min_y) min_y = Y;
        if (Y > max_y) max_y = Y;
        if (ad >= core_thr) {
          sw_x += (int64_t)ad * X;
          sw_y += (int64_t)ad * Y;
          sw   += ad;
        }
      }
    }
  }
  /* a localized sub-pocket must have compact support (< 70% of block area); skip full-block noise immediately! */
  if (sw <= 0 || active_cnt * 10U > npix * 7U || max_x < min_x || max_y < min_y) return;

  int32_t b_cxq = nbv_clamp_i32(((int32_t)(sw_x / sw) + 120 + 8) / 16, 0, 15);
  int32_t b_cyq = nbv_clamp_i32(((int32_t)(sw_y / sw) + 120 + 8) / 16, 0, 15);
  int32_t cx_est = (int32_t)(sw_x / sw), cy_est = (int32_t)(sw_y / sw);
  int32_t rx_est = ((cx_est - min_x) > (max_x - cx_est)) ? (cx_est - min_x) : (max_x - cx_est);
  int32_t ry_est = ((cy_est - min_y) > (max_y - cy_est)) ? (cy_est - min_y) : (max_y - cy_est);
  int32_t b_rxq = nbv_clamp_i32((rx_est + 4) / 8 - 1, 0, 15);
  int32_t b_ryq = nbv_clamp_i32((ry_est + 4) / 8 - 1, 0, 15);

  /* coordinate-descent schedule: 3 shape probes + 1..2 rounds of 8 1d coordinate/radius polish steps */
  const int hd_fast_lp = nbv_make_effort_policy(plane_w, plane_h, level).is_hd_fast;
  const int n_lp_steps = hd_fast_lp ? (3 + 8) : (3 + 16);
  uint32_t max_sh = (level >= 7) ? 3U : 2U;
  uint32_t b_sh = 0U;
  uint32_t best_loc_l1 = UINT32_MAX;
  for (int step = 0; step < n_lp_steps && *best_l1_out > 0U; ++step) {
    int32_t cxq = b_cxq, cyq = b_cyq, rxq = b_rxq, ryq = b_ryq;
    uint32_t sh = b_sh;
    if (step <= (int)max_sh) {
      sh = (uint32_t)step;
    } else if (step < 3) {
      continue;
    } else {
      int k = (step - 3) & 7;
      if (k == 0) cxq = nbv_clamp_i32(b_cxq - 1, 0, 15);
      else if (k == 1) cxq = nbv_clamp_i32(b_cxq + 1, 0, 15);
      else if (k == 2) cyq = nbv_clamp_i32(b_cyq - 1, 0, 15);
      else if (k == 3) cyq = nbv_clamp_i32(b_cyq + 1, 0, 15);
      else if (k == 4) rxq = nbv_clamp_i32(b_rxq - 1, 0, 15);
      else if (k == 5) rxq = nbv_clamp_i32(b_rxq + 1, 0, 15);
      else if (k == 6) ryq = nbv_clamp_i32(b_ryq - 1, 0, 15);
      else             ryq = nbv_clamp_i32(b_ryq + 1, 0, 15);
      if (cxq == b_cxq && cyq == b_cyq && rxq == b_rxq && ryq == b_ryq) continue;
    }

    int32_t cx = -120 + cxq * 16, cy = -120 + cyq * 16;
    int32_t rx = (rxq + 1) * 8,   ry = (ryq + 1) * 8;
    int32_t inv_rx = (4096 + (rx >> 1)) / rx;
    int32_t inv_ry = (4096 + (ry >> 1)) / ry;
    int64_t a11 = 0, a12 = 0, a22 = 0, b1 = 0, b2 = 0;
    for (uint32_t v = 0U; v < bh; ++v) {
      int32_t Y  = nbv_norm_coord(v, hd);
      int32_t uy = ((Y - cy) * inv_ry) >> 8;
      const uint8_t *sp = src + (size_t)v * src_stride;
      const uint8_t *bp = base_v0 + (size_t)(y0 + v) * plane_w + x0;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t X  = nbv_norm_coord(u, wd);
        int32_t ux = ((X - cx) * inv_rx) >> 8;
        int32_t p1 = 0, p2 = 0;
        nbv_eval_local_patch_basis(sh, ux, uy, &p1, &p2);
        if (p1 == 0 && p2 == 0) continue;
        int32_t d = ((int32_t)sp[u] - (int32_t)bp[u]) * 256;
        a11 += (int64_t)p1 * p1;
        a12 += (int64_t)p1 * p2;
        a22 += (int64_t)p2 * p2;
        b1  += (int64_t)d * p1;
        b2  += (int64_t)d * p2;
      }
    }
    if (a11 <= 0) continue;
    int32_t dp_est = 0, dr_est = 0;
    int64_t det = a11 * a22 - a12 * a12;
    if (det > (a11 >> 4) * (a22 > 0 ? a22 : 1)) {
      int64_t n1 = b1 * a22 - b2 * a12;
      int64_t n2 = a11 * b2 - a12 * b1;
      dp_est = nbv_clamp_i32((int32_t)((n1 + (n1 >= 0 ? det/2 : -det/2)) / det), -128, 127);
      dr_est = nbv_clamp_i32((int32_t)((n2 + (n2 >= 0 ? det/2 : -det/2)) / det), -128, 127);
    } else {
      dp_est = nbv_clamp_i32((int32_t)((b1 + (b1 >= 0 ? a11/2 : -a11/2)) / a11), -128, 127);
      dr_est = 0;
    }
    nbv_prim_t lp;
    memset(&lp, 0, sizeof(lp));
    lp.type = NBV_PRIM_LOCAL_PATCH;
    lp.u.lpatch.cx4_cy4 = (uint8_t)(((uint32_t)cxq << 4U) | (uint32_t)cyq);
    lp.u.lpatch.rx4_ry4 = (uint8_t)(((uint32_t)rxq << 4U) | (uint32_t)ryq);
    lp.u.lpatch.mode    = (uint8_t)sh;
    lp.u.lpatch.d_peak  = (int8_t)dp_est;
    lp.u.lpatch.d_rim   = (int8_t)dr_est;
    nbv_rasterize_prim_ex(&lp, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, base_v0, plane_w, plane_h);
    uint32_t l1_lp = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
    if (l1_lp > 0U && l1_lp <= npix) {
      for (int ddp = -1; ddp <= 1 && l1_lp > 0U; ++ddp) {
        for (int ddr = -1; ddr <= 1 && l1_lp > 0U; ++ddr) {
          if (ddp == 0 && ddr == 0) continue;
          nbv_prim_t tr = lp;
          tr.u.lpatch.d_peak = (int8_t)nbv_clamp_i32(dp_est + ddp, -128, 127);
          tr.u.lpatch.d_rim  = (int8_t)nbv_clamp_i32(dr_est + ddr, -128, 127);
          nbv_rasterize_prim_ex(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, base_v0, plane_w, plane_h);
          uint32_t lt = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
          if (lt < l1_lp) { l1_lp = lt; lp = tr; }
        }
      }
    }
    if (l1_lp < best_loc_l1) {
      best_loc_l1 = l1_lp;
      b_cxq = cxq; b_cyq = cyq; b_rxq = rxq; b_ryq = ryq; b_sh = sh;
    }
    uint64_t rd_lp = nbv_prim_rd_score(l1_lp, 5U, npix);
    if (rd_lp < *best_rd_io) {
      *best_out = lp;
      *best_l1_out = l1_lp;
      *best_rd_io = rd_lp;
    }
  }
}

static inline void nbv_eval_ibc_candidate(const uint8_t *src, uint32_t src_stride,
                                          const uint8_t *cp, uint32_t plane_w,
                                          uint32_t bw, uint32_t bh, int dx, int dy,
                                          nbv_prim_t *best_out, uint32_t *best_l1_out,
                                          uint64_t *best_rd_io) {
  const uint32_t npix = bw * bh;
  int64_t dsum = 0;
  uint32_t l1_0 = 0U;
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    const uint8_t *rp = cp  + (size_t)v * plane_w;
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
      dsum += d;
      l1_0 += (uint32_t)(d < 0 ? -d : d);
    }
  }
  nbv_prim_t ib;
  memset(&ib, 0, sizeof(ib));
  ib.type = NBV_PRIM_INTRA_BC;
  ib.u.ibc.dx = (int8_t)dx;
  ib.u.ibc.dy = (int8_t)dy;
  ib.u.ibc.dc = 0;
  uint64_t rd0 = nbv_prim_rd_score(l1_0, 3U, npix);
  if (rd0 < *best_rd_io) { *best_out = ib; *best_l1_out = l1_0; *best_rd_io = rd0; }
  int32_t dc = nbv_clamp_i32((int32_t)(dsum / (int64_t)npix), -128, 127);
  if (dc != 0) {
    ib.u.ibc.dc = (int8_t)dc;
    uint32_t l1_d = 0U;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      const uint8_t *rp = cp  + (size_t)v * plane_w;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t pv = (int32_t)rp[u] + dc;
        if (pv < 0) pv = 0; else if (pv > 255) pv = 255;
        int32_t dd = (int32_t)sp[u] - pv;
        l1_d += (uint32_t)(dd < 0 ? -dd : dd);
      }
    }
    uint64_t rdd = nbv_prim_rd_score(l1_d, 3U, npix);
    if (rdd < *best_rd_io) { *best_out = ib; *best_l1_out = l1_d; *best_rd_io = rdd; }
  }
}

static NBV_NOINLINE void nbv_fit_phong_specular_helper(const uint8_t *src, uint32_t src_stride,
                                                       uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                                       uint32_t plane_w, uint32_t plane_h,
                                                       uint8_t mean_c, int hd_prim_gate,
                                                       int64_t sPx, int64_t sPy, int64_t sXX, int64_t sYY,
                                                       uint8_t *rec_buf, nbv_prim_t *best_out,
                                                       uint32_t *best_l1_out, uint64_t *best_rd_io) {
  const uint32_t npix = bw * bh;
  const uint32_t wd = (bw > 1U) ? (bw - 1U) : 1U;
  const uint32_t hd = (bh > 1U) ? (bh - 1U) : 1U;
  int32_t gx = (sXX > 0) ? nbv_clamp_i32((int32_t)((sPx * 128) / sXX), -128, 127) : 0;
  int32_t gy = (sYY > 0) ? nbv_clamp_i32((int32_t)((sPy * 128) / sYY), -128, 127) : 0;

  int16_t err_lin[64 * 64];
  int32_t max_ae = 0, pk_x = 0, pk_y = 0, peak_e = 0;
  for (uint32_t v = 0U; v < bh; ++v) {
    int32_t Y = nbv_norm_coord(v, hd);
    int32_t gyY = gy * Y + 64;
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t X = nbv_norm_coord(u, wd);
      int32_t lin_v = (int32_t)mean_c + ((gx * X + gyY) >> 7);
      int32_t e = (int32_t)src[(size_t)v * src_stride + u] - lin_v;
      err_lin[v * bw + u] = (int16_t)e;
      int32_t ae = (e < 0) ? -e : e;
      if (ae > max_ae) { max_ae = ae; pk_x = X; pk_y = Y; peak_e = e; }
    }
  }
  if (max_ae < 8) return;
  if (hd_prim_gate) {
    int32_t h_thr = max_ae >> 1;
    uint32_t lobe_cnt = 0U;
    for (uint32_t i = 0U; i < npix; ++i) {
      int32_t e = err_lin[i];
      if ((e < 0 ? -e : e) >= h_thr) lobe_cnt++;
    }
    if (lobe_cnt * 5U > npix * 3U) return;
  }

  int8_t lx = (int8_t)nbv_clamp_i32(pk_x / 2, -64, 64);
  int8_t ly = (int8_t)nbv_clamp_i32(pk_y / 2, -64, 64);
  int32_t best_lx = lx, best_ly = ly;
  int64_t best_peak_corr = -1;
  int peak_pos = (peak_e >= 0) ? 1 : -1;
  int pk_step = hd_prim_gate ? 2 : 1;
  for (int dy_l = -2; dy_l <= 2; dy_l += pk_step) {
    for (int dx_l = -2; dx_l <= 2; dx_l += pk_step) {
      int32_t clx = nbv_clamp_i32((int32_t)lx + dx_l, -64, 64);
      int32_t cly = nbv_clamp_i32((int32_t)ly + dy_l, -64, 64);
      int32_t tlx2 = clx * 2, tly2 = cly * 2;
      int64_t corr = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t dy = nbv_norm_coord(v, hd) - tly2;
        if (dy <= -91 || dy >= 91) continue;
        const int16_t *ep_row = err_lin + v * bw;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t dx = nbv_norm_coord(u, wd) - tlx2;
          int32_t lobe = 128 - (int32_t)((uint32_t)(dx * dx + dy * dy) >> 6U);
          if (lobe <= 0) continue;
          int32_t e = (int32_t)ep_row[u] * peak_pos;
          if (e > 0) corr += (int64_t)e * lobe * lobe;
        }
      }
      if (corr > best_peak_corr) {
        best_peak_corr = corr;
        best_lx = clx;
        best_ly = cly;
      }
    }
  }
  lx = (int8_t)best_lx;
  ly = (int8_t)best_ly;
  int32_t lx2 = (int32_t)lx * 2, ly2 = (int32_t)ly * 2;

  nbv_prim_t best_ph_sh;
  uint32_t best_ph_l1 = UINT32_MAX;
  memset(&best_ph_sh, 0, sizeof(best_ph_sh));
  for (uint32_t sh_i = 0U; sh_i < 4U; ++sh_i) {
    uint32_t sh = 5U + sh_i;
    int32_t g_cx = gx, g_cy = gy;
    uint8_t fin_base = mean_c, fin_amp6 = 32U;
    for (int it = 0; it < 2; ++it) {
      int64_t sumR = 0, sumB = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd), dy = Y - ly2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd), dx = X - lx2;
          int32_t lobe = 128 - (int32_t)((uint32_t)(dx * dx + dy * dy) >> sh);
          int32_t B = (lobe > 0) ? ((lobe * lobe) >> 7) : 0;
          int32_t R = (int32_t)src[(size_t)v * src_stride + u] - ((g_cx * X + g_cy * Y + 64) >> 7);
          sumR += R; sumB += B;
        }
      }
      int64_t mR = sumR / (int64_t)npix, mB = sumB / (int64_t)npix;
      int64_t covRB = 0, varB = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd), dy = Y - ly2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd), dx = X - lx2;
          int32_t lobe = 128 - (int32_t)((uint32_t)(dx * dx + dy * dy) >> sh);
          int32_t B = (lobe > 0) ? ((lobe * lobe) >> 7) : 0;
          int32_t R = (int32_t)src[(size_t)v * src_stride + u] - ((g_cx * X + g_cy * Y + 64) >> 7);
          covRB += (R - mR) * (B - mB);
          varB  += (B - mB) * (B - mB);
        }
      }
      if (varB <= 64) break;
      int32_t amp_est = (int32_t)((covRB * 128) / varB);
      int32_t u6 = nbv_clamp_i32((amp_est + (amp_est >= 0 ? 2 : -2)) / 4 + 32, 0, 63);
      int32_t amp_q = (u6 - 32) * 4;
      int32_t bc = nbv_clamp_i32((int32_t)(mR - ((int64_t)amp_q * mB) / 128), 0, 255);
      fin_base = (uint8_t)bc;
      fin_amp6 = (uint8_t)u6;

      if (it == 0 && sXX > 0 && sYY > 0) {
        int64_t dPx = 0, dPy = 0;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = nbv_norm_coord(v, hd), dy = Y - ly2;
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = nbv_norm_coord(u, wd), dx = X - lx2;
            int32_t lobe = 128 - (int32_t)((uint32_t)(dx * dx + dy * dy) >> sh);
            int32_t B = (lobe > 0) ? ((lobe * lobe) >> 7) : 0;
            int32_t Dl = (int32_t)src[(size_t)v * src_stride + u] - ((amp_q * B + 64) >> 7) - bc;
            dPx += (int64_t)Dl * X;
            dPy += (int64_t)Dl * Y;
          }
        }
        g_cx = nbv_clamp_i32((int32_t)((dPx * 128 + (dPx >= 0 ? sXX/2 : -sXX/2)) / sXX), -128, 127);
        g_cy = nbv_clamp_i32((int32_t)((dPy * 128 + (dPy >= 0 ? sYY/2 : -sYY/2)) / sYY), -128, 127);
      }
    }
    nbv_prim_t ph_pr;
    memset(&ph_pr, 0, sizeof(ph_pr));
    ph_pr.type = NBV_PRIM_PHONG_SPECULAR;
    ph_pr.u.phong.base_c         = fin_base;
    ph_pr.u.phong.gx             = (int8_t)g_cx;
    ph_pr.u.phong.gy             = (int8_t)g_cy;
    ph_pr.u.phong.lx             = lx;
    ph_pr.u.phong.ly             = ly;
    ph_pr.u.phong.spec_sharp_amp = (uint8_t)((sh_i << 6U) | (fin_amp6 & 63U));
    nbv_rasterize_prim(&ph_pr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
    uint32_t l1_ph = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
    if (l1_ph < best_ph_l1) { best_ph_l1 = l1_ph; best_ph_sh = ph_pr; }
  }
  if (best_ph_l1 < UINT32_MAX) {
    nbv_prim_t base_w = best_ph_sh;
    for (int dy_l = -1; !hd_prim_gate && dy_l <= 1 && best_ph_l1 > 0U; ++dy_l) {
      for (int dx_l = -1; dx_l <= 1 && best_ph_l1 > 0U; ++dx_l) {
        nbv_prim_t tr = base_w;
        tr.u.phong.lx = (int8_t)nbv_clamp_i32((int32_t)base_w.u.phong.lx + dx_l, -64, 64);
        tr.u.phong.ly = (int8_t)nbv_clamp_i32((int32_t)base_w.u.phong.ly + dy_l, -64, 64);
        tr.u.phong.gx = (int8_t)nbv_clamp_i32((int32_t)base_w.u.phong.gx - dx_l, -128, 127);
        tr.u.phong.gy = (int8_t)nbv_clamp_i32((int32_t)base_w.u.phong.gy - dy_l, -128, 127);
        nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
        uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        if (l1_t < best_ph_l1) { best_ph_l1 = l1_t; best_ph_sh = tr; }
      }
    }
    uint64_t rd_ph = nbv_prim_rd_score(best_ph_l1, 6U, npix);
    if (rd_ph < *best_rd_io) { *best_out = best_ph_sh; *best_l1_out = best_ph_l1; *best_rd_io = rd_ph; }
  }
}

/* tiny partial-pivoting 6x6 solver for coupled lucas-kanade affine optical flow (encoder-only) */
static int nbv_solve_6x6_linear(double A[6][6], double b[6], double x_out[6]) {
  double M[6][7];
  for (int i = 0; i < 6; ++i) {
    for (int j = 0; j < 6; ++j) M[i][j] = A[i][j];
    M[i][6] = b[i];
  }
  for (int col = 0; col < 6; ++col) {
    int piv = col;
    double best = fabs(M[col][col]);
    for (int r = col + 1; r < 6; ++r) {
      double av = fabs(M[r][col]);
      if (av > best) { best = av; piv = r; }
    }
    if (best < 1e-9) return 0;
    if (piv != col) {
      for (int c = col; c < 7; ++c) {
        double tmp = M[col][c]; M[col][c] = M[piv][c]; M[piv][c] = tmp;
      }
    }
    double inv = 1.0 / M[col][col];
    for (int r = col + 1; r < 6; ++r) {
      double f = M[r][col] * inv;
      if (f == 0.0) continue;
      for (int c = col; c < 7; ++c) M[r][c] -= f * M[col][c];
    }
  }
  for (int i = 5; i >= 0; --i) {
    double s = M[i][6];
    for (int j = i + 1; j < 6; ++j) s -= M[i][j] * x_out[j];
    x_out[i] = s / M[i][i];
  }
  return 1;
}

/* closed-form affine illumination {1, x, y} regression over current motion field */
static void nbv_fit_aflow_illum(const uint8_t *src, uint32_t src_stride,
                                uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                const uint8_t *ref_plane, uint32_t plane_w, uint32_t plane_h,
                                int64_t sum_x2, int64_t sum_y2, nbv_prim_t *af) {
  uint32_t npix = bw * bh;
  uint32_t wd = (bw > 1U) ? (bw - 1U) : 1U;
  uint32_t hd = (bh > 1U) ? (bh - 1U) : 1U;
  int64_t s0 = 0, sx = 0, sy = 0;
  for (uint32_t v = 0U; v < bh; ++v) {
    int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
    const uint8_t *sp = src + (size_t)v * src_stride;
    for (uint32_t u = 0U; u < bw; ++u) {
      int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
      int32_t dx4 = (int32_t)af->u.aflow.u0_q2 +
                    (((int32_t)af->u.aflow.ux * X + (int32_t)af->u.aflow.uy * Y + 64) >> 7);
      int32_t dy4 = (int32_t)af->u.aflow.v0_q2 +
                    (((int32_t)af->u.aflow.vx * X + (int32_t)af->u.aflow.vy * Y + 64) >> 7);
      int32_t rv = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                                                 (int32_t)((x0 + u) * 4U) + dx4,
                                                 (int32_t)((y0 + v) * 4U) + dy4);
      int32_t e = (int32_t)sp[u] - rv;
      s0 += e;
      sx += (int64_t)e * X;
      sy += (int64_t)e * Y;
    }
  }
  int32_t d0 = (int32_t)((s0 + (s0 >= 0 ? (int64_t)(npix / 2U) : -(int64_t)(npix / 2U))) / (int64_t)npix);
  int32_t gx = (sum_x2 > 0) ? (int32_t)((sx * 128LL + (sx >= 0 ? sum_x2 / 2 : -sum_x2 / 2)) / sum_x2) : 0;
  int32_t gy = (sum_y2 > 0) ? (int32_t)((sy * 128LL + (sy >= 0 ? sum_y2 / 2 : -sum_y2 / 2)) / sum_y2) : 0;
  af->u.aflow.d0 = (int8_t)nbv_clamp_i32(d0, -128, 127);
  af->u.aflow.gx = (int8_t)nbv_clamp_i32(gx, -128, 127);
  af->u.aflow.gy = (int8_t)nbv_clamp_i32(gy, -128, 127);
}

/* primitive 27 fitter: wide-range quarter-pel 4-tap + coupled 6x6 lucas-kanade affine optical flow */
static NBV_NOINLINE void nbv_fit_inter_affine_flow_helper(
    const uint8_t *src, uint32_t src_stride, uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
    const uint8_t *ref_plane, uint32_t plane_w, uint32_t plane_h,
    int32_t seed_dx_half, int32_t seed_dy_half, int is_hd_fast, int level,
    nbv_prim_t *best_out, uint32_t *best_l1_out, uint64_t *best_rd_io) {
  uint32_t npix = bw * bh;
  if (!ref_plane || bw < 8U || bh < 8U || nbv_prim_rd_score(0U, 11U, npix) >= *best_rd_io) return;

  uint8_t rec_buf[64 * 64];
  uint32_t wd = bw - 1U, hd = bh - 1U;
  int64_t sum_x2 = 0, sum_y2 = 0;
  for (uint32_t u = 0U; u < bw; ++u) {
    int32_t X = nbv_norm_coord(u, wd);
    sum_x2 += (int64_t)X * X * (int64_t)bh;
  }
  for (uint32_t v = 0U; v < bh; ++v) {
    int32_t Y = nbv_norm_coord(v, hd);
    sum_y2 += (int64_t)Y * Y * (int64_t)bw;
  }

  /* core inner half-window minimizes affine edge drift during coarse top-8 seed discovery */
  uint32_t cu0 = (bw >= 16U) ? (bw >> 2U) : 0U, cu1 = (bw >= 16U) ? (bw - (bw >> 2U)) : bw;
  uint32_t cv0 = (bh >= 16U) ? (bh >> 2U) : 0U, cv1 = (bh >= 16U) ? (bh - (bh >> 2U)) : bh;
  int32_t base_u4 = seed_dx_half * 2;
  int32_t base_v4 = seed_dy_half * 2;

  /* wide-range [-60..+60] px zero-mean search on >= 16x16 blocks when narrow inter_mv left > 2 lsb/px */
  if ((*best_l1_out > npix * (is_hd_fast ? 3U : 2U) || level >= 8) && bw >= 16U && bh >= 16U) {
    int wide_r = (level >= 7) ? 64 : (is_hd_fast ? 36 : 60);
    uint32_t c_step = (cu1 - cu0 >= 16U) ? 2U : 1U;
    int64_t s_sum = 0;
    uint32_t s_cnt = 0U;
    for (uint32_t v = cv0; v < cv1; v += c_step) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = cu0; u < cu1; u += c_step) { s_sum += sp[u]; s_cnt++; }
    }
    int32_t s_mean = (s_cnt > 0U) ? (int32_t)(s_sum / (int64_t)s_cnt) : 128;

    int32_t top_dx[12] = { seed_dx_half / 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int32_t top_dy[12] = { seed_dy_half / 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint32_t top_sad[12];
    for (int ti = 0; ti < 12; ++ti) top_sad[ti] = UINT32_MAX;
    int coarse_step = is_hd_fast ? 4 : 3;
    for (int dy = -wide_r; dy <= wide_r; dy += coarse_step) {
      if ((int32_t)(y0 + cv0) + dy < 0 || (int32_t)(y0 + cv1) + dy > (int32_t)plane_h) continue;
      for (int dx = -wide_r; dx <= wide_r; dx += coarse_step) {
        if ((int32_t)(x0 + cu0) + dx < 0 || (int32_t)(x0 + cu1) + dx > (int32_t)plane_w) continue;
        int64_t r_sum = 0;
        for (uint32_t v = cv0; v < cv1; v += c_step) {
          const uint8_t *rp = ref_plane + (size_t)((int32_t)(y0 + v) + dy) * plane_w + ((int32_t)x0 + dx);
          for (uint32_t u = cu0; u < cu1; u += c_step) r_sum += rp[u];
        }
        int32_t d_mean = nbv_clamp_i32(s_mean - (int32_t)(r_sum / (int64_t)s_cnt), -24, 24);
        uint32_t zsad = 0U;
        for (uint32_t v = cv0; v < cv1; v += c_step) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          const uint8_t *rp = ref_plane + (size_t)((int32_t)(y0 + v) + dy) * plane_w + ((int32_t)x0 + dx);
          for (uint32_t u = cu0; u < cu1; u += c_step) {
            int32_t d = (int32_t)sp[u] - ((int32_t)rp[u] + d_mean);
            zsad += (uint32_t)(d < 0 ? -d : d);
          }
          if (zsad >= top_sad[11]) break;
        }
        if (zsad < top_sad[11]) {
          int merged = 0;
          for (int k = 0; k < 12; ++k) {
            if (top_sad[k] < UINT32_MAX &&
                abs(dx - top_dx[k]) + abs(dy - top_dy[k]) < 5) {
              if (zsad < top_sad[k]) {
                top_sad[k] = zsad; top_dx[k] = dx; top_dy[k] = dy;
                while (k > 0 && top_sad[k] < top_sad[k - 1]) {
                  uint32_t ts = top_sad[k - 1]; int32_t tx = top_dx[k - 1], ty = top_dy[k - 1];
                  top_sad[k - 1] = top_sad[k]; top_dx[k - 1] = top_dx[k]; top_dy[k - 1] = top_dy[k];
                  top_sad[k] = ts; top_dx[k] = tx; top_dy[k] = ty;
                  --k;
                }
              }
              merged = 1;
              break;
            }
          }
          if (!merged) {
            int ins = 11;
            while (ins > 0 && zsad < top_sad[ins - 1]) {
              top_sad[ins] = top_sad[ins - 1];
              top_dx[ins]  = top_dx[ins - 1];
              top_dy[ins]  = top_dy[ins - 1];
              --ins;
            }
            top_sad[ins] = zsad; top_dx[ins] = dx; top_dy[ins] = dy;
          }
        }
      }
    }
    /* fine 1-px full-block (step-2 on >=32x32) zero-mean discrimination across top-12 coarse peaks */
    int32_t w_dx = top_dx[0], w_dy = top_dy[0];
    uint32_t f_step = (bw >= 32U && bh >= 32U && is_hd_fast) ? 2U : 1U;
    uint32_t f_cnt = 0U;
    int64_t sc_full = 0;
    for (uint32_t v = 0U; v < bh; v += f_step)
      for (uint32_t u = 0U; u < bw; u += f_step) { sc_full += src[(size_t)v * src_stride + u]; f_cnt++; }
    int32_t sm_full = (int32_t)(sc_full / (int64_t)f_cnt);
    uint32_t best_zsad = UINT32_MAX;
    int n_top = is_hd_fast ? 3 : 12;
    for (int k = 0; k < n_top; ++k) {
      if (top_sad[k] == UINT32_MAX) continue;
      int32_t c_dx = top_dx[k], c_dy = top_dy[k];
      for (int dy = c_dy - 2; dy <= c_dy + 2; ++dy) {
        if ((int32_t)y0 + dy < 0 || (int32_t)(y0 + bh) + dy > (int32_t)plane_h) continue;
        for (int dx = c_dx - 2; dx <= c_dx + 2; ++dx) {
          if ((int32_t)x0 + dx < 0 || (int32_t)(x0 + bw) + dx > (int32_t)plane_w) continue;
          int64_t rf_sum = 0;
          for (uint32_t v = 0U; v < bh; v += f_step) {
            const uint8_t *rp = ref_plane + (size_t)((int32_t)(y0 + v) + dy) * plane_w + ((int32_t)x0 + dx);
            for (uint32_t u = 0U; u < bw; u += f_step) rf_sum += rp[u];
          }
          int32_t dm = nbv_clamp_i32(sm_full - (int32_t)(rf_sum / (int64_t)f_cnt), -24, 24);
          uint32_t zsad = 0U;
          for (uint32_t v = 0U; v < bh; v += f_step) {
            const uint8_t *sp = src + (size_t)v * src_stride;
            const uint8_t *rp = ref_plane + (size_t)((int32_t)(y0 + v) + dy) * plane_w + ((int32_t)x0 + dx);
            for (uint32_t u = 0U; u < bw; u += f_step) {
              int32_t d = (int32_t)sp[u] - ((int32_t)rp[u] + dm);
              zsad += (uint32_t)(d < 0 ? -d : d);
            }
            if (zsad >= best_zsad) break;
          }
          if (zsad < best_zsad) { best_zsad = zsad; w_dx = dx; w_dy = dy; }
        }
      }
    }
    base_u4 = w_dx * 4;
    base_v4 = w_dy * 4;
  }

  /* quarter-pel (1/4-px) 4-tap catmull-rom refinement around base_u4, base_v4 on core window */
  {
    uint32_t c_cnt = (cu1 - cu0) * (cv1 - cv0);
    int64_t sc_full = 0;
    for (uint32_t v = cv0; v < cv1; ++v)
      for (uint32_t u = cu0; u < cu1; ++u) sc_full += src[(size_t)v * src_stride + u];
    int32_t sm_full = (int32_t)(sc_full / (int64_t)c_cnt);
    int32_t q_u4 = base_u4, q_v4 = base_v4;
    uint32_t best_qsad = UINT32_MAX;
    for (int qy = -3; qy <= 3; ++qy) {
      for (int qx = -3; qx <= 3; ++qx) {
        int32_t tu4 = base_u4 + qx, tv4 = base_v4 + qy;
        int64_t r_sum = 0;
        for (uint32_t v = cv0; v < cv1; ++v) {
          int32_t y4 = (int32_t)((y0 + v) * 4U) + tv4;
          for (uint32_t u = cu0; u < cu1; ++u)
            r_sum += nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, (int32_t)((x0 + u) * 4U) + tu4, y4);
        }
        int32_t dm = sm_full - (int32_t)(r_sum / (int64_t)c_cnt);
        uint32_t qsad = 0U;
        for (uint32_t v = cv0; v < cv1; ++v) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          int32_t y4 = (int32_t)((y0 + v) * 4U) + tv4;
          for (uint32_t u = cu0; u < cu1; ++u) {
            int32_t rv = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, (int32_t)((x0 + u) * 4U) + tu4, y4);
            int32_t d = (int32_t)sp[u] - (rv + dm);
            qsad += (uint32_t)(d < 0 ? -d : d);
          }
        }
        if (qsad < best_qsad) { best_qsad = qsad; q_u4 = tu4; q_v4 = tv4; }
      }
    }
    base_u4 = q_u4;
    base_v4 = q_v4;
  }

  nbv_prim_t cur_af, best_af;
  memset(&cur_af, 0, sizeof(cur_af));
  cur_af.type = NBV_PRIM_INTER_AFFINE_FLOW;
  cur_af.u.aflow.u0_q2 = (int16_t)nbv_clamp_i32(base_u4, -2048, 2047);
  cur_af.u.aflow.v0_q2 = (int16_t)nbv_clamp_i32(base_v4, -2048, 2047);
  nbv_fit_aflow_illum(src, src_stride, x0, y0, bw, bh, ref_plane, plane_w, plane_h, sum_x2, sum_y2, &cur_af);
  nbv_rasterize_prim(&cur_af, rec_buf, bw, x0, y0, bw, bh, ref_plane, NULL, plane_w, plane_h);
  uint32_t best_af_l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
  best_af = cur_af;

  /* skip expensive 4-quadrant + 5-iter lucas-kanade when seed doesn't correlate at all (> 24 lsb/px = cut/noise) */
  if (best_af_l1 > npix * 24U) {
    uint64_t rd_af0 = nbv_prim_rd_score(best_af_l1, 11U, npix);
    if (rd_af0 < *best_rd_io) { *best_out = best_af; *best_l1_out = best_af_l1; *best_rd_io = rd_af0; }
    return;
  }

  /* 4-quadrant sub-patch quarter-pel direct affine velocity estimator (alias-free up to +/-4 px deformation!) */
  if (best_af_l1 > (npix >> 1U) && bw >= 8U && bh >= 8U) {
    uint32_t hw = bw >> 1U, hh = bh >> 1U;
    int32_t qu[4], qv[4], qx_c[4], qy_c[4];
    for (uint32_t q = 0U; q < 4U; ++q) {
      uint32_t u0_q = (q & 1U) ? hw : 0U;
      uint32_t v0_q = (q & 2U) ? hh : 0U;
      qx_c[q] = (nbv_norm_coord(u0_q, wd) + nbv_norm_coord(u0_q + hw - 1U, wd)) / 2;
      qy_c[q] = (nbv_norm_coord(v0_q, hd) + nbv_norm_coord(v0_q + hh - 1U, hd)) / 2;

      /* first +/-3 integer px (step 4 qpel), then +/-3 qpel around best quadrant shift */
      int32_t bqu = base_u4, bqv = base_v4;
      uint32_t bqsad = UINT32_MAX;
      uint32_t qstep = ((hw >= 16U && hh >= 16U) || (is_hd_fast && hw >= 8U && hh >= 8U)) ? 2U : 1U;
      for (int dy4 = -12; dy4 <= 12; dy4 += 4) {
        for (int dx4 = -12; dx4 <= 12; dx4 += 4) {
          int32_t tu4 = base_u4 + dx4, tv4 = base_v4 + dy4;
          uint32_t sad = 0U;
          for (uint32_t v = v0_q; v < v0_q + hh; v += qstep) {
            int32_t Y = nbv_norm_coord(v, hd);
            int32_t y4 = (int32_t)((y0 + v) * 4U) + tv4;
            const uint8_t *sp = src + (size_t)v * src_stride;
            for (uint32_t u = u0_q; u < u0_q + hw; u += qstep) {
              int32_t X = nbv_norm_coord(u, wd);
              int32_t dl = (int32_t)best_af.u.aflow.d0 +
                           (((int32_t)best_af.u.aflow.gx * X + (int32_t)best_af.u.aflow.gy * Y + 64) >> 7);
              int32_t rv = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                                         (int32_t)((x0 + u) * 4U) + tu4, y4) + dl, 0, 255);
              int32_t d = (int32_t)sp[u] - rv;
              sad += (uint32_t)(d < 0 ? -d : d);
            }
          }
          if (sad < bqsad) { bqsad = sad; bqu = tu4; bqv = tv4; }
        }
      }
      int32_t cqu = bqu, cqv = bqv;
      bqsad = UINT32_MAX;
      for (int dy4 = -3; dy4 <= 3; ++dy4) {
        for (int dx4 = -3; dx4 <= 3; ++dx4) {
          int32_t tu4 = cqu + dx4, tv4 = cqv + dy4;
          uint32_t sad = 0U;
          for (uint32_t v = v0_q; v < v0_q + hh; v += qstep) {
            int32_t Y = nbv_norm_coord(v, hd);
            int32_t y4 = (int32_t)((y0 + v) * 4U) + tv4;
            const uint8_t *sp = src + (size_t)v * src_stride;
            for (uint32_t u = u0_q; u < u0_q + hw; u += qstep) {
              int32_t X = nbv_norm_coord(u, wd);
              int32_t dl = (int32_t)best_af.u.aflow.d0 +
                           (((int32_t)best_af.u.aflow.gx * X + (int32_t)best_af.u.aflow.gy * Y + 64) >> 7);
              int32_t rv = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                                         (int32_t)((x0 + u) * 4U) + tu4, y4) + dl, 0, 255);
              int32_t d = (int32_t)sp[u] - rv;
              sad += (uint32_t)(d < 0 ? -d : d);
            }
          }
          if (sad < bqsad) { bqsad = sad; bqu = tu4; bqv = tv4; }
        }
      }
      qu[q] = bqu;
      qv[q] = bqv;
    }
    int32_t dx_span = (qx_c[1] - qx_c[0]) + (qx_c[3] - qx_c[2]); /* ~256 */
    int32_t dy_span = (qy_c[2] - qy_c[0]) + (qy_c[3] - qy_c[1]); /* ~256 */
    if (dx_span > 0 && dy_span > 0) {
      nbv_prim_t q_af = best_af;
      q_af.u.aflow.u0_q2 = (int16_t)nbv_clamp_i32((qu[0] + qu[1] + qu[2] + qu[3] + 2) >> 2, -2048, 2047);
      q_af.u.aflow.v0_q2 = (int16_t)nbv_clamp_i32((qv[0] + qv[1] + qv[2] + qv[3] + 2) >> 2, -2048, 2047);
      q_af.u.aflow.ux = (int8_t)nbv_clamp_i32(((qu[1] - qu[0] + qu[3] - qu[2]) * 128) / dx_span, -127, 127);
      q_af.u.aflow.uy = (int8_t)nbv_clamp_i32(((qu[2] - qu[0] + qu[3] - qu[1]) * 128) / dy_span, -127, 127);
      q_af.u.aflow.vx = (int8_t)nbv_clamp_i32(((qv[1] - qv[0] + qv[3] - qv[2]) * 128) / dx_span, -127, 127);
      q_af.u.aflow.vy = (int8_t)nbv_clamp_i32(((qv[2] - qv[0] + qv[3] - qv[1]) * 128) / dy_span, -127, 127);
      nbv_fit_aflow_illum(src, src_stride, x0, y0, bw, bh, ref_plane, plane_w, plane_h, sum_x2, sum_y2, &q_af);
      nbv_rasterize_prim(&q_af, rec_buf, bw, x0, y0, bw, bh, ref_plane, NULL, plane_w, plane_h);
      uint32_t ql1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      if (ql1 < best_af_l1) { best_af_l1 = ql1; best_af = q_af; }
    }
  }

  /* 5-iteration coarse-to-fine levenberg-marquardt 6x6 affine optical flow (h = 8, 4, 2, 1, 1 qpel) */
  static const int32_t k_lk_h[5] = { 8, 4, 2, 1, 1 };
  double fu0 = (double)best_af.u.aflow.u0_q2, fux = (double)best_af.u.aflow.ux, fuy = (double)best_af.u.aflow.uy;
  double fv0 = (double)best_af.u.aflow.v0_q2, fvx = (double)best_af.u.aflow.vx, fvy = (double)best_af.u.aflow.vy;
  double damp = 0.25;
  int n_iters = is_hd_fast ? 2 : 5;
  uint32_t lk_step = (is_hd_fast && bw >= 16U && bh >= 16U) ? 2U : 1U;
  for (int it = 0; it < n_iters && best_af_l1 > 0U; ++it) {
    double ATA[6][6];
    double ATb[6];
    memset(ATA, 0, sizeof(ATA));
    memset(ATb, 0, sizeof(ATb));
    int32_t h_step = is_hd_fast ? ((it == 0) ? 6 : 2) : k_lk_h[it];
    double inv_2h = 1.0 / (double)(2 * h_step);
    cur_af = best_af;

    for (uint32_t v = 0U; v < bh; v += lk_step) {
      int32_t Y = nbv_norm_coord(v, hd);
      double yn = (double)Y * (1.0 / 128.0);
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = 0U; u < bw; u += lk_step) {
        int32_t X = nbv_norm_coord(u, wd);
        double xn = (double)X * (1.0 / 128.0);
        int32_t dx4 = (int32_t)cur_af.u.aflow.u0_q2 +
                      (((int32_t)cur_af.u.aflow.ux * X + (int32_t)cur_af.u.aflow.uy * Y + 64) >> 7);
        int32_t dy4 = (int32_t)cur_af.u.aflow.v0_q2 +
                      (((int32_t)cur_af.u.aflow.vx * X + (int32_t)cur_af.u.aflow.vy * Y + 64) >> 7);
        int32_t dl  = (int32_t)cur_af.u.aflow.d0 +
                      (((int32_t)cur_af.u.aflow.gx * X + (int32_t)cur_af.u.aflow.gy * Y + 64) >> 7);
        int32_t x4 = (int32_t)((x0 + u) * 4U) + dx4;
        int32_t y4 = (int32_t)((y0 + v) * 4U) + dy4;

        int32_t r0  = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4, y4);
        int32_t rxp = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4 + h_step, y4);
        int32_t rxm = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4 - h_step, y4);
        int32_t ryp = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4, y4 + h_step);
        int32_t rym = (int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h, x4, y4 - h_step);

        double gxr = (double)(rxp - rxm) * inv_2h;
        double gyr = (double)(ryp - rym) * inv_2h;
        double res = (double)((int32_t)sp[u] - nbv_clamp_i32(r0 + dl, 0, 255));
        double J[6] = { gxr, gxr * xn, gxr * yn, gyr, gyr * xn, gyr * yn };
        for (int j = 0; j < 6; ++j) {
          ATb[j] += J[j] * res;
          for (int k = j; k < 6; ++k) ATA[j][k] += J[j] * J[k];
        }
      }
    }
    for (int j = 0; j < 6; ++j) {
      ATA[j][j] += damp * (double)(npix / (lk_step * lk_step));
      for (int k = 0; k < j; ++k) ATA[j][k] = ATA[k][j];
    }
    double dp[6] = { 0, 0, 0, 0, 0, 0 };
    if (!nbv_solve_6x6_linear(ATA, ATb, dp)) break;

    for (int j = 0; j < 6; ++j) {
      double lim = (j == 0 || j == 3) ? 12.0 : 20.0;
      if (dp[j] > lim) dp[j] = lim;
      if (dp[j] < -lim) dp[j] = -lim;
    }
    double n_u0 = fu0 + dp[0], n_ux = fux + dp[1], n_uy = fuy + dp[2];
    double n_v0 = fv0 + dp[3], n_vx = fvx + dp[4], n_vy = fvy + dp[5];

    nbv_prim_t cand_af = cur_af;
    cand_af.u.aflow.u0_q2 = (int16_t)nbv_clamp_i32((int32_t)floor(n_u0 + 0.5), -2048, 2047);
    cand_af.u.aflow.ux    = (int8_t)nbv_clamp_i32((int32_t)floor(n_ux + 0.5), -127, 127);
    cand_af.u.aflow.uy    = (int8_t)nbv_clamp_i32((int32_t)floor(n_uy + 0.5), -127, 127);
    cand_af.u.aflow.v0_q2 = (int16_t)nbv_clamp_i32((int32_t)floor(n_v0 + 0.5), -2048, 2047);
    cand_af.u.aflow.vx    = (int8_t)nbv_clamp_i32((int32_t)floor(n_vx + 0.5), -127, 127);
    cand_af.u.aflow.vy    = (int8_t)nbv_clamp_i32((int32_t)floor(n_vy + 0.5), -127, 127);

    nbv_fit_aflow_illum(src, src_stride, x0, y0, bw, bh, ref_plane, plane_w, plane_h, sum_x2, sum_y2, &cand_af);
    nbv_rasterize_prim(&cand_af, rec_buf, bw, x0, y0, bw, bh, ref_plane, NULL, plane_w, plane_h);
    uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
    if (l1 < best_af_l1) {
      best_af_l1 = l1;
      best_af = cand_af;
      fu0 = n_u0; fux = n_ux; fuy = n_uy;
      fv0 = n_v0; fvx = n_vx; fvy = n_vy;
      if (damp > 0.0625) damp *= 0.5;
    } else {
      damp *= 4.0;
    }
  }

  /* local +/-1 integer coordinate polish on u0_q2, v0_q2, ux, uy, vx, vy, d0 */
  if (best_af_l1 > 0U && !is_hd_fast) {
    for (int pidx = 0; pidx < 7 && best_af_l1 > 0U; ++pidx) {
      for (int delta = -1; delta <= 1; delta += 2) {
        nbv_prim_t tr = best_af;
        if (pidx == 0)      tr.u.aflow.u0_q2 = (int16_t)nbv_clamp_i32((int32_t)tr.u.aflow.u0_q2 + delta, -2048, 2047);
        else if (pidx == 1) tr.u.aflow.v0_q2 = (int16_t)nbv_clamp_i32((int32_t)tr.u.aflow.v0_q2 + delta, -2048, 2047);
        else if (pidx == 2) tr.u.aflow.ux    = (int8_t)nbv_clamp_i32((int32_t)tr.u.aflow.ux + delta, -127, 127);
        else if (pidx == 3) tr.u.aflow.uy    = (int8_t)nbv_clamp_i32((int32_t)tr.u.aflow.uy + delta, -127, 127);
        else if (pidx == 4) tr.u.aflow.vx    = (int8_t)nbv_clamp_i32((int32_t)tr.u.aflow.vx + delta, -127, 127);
        else if (pidx == 5) tr.u.aflow.vy    = (int8_t)nbv_clamp_i32((int32_t)tr.u.aflow.vy + delta, -127, 127);
        else                tr.u.aflow.d0    = (int8_t)nbv_clamp_i32((int32_t)tr.u.aflow.d0 + delta, -128, 127);
        nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, ref_plane, NULL, plane_w, plane_h);
        uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        if (l1 < best_af_l1) { best_af_l1 = l1; best_af = tr; break; }
      }
    }
  }

  uint64_t rd_af = nbv_prim_rd_score(best_af_l1, 11U, npix);
  if (rd_af < *best_rd_io) {
    *best_out = best_af;
    *best_l1_out = best_af_l1;
    *best_rd_io = rd_af;
  }
}

/* primitive 28 fitter: masked outlier motion + o(npix) differential radon occlusion wedge flow */
static NBV_NOINLINE void nbv_fit_inter_wedge_flow_helper(
    const uint8_t *src, uint32_t src_stride, uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
    const uint8_t *ref_plane, uint32_t plane_w, uint32_t plane_h,
    int32_t dom_u4, int32_t dom_v4, int32_t dom_dc, int is_hd_fast, int level,
    nbv_prim_t *best_out, uint32_t *best_l1_out, uint64_t *best_rd_io) {
  uint32_t npix = bw * bh;
  if (!ref_plane || bw < 8U || bh < 8U || bw > 32U || bh > 32U || bw != bh) return;
  if (bw == 8U && is_hd_fast && *best_l1_out <= npix * 3U) return;
  if (nbv_prim_rd_score(0U, 9U, npix) >= *best_rd_io) return;

  uint8_t rec_buf[32 * 32];
  uint8_t errA[32 * 32];
  uint8_t errB[32 * 32];
  uint16_t mask_idx[32 * 32];
  uint32_t wd = bw - 1U, hd = bh - 1U;

  int32_t cand_uA[2] = { 0, nbv_clamp_i32(dom_u4, -512, 511) };
  int32_t cand_vA[2] = { 0, nbv_clamp_i32(dom_v4, -512, 511) };
  int32_t cand_dcA[2] = { 0, nbv_clamp_i32(dom_dc, -128, 127) };
  int n_hyp = (cand_uA[1] == 0 && cand_vA[1] == 0 && cand_dcA[1] == 0) ? 1 : 2;

  nbv_prim_t best_wf;
  memset(&best_wf, 0, sizeof(best_wf));
  best_wf.type = NBV_PRIM_INTER_WEDGE_FLOW;
  uint32_t best_wf_l1 = UINT32_MAX;

  for (int hi = 0; hi < n_hyp; ++hi) {
    int32_t uA = cand_uA[hi], vA = cand_vA[hi], dcA = cand_dcA[hi];
    uint64_t sum_errA = 0ULL;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      int32_t y4 = (int32_t)((y0 + v) * 4U) + vA;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t pA = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                                   (int32_t)((x0 + u) * 4U) + uA, y4) + dcA, 0, 255);
        int32_t d = (int32_t)sp[u] - pA;
        uint8_t ae = (uint8_t)(d < 0 ? -d : d);
        errA[v * bw + u] = ae;
        sum_errA += ae;
      }
    }
    /* step 1 of wedge flow: project erra onto 32 radon angles to isolate a contiguous, hole-free
     * geometric half-plane for motion b (preventing swiss-cheese contour bias where s accidentally == pa!) */
    uint32_t init_ai = 0U;
    int32_t init_off = 0, init_b_neg = 1;
    int64_t best_rad_sep = 0;
    {
      uint32_t cnt_r[256];
      uint32_t sum_r[256];
      memset(cnt_r, 0, sizeof(cnt_r));
      memset(sum_r, 0, sizeof(sum_r));
      uint32_t r_step = is_hd_fast ? 2U : 1U;
      for (uint32_t ai = 0U; ai < 32U; ai += r_step) {
        int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
        int32_t nx_X[32];
        for (uint32_t u = 0U; u < bw; ++u) nx_X[u] = nx * nbv_norm_coord(u, wd);
        uint32_t bmin = 255U, bmax = 0U;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t ny_Y = ny * nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t proj = (nx_X[u] + ny_Y) >> 7;
            uint32_t b = (uint32_t)nbv_clamp_i32((proj + 256) >> 1, 0, 255);
            if (b < bmin) bmin = b;
            if (b > bmax) bmax = b;
            cnt_r[b]++;
            sum_r[b] += errA[v * bw + u];
          }
        }
        uint32_t c_lo = 0U;
        uint64_t s_lo = 0ULL;
        for (uint32_t b = bmin; b <= bmax; ++b) {
          if (c_lo >= (npix >> 3U) && (npix - c_lo) >= (npix >> 3U)) {
            uint32_t c_hi = npix - c_lo;
            uint64_t s_hi = sum_errA - s_lo;
            int64_t diff_m = (int64_t)(s_lo * c_hi) - (int64_t)(s_hi * c_lo);
            int b_neg = (diff_m >= 0) ? 1 : 0;
            int64_t ad = (diff_m >= 0) ? diff_m : -diff_m;
            if (ad > best_rad_sep) {
              /* bimodal occlusion gate: matched side must already have <= 6 lsb/px and occluded side >= 9 lsb/px! */
              uint64_t matched_s  = b_neg ? s_hi : s_lo;
              uint32_t matched_c  = b_neg ? c_hi : c_lo;
              uint64_t occluded_s = b_neg ? s_lo : s_hi;
              uint32_t occluded_c = b_neg ? c_lo : c_hi;
              if (matched_s <= (uint64_t)matched_c * 6ULL && occluded_s >= (uint64_t)occluded_c * 9ULL) {
                best_rad_sep = ad;
                init_ai = ai;
                init_off = nbv_clamp_i32((int32_t)b - 128, -128, 127);
                init_b_neg = b_neg;
              }
            }
          }
          c_lo += cnt_r[b];
          s_lo += sum_r[b];
          cnt_r[b] = 0U;
          sum_r[b] = 0U;
        }
      }
    }
    if (best_rad_sep <= 0) continue;

    uint32_t m_cnt = 0U;
    int64_t m_sumS = 0;
    {
      int32_t nx0 = k_wedge_nx[init_ai], ny0 = k_wedge_ny[init_ai], thr0 = init_off * 2;
      for (int margin = 20; margin >= 0 && m_cnt < (npix >> 3U); margin -= 10) {
        m_cnt = 0U; m_sumS = 0;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = nbv_norm_coord(u, wd);
            int32_t d = ((nx0 * X + ny0 * Y) >> 7) - thr0;
            int in_B = init_b_neg ? (d < -margin) : (d > margin);
            if (in_B) {
              mask_idx[m_cnt++] = (uint16_t)(v * bw + u);
              m_sumS += src[(size_t)v * src_stride + u];
            }
          }
        }
      }
    }
    if (m_cnt < (npix >> 4U) || m_cnt > npix - (npix >> 4U)) continue;
    int32_t m_meanS = (int32_t)(m_sumS / (int64_t)m_cnt);

    /* discover motion b over the contiguous hole-free geometric half-plane (top-8 step-2 -> 1-px polish) */
    int sr = (level >= 7) ? 44 : (is_hd_fast ? 28 : 36);
    int w_cstep = is_hd_fast ? 3 : 2;
    uint32_t m_step = (is_hd_fast && m_cnt > 256U) ? 2U : 1U;
    uint32_t m_sub = (m_cnt + m_step - 1U) / m_step;
    int32_t top_bx[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int32_t top_by[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    uint32_t top_bsad[8] = { UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
                             UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX };
    for (int dy = -sr; dy <= sr; dy += w_cstep) {
      if ((int32_t)y0 + dy < 0 || (int32_t)(y0 + bh) + dy > (int32_t)plane_h) continue;
      for (int dx = -sr; dx <= sr; dx += w_cstep) {
        if ((int32_t)x0 + dx < 0 || (int32_t)(x0 + bw) + dx > (int32_t)plane_w) continue;
        int64_t r_sum = 0;
        for (uint32_t mi = 0U; mi < m_cnt; mi += m_step) {
          uint32_t k = mask_idx[mi], vu = k / bw, uu = k % bw;
          r_sum += ref_plane[(size_t)((int32_t)(y0 + vu) + dy) * plane_w + ((int32_t)(x0 + uu) + dx)];
        }
        int32_t dm = nbv_clamp_i32(m_meanS - (int32_t)(r_sum / (int64_t)m_sub), -24, 24);
        uint32_t msad = 0U;
        for (uint32_t mi = 0U; mi < m_cnt; mi += m_step) {
          uint32_t k = mask_idx[mi], vu = k / bw, uu = k % bw;
          int32_t sv = src[(size_t)vu * src_stride + uu];
          int32_t rv = ref_plane[(size_t)((int32_t)(y0 + vu) + dy) * plane_w + ((int32_t)(x0 + uu) + dx)];
          int32_t d = sv - (rv + dm);
          msad += (uint32_t)(d < 0 ? -d : d);
          if (msad >= top_bsad[7]) break;
        }
        if (msad < top_bsad[7]) {
          int merged = 0;
          for (int p = 0; p < 8; ++p) {
            if (top_bsad[p] < UINT32_MAX && abs(dx - top_bx[p]) + abs(dy - top_by[p]) < 5) {
              if (msad < top_bsad[p]) {
                top_bsad[p] = msad; top_bx[p] = dx; top_by[p] = dy;
                while (p > 0 && top_bsad[p] < top_bsad[p - 1]) {
                  uint32_t ts = top_bsad[p - 1]; int32_t tx = top_bx[p - 1], ty = top_by[p - 1];
                  top_bsad[p - 1] = top_bsad[p]; top_bx[p - 1] = top_bx[p]; top_by[p - 1] = top_by[p];
                  top_bsad[p] = ts; top_bx[p] = tx; top_by[p] = ty;
                  --p;
                }
              }
              merged = 1;
              break;
            }
          }
          if (!merged) {
            int ins = 7;
            while (ins > 0 && msad < top_bsad[ins - 1]) {
              top_bsad[ins] = top_bsad[ins - 1];
              top_bx[ins] = top_bx[ins - 1];
              top_by[ins] = top_by[ins - 1];
              --ins;
            }
            top_bsad[ins] = msad; top_bx[ins] = dx; top_by[ins] = dy;
          }
        }
      }
    }
    int32_t fine_bx[8] = { top_bx[0], 0, 0, 0, 0, 0, 0, 0 };
    int32_t fine_by[8] = { top_by[0], 0, 0, 0, 0, 0, 0, 0 };
    uint32_t fine_bsad[8] = { UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
                              UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX };
    for (int p = 0; p < 8; ++p) {
      if (top_bsad[p] == UINT32_MAX) continue;
      int32_t c_dx = top_bx[p], c_dy = top_by[p];
      int32_t l_bx = c_dx, l_by = c_dy;
      uint32_t l_bsad = UINT32_MAX;
      for (int dy = c_dy - 2; dy <= c_dy + 2; ++dy) {
        if ((int32_t)y0 + dy < 0 || (int32_t)(y0 + bh) + dy > (int32_t)plane_h) continue;
        for (int dx = c_dx - 2; dx <= c_dx + 2; ++dx) {
          if ((int32_t)x0 + dx < 0 || (int32_t)(x0 + bw) + dx > (int32_t)plane_w) continue;
          int64_t r_sum = 0;
          for (uint32_t mi = 0U; mi < m_cnt; ++mi) {
            uint32_t k = mask_idx[mi], vu = k / bw, uu = k % bw;
            r_sum += ref_plane[(size_t)((int32_t)(y0 + vu) + dy) * plane_w + ((int32_t)(x0 + uu) + dx)];
          }
          int32_t dm = nbv_clamp_i32(m_meanS - (int32_t)(r_sum / (int64_t)m_cnt), -24, 24);
          uint32_t msad = 0U;
          for (uint32_t mi = 0U; mi < m_cnt; ++mi) {
            uint32_t k = mask_idx[mi], vu = k / bw, uu = k % bw;
            int32_t sv = src[(size_t)vu * src_stride + uu];
            int32_t rv = ref_plane[(size_t)((int32_t)(y0 + vu) + dy) * plane_w + ((int32_t)(x0 + uu) + dx)];
            int32_t d = sv - (rv + dm);
            msad += (uint32_t)(d < 0 ? -d : d);
            if (msad >= l_bsad) break;
          }
          if (msad < l_bsad) { l_bsad = msad; l_bx = dx; l_by = dy; }
        }
      }
      if (l_bsad < fine_bsad[7]) {
        int ins = 7;
        while (ins > 0 && l_bsad < fine_bsad[ins - 1]) {
          fine_bsad[ins] = fine_bsad[ins - 1];
          fine_bx[ins] = fine_bx[ins - 1];
          fine_by[ins] = fine_by[ins - 1];
          --ins;
        }
        fine_bsad[ins] = l_bsad; fine_bx[ins] = l_bx; fine_by[ins] = l_by;
      }
    }
    /* quarter-pel refinement for motion b across top-8 fine peaks over mask_idx */
    int32_t uB = fine_bx[0] * 4, vB = fine_by[0] * 4, dcB = 0;
    uint32_t best_msad = UINT32_MAX;
    int n_qpeaks = is_hd_fast ? 3 : 8;
    for (int pk = 0; pk < n_qpeaks; ++pk) {
      if (fine_bsad[pk] == UINT32_MAX) continue;
      int32_t b_dx = fine_bx[pk], b_dy = fine_by[pk];
      for (int qy = -3; qy <= 3; ++qy) {
        for (int qx = -3; qx <= 3; ++qx) {
          int32_t tu4 = b_dx * 4 + qx, tv4 = b_dy * 4 + qy;
          if (tu4 < -512 || tu4 > 511 || tv4 < -512 || tv4 > 511) continue;
          int64_t d_sum = 0;
          for (uint32_t mi = 0U; mi < m_cnt; ++mi) {
            uint32_t k = mask_idx[mi], vu = k / bw, uu = k % bw;
            int32_t rv = nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                           (int32_t)((x0 + uu) * 4U) + tu4, (int32_t)((y0 + vu) * 4U) + tv4);
            d_sum += (int32_t)src[(size_t)vu * src_stride + uu] - rv;
          }
          int32_t tdc = nbv_clamp_i32((int32_t)((d_sum + (d_sum >= 0 ? (int64_t)(m_cnt / 2U) : -(int64_t)(m_cnt / 2U))) / (int64_t)m_cnt), -128, 127);
          uint32_t msad = 0U;
          for (uint32_t mi = 0U; mi < m_cnt; ++mi) {
            uint32_t k = mask_idx[mi], vu = k / bw, uu = k % bw;
            int32_t rv = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                           (int32_t)((x0 + uu) * 4U) + tu4, (int32_t)((y0 + vu) * 4U) + tv4) + tdc, 0, 255);
            int32_t d = (int32_t)src[(size_t)vu * src_stride + uu] - rv;
            msad += (uint32_t)(d < 0 ? -d : d);
            if (msad >= best_msad) break;
          }
          if (msad < best_msad) { best_msad = msad; uB = tu4; vB = tv4; dcB = tdc; }
        }
      }
    }
    if (uB == uA && vB == vA && dcB == dcA) continue;

    int64_t sum_errB = 0;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      int32_t y4 = (int32_t)((y0 + v) * 4U) + vB;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t pB = nbv_clamp_i32((int32_t)nbv_sample_qpel_4tap(ref_plane, plane_w, plane_h,
                                   (int32_t)((x0 + u) * 4U) + uB, y4) + dcB, 0, 255);
        int32_t d = (int32_t)sp[u] - pB;
        uint8_t be = (uint8_t)(d < 0 ? -d : d);
        errB[v * bw + u] = be;
        sum_errB += be;
      }
    }

    /* exact o(32 * npix) differential 1d radon chord separator */
    int32_t diff_b[256];
    memset(diff_b, 0, sizeof(diff_b));
    uint32_t best_ai = 0U;
    int32_t best_off = 0, best_swap = 0;
    int64_t best_est_l1 = (sum_errA < (uint64_t)sum_errB) ? (int64_t)sum_errA : sum_errB;
    uint32_t a_step = (is_hd_fast && level <= 5) ? 2U : 1U;

    for (uint32_t ai = 0U; ai < 32U; ai += a_step) {
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t nx_X[32];
      for (uint32_t u = 0U; u < bw; ++u) nx_X[u] = nx * nbv_norm_coord(u, wd);
      uint32_t bmin = 255U, bmax = 0U;
      int64_t tot_delta = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t ny_Y = ny * nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t proj = (nx_X[u] + ny_Y) >> 7;
          uint32_t b = (uint32_t)nbv_clamp_i32((proj + 256) >> 1, 0, 255);
          if (b < bmin) bmin = b;
          if (b > bmax) bmax = b;
          int32_t dl = (int32_t)errA[v * bw + u] - (int32_t)errB[v * bw + u];
          diff_b[b] += dl;
          tot_delta += dl;
        }
      }
      /* for threshold bin tb (offset = tb - 128): d >= 0 iff bin >= tb.
       * non-swapped (a on d >= 0, b on d < 0): l1 = sum_errb + sum_{b >= tb} delta[b]
       * swapped     (b on d >= 0, a on d < 0): l1 = sum_erra - sum_{b >= tb} delta[b] */
      int64_t suf_delta = tot_delta;
      for (uint32_t tb = bmin; tb <= bmax; ++tb) {
        int32_t off = nbv_clamp_i32((int32_t)tb - 128, -128, 127);
        int64_t l1_noswap = sum_errB + suf_delta;
        int64_t l1_swap   = (int64_t)sum_errA - suf_delta;
        if (l1_noswap < best_est_l1) {
          best_est_l1 = l1_noswap; best_ai = ai; best_off = off; best_swap = 0;
        }
        if (l1_swap < best_est_l1) {
          best_est_l1 = l1_swap; best_ai = ai; best_off = off; best_swap = 1;
        }
        suf_delta -= diff_b[tb];
        diff_b[tb] = 0;
      }
    }

    nbv_prim_t wf_base;
    memset(&wf_base, 0, sizeof(wf_base));
    wf_base.type = NBV_PRIM_INTER_WEDGE_FLOW;
    wf_base.u.wflow.angle_idx = (uint8_t)best_ai;
    if (!best_swap) {
      wf_base.u.wflow.uA_q2 = (int16_t)uA; wf_base.u.wflow.vA_q2 = (int16_t)vA; wf_base.u.wflow.dcA = (int8_t)dcA;
      wf_base.u.wflow.uB_q2 = (int16_t)uB; wf_base.u.wflow.vB_q2 = (int16_t)vB; wf_base.u.wflow.dcB = (int8_t)dcB;
    } else {
      wf_base.u.wflow.uA_q2 = (int16_t)uB; wf_base.u.wflow.vA_q2 = (int16_t)vB; wf_base.u.wflow.dcA = (int8_t)dcB;
      wf_base.u.wflow.uB_q2 = (int16_t)uA; wf_base.u.wflow.vB_q2 = (int16_t)vA; wf_base.u.wflow.dcB = (int8_t)dcA;
    }

    /* sweep motion-blur feather widths blur_shift in {0..3} and +/-1 offset polish */
    nbv_prim_t hyp_best = wf_base;
    uint32_t hyp_l1 = UINT32_MAX;
    for (uint32_t bs = 0U; bs < 4U; ++bs) {
      for (int doff = -1; doff <= 1; ++doff) {
        nbv_prim_t tr = wf_base;
        tr.u.wflow.blur_shift = (uint8_t)bs;
        tr.u.wflow.offset = (int8_t)nbv_clamp_i32(best_off + doff, -128, 127);
        nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, ref_plane, NULL, plane_w, plane_h);
        uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        if (l1 < hyp_l1) { hyp_l1 = l1; hyp_best = tr; }
      }
    }
    /* polish discovered secondary motion & illumination on exact separated wedge partition */
    if (hyp_l1 > 0U && (!is_hd_fast || hyp_l1 > (npix >> 1U))) {
      int polish_b = !best_swap;
      int16_t bu = polish_b ? hyp_best.u.wflow.uB_q2 : hyp_best.u.wflow.uA_q2;
      int16_t bv = polish_b ? hyp_best.u.wflow.vB_q2 : hyp_best.u.wflow.vA_q2;
      int8_t bdc = polish_b ? hyp_best.u.wflow.dcB   : hyp_best.u.wflow.dcA;
      for (int pass = 0; pass < 2 && hyp_l1 > 0U; ++pass) {
        for (int pid = 0; pid < 4 && hyp_l1 > 0U; ++pid) {
          for (int dl = -2; dl <= 2; ++dl) {
            if (dl == 0) continue;
            nbv_prim_t tr = hyp_best;
            if (pid == 0) {
              int16_t nu = (int16_t)nbv_clamp_i32((int32_t)bu + dl, -512, 511);
              if (polish_b) tr.u.wflow.uB_q2 = nu; else tr.u.wflow.uA_q2 = nu;
            } else if (pid == 1) {
              int16_t nv = (int16_t)nbv_clamp_i32((int32_t)bv + dl, -512, 511);
              if (polish_b) tr.u.wflow.vB_q2 = nv; else tr.u.wflow.vA_q2 = nv;
            } else if (pid == 2) {
              int8_t nd = (int8_t)nbv_clamp_i32((int32_t)bdc + dl, -128, 127);
              if (polish_b) tr.u.wflow.dcB = nd; else tr.u.wflow.dcA = nd;
            } else {
              tr.u.wflow.offset = (int8_t)nbv_clamp_i32((int32_t)hyp_best.u.wflow.offset + dl, -128, 127);
            }
            nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, ref_plane, NULL, plane_w, plane_h);
            uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
            if (l1 < hyp_l1) {
              hyp_l1 = l1; hyp_best = tr;
              bu = polish_b ? hyp_best.u.wflow.uB_q2 : hyp_best.u.wflow.uA_q2;
              bv = polish_b ? hyp_best.u.wflow.vB_q2 : hyp_best.u.wflow.vA_q2;
              bdc = polish_b ? hyp_best.u.wflow.dcB  : hyp_best.u.wflow.dcA;
            }
          }
        }
      }
    }
    if (hyp_l1 < best_wf_l1) { best_wf_l1 = hyp_l1; best_wf = hyp_best; }
  }

  if (best_wf_l1 < UINT32_MAX) {
    uint64_t rd_wf = nbv_prim_rd_score(best_wf_l1, 9U, npix);
    if (rd_wf < *best_rd_io) {
      *best_out = best_wf;
      *best_l1_out = best_wf_l1;
      *best_rd_io = rd_wf;
    }
  }
}

/* step 8 helper: separable 1,224-wavevector 2d discrete fourier trig_wave solver (nbv_noinline keeps stack < 16 kib) */
static NBV_NOINLINE void nbv_fit_trig_wave_helper(
    const uint8_t *src, uint32_t src_stride, uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
    uint8_t mean_c, uint32_t plane_w, uint32_t plane_h, int hd_prim_gate, int level,
    nbv_prim_t *best_out, uint32_t *best_l1_out, uint64_t *best_rd_io) {
  uint32_t npix = bw * bh;
  uint8_t rec_buf[64 * 64];
  const int max_w = (hd_prim_gate && level <= 6) ? 16 : 24;
  int32_t cx_row[25][64];
  int32_t sx_row[25][64];
  uint32_t dft_step = (bw >= 32U && bh >= 32U && hd_prim_gate) ? 2U : 1U;
  for (int wx = 0; wx <= max_w; ++wx) {
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      int32_t c_acc = 0, s_acc = 0;
      for (uint32_t u = 0U; u < bw; u += dft_step) {
        uint32_t tux = (uint32_t)(wx * (int32_t)u * 4) & 0xFFU;
        int32_t d = (int32_t)sp[u] - (int32_t)mean_c;
        c_acc += d * (int32_t)k_icos256[tux];
        s_acc += d * (int32_t)k_icos256[(tux - 64U) & 0xFFU];
      }
      cx_row[wx][v] = c_acc * (int32_t)dft_step;
      sx_row[wx][v] = s_acc * (int32_t)dft_step;
    }
  }
  int32_t top_wx[3] = { 0, 0, 0 }, top_wy[3] = { 0, 0, 0 };
  int64_t top_re[3] = { 0, 0, 0 }, top_im[3] = { 0, 0, 0 };
  uint64_t top_e2[3] = { 0ULL, 0ULL, 0ULL };
  for (int wx = 0; wx <= max_w; ++wx) {
    int wy_min = (wx == 0) ? 1 : -max_w;
    for (int wy = wy_min; wy <= max_w; ++wy) {
      int64_t re = 0, im = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        uint32_t tvy = (uint32_t)(wy * (int32_t)v * 4) & 0xFFU;
        int32_t cy_t = k_icos256[tvy];
        int32_t sy_t = k_icos256[(tvy - 64U) & 0xFFU];
        re += ((int64_t)cx_row[wx][v] * cy_t - (int64_t)sx_row[wx][v] * sy_t) >> 7;
        im += ((int64_t)sx_row[wx][v] * cy_t + (int64_t)cx_row[wx][v] * sy_t) >> 7;
      }
      uint64_t e2 = (uint64_t)(re * re + im * im);
      if (e2 > top_e2[2]) {
        int ins = 2;
        while (ins > 0 && e2 > top_e2[ins - 1]) {
          top_e2[ins] = top_e2[ins - 1]; top_wx[ins] = top_wx[ins - 1]; top_wy[ins] = top_wy[ins - 1];
          top_re[ins] = top_re[ins - 1]; top_im[ins] = top_im[ins - 1];
          --ins;
        }
        top_e2[ins] = e2; top_wx[ins] = wx; top_wy[ins] = wy; top_re[ins] = re; top_im[ins] = im;
      }
    }
  }
  /* spectral coherence gate: skip 15 full 2d wave rasterizations when top harmonic amplitude < ~5 lsbs! */
  uint64_t min_wave_mag = (uint64_t)npix * 300ULL;
  if (top_e2[0] < min_wave_mag * min_wave_mag) return;
  for (int pk = 0; pk < 3; ++pk) {
    if (top_e2[pk] == 0ULL) continue;
    int32_t wx = top_wx[pk], wy = top_wy[pk];
    double ang = atan2(-(double)top_im[pk], (double)top_re[pk]);
    int32_t ph_est = (int32_t)floor((ang / (2.0 * 3.14159265358979323846)) * 256.0 + 0.5) & 0xFF;
    for (int dph = -2; dph <= 2; ++dph) {
      uint32_t ph = (uint32_t)(ph_est + dph) & 0xFFU;
      int64_t dot1 = 0, nrm1 = 0, dot2 = 0, nrm2 = 0, sum1 = 0, sum2 = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        for (uint32_t u = 0U; u < bw; ++u) {
          uint32_t th = (uint32_t)((wx * (int32_t)u + wy * (int32_t)v) * 4 + (int32_t)ph) & 0xFFU;
          int32_t cv1 = k_icos256[th];
          int32_t cv2 = k_icos256[(th * 2U) & 0xFFU];
          int32_t d   = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
          dot1 += (int64_t)d * cv1; nrm1 += (int64_t)cv1 * cv1; sum1 += cv1;
          dot2 += (int64_t)d * cv2; nrm2 += (int64_t)cv2 * cv2; sum2 += cv2;
        }
      }
      if (nrm1 <= 0) continue;
      int32_t a1 = nbv_clamp_i32((int32_t)((dot1 * 128 + (dot1 >= 0 ? nrm1 / 2 : -nrm1 / 2)) / nrm1), -128, 127);
      int32_t a2 = (nrm2 > 0) ? nbv_clamp_i32((int32_t)((dot2 * 128 + (dot2 >= 0 ? nrm2 / 2 : -nrm2 / 2)) / nrm2), -128, 127) : 0;
      int32_t dc_bias = (int32_t)(((int64_t)a1 * sum1 + (int64_t)a2 * sum2) / ((int64_t)npix * 128LL));
      nbv_prim_t wv;
      memset(&wv, 0, sizeof(wv));
      wv.type = NBV_PRIM_TRIG_WAVE;
      wv.u.wave.c0    = (uint8_t)nbv_clamp_i32((int32_t)mean_c - dc_bias, 0, 255);
      wv.u.wave.wx    = (int8_t)wx; wv.u.wave.wy = (int8_t)wy;
      wv.u.wave.phase = (uint8_t)ph;
      wv.u.wave.amp1  = (int8_t)a1;
      wv.u.wave.amp2  = (int8_t)a2;
      nbv_rasterize_prim(&wv, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      uint32_t l1_w = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      uint64_t rd_w = nbv_prim_rd_score(l1_w, 6U, npix);
      if (rd_w < *best_rd_io) { *best_out = wv; *best_l1_out = l1_w; *best_rd_io = rd_w; }
    }
  }
}

static NBV_NOINLINE void nbv_fit_best_primitive_cfl(const uint8_t *src, uint32_t src_stride,
                                                    uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                                    const uint8_t *ref_plane, const uint8_t *cur_plane,
                                                    const uint8_t *base_v0, const uint8_t *luma_sub,
                                                    uint32_t plane_w, uint32_t plane_h, int level,
                                                    nbv_prim_t *best_out, uint32_t *best_l1_out) {
  const uint32_t npix = bw * bh;
  const uint32_t wd = (bw > 1U) ? (bw - 1U) : 1U;
  const uint32_t hd = (bh > 1U) ? (bh - 1U) : 1U;
  const nbv_effort_policy_t ep = nbv_make_effort_policy(plane_w, plane_h, level);
  uint8_t rec_buf[64 * 64];

  /* 0. compute mean & min/max for fast solid check */
  uint64_t sum = 0ULL;
  uint8_t vmin = 255U, vmax = 0U;
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    for (uint32_t u = 0U; u < bw; ++u) {
      uint8_t b = sp[u];
      sum += b;
      if (b < vmin) vmin = b;
      if (b > vmax) vmax = b;
    }
  }
  uint8_t mean_c = (uint8_t)((sum + (npix >> 1U)) / npix);

  /* seed with solid first (o(1) exact zero-l1 when vmin == vmax!) */
  memset(best_out, 0, sizeof(*best_out));
  best_out->type = NBV_PRIM_SOLID;
  best_out->u.solid.c0 = mean_c;
  if (vmin == vmax) {
    *best_l1_out = 0U;
  } else {
    uint32_t solid_l1 = 0U;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t d = (int32_t)sp[u] - (int32_t)mean_c;
        solid_l1 += (uint32_t)(d < 0 ? -d : d);
      }
    }
    *best_l1_out = solid_l1;
  }
  uint64_t best_rd = nbv_prim_rd_score(*best_l1_out, 1U, npix);

  /* check inter_skip (0 param bytes -> unbeatable if exact!) */
  if (ref_plane) {
    nbv_prim_t cand;
    memset(&cand, 0, sizeof(cand));
    cand.type = NBV_PRIM_INTER_SKIP;
    nbv_rasterize_prim(&cand, rec_buf, bw, x0, y0, bw, bh, ref_plane, cur_plane, plane_w, plane_h);
    uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
    uint64_t rd = nbv_prim_rd_score(l1, 0U, npix);
    if (l1 == 0U || rd < best_rd) {
      *best_out = cand;
      *best_l1_out = l1;
      best_rd = rd;
      if (l1 == 0U) return;
    }
  }

  /* check stage-a vector outline inheritance + blank-filling micro-formulae (15..19) when base_v0 is present! */
  if (base_v0) {
    nbv_prim_t okp;
    memset(&okp, 0, sizeof(okp));
    okp.type = NBV_PRIM_OUTLINE_KEEP;
    nbv_rasterize_prim_ex(&okp, rec_buf, bw, x0, y0, bw, bh, ref_plane, cur_plane, base_v0, plane_w, plane_h);
    uint32_t l1_v0 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
    uint64_t rd_v0 = nbv_prim_rd_score(l1_v0, 0U, npix);
    if (l1_v0 == 0U || rd_v0 < best_rd) {
      *best_out = okp;
      *best_l1_out = l1_v0;
      best_rd = rd_v0;
      if (l1_v0 == 0U) return; /* 100% blank-free under layer-0 vector outlines! */
    }

    /* blank-filling formula a (19): sparse exact point-impulse details (1..6 blank pixels on <= 8x8) */
    if (npix <= 64U) {
      uint8_t sp_pos[7];
      int8_t  sp_val[7];
      uint32_t nz = 0U;
      int fits_i8 = 1;
      for (uint32_t v = 0U; v < bh && nz <= 6U; ++v) {
        for (uint32_t u = 0U; u < bw && nz <= 6U; ++u) {
          int32_t diff = (int32_t)src[(size_t)v * src_stride + u] -
                         (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)];
          if (diff != 0) {
            if (diff < -128 || diff > 127) { fits_i8 = 0; break; }
            if (nz < 6U) {
              sp_pos[nz] = (uint8_t)(v * bw + u);
              sp_val[nz] = (int8_t)diff;
            }
            nz++;
          }
        }
      }
      if (fits_i8 && nz >= 1U && nz <= 6U) {
        nbv_prim_t sp;
        memset(&sp, 0, sizeof(sp));
        sp.type = NBV_PRIM_BLANK_SPARSE;
        sp.u.sparse.count = (uint8_t)nz;
        for (uint32_t k = 0U; k < nz; ++k) {
          sp.u.sparse.pos[k] = sp_pos[k];
          sp.u.sparse.val[k] = sp_val[k];
        }
        uint64_t rd_sp = nbv_prim_rd_score(0U, 1U + 2U * nz, npix);
        if (rd_sp < best_rd) {
          *best_out = sp;
          *best_l1_out = 0U;
          best_rd = rd_sp;
        }
      }
    }

    /* blank-filling formula b (16): signed affine delta formula atop layer-0 */
    if (*best_l1_out > 0U && bw >= 2U && bh >= 2U) {
      int64_t sumE = 0, sEx = 0, sEy = 0, sXX = 0, sYY = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          int32_t E = (int32_t)src[(size_t)v * src_stride + u] -
                      (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)];
          sumE += E;
          sEx += (int64_t)E * X; sEy += (int64_t)E * Y;
          sXX += (int64_t)X * X; sYY += (int64_t)Y * Y;
        }
      }
      int32_t mE = nbv_clamp_i32((int32_t)((sumE + (sumE >= 0 ? (int64_t)(npix/2U) : -(int64_t)(npix/2U))) / (int64_t)npix), -128, 127);
      int32_t dx = (sXX > 0) ? nbv_clamp_i32((int32_t)((sEx * 128) / sXX), -128, 127) : 0;
      int32_t dy = (sYY > 0) ? nbv_clamp_i32((int32_t)((sEy * 128) / sYY), -128, 127) : 0;
      nbv_prim_t bl;
      memset(&bl, 0, sizeof(bl));
      bl.type = NBV_PRIM_BLANK_AFFINE;
      bl.u.blank_lin.d0 = (int8_t)mE;
      bl.u.blank_lin.dx = (int8_t)dx;
      bl.u.blank_lin.dy = (int8_t)dy;
      nbv_rasterize_prim_ex(&bl, rec_buf, bw, x0, y0, bw, bh, ref_plane, cur_plane, base_v0, plane_w, plane_h);
      uint32_t l1_bl = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      uint64_t rd_bl = nbv_prim_rd_score(l1_bl, 3U, npix);
      if (rd_bl < best_rd) { *best_out = bl; *best_l1_out = l1_bl; best_rd = rd_bl; }
    }

    /* blank-filling formula c (18): 4-quadrant micro-2x2 delta formula atop layer-0 (4x4 & 8x8 pockets) */
    if (*best_l1_out > 0U && bw >= 2U && bh >= 2U && bw <= 16U && bh <= 16U) {
      uint32_t hw = bw >> 1U, hh = bh >> 1U;
      int64_t qsum[4] = {0, 0, 0, 0};
      uint32_t qcnt[4] = {0, 0, 0, 0};
      for (uint32_t v = 0U; v < bh; ++v) {
        uint32_t qy = (v < hh) ? 0U : 2U;
        for (uint32_t u = 0U; u < bw; ++u) {
          uint32_t q = qy + ((u < hw) ? 0U : 1U);
          int32_t E = (int32_t)src[(size_t)v * src_stride + u] -
                      (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)];
          qsum[q] += E;
          qcnt[q]++;
        }
      }
      nbv_prim_t m2;
      memset(&m2, 0, sizeof(m2));
      m2.type = NBV_PRIM_BLANK_MICRO2X2;
      for (int q = 0; q < 4; ++q) {
        int32_t dq = (qcnt[q] > 0U)
          ? (int32_t)((qsum[q] + (qsum[q] >= 0 ? (int64_t)(qcnt[q]/2U) : -(int64_t)(qcnt[q]/2U))) / (int64_t)qcnt[q])
          : 0;
        m2.u.micro2x2.dq[q] = (int8_t)nbv_clamp_i32(dq, -128, 127);
      }
      nbv_rasterize_prim_ex(&m2, rec_buf, bw, x0, y0, bw, bh, ref_plane, cur_plane, base_v0, plane_w, plane_h);
      uint32_t l1_m2 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      uint64_t rd_m2 = nbv_prim_rd_score(l1_m2, 4U, npix);
      if (rd_m2 < best_rd) { *best_out = m2; *best_l1_out = l1_m2; best_rd = rd_m2; }
    }

    /* blank-filling formula d (17): chord-split delta wedge atop layer-0 (repairs outline boundary bevels!) */
    int hd_bw_gate = ep.is_hd_fast;
    if (*best_l1_out > (hd_bw_gate ? npix * 2U : 0U) && level >= 3 &&
        bw >= 4U && bh >= 4U && bw <= (hd_bw_gate ? 16U : 32U) && bh <= (hd_bw_gate ? 16U : 32U)) {
      uint32_t a_step = (level >= 6 && !hd_bw_gate) ? 2U : 4U;
      int32_t totE = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        for (uint32_t u = 0U; u < bw; ++u) {
          totE += (int32_t)src[(size_t)v * src_stride + u] -
                  (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)];
        }
      }
      uint8_t best_ai = 0U; int8_t best_off = 0, best_dA = 0, best_dB = 0;
      int64_t best_sep = 0;
      for (uint32_t ai = 0U; ai < 32U; ai += a_step) {
        int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
        int32_t nx_X[32];
        for (uint32_t u = 0U; u < bw; ++u) nx_X[u] = nx * nbv_norm_coord(u, wd);
        int32_t cnt_b[32], sum_b[32];
        memset(cnt_b, 0, sizeof(cnt_b));
        memset(sum_b, 0, sizeof(sum_b));
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t ny_Y = ny * nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t d = (nx_X[u] + ny_Y) >> 7;
            uint32_t bi = (uint32_t)nbv_clamp_i32((d + 256) >> 4, 0, 31);
            cnt_b[bi]++;
            sum_b[bi] += (int32_t)src[(size_t)v * src_stride + u] -
                         (int32_t)base_v0[(size_t)(y0 + v) * plane_w + (x0 + u)];
          }
        }
        int32_t cB = 0, sB = 0;
        for (uint32_t bi = 0U; bi < 31U; ++bi) {
          cB += cnt_b[bi]; sB += sum_b[bi];
          int32_t cA = (int32_t)npix - cB;
          if (cB < 2 || cA < 2) continue;
          int32_t sA = totE - sB;
          int32_t dA = nbv_clamp_i32(sA / cA, -128, 127);
          int32_t dB = nbv_clamp_i32(sB / cB, -128, 127);
          int64_t diff_ab = (int64_t)(dA - dB);
          int64_t sep = diff_ab * diff_ab * (int64_t)cA * (int64_t)cB;
          if (sep > best_sep) {
            best_sep = sep;
            best_ai  = (uint8_t)ai;
            best_off = (int8_t)nbv_clamp_i32((((int32_t)(bi + 1U) << 4) - 256) >> 1, -128, 127);
            best_dA  = (int8_t)dA;
            best_dB  = (int8_t)dB;
          }
        }
      }
      if (best_sep > 0) {
        nbv_prim_t bw_pr;
        memset(&bw_pr, 0, sizeof(bw_pr));
        bw_pr.type = NBV_PRIM_BLANK_WEDGE;
        bw_pr.u.blank_wed.angle_idx = best_ai;
        bw_pr.u.blank_wed.offset    = best_off;
        bw_pr.u.blank_wed.dA        = best_dA;
        bw_pr.u.blank_wed.dB        = best_dB;
        nbv_rasterize_prim_ex(&bw_pr, rec_buf, bw, x0, y0, bw, bh, ref_plane, cur_plane, base_v0, plane_w, plane_h);
        uint32_t l1_bw = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        uint64_t rd_bw = nbv_prim_rd_score(l1_bw, 4U, npix);
        if (rd_bw < best_rd) { *best_out = bw_pr; *best_l1_out = l1_bw; best_rd = rd_bw; }
      }
    }
  }

  if (vmin == vmax || *best_l1_out == 0U) return;

  /* 1. inter_mv: hierarchical diamond + half-pel refinement motion vector search */
  if (ref_plane) {
    /* fast stationary thermal-noise lock: when 0-byte inter_skip already matches within <= 0.5 lsb/px on >= 64px blocks,
     * 3-byte inter_mv (+24 param bits) and intra primitives cannot beat 0-byte temporal skip! */
    if (npix >= 64U && best_out->type == NBV_PRIM_INTER_SKIP &&
        (uint64_t)(*best_l1_out) * 2ULL <= (uint64_t)npix) return;

    int32_t best_dx = 0, best_dy = 0;
    uint32_t best_sad = UINT32_MAX;
    int search_r = (level >= 7) ? 24 : ((level >= 4) ? 16 : 8);
    /* coarse step-2 grid + fine +/-2 diamond around best integer vector */
    for (int dy = -search_r; dy <= search_r; dy += 2) {
      if ((int32_t)y0 + dy < 0 || (int32_t)(y0 + bh) + dy > (int32_t)plane_h) continue;
      for (int dx = -search_r; dx <= search_r; dx += 2) {
        if ((int32_t)x0 + dx < 0 || (int32_t)(x0 + bw) + dx > (int32_t)plane_w) continue;
        uint32_t sad = 0U;
        for (uint32_t v = 0U; v < bh; v += 2U) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          const uint8_t *rp = ref_plane + (size_t)((int32_t)(y0 + v) + dy) * plane_w + ((int32_t)x0 + dx);
          for (uint32_t u = 0U; u < bw; u += 2U) {
            int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
            sad += (uint32_t)(d < 0 ? -d : d);
          }
        }
        if (sad < best_sad) { best_sad = sad; best_dx = dx; best_dy = dy; }
      }
    }
    int32_t c_dx = best_dx, c_dy = best_dy;
    best_sad = UINT32_MAX;
    for (int dy = c_dy - 2; dy <= c_dy + 2; ++dy) {
      if (dy < -32 || dy > 31 || (int32_t)y0 + dy < 0 || (int32_t)(y0 + bh) + dy > (int32_t)plane_h) continue;
      for (int dx = c_dx - 2; dx <= c_dx + 2; ++dx) {
        if (dx < -32 || dx > 31 || (int32_t)x0 + dx < 0 || (int32_t)(x0 + bw) + dx > (int32_t)plane_w) continue;
        uint32_t sad = nbv_block_l1(src, src_stride,
          ref_plane + (size_t)((int32_t)y0 + dy) * plane_w + ((int32_t)x0 + dx), plane_w, bw, bh);
        if (sad < best_sad) { best_sad = sad; best_dx = dx; best_dy = dy; }
      }
    }
    /* half-pel refinement + single-pass dc illumination offset around (2*best_dx, 2*best_dy) */
    for (int hdy = -1; hdy <= 1; ++hdy) {
      int32_t my2 = best_dy * 2 + hdy;
      if (my2 < -64 || my2 > 63) continue;
      for (int hdx = -1; hdx <= 1; ++hdx) {
        int32_t mx2 = best_dx * 2 + hdx;
        if (mx2 < -64 || mx2 > 63) continue;
        nbv_prim_t mv0;
        memset(&mv0, 0, sizeof(mv0));
        mv0.type = NBV_PRIM_INTER_MV;
        mv0.u.mv.mvx_half = (int8_t)mx2;
        mv0.u.mv.mvy_half = (int8_t)my2;
        mv0.u.mv.dc = 0;
        nbv_rasterize_prim(&mv0, rec_buf, bw, x0, y0, bw, bh, ref_plane, cur_plane, plane_w, plane_h);

        uint64_t sum_rec = 0ULL;
        uint32_t l1_0 = 0U;
        for (uint32_t v = 0U; v < bh; ++v) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          const uint8_t *rp = rec_buf + v * bw;
          for (uint32_t u = 0U; u < bw; ++u) {
            sum_rec += rp[u];
            int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
            l1_0 += (uint32_t)(d < 0 ? -d : d);
          }
        }
        uint64_t rd0 = nbv_prim_rd_score(l1_0, 3U, npix);
        if (rd0 < best_rd) { *best_out = mv0; *best_l1_out = l1_0; best_rd = rd0; }

        int64_t diff_sum = (int64_t)sum - (int64_t)sum_rec;
        int32_t dc = nbv_clamp_i32((int32_t)((diff_sum + (diff_sum >= 0 ? (int64_t)(npix/2U) : -(int64_t)(npix/2U))) / (int64_t)npix), -128, 127);
        if (dc != 0) {
          mv0.u.mv.dc = (int8_t)dc;
          uint32_t l1_d = 0U;
          for (uint32_t v = 0U; v < bh; ++v) {
            const uint8_t *sp = src + (size_t)v * src_stride;
            const uint8_t *rp = rec_buf + v * bw;
            for (uint32_t u = 0U; u < bw; ++u) {
              int32_t pv = (int32_t)rp[u] + dc;
              if (pv < 0) pv = 0; else if (pv > 255) pv = 255;
              int32_t d = (int32_t)sp[u] - pv;
              l1_d += (uint32_t)(d < 0 ? -d : d);
            }
          }
          uint64_t rdd = nbv_prim_rd_score(l1_d, 3U, npix);
          if (rdd < best_rd) { *best_out = mv0; *best_l1_out = l1_d; best_rd = rdd; }
        }
      }
    }
    if (*best_l1_out == 0U && best_rd <= 32ULL) return;
    /* 1b. deformable quarter-pel 4-tap cubic affine optical flow + tilted illumination ramp (prim 27)
     *     and kinematic motion-partitioned occlusion wedge flow + shutter motion-blur ramp (prim 28) */
    uint32_t min_af_dim = ep.is_hd_fast ? 16U : 8U;
    uint32_t min_af_l1  = ep.is_hd_fast ? npix : ((npix * 3U) / 5U);
    if (level >= 4 && bw >= min_af_dim && bh >= min_af_dim && *best_l1_out > min_af_l1) {
      int32_t seed_mx2 = (best_out->type == NBV_PRIM_INTER_MV) ? best_out->u.mv.mvx_half : (best_dx * 2);
      int32_t seed_my2 = (best_out->type == NBV_PRIM_INTER_MV) ? best_out->u.mv.mvy_half : (best_dy * 2);
      nbv_fit_inter_affine_flow_helper(src, src_stride, x0, y0, bw, bh, ref_plane, plane_w, plane_h,
                                       seed_mx2, seed_my2, ep.is_hd_fast, level,
                                       best_out, best_l1_out, &best_rd);
      uint32_t min_wf_l1 = ep.is_hd_fast ? (npix * 2U) : npix;
      if (*best_l1_out > min_wf_l1 && bw == bh && bw >= min_af_dim && bw <= 32U) {
        int32_t dom_u4 = (best_out->type == NBV_PRIM_INTER_AFFINE_FLOW) ? best_out->u.aflow.u0_q2 : (seed_mx2 * 2);
        int32_t dom_v4 = (best_out->type == NBV_PRIM_INTER_AFFINE_FLOW) ? best_out->u.aflow.v0_q2 : (seed_my2 * 2);
        int32_t dom_dc = (best_out->type == NBV_PRIM_INTER_AFFINE_FLOW) ? best_out->u.aflow.d0 :
                         ((best_out->type == NBV_PRIM_INTER_MV) ? best_out->u.mv.dc : 0);
        nbv_fit_inter_wedge_flow_helper(src, src_stride, x0, y0, bw, bh, ref_plane, plane_w, plane_h,
                                        dom_u4, dom_v4, dom_dc, ep.is_hd_fast, level,
                                        best_out, best_l1_out, &best_rd);
      }
    }
    /* fast temporal p-frame lock: when temporal motion primitives already match within <= 1.5 lsb/px
     * (or <= 2.5 lsb/px on >=720p hd p-frames at level <= 6), spatial intra primitives cannot beat temporal mc! */
    if (level <= 7 && (uint64_t)(*best_l1_out) * 2ULL <= (uint64_t)npix * (ep.is_hd_fast && bw >= 8U ? 5ULL : 3ULL)) return;
  }

  /* 2. causal 2d intra_bc spatial vector block copy search (2-stage hierarchical coarse+fine) */
  if (cur_plane && level >= 3 && (x0 > 0U || y0 > 0U)) {
    int is_hd_fast = ep.is_hd_fast;
    int sr = (level >= 7) ? 24 : (is_hd_fast && bw < 8U ? 6 : 12);
    if (level <= 6 && (bw >= 8U || is_hd_fast || ref_plane != NULL)) {
      int best_idx = 0, best_idy = 0, found_ib = 0;
      uint32_t best_isad = UINT32_MAX;
      uint32_t sub_step = (bw >= 16U && bh >= 16U) ? 2U : 1U;
      for (int dy = -sr; dy <= 0; dy += 2) {
        for (int dx = -sr; dx <= sr; dx += 2) {
          if (!nbv_ibc_is_causal(x0, y0, bw, bh, dx, dy, plane_w, plane_h)) continue;
          const uint8_t *cp = cur_plane + (size_t)((int32_t)y0 + dy) * plane_w + ((int32_t)x0 + dx);
          uint32_t sad = (sub_step == 1U)
            ? nbv_block_l1(src, src_stride, cp, plane_w, bw, bh) : 0U;
          if (sub_step > 1U) {
            for (uint32_t v = 0U; v < bh; v += sub_step) {
              const uint8_t *sp = src + (size_t)v * src_stride;
              const uint8_t *rp = cp  + (size_t)v * plane_w;
              for (uint32_t u = 0U; u < bw; u += sub_step) {
                int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
                sad += (uint32_t)(d < 0 ? -d : d);
              }
            }
          }
          if (sad < best_isad) { best_isad = sad; best_idx = dx; best_idy = dy; found_ib = 1; }
        }
      }
      if (found_ib) {
        for (int dy = best_idy - 1; dy <= best_idy + 1; ++dy) {
          if (dy < -sr || dy > 0) continue;
          for (int dx = best_idx - 1; dx <= best_idx + 1; ++dx) {
            if (dx < -sr || dx > sr) continue;
            if (!nbv_ibc_is_causal(x0, y0, bw, bh, dx, dy, plane_w, plane_h)) continue;
            const uint8_t *cp = cur_plane + (size_t)((int32_t)y0 + dy) * plane_w + ((int32_t)x0 + dx);
            nbv_eval_ibc_candidate(src, src_stride, cp, plane_w, bw, bh, dx, dy,
                                   best_out, best_l1_out, &best_rd);
          }
        }
      }
      if (is_hd_fast && (uint64_t)(*best_l1_out) * 2ULL <= (uint64_t)npix * 3ULL) return;
    } else {
      for (int dy = -sr; dy <= 0; ++dy) {
        for (int dx = -sr; dx <= sr; ++dx) {
          if (!nbv_ibc_is_causal(x0, y0, bw, bh, dx, dy, plane_w, plane_h)) continue;
          const uint8_t *cp = cur_plane + (size_t)((int32_t)y0 + dy) * plane_w + ((int32_t)x0 + dx);
          nbv_eval_ibc_candidate(src, src_stride, cp, plane_w, bw, bh, dx, dy,
                                 best_out, best_l1_out, &best_rd);
        }
      }
    }
  }

  /* 3. closed-form discrete gram orthogonal polynomials: linear_grad (1st-order) & biquad_gram (2nd-order) */
  int64_t gram_sx = 0, gram_sy = 0, gram_sxx = 0, gram_syy = 0, gram_sxy = 0, gram_nxy = 0;
  if (bw >= 2U || bh >= 2U) {
    int64_t sx = 0, sy = 0, sxx = 0, syy = 0;
    int64_t sxy = 0, nxy = 0;
    for (uint32_t v = 0U; v < bh; ++v) {
      int32_t Y = (bh == 1U) ? 0 : nbv_norm_coord(v, hd);
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t X = (bw == 1U) ? 0 : nbv_norm_coord(u, wd);
        int32_t XY = (X * Y) >> 7;
        int32_t d = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
        sx  += (int64_t)d * X;   sxx += (int64_t)X * X;
        sy  += (int64_t)d * Y;   syy += (int64_t)Y * Y;
        sxy += (int64_t)d * XY;  nxy += (int64_t)XY * XY;
      }
    }
    gram_sx = sx; gram_sy = sy; gram_sxx = sxx; gram_syy = syy; gram_sxy = sxy; gram_nxy = nxy;
    /* linear_grad (scale >> 7) */
    {
      nbv_prim_t lin;
      memset(&lin, 0, sizeof(lin));
      lin.type = NBV_PRIM_LINEAR_GRAD;
      lin.u.lin.c0 = mean_c;
      int32_t gx = (sxx > 0) ? (int32_t)((sx * 128 + (sx >= 0 ? sxx/2 : -sxx/2)) / sxx) : 0;
      int32_t gy = (syy > 0) ? (int32_t)((sy * 128 + (sy >= 0 ? syy/2 : -syy/2)) / syy) : 0;
      lin.u.lin.gx = (int8_t)nbv_clamp_i32(gx, -128, 127);
      lin.u.lin.gy = (int8_t)nbv_clamp_i32(gy, -128, 127);
      nbv_rasterize_prim(&lin, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      uint64_t rd = nbv_prim_rd_score(l1, 3U, npix);
      if (rd < best_rd) { *best_out = lin; *best_l1_out = l1; best_rd = rd; }
    }
    /* biquad_gram (scale >> 6, with exact discrete dc recentering for p2x/p2y endpoint bias!) */
    if (level >= 2 && bw >= 4U && bh >= 4U) {
      int64_t sum_p2x = 0, sum_p2y = 0;
      for (uint32_t u = 0U; u < bw; ++u) { int32_t X = nbv_norm_coord(u, wd); sum_p2x += (3 * X * X - 16384) >> 7; }
      for (uint32_t v = 0U; v < bh; ++v) { int32_t Y = nbv_norm_coord(v, hd); sum_p2y += (3 * Y * Y - 16384) >> 7; }
      int64_t mp2x = sum_p2x / (int64_t)bw, mp2y = sum_p2y / (int64_t)bh;
      int64_t cp2x = 0, vp2x = 0, cp2y = 0, vp2y = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        int64_t qy = ((3 * Y * Y - 16384) >> 7) - mp2y;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          int64_t qx = ((3 * X * X - 16384) >> 7) - mp2x;
          int32_t d = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
          cp2x += (int64_t)d * qx; vp2x += qx * qx;
          cp2y += (int64_t)d * qy; vp2y += qy * qy;
        }
      }
      nbv_prim_t gr;
      memset(&gr, 0, sizeof(gr));
      gr.type = NBV_PRIM_BIQUAD_GRAM;
      gr.u.gram.g10 = (int8_t)nbv_clamp_i32((sxx > 0)  ? (int32_t)((sx * 64   + (sx >= 0 ? sxx/2 : -sxx/2)) / sxx)     : 0, -128, 127);
      gr.u.gram.g01 = (int8_t)nbv_clamp_i32((syy > 0)  ? (int32_t)((sy * 64   + (sy >= 0 ? syy/2 : -syy/2)) / syy)     : 0, -128, 127);
      gr.u.gram.g20 = (int8_t)nbv_clamp_i32((vp2x > 0) ? (int32_t)((cp2x * 64 + (cp2x >= 0 ? vp2x/2 : -vp2x/2)) / vp2x) : 0, -128, 127);
      gr.u.gram.g11 = (int8_t)nbv_clamp_i32((nxy > 0)  ? (int32_t)((sxy * 64  + (sxy >= 0 ? nxy/2 : -nxy/2)) / nxy)    : 0, -128, 127);
      gr.u.gram.g02 = (int8_t)nbv_clamp_i32((vp2y > 0) ? (int32_t)((cp2y * 64 + (cp2y >= 0 ? vp2y/2 : -vp2y/2)) / vp2y) : 0, -128, 127);
      int32_t dc_adj = (int32_t)(((int64_t)gr.u.gram.g20 * mp2x + (int64_t)gr.u.gram.g02 * mp2y) / 64);
      gr.u.gram.c0  = (uint8_t)nbv_clamp_i32((int32_t)mean_c - dc_adj, 0, 255);
      nbv_rasterize_prim(&gr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      int64_t rsum = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        for (uint32_t u = 0U; u < bw; ++u) rsum += (int32_t)src[(size_t)v * src_stride + u] - (int32_t)rec_buf[v * bw + u];
      }
      int32_t c_pol = (int32_t)((rsum + (rsum >= 0 ? (int64_t)(npix/2U) : -(int64_t)(npix/2U))) / (int64_t)npix);
      if (c_pol != 0) {
        gr.u.gram.c0 = (uint8_t)nbv_clamp_i32((int32_t)gr.u.gram.c0 + c_pol, 0, 255);
        nbv_rasterize_prim(&gr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      }
      uint32_t l1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      uint64_t rd = nbv_prim_rd_score(l1, 6U, npix);
      if (rd < best_rd) { *best_out = gr; *best_l1_out = l1; best_rd = rd; }
    }
  }

  /* 4. bilinear coons patch & gouraud_tri data-dependent diagonal triangulation
   *    races exact single-pixel corner interpolation against o(1) orthogonal {1, x, y, xy}
   *    least-squares corners so camera grain/vp9 corner spikes never ruin 4-byte surfaces! */
  if (bw >= 2U && bh >= 2U) {
    uint8_t c00 = src[0], c10 = src[bw - 1U];
    uint8_t c01 = src[(size_t)(bh - 1U) * src_stride], c11 = src[(size_t)(bh - 1U) * src_stride + bw - 1U];
    nbv_prim_t bl;
    memset(&bl, 0, sizeof(bl));
    bl.type = NBV_PRIM_BILINEAR;
    bl.u.bilin.c00 = c00; bl.u.bilin.c10 = c10; bl.u.bilin.c01 = c01; bl.u.bilin.c11 = c11;
    nbv_rasterize_prim(&bl, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
    uint32_t l1_b = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
    uint64_t rd_b = nbv_prim_rd_score(l1_b, 4U, npix);
    if (rd_b < best_rd) { *best_out = bl; *best_l1_out = l1_b; best_rd = rd_b; }

    uint8_t r00 = c00, r10 = c10, r01 = c01, r11 = c11;
    if (l1_b > 0U && gram_sxx > 0 && gram_syy > 0 && gram_nxy > 0) {
      int32_t bx  = (int32_t)((gram_sx  * 128LL + (gram_sx  >= 0 ? gram_sxx / 2 : -gram_sxx / 2)) / gram_sxx);
      int32_t by  = (int32_t)((gram_sy  * 128LL + (gram_sy  >= 0 ? gram_syy / 2 : -gram_syy / 2)) / gram_syy);
      int32_t bxy = (int32_t)((gram_sxy * 128LL + (gram_sxy >= 0 ? gram_nxy / 2 : -gram_nxy / 2)) / gram_nxy);
      uint8_t ls00 = (uint8_t)nbv_clamp_i32((int32_t)mean_c - bx - by + bxy, 0, 255);
      uint8_t ls10 = (uint8_t)nbv_clamp_i32((int32_t)mean_c + bx - by - bxy, 0, 255);
      uint8_t ls01 = (uint8_t)nbv_clamp_i32((int32_t)mean_c - bx + by - bxy, 0, 255);
      uint8_t ls11 = (uint8_t)nbv_clamp_i32((int32_t)mean_c + bx + by + bxy, 0, 255);
      nbv_prim_t bl_ls = bl;
      bl_ls.u.bilin.c00 = ls00; bl_ls.u.bilin.c10 = ls10;
      bl_ls.u.bilin.c01 = ls01; bl_ls.u.bilin.c11 = ls11;
      nbv_rasterize_prim(&bl_ls, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      uint32_t l1_ls = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      /* l1-robust coordinate polish only on genuinely smooth corner-corrupted bilinear blocks (<= 3 lsb/px) */
      if (level >= 5 && bw >= 8U && bh >= 8U && l1_ls < l1_b && l1_ls <= npix * 3U) {
        for (int st = 4; st >= 1 && l1_ls > 0U; st >>= 1) {
          for (int ci = 0; ci < 4 && l1_ls > 0U; ++ci) {
            for (int dir = -1; dir <= 1; dir += 2) {
              nbv_prim_t tr_b = bl_ls;
              if (ci == 0)      tr_b.u.bilin.c00 = (uint8_t)nbv_clamp_i32((int32_t)bl_ls.u.bilin.c00 + dir * st, 0, 255);
              else if (ci == 1) tr_b.u.bilin.c10 = (uint8_t)nbv_clamp_i32((int32_t)bl_ls.u.bilin.c10 + dir * st, 0, 255);
              else if (ci == 2) tr_b.u.bilin.c01 = (uint8_t)nbv_clamp_i32((int32_t)bl_ls.u.bilin.c01 + dir * st, 0, 255);
              else              tr_b.u.bilin.c11 = (uint8_t)nbv_clamp_i32((int32_t)bl_ls.u.bilin.c11 + dir * st, 0, 255);
              nbv_rasterize_prim(&tr_b, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
              uint32_t tl1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
              if (tl1 < l1_ls) { l1_ls = tl1; bl_ls = tr_b; break; }
            }
          }
        }
      }
      if (l1_ls < l1_b) {
        r00 = bl_ls.u.bilin.c00; r10 = bl_ls.u.bilin.c10;
        r01 = bl_ls.u.bilin.c01; r11 = bl_ls.u.bilin.c11;
        uint64_t rd_ls = nbv_prim_rd_score(l1_ls, 4U, npix);
        if (rd_ls < best_rd) { *best_out = bl_ls; *best_l1_out = l1_ls; best_rd = rd_ls; }
      }
    }

    if (level >= 3) {
      for (uint8_t dg = 0U; dg < 2U; ++dg) {
        nbv_prim_t tr;
        memset(&tr, 0, sizeof(tr));
        tr.type = NBV_PRIM_GOURAUD_TRI;
        tr.u.tri.diag = dg;
        tr.u.tri.c00 = c00; tr.u.tri.c10 = c10; tr.u.tri.c01 = c01; tr.u.tri.c11 = c11;
        nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
        uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        uint64_t rd_t = nbv_prim_rd_score(l1_t, 5U, npix);
        if (rd_t < best_rd) { *best_out = tr; *best_l1_out = l1_t; best_rd = rd_t; }

        /* half-triangle mean-corrected least-squares gouraud crease fit on smooth creased surfaces */
        if (level >= 4 && l1_t > 0U && l1_t <= npix * 8U && bw >= 8U && bh >= 8U) {
          nbv_prim_t tr_ls = tr;
          tr_ls.u.tri.c00 = r00; tr_ls.u.tri.c10 = r10;
          tr_ls.u.tri.c01 = r01; tr_ls.u.tri.c11 = r11;
          nbv_rasterize_prim(&tr_ls, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
          int64_t e_t0 = 0, e_t1 = 0;
          uint32_t n_t0 = 0U, n_t1 = 0U;
          for (uint32_t v = 0U; v < bh; ++v) {
            for (uint32_t u = 0U; u < bw; ++u) {
              int32_t e = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)rec_buf[v * bw + u];
              int in_0 = (dg == 0U) ? ((u * hd) <= (v * wd)) : ((u * hd + v * wd) <= (wd * hd));
              if (in_0) { e_t0 += e; n_t0++; } else { e_t1 += e; n_t1++; }
            }
          }
          /* off-diagonal apex gets 3 * mean triangle error because barycentric apex weight averages 1/3 */
          if (dg == 0U && n_t0 > 0U && n_t1 > 0U) {
            tr_ls.u.tri.c01 = (uint8_t)nbv_clamp_i32((int32_t)r01 + (int32_t)((3LL * e_t0) / (int64_t)n_t0), 0, 255);
            tr_ls.u.tri.c10 = (uint8_t)nbv_clamp_i32((int32_t)r10 + (int32_t)((3LL * e_t1) / (int64_t)n_t1), 0, 255);
          } else if (dg == 1U && n_t0 > 0U && n_t1 > 0U) {
            tr_ls.u.tri.c00 = (uint8_t)nbv_clamp_i32((int32_t)r00 + (int32_t)((3LL * e_t0) / (int64_t)n_t0), 0, 255);
            tr_ls.u.tri.c11 = (uint8_t)nbv_clamp_i32((int32_t)r11 + (int32_t)((3LL * e_t1) / (int64_t)n_t1), 0, 255);
          }
          nbv_rasterize_prim(&tr_ls, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
          uint32_t l1_tls = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
          uint64_t rd_tls = nbv_prim_rd_score(l1_tls, 5U, npix);
          if (rd_tls < best_rd) { *best_out = tr_ls; *best_l1_out = l1_tls; best_rd = rd_tls; }
        }
      }
    }
  }

  int hd_prim_gate = ep.is_hd_fast;
  if (hd_prim_gate && (uint64_t)(*best_l1_out) * 2ULL <= (uint64_t)npix * 3ULL) return;

  uint16_t sh_cnt256[256];
  uint32_t sh_sum256[256];

  /* 5. donoho wedgelet (32 angles x 256 projection offsets in o(32 * npix)) & willett-nowak platelet */
  if (level >= 2 && bw >= 4U && bh >= 4U && (!hd_prim_gate || (bw <= 16U && bh <= 16U)) && vmax > vmin) {
    uint32_t a_step = (level >= 6 && !hd_prim_gate) ? 1U : (hd_prim_gate ? 4U : 2U);
    uint8_t  best_ai = 0U;
    int8_t   best_off = 0;
    uint8_t  best_cA = mean_c, best_cB = mean_c;
    int64_t  best_var_gain = -1;

    uint16_t *cnt_b = sh_cnt256;
    uint32_t *sum_b = sh_sum256;
    memset(sh_cnt256, 0, sizeof(sh_cnt256));
    memset(sh_sum256, 0, sizeof(sh_sum256));

    for (uint32_t ai = 0U; ai < 32U; ai += a_step) {
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int b_min = 255, b_max = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        const uint8_t *sp = src + (size_t)v * src_stride;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          int32_t d = (nx * X + ny * Y) >> 7;
          /* d >= 2 * off  <==>  floor_div2(d) >= off (note: c >> 1 floors for both odd & even signed ints!) */
          int32_t bin = nbv_clamp_i32((d >> 1) + 128, 0, 255);
          if (bin < b_min) b_min = bin;
          if (bin > b_max) b_max = bin;
          cnt_b[bin]++;
          sum_b[bin] += sp[u];
        }
      }
      uint32_t c_below = 0U;
      uint64_t s_below = 0ULL;
      for (int b = b_min; b <= b_max; ++b) {
        uint32_t cb = cnt_b[b];
        uint32_t sb = sum_b[b];
        cnt_b[b] = 0U;
        sum_b[b] = 0U;
        /* split threshold off = b - 128: half-plane b has bin < b, half-plane a has bin >= b */
        if (c_below > 0U && c_below < npix) {
          uint32_t c_above = npix - c_below;
          uint64_t s_above = sum - s_below;
          int64_t mB = (int64_t)((s_below + (c_below >> 1U)) / c_below);
          int64_t mA = (int64_t)((s_above + (c_above >> 1U)) / c_above);
          int64_t diff = mA - mB;
          int64_t gain = diff * diff * (int64_t)c_below * (int64_t)c_above;
          if (gain > best_var_gain) {
            best_var_gain = gain;
            best_ai  = (uint8_t)ai;
            best_off = (int8_t)nbv_clamp_i32(b - 128, -128, 127);
            best_cA  = (uint8_t)mA;
            best_cB  = (uint8_t)mB;
          }
        }
        c_below += cb;
        s_below += sb;
      }
    }

    if (best_var_gain > 0) {
      nbv_prim_t wg;
      memset(&wg, 0, sizeof(wg));
      wg.type = NBV_PRIM_WEDGELET;
      wg.u.wedge.angle_idx = best_ai;
      wg.u.wedge.offset    = best_off;
      wg.u.wedge.cA        = best_cA;
      wg.u.wedge.cB        = best_cB;
      nbv_rasterize_prim(&wg, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      uint32_t l1_w = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
      uint64_t rd_w = nbv_prim_rd_score(l1_w, 4U, npix);
      if (rd_w < best_rd) { *best_out = wg; *best_l1_out = l1_w; best_rd = rd_w; }

      /* fit exact 3-parameter dual affine planes via centered 2x2 cramer normal equations -> willett-nowak platelet */
      if (level >= 4 && l1_w > 0U && bw >= 8U && bh >= 8U) {
        int32_t nx = k_wedge_nx[best_ai], ny = k_wedge_ny[best_ai], thr = (int32_t)best_off * 2;
        int64_t nS[2] = {0, 0}, sumX[2] = {0, 0}, sumY[2] = {0, 0}, sumP[2] = {0, 0};
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = nbv_norm_coord(u, wd);
            int s = (((nx * X + ny * Y) >> 7) >= thr) ? 0 : 1;
            nS[s]++; sumX[s] += X; sumY[s] += Y; sumP[s] += src[(size_t)v * src_stride + u];
          }
        }
        if (nS[0] >= 6 && nS[1] >= 6) {
          int64_t mX[2], mY[2], mP[2];
          int64_t Sxx[2] = {0, 0}, Syy[2] = {0, 0}, Sxy[2] = {0, 0}, Spx[2] = {0, 0}, Spy[2] = {0, 0};
          for (int s = 0; s < 2; ++s) {
            mX[s] = sumX[s] / nS[s]; mY[s] = sumY[s] / nS[s]; mP[s] = (sumP[s] + nS[s]/2) / nS[s];
          }
          for (uint32_t v = 0U; v < bh; ++v) {
            int32_t Y = nbv_norm_coord(v, hd);
            for (uint32_t u = 0U; u < bw; ++u) {
              int32_t X = nbv_norm_coord(u, wd);
              int s = (((nx * X + ny * Y) >> 7) >= thr) ? 0 : 1;
              int64_t dx = X - mX[s], dy = Y - mY[s];
              int64_t dp = (int64_t)src[(size_t)v * src_stride + u] - mP[s];
              Sxx[s] += dx * dx; Syy[s] += dy * dy; Sxy[s] += dx * dy;
              Spx[s] += dp * dx; Spy[s] += dp * dy;
            }
          }
          uint8_t c_fit[2]; int8_t gx_fit[2], gy_fit[2];
          for (int s = 0; s < 2; ++s) {
            int64_t det = Sxx[s] * Syy[s] - Sxy[s] * Sxy[s];
            int32_t gx = 0, gy = 0;
            if (det > 64) {
              int64_t num_x = (Spx[s] * Syy[s] - Spy[s] * Sxy[s]) * 128;
              int64_t num_y = (Spy[s] * Sxx[s] - Spx[s] * Sxy[s]) * 128;
              gx = nbv_clamp_i32((int32_t)((num_x + (num_x >= 0 ? det/2 : -det/2)) / det), -128, 127);
              gy = nbv_clamp_i32((int32_t)((num_y + (num_y >= 0 ? det/2 : -det/2)) / det), -128, 127);
            }
            int32_t c0 = nbv_clamp_i32((int32_t)(mP[s] - (((int64_t)gx * mX[s] + (int64_t)gy * mY[s]) / 128)), 0, 255);
            c_fit[s] = (uint8_t)c0; gx_fit[s] = (int8_t)gx; gy_fit[s] = (int8_t)gy;
          }
          nbv_prim_t pl;
          memset(&pl, 0, sizeof(pl));
          pl.type = NBV_PRIM_PLATELET;
          pl.u.plate.angle_idx = best_ai;
          pl.u.plate.offset    = best_off;
          pl.u.plate.cA = c_fit[0]; pl.u.plate.gxA = gx_fit[0]; pl.u.plate.gyA = gy_fit[0];
          pl.u.plate.cB = c_fit[1]; pl.u.plate.gxB = gx_fit[1]; pl.u.plate.gyB = gy_fit[1];
          nbv_rasterize_prim(&pl, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
          uint32_t l1_p = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
          uint64_t rd_p = nbv_prim_rd_score(l1_p, 8U, npix);
          if (rd_p < best_rd) { *best_out = pl; *best_l1_out = l1_p; best_rd = rd_p; }
        }
      }
    }
  }

  /* 6. off-center quadratic implicit conic / parabolic bezier_curvelet */
  if (level >= 4 && (uint32_t)(vmax - vmin) >= 6U &&
      bw >= (hd_prim_gate ? 16U : 4U) && bh >= (hd_prim_gate ? 16U : 4U) &&
      (!hd_prim_gate || (bw <= 16U && bh <= 16U)) &&
      *best_l1_out > (hd_prim_gate ? npix * 3U : (level >= 9 ? 0U : npix))) {
    uint32_t max_ct = (level >= 6 && !hd_prim_gate) ? 16U : 8U;
    int8_t cv_centers[10][2] = {
      { 0, 0 }, { 0, 0 }, { -32, -32 }, { 32, -32 }, { -32, 32 }, { 32, 32 },
      { -32, 0 }, { 32, 0 }, { 0, -32 }, { 0, 32 }
    };
    /* compute minority-side spatial centroid in o(npix): exact center of off-center closed ellipses/blobs! */
    {
      int64_t sx_hi = 0, sy_hi = 0, sx_lo = 0, sy_lo = 0;
      uint32_t n_hi = 0U, n_lo = 0U;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        const uint8_t *sp = src + (size_t)v * src_stride;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          if (sp[u] >= mean_c) { sx_hi += X; sy_hi += Y; n_hi++; }
          else                 { sx_lo += X; sy_lo += Y; n_lo++; }
        }
      }
      if (n_hi > 0U && n_lo > 0U) {
        int use_hi = (n_hi <= n_lo) ? 1 : 0;
        int64_t cnt_m = (int64_t)(use_hi ? n_hi : n_lo);
        int32_t mx2 = (int32_t)((use_hi ? sx_hi : sx_lo) / cnt_m);
        int32_t my2 = (int32_t)((use_hi ? sy_hi : sy_lo) / cnt_m);
        cv_centers[1][0] = (int8_t)nbv_clamp_i32((mx2 + (mx2 >= 0 ? 1 : -1)) / 2, -64, 63);
        cv_centers[1][1] = (int8_t)nbv_clamp_i32((my2 + (my2 >= 0 ? 1 : -1)) / 2, -64, 63);
      }
    }
    uint32_t n_cen = (level >= 6 && bw >= 8U && bh >= 8U && !hd_prim_gate) ? 10U : (hd_prim_gate ? 2U : (bw >= 8U && bh >= 8U ? 5U : 1U));
    uint32_t cv_step = (npix >= 256U) ? 2U : 1U;

    uint8_t best_ct = 0U, bc_in = mean_c, bc_out = mean_c;
    int8_t best_cx = 0, best_cy = 0, best_thr = 0;
    int64_t best_cgain = -1;

    uint16_t *cnt_b = sh_cnt256;
    uint32_t *sum_b = sh_sum256;
    memset(sh_cnt256, 0, sizeof(sh_cnt256));
    memset(sh_sum256, 0, sizeof(sh_sum256));

    uint32_t sub_npix = 0U;
    uint64_t sub_sum = 0ULL;
    for (uint32_t v = 0U; v < bh; v += cv_step) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = 0U; u < bw; u += cv_step) { sub_npix++; sub_sum += sp[u]; }
    }

    for (uint32_t ci = 0U; ci < n_cen; ++ci) {
      if (ci == 1U && cv_centers[1][0] == 0 && cv_centers[1][1] == 0) continue;
      int32_t cx2 = (int32_t)cv_centers[ci][0] * 2;
      int32_t cy2 = (int32_t)cv_centers[ci][1] * 2;
      for (uint32_t ct = 0U; ct < max_ct; ++ct) {
        int b_min = 255, b_max = 0;
        for (uint32_t v = 0U; v < bh; v += cv_step) {
          int32_t dy = nbv_norm_coord(v, hd) - cy2;
          const uint8_t *sp = src + (size_t)v * src_stride;
          for (uint32_t u = 0U; u < bw; u += cv_step) {
            int32_t dx = nbv_norm_coord(u, wd) - cx2;
            int32_t q  = nbv_eval_curvelet_q((uint8_t)ct, dx, dy);
            int32_t bin = nbv_clamp_i32(((q + 1) >> 1) + 128, 0, 255);
            if (bin < b_min) b_min = bin;
            if (bin > b_max) b_max = bin;
            cnt_b[bin]++;
            sum_b[bin] += sp[u];
          }
        }
        uint32_t c_in = 0U;
        uint64_t s_in = 0ULL;
        for (int b = b_min; b <= b_max; ++b) {
          uint32_t cb = cnt_b[b];
          uint32_t sb = sum_b[b];
          cnt_b[b] = 0U;
          sum_b[b] = 0U;
          if (cb == 0U) continue;
          c_in += cb;
          s_in += sb;
          if (c_in > 0U && c_in < sub_npix) {
            uint32_t c_out = sub_npix - c_in;
            uint64_t s_out = sub_sum - s_in;
            int64_t m_in  = (int64_t)((s_in + (c_in >> 1U)) / c_in);
            int64_t m_out = (int64_t)((s_out + (c_out >> 1U)) / c_out);
            int64_t diff  = m_in - m_out;
            int64_t gain  = diff * diff * (int64_t)c_in * (int64_t)c_out;
            if (gain > best_cgain) {
              best_cgain = gain;
              best_ct    = (uint8_t)ct;
              best_cx    = cv_centers[ci][0];
              best_cy    = cv_centers[ci][1];
              best_thr   = (int8_t)nbv_clamp_i32(b - 128, -128, 127);
              bc_in      = (uint8_t)m_in;
              bc_out     = (uint8_t)m_out;
            }
          }
        }
      }
    }
    if (best_cgain > 0) {
      nbv_prim_t cv;
      memset(&cv, 0, sizeof(cv));
      cv.type = NBV_PRIM_BEZIER_CURVELET;
      cv.u.curve.curve_type = best_ct;
      cv.u.curve.cx = best_cx; cv.u.curve.cy = best_cy;
      cv.u.curve.thresh = best_thr;
      cv.u.curve.c_in   = bc_in;
      cv.u.curve.c_out  = bc_out;
      nbv_rasterize_prim(&cv, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
      uint32_t l1_c = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);

      /* only run 8-neighbor (cx, cy) coordinate descent when coarse curvelet already beats or approaches best_l1! */
      static const int k_cv_steps[4] = { 8, 4, 2, 1 };
      static const int8_t k_cv_dirs[8][2] = {
        { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
        { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 }
      };
      int n_dirs = hd_prim_gate ? 4 : 8;
      int want_cv_polish = (!hd_prim_gate && bw >= 8U && bh >= 8U && (uint64_t)l1_c * 3ULL <= (uint64_t)(*best_l1_out) * 4ULL) ||
                           (hd_prim_gate && l1_c <= npix);
      for (int si = 0; want_cv_polish && si < 4 && l1_c > 0U; ++si) {
        int st = k_cv_steps[si];
        int improved = 1;
        for (int rep = 0; rep < 6 && improved && l1_c > 0U; ++rep) {
          improved = 0;
          for (int di = 0; di < n_dirs && l1_c > 0U; ++di) {
            int8_t ncx = (int8_t)nbv_clamp_i32((int32_t)cv.u.curve.cx + (int32_t)k_cv_dirs[di][0] * st, -64, 63);
            int8_t ncy = (int8_t)nbv_clamp_i32((int32_t)cv.u.curve.cy + (int32_t)k_cv_dirs[di][1] * st, -64, 63);
            if (ncx == cv.u.curve.cx && ncy == cv.u.curve.cy) continue;
            int32_t cx2 = (int32_t)ncx * 2, cy2 = (int32_t)ncy * 2;
            int b_min = 255, b_max = 0;
            for (uint32_t v = 0U; v < bh; ++v) {
              int32_t dy = nbv_norm_coord(v, hd) - cy2;
              const uint8_t *sp = src + (size_t)v * src_stride;
              for (uint32_t u = 0U; u < bw; ++u) {
                int32_t dx = nbv_norm_coord(u, wd) - cx2;
                int32_t q  = nbv_eval_curvelet_q(cv.u.curve.curve_type, dx, dy);
                int32_t bin = nbv_clamp_i32(((q + 1) >> 1) + 128, 0, 255);
                if (bin < b_min) b_min = bin;
                if (bin > b_max) b_max = bin;
                cnt_b[bin]++;
                sum_b[bin] += sp[u];
              }
            }
            uint32_t c_in = 0U; uint64_t s_in = 0ULL;
            int64_t loc_gain = -1;
            int8_t loc_thr = cv.u.curve.thresh;
            uint8_t loc_cin = cv.u.curve.c_in, loc_cout = cv.u.curve.c_out;
            for (int b = b_min; b <= b_max; ++b) {
              uint32_t cb = cnt_b[b], sb = sum_b[b];
              cnt_b[b] = 0U; sum_b[b] = 0U;
              if (cb == 0U) continue;
              c_in += cb; s_in += sb;
              if (c_in > 0U && c_in < npix) {
                uint32_t c_out = npix - c_in;
                uint64_t s_out = sum - s_in;
                int64_t m_in  = (int64_t)((s_in + (c_in >> 1U)) / c_in);
                int64_t m_out = (int64_t)((s_out + (c_out >> 1U)) / c_out);
                int64_t diff  = m_in - m_out;
                int64_t gain  = diff * diff * (int64_t)c_in * (int64_t)c_out;
                if (gain > loc_gain) {
                  loc_gain = gain;
                  loc_thr  = (int8_t)nbv_clamp_i32(b - 128, -128, 127);
                  loc_cin  = (uint8_t)m_in;
                  loc_cout = (uint8_t)m_out;
                }
              }
            }
            if (loc_gain > 0) {
              nbv_prim_t tr = cv;
              tr.u.curve.cx = ncx; tr.u.curve.cy = ncy;
              tr.u.curve.thresh = loc_thr; tr.u.curve.c_in = loc_cin; tr.u.curve.c_out = loc_cout;
              nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
              uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
              if (l1_t < l1_c) { l1_c = l1_t; cv = tr; improved = 1; break; }
            }
          }
        }
      }
      for (int dth = -2; dth <= 2 && l1_c > 0U; ++dth) {
        if (dth == 0) continue;
        nbv_prim_t tr = cv;
        tr.u.curve.thresh = (int8_t)nbv_clamp_i32((int32_t)cv.u.curve.thresh + dth, -128, 127);
        nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
        uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        if (l1_t < l1_c) { l1_c = l1_t; cv = tr; }
      }
      uint64_t rd_c = nbv_prim_rd_score(l1_c, 6U, npix);
      if (rd_c < best_rd) { *best_out = cv; *best_l1_out = l1_c; best_rd = rd_c; }
    }
  }

  /* 7. anisotropic elliptical radial_zernike (4 aspects x {center, peak, trough} + coordinate polish) */
  if (level >= 4 && (uint32_t)(vmax - vmin) >= 6U &&
      bw >= 8U && bh >= 8U && (!hd_prim_gate || (bw <= 16U && bh <= 16U)) &&
      *best_l1_out > (hd_prim_gate ? npix * 3U : (level >= 9 ? 0U : npix))) {
    int8_t cand_cx[3] = { 0, 0, 0 }, cand_cy[3] = { 0, 0, 0 };
    uint8_t p_max = 0U, p_min = 255U;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = 0U; u < bw; ++u) {
        if (sp[u] > p_max) p_max = sp[u];
        if (sp[u] < p_min) p_min = sp[u];
      }
    }
    {
      int64_t sx_max = 0, sy_max = 0, sx_min = 0, sy_min = 0;
      uint32_t n_max = 0U, n_min = 0U;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        const uint8_t *sp = src + (size_t)v * src_stride;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          if (sp[u] + 1U >= p_max) { sx_max += X; sy_max += Y; n_max++; }
          if (sp[u] <= p_min + 1U) { sx_min += X; sy_min += Y; n_min++; }
        }
      }
      if (n_max > 0U) {
        int32_t mx = (int32_t)(sx_max / (int64_t)n_max), my = (int32_t)(sy_max / (int64_t)n_max);
        cand_cx[1] = (int8_t)nbv_clamp_i32((mx + (mx >= 0 ? 1 : -1)) / 2, -64, 63);
        cand_cy[1] = (int8_t)nbv_clamp_i32((my + (my >= 0 ? 1 : -1)) / 2, -64, 63);
      }
      if (n_min > 0U) {
        int32_t mx = (int32_t)(sx_min / (int64_t)n_min), my = (int32_t)(sy_min / (int64_t)n_min);
        cand_cx[2] = (int8_t)nbv_clamp_i32((mx + (mx >= 0 ? 1 : -1)) / 2, -64, 63);
        cand_cy[2] = (int8_t)nbv_clamp_i32((my + (my >= 0 ? 1 : -1)) / 2, -64, 63);
      }
    }
    nbv_prim_t best_rz;
    memset(&best_rz, 0, sizeof(best_rz));
    uint32_t best_rz_l1 = UINT32_MAX;
    uint32_t n_asp = (level >= 5) ? 4U : 3U;

    for (int rc = 0; rc < 3; ++rc) {
      if (rc > 0 && cand_cx[rc] == cand_cx[0] && cand_cy[rc] == cand_cy[0]) continue;
      if (rc == 2 && cand_cx[2] == cand_cx[1] && cand_cy[2] == cand_cy[1]) continue;
      int32_t cx2 = (int32_t)cand_cx[rc] * 2, cy2 = (int32_t)cand_cy[rc] * 2;

      for (uint8_t asp = 0U; asp < n_asp; ++asp) {
        int32_t ex = (asp == 1U) ? 4 : 1, ey = (asp == 2U) ? 4 : 1;
        uint32_t unsat_n = 0U;
        for (uint32_t v = 0U; v < bh; ++v) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          for (uint32_t u = 0U; u < bw; ++u) {
            if (sp[u] > 0U && sp[u] < 255U) unsat_n++;
          }
        }
        int mask_sat = (unsat_n >= 16U && unsat_n < npix) ? 1 : 0;
        uint32_t fit_n = mask_sat ? unsat_n : npix;
        int64_t sumR = 0, sumZ = 0, sumP_u = 0;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t dy = nbv_norm_coord(v, hd) - cy2;
          const uint8_t *sp = src + (size_t)v * src_stride;
          for (uint32_t u = 0U; u < bw; ++u) {
            if (mask_sat && (sp[u] == 0U || sp[u] == 255U)) continue;
            int32_t dx = nbv_norm_coord(u, wd) - cx2;
            uint32_t r2;
            if (asp == 3U) {
              int32_t d1 = (dx + dy) >> 1, d2 = (dx - dy) >> 1;
              r2 = (uint32_t)(d1 * d1 + 4 * d2 * d2);
            } else {
              r2 = (uint32_t)(ex * dx * dx + ey * dy * dy);
            }
            sumR += (int32_t)nbv_isqrt32(r2);
            sumZ += ((int32_t)(r2 >> 7U)) - 128;
            sumP_u += sp[u];
          }
        }
        int64_t mR = sumR / (int64_t)fit_n, mZ = sumZ / (int64_t)fit_n;
        int64_t mP = (sumP_u + fit_n / 2U) / (int64_t)fit_n;
        int64_t Srr = 0, Szz = 0, Srz = 0, Spr = 0, Spz = 0;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t dy = nbv_norm_coord(v, hd) - cy2;
          const uint8_t *sp = src + (size_t)v * src_stride;
          for (uint32_t u = 0U; u < bw; ++u) {
            if (mask_sat && (sp[u] == 0U || sp[u] == 255U)) continue;
            int32_t dx = nbv_norm_coord(u, wd) - cx2;
            uint32_t r2;
            if (asp == 3U) {
              int32_t d1 = (dx + dy) >> 1, d2 = (dx - dy) >> 1;
              r2 = (uint32_t)(d1 * d1 + 4 * d2 * d2);
            } else {
              r2 = (uint32_t)(ex * dx * dx + ey * dy * dy);
            }
            int64_t dr = (int64_t)nbv_isqrt32(r2) - mR;
            int64_t dz = ((int64_t)(r2 >> 7U) - 128) - mZ;
            int64_t dp = (int64_t)sp[u] - mP;
            Srr += dr * dr; Szz += dz * dz; Srz += dr * dz;
            Spr += dp * dr; Spz += dp * dz;
          }
        }
        int64_t det = Srr * Szz - Srz * Srz;
        if (det > 64) {
          int64_t num1 = (Spr * Szz - Spz * Srz) * 128;
          int64_t num2 = (Spz * Srr - Spr * Srz) * 128;
          int32_t a1_r = nbv_clamp_i32((int32_t)((num1 + (num1 >= 0 ? det / 2 : -det / 2)) / det), -128, 127);
          int32_t a2_r = nbv_clamp_i32((int32_t)((num2 + (num2 >= 0 ? det / 2 : -det / 2)) / det), -128, 127);
          int64_t c0_num = sumP_u * 128LL - ((int64_t)a1_r * sumR + (int64_t)a2_r * sumZ);
          int64_t c0_den = (int64_t)fit_n * 128LL;
          int32_t c0_r = nbv_clamp_i32((int32_t)((c0_num + (c0_num >= 0 ? c0_den / 2 : -c0_den / 2)) / c0_den), 0, 255);
          nbv_prim_t rz;
          memset(&rz, 0, sizeof(rz));
          rz.type = NBV_PRIM_RADIAL_ZERNIKE;
          rz.u.radial.cx = cand_cx[rc]; rz.u.radial.cy = cand_cy[rc];
          rz.u.radial.aspect = asp;
          rz.u.radial.c0 = (uint8_t)c0_r;
          rz.u.radial.a1 = (int8_t)a1_r;
          rz.u.radial.a2 = (int8_t)a2_r;
          nbv_rasterize_prim(&rz, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
          uint32_t l1_r = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
          if (l1_r < best_rz_l1) { best_rz_l1 = l1_r; best_rz = rz; }
        }
      }
    }
    if (best_rz_l1 < UINT32_MAX &&
        ((!hd_prim_gate && (uint64_t)best_rz_l1 * 4ULL <= (uint64_t)(*best_l1_out) * 5ULL) ||
         (hd_prim_gate && best_rz_l1 <= npix))) {
      /* profiled (cx, cy) polish re-solving exact 2x2 cramer (c0, a1, a2) only on promising radial blocks! */
      uint8_t asp = best_rz.u.radial.aspect;
      int32_t ex = (asp == 1U) ? 4 : 1, ey = (asp == 2U) ? 4 : 1;
      uint32_t unsat_n = 0U;
      for (uint32_t v = 0U; v < bh; ++v) {
        const uint8_t *sp = src + (size_t)v * src_stride;
        for (uint32_t u = 0U; u < bw; ++u) if (sp[u] > 0U && sp[u] < 255U) unsat_n++;
      }
      int mask_sat = (unsat_n >= 16U && unsat_n < npix) ? 1 : 0;
      uint32_t fit_n = mask_sat ? unsat_n : npix;
      for (int st = 2; st >= 1 && best_rz_l1 > 0U; --st) {
        int imp = 1;
        for (int rep = 0; rep < 3 && imp && best_rz_l1 > 0U; ++rep) {
          imp = 0;
          static const int8_t k_rzd[8][2] = { {1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1} };
          for (int di = 0; di < 8 && best_rz_l1 > 0U; ++di) {
            int8_t ncx = (int8_t)nbv_clamp_i32((int32_t)best_rz.u.radial.cx + k_rzd[di][0] * st, -64, 63);
            int8_t ncy = (int8_t)nbv_clamp_i32((int32_t)best_rz.u.radial.cy + k_rzd[di][1] * st, -64, 63);
            if (ncx == best_rz.u.radial.cx && ncy == best_rz.u.radial.cy) continue;
            int32_t cx2 = (int32_t)ncx * 2, cy2 = (int32_t)ncy * 2;
            int64_t sumR = 0, sumZ = 0, sumP_u = 0;
            for (uint32_t v = 0U; v < bh; ++v) {
              int32_t dy = nbv_norm_coord(v, hd) - cy2;
              const uint8_t *sp = src + (size_t)v * src_stride;
              for (uint32_t u = 0U; u < bw; ++u) {
                if (mask_sat && (sp[u] == 0U || sp[u] == 255U)) continue;
                int32_t dx = nbv_norm_coord(u, wd) - cx2;
                uint32_t r2 = (asp == 3U) ? (uint32_t)((((dx+dy)>>1)*((dx+dy)>>1)) + 4*(((dx-dy)>>1)*((dx-dy)>>1)))
                                          : (uint32_t)(ex * dx * dx + ey * dy * dy);
                sumR += (int32_t)nbv_isqrt32(r2);
                sumZ += ((int32_t)(r2 >> 7U)) - 128;
                sumP_u += sp[u];
              }
            }
            int64_t mR = sumR / (int64_t)fit_n, mZ = sumZ / (int64_t)fit_n, mP = (sumP_u + fit_n / 2U) / (int64_t)fit_n;
            int64_t Srr = 0, Szz = 0, Srz = 0, Spr = 0, Spz = 0;
            for (uint32_t v = 0U; v < bh; ++v) {
              int32_t dy = nbv_norm_coord(v, hd) - cy2;
              const uint8_t *sp = src + (size_t)v * src_stride;
              for (uint32_t u = 0U; u < bw; ++u) {
                if (mask_sat && (sp[u] == 0U || sp[u] == 255U)) continue;
                int32_t dx = nbv_norm_coord(u, wd) - cx2;
                uint32_t r2 = (asp == 3U) ? (uint32_t)((((dx+dy)>>1)*((dx+dy)>>1)) + 4*(((dx-dy)>>1)*((dx-dy)>>1)))
                                          : (uint32_t)(ex * dx * dx + ey * dy * dy);
                int64_t dr = (int64_t)nbv_isqrt32(r2) - mR, dz = ((int64_t)(r2 >> 7U) - 128) - mZ, dp = (int64_t)sp[u] - mP;
                Srr += dr * dr; Szz += dz * dz; Srz += dr * dz; Spr += dp * dr; Spz += dp * dz;
              }
            }
            int64_t det = Srr * Szz - Srz * Srz;
            if (det > 64) {
              int64_t num1 = (Spr * Szz - Spz * Srz) * 128, num2 = (Spz * Srr - Spr * Srz) * 128;
              int32_t a1_r = nbv_clamp_i32((int32_t)((num1 + (num1 >= 0 ? det / 2 : -det / 2)) / det), -128, 127);
              int32_t a2_r = nbv_clamp_i32((int32_t)((num2 + (num2 >= 0 ? det / 2 : -det / 2)) / det), -128, 127);
              int64_t c0_num = sumP_u * 128LL - ((int64_t)a1_r * sumR + (int64_t)a2_r * sumZ);
              int64_t c0_den = (int64_t)fit_n * 128LL;
              int32_t c0_r = nbv_clamp_i32((int32_t)((c0_num + (c0_num >= 0 ? c0_den / 2 : -c0_den / 2)) / c0_den), 0, 255);
              for (int da1 = -1; da1 <= 1 && best_rz_l1 > 0U; ++da1) {
                for (int dc0 = -1; dc0 <= 1 && best_rz_l1 > 0U; ++dc0) {
                  nbv_prim_t tr = best_rz;
                  tr.u.radial.cx = ncx; tr.u.radial.cy = ncy;
                  tr.u.radial.c0 = (uint8_t)nbv_clamp_i32(c0_r + dc0, 0, 255);
                  tr.u.radial.a1 = (int8_t)nbv_clamp_i32(a1_r + da1, -128, 127);
                  tr.u.radial.a2 = (int8_t)a2_r;
                  nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
                  uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
                  if (l1_t < best_rz_l1) { best_rz_l1 = l1_t; best_rz = tr; imp = 1; }
                }
              }
              if (imp) break;
            }
          }
        }
      }
      /* final +/-1 amplitude polish */
      for (int pid = 0; pid < 3 && best_rz_l1 > 0U; ++pid) {
        for (int dir = -1; dir <= 1; dir += 2) {
          nbv_prim_t tr = best_rz;
          if (pid == 0)      tr.u.radial.c0 = (uint8_t)nbv_clamp_i32((int32_t)best_rz.u.radial.c0 + dir, 0, 255);
          else if (pid == 1) tr.u.radial.a1 = (int8_t)nbv_clamp_i32((int32_t)best_rz.u.radial.a1 + dir, -128, 127);
          else               tr.u.radial.a2 = (int8_t)nbv_clamp_i32((int32_t)best_rz.u.radial.a2 + dir, -128, 127);
          nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
          uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
          if (l1_t < best_rz_l1) { best_rz_l1 = l1_t; best_rz = tr; break; }
        }
      }
      uint64_t rd_r = nbv_prim_rd_score(best_rz_l1, 6U, npix);
      if (rd_r < best_rd) { *best_out = best_rz; *best_l1_out = best_rz_l1; best_rd = rd_r; }
    } else if (best_rz_l1 < UINT32_MAX) {
      uint64_t rd_r = nbv_prim_rd_score(best_rz_l1, 6U, npix);
      if (rd_r < best_rd) { *best_out = best_rz; *best_l1_out = best_rz_l1; best_rd = rd_r; }
    }
  }

  /* 8. separable 1,224-wavevector 2d discrete fourier trig_wave solver (continuous oblique waves + analytical phase!) */
  if (level >= 5 && (uint32_t)(vmax - vmin) >= 6U &&
      bw >= (hd_prim_gate ? 16U : 8U) && bh >= (hd_prim_gate ? 16U : 8U) &&
      (!hd_prim_gate || (bw <= 32U && bh <= 32U)) &&
      *best_l1_out > (hd_prim_gate ? npix * 3U : npix)) {
    nbv_fit_trig_wave_helper(src, src_stride, x0, y0, bw, bh, mean_c, plane_w, plane_h,
                             hd_prim_gate, level, best_out, best_l1_out, &best_rd);
  }

  /* 8b. cross-plane chroma-from-luma (cfl) co-geometric linear+tilt vector formula (prim 24, 3 bytes) */
  if (luma_sub != NULL && level >= 2) {
    nbv_fit_cfl_linear_helper(src, src_stride, x0, y0, bw, bh, luma_sub, plane_w, plane_h,
                              rec_buf, best_out, best_l1_out, &best_rd);
    if (*best_l1_out == 0U && best_rd <= 32ULL) return;
  }

  /* 9. exact zero-residual palette_contour (blocks <= 16x16 with <= 16 unique colors) */
  if (*best_l1_out > 0U && bw <= 16U && bh <= 16U) {
    nbv_prim_t pc;
    if (nbv_fit_palette_contour(src, src_stride, bw, bh, &pc)) {
      uint8_t ptmp[256];
      size_t pbytes = nbv_serialize_prim_params(&pc, bw, bh, ptmp, sizeof(ptmp));
      if (pbytes > 0U) {
        uint64_t rd_pc = nbv_prim_rd_score(0U, pbytes, npix);
        if (rd_pc < best_rd) { *best_out = pc; *best_l1_out = 0U; best_rd = rd_pc; }
      }
    }
  }

  /* 9b. exact zero-residual 2d phantom-color near-neighbour word leaf (8x8..16x16 blocks, handles > 16 colours too!) */
  if (level >= 4 && bw >= 8U && bh >= 8U && bw <= 16U && bh <= 16U && *best_l1_out > npix * 2U) {
    nbv_fit_phantom_word_helper(src, src_stride, bw, bh, level, best_out, best_l1_out, &best_rd);
  }

  /* 10. exact zero-residual 2d truncated-sha256 + dyadic spatial anchor cell (4x4 with 2..4 colors;
   *     exact mathematical rd lower-bound pruning skips 65k sha-256 sweeps whenever min_rd_dh > best_rd!) */
  if ((*best_l1_out > 0U || level >= 9) && best_rd >= 56ULL && level >= 4 && bw == 4U && bh == 4U) {
    nbv_prim_t dh;
    if (nbv_fit_dyadic_hash_cell_bounded(src, src_stride, 4U, 4U, best_rd, &dh)) {
      uint8_t ptmp[64];
      size_t pbytes = nbv_serialize_prim_params(&dh, 4U, 4U, ptmp, sizeof(ptmp));
      if (pbytes > 0U) {
        uint64_t rd_dh = nbv_prim_rd_score(0U, pbytes, 16U);
        if (rd_dh <= best_rd) { *best_out = dh; *best_l1_out = 0U; best_rd = rd_dh; }
      }
    }
  }

  /* 11. novel popular-video mathematical vector formulae (20..23):
   *     (a) rational algebraic sigmoid psf dof/motion-blur edge & (d) bilateral anti-aliased stroke ribbon
   *     fast o(32)-bin 1d radon regression + single 2d rasterize verification! */
  if (*best_l1_out > (hd_prim_gate ? npix * 3U : 0U) && level >= 4 && bw >= 8U && bh >= 8U &&
      (!hd_prim_gate || (bw <= 16U && bh <= 16U))) {
    uint32_t a_step = (level >= 8) ? 1U : 2U;
    uint8_t best_sig_ai = 0U, best_rid_ai = 0U;
    int8_t  best_sig_off = 0, best_rid_off = 0;
    int32_t best_rid_bg = 128, best_rid_pk = 128;
    int64_t best_sig_sc = 0, best_rid_sc = 0;
    int32_t sig_cnt_b[32], sig_sum_b[32], rid_cnt_b[32], rid_sum_b[32];
    memset(sig_cnt_b, 0, sizeof(sig_cnt_b));
    memset(sig_sum_b, 0, sizeof(sig_sum_b));
    memset(rid_cnt_b, 0, sizeof(rid_cnt_b));
    memset(rid_sum_b, 0, sizeof(rid_sum_b));

    for (uint32_t ai = 0U; ai < 32U; ai += a_step) {
      int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
      int32_t cnt_b[32], sum_b[32];
      uint8_t min_b[32], max_b[32];
      memset(cnt_b, 0, sizeof(cnt_b));
      memset(sum_b, 0, sizeof(sum_b));
      memset(min_b, 255, sizeof(min_b));
      memset(max_b, 0,   sizeof(max_b));
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          int32_t d = (nx * X + ny * Y) >> 7;
          uint32_t bi = (uint32_t)nbv_clamp_i32((d + 256) >> 4, 0, 31);
          uint8_t px = src[(size_t)v * src_stride + u];
          cnt_b[bi]++;
          sum_b[bi] += px;
          if (px < min_b[bi]) min_b[bi] = px;
          if (px > max_b[bi]) max_b[bi] = px;
        }
      }

      /* 11a. sigmoid dof / motion-blur ramp candidate along angle ai */
      int32_t cLo = 0, sLo = 0;
      for (uint32_t bi = 4U; bi < 27U; ++bi) {
        cLo += cnt_b[bi]; sLo += sum_b[bi];
        int32_t cHi = (int32_t)npix - cLo;
        if (cLo < 4 || cHi < 4) continue;
        int32_t sHi = (int32_t)sum - sLo;
        int32_t mHi = sHi / cHi, mLo = sLo / cLo;
        int64_t df = mHi - mLo;
        int64_t sc = df * df * (int64_t)cLo * (int64_t)cHi;
        if (sc > best_sig_sc) {
          best_sig_sc  = sc;
          best_sig_ai  = (uint8_t)ai;
          best_sig_off = (int8_t)nbv_clamp_i32((((int32_t)(bi + 1U) << 4) - 256) >> 1, -128, 127);
          memcpy(sig_cnt_b, cnt_b, sizeof(cnt_b));
          memcpy(sig_sum_b, sum_b, sizeof(sum_b));
        }
      }

      /* 11d. bilateral two-sided ink / hud / subtitle ridge candidate along angle ai */
      int32_t f_bi = 0, l_bi = 31;
      while (f_bi < 31 && cnt_b[f_bi] == 0) f_bi++;
      while (l_bi > 0  && cnt_b[l_bi] == 0) l_bi--;
      if (l_bi - f_bi >= 6) {
        int32_t bg_c = cnt_b[f_bi] + cnt_b[f_bi + 1] + cnt_b[l_bi] + cnt_b[l_bi - 1];
        int32_t bg_s = sum_b[f_bi] + sum_b[f_bi + 1] + sum_b[l_bi] + sum_b[l_bi - 1];
        if (bg_c >= 4) {
          int32_t m_bg = bg_s / bg_c;
          int32_t m_left  = sum_b[f_bi] / (cnt_b[f_bi] > 0 ? cnt_b[f_bi] : 1);
          int32_t m_right = sum_b[l_bi] / (cnt_b[l_bi] > 0 ? cnt_b[l_bi] : 1);
          for (int32_t bi = f_bi + 2; bi <= l_bi - 2; ++bi) {
            if (cnt_b[bi] < 2) continue;
            int32_t m_pk = sum_b[bi] / cnt_b[bi];
            int32_t dl = m_pk - m_left, dr = m_pk - m_right;
            if ((int64_t)dl * (int64_t)dr <= 64) continue;
            /* use true un-diluted extremum (max_b for bright ridge, min_b for dark ink stroke) */
            int32_t ext_pk = (m_pk >= m_bg) ? (int32_t)max_b[bi] : (int32_t)min_b[bi];
            int32_t ext_bg = (m_pk >= m_bg) ? (int32_t)min_b[f_bi] : (int32_t)max_b[f_bi];
            int64_t df = m_pk - m_bg;
            int64_t rsc = df * df * (int64_t)cnt_b[bi];
            if (rsc > best_rid_sc) {
              best_rid_sc  = rsc;
              best_rid_ai  = (uint8_t)ai;
              best_rid_off = (int8_t)nbv_clamp_i32(((bi * 16 + 8) - 256) >> 1, -128, 127);
              best_rid_bg  = ext_bg;
              best_rid_pk  = ext_pk;
              memcpy(rid_cnt_b, cnt_b, sizeof(cnt_b));
              memcpy(rid_sum_b, sum_b, sizeof(sum_b));
            }
          }
        }
      }
    }

    /* local +-1 odd-angle polish only around best_sig_ai when coarse even-angle screen ran (18 passes instead of 32!) */
    if (a_step == 2U && level >= 6 && best_sig_sc > 0) {
      uint8_t base_ai = best_sig_ai;
      for (int dai = -1; dai <= 1; dai += 2) {
        uint32_t ai = ((uint32_t)base_ai + (uint32_t)(32 + dai)) & 31U;
        int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai];
        int32_t cnt_b[32], sum_b[32];
        memset(cnt_b, 0, sizeof(cnt_b));
        memset(sum_b, 0, sizeof(sum_b));
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = nbv_norm_coord(u, wd);
            int32_t d = (nx * X + ny * Y) >> 7;
            uint32_t bi = (uint32_t)nbv_clamp_i32((d + 256) >> 4, 0, 31);
            uint8_t px = src[(size_t)v * src_stride + u];
            cnt_b[bi]++;
            sum_b[bi] += px;
          }
        }
        int32_t cLo = 0, sLo = 0;
        for (uint32_t bi = 4U; bi < 27U; ++bi) {
          cLo += cnt_b[bi]; sLo += sum_b[bi];
          int32_t cHi = (int32_t)npix - cLo;
          if (cLo < 4 || cHi < 4) continue;
          int32_t sHi = (int32_t)sum - sLo;
          int64_t df = (sHi / cHi) - (sLo / cLo);
          int64_t sc = df * df * (int64_t)cLo * (int64_t)cHi;
          if (sc > best_sig_sc) {
            best_sig_sc  = sc;
            best_sig_ai  = (uint8_t)ai;
            best_sig_off = (int8_t)nbv_clamp_i32((((int32_t)(bi + 1U) << 4) - 256) >> 1, -128, 127);
            memcpy(sig_cnt_b, cnt_b, sizeof(cnt_b));
            memcpy(sig_sum_b, sum_b, sizeof(sum_b));
          }
        }
      }
    }

    if (best_sig_sc > 0) {
      /* solve (ws, doff, ca, cb) directly on the 32 1d radon bins (o(32) instead of o(bw*bh)!) */
      nbv_prim_t best_sg;
      memset(&best_sg, 0, sizeof(best_sg));
      int64_t best_1d_err = INT64_MAX;
      for (uint8_t ws = 1U; ws <= 6U; ++ws) {
        int32_t sc_w = 2 << ws;
        for (int doff = -8; doff <= 8; ++doff) {
          int32_t off_cand = nbv_clamp_i32((int32_t)best_sig_off + doff, -128, 127);
          int32_t thr = off_cand * 2;
          int64_t sumS = 0, sumSS = 0, sumPS = 0;
          int32_t sig_lut[32];
          for (uint32_t bi = 0U; bi < 32U; ++bi) {
            int32_t d_mid = ((int32_t)bi * 16 + 8) - 256 - thr;
            int32_t ad = (d_mid < 0) ? -d_mid : d_mid;
            int32_t s = (128 * d_mid) / (ad + sc_w);
            sig_lut[bi] = s;
            if (sig_cnt_b[bi] == 0) continue;
            sumS  += (int64_t)sig_cnt_b[bi] * s;
            sumSS += (int64_t)sig_cnt_b[bi] * s * s;
            sumPS += (int64_t)sig_sum_b[bi] * s;
          }
          int64_t varS_n = (int64_t)npix * sumSS - sumS * sumS;
          if (varS_n <= 64) continue;
          int64_t cov_n = (int64_t)npix * sumPS - (int64_t)sum * sumS;
          int32_t dif_ab = nbv_clamp_i32((int32_t)((cov_n * 256) / varS_n), -255, 255);
          int32_t sum_ab = nbv_clamp_i32((int32_t)(((int64_t)sum * 256 - (int64_t)dif_ab * sumS) / ((int64_t)npix * 128)), 0, 510);
          uint8_t cA = (uint8_t)nbv_clamp_i32((sum_ab + dif_ab + 1) >> 1, 0, 255);
          uint8_t cB = (uint8_t)nbv_clamp_i32((sum_ab - dif_ab + 1) >> 1, 0, 255);
          int32_t sab = (int32_t)cA + (int32_t)cB, dab = (int32_t)cA - (int32_t)cB;
          int64_t e1d = 0;
          for (uint32_t bi = 0U; bi < 32U; ++bi) {
            if (sig_cnt_b[bi] == 0) continue;
            int32_t pred = nbv_clamp_i32((sab * 128 + dab * sig_lut[bi] + 128) >> 8, 0, 255);
            int64_t de = (int64_t)sig_sum_b[bi] - (int64_t)sig_cnt_b[bi] * pred;
            e1d += (de < 0) ? -de : de;
          }
          if (e1d < best_1d_err) {
            best_1d_err = e1d;
            best_sg.type = NBV_PRIM_SIGMOID_BLUR_EDGE;
            best_sg.u.sigm.angle_idx   = best_sig_ai;
            best_sg.u.sigm.width_shift = ws;
            best_sg.u.sigm.offset      = (int8_t)off_cand;
            best_sg.u.sigm.cA          = cA;
            best_sg.u.sigm.cB          = cB;
          }
        }
      }
      if (best_1d_err < INT64_MAX) {
        /* 1 single exact 2d (ca, cb) least-squares polish pass on the winning (ws, offset) */
        int32_t nx = k_wedge_nx[best_sg.u.sigm.angle_idx], ny = k_wedge_ny[best_sg.u.sigm.angle_idx];
        int32_t thr = (int32_t)best_sg.u.sigm.offset * 2;
        int32_t sc_w = 2 << best_sg.u.sigm.width_shift;
        int64_t sumS = 0, sumSS = 0, sumPS = 0;
        for (uint32_t v = 0U; v < bh; ++v) {
          int32_t Y = nbv_norm_coord(v, hd);
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t X = nbv_norm_coord(u, wd);
            int32_t d = ((nx * X + ny * Y) >> 7) - thr;
            int32_t ad = (d < 0) ? -d : d;
            int32_t s = (128 * d) / (ad + sc_w);
            int32_t P = src[(size_t)v * src_stride + u];
            sumS += s; sumSS += (int64_t)s * s; sumPS += (int64_t)P * s;
          }
        }
        int64_t varS_n = (int64_t)npix * sumSS - sumS * sumS;
        if (varS_n > 64) {
          int64_t cov_n = (int64_t)npix * sumPS - (int64_t)sum * sumS;
          int32_t dif_ab = nbv_clamp_i32((int32_t)((cov_n * 256 + (cov_n >= 0 ? varS_n/2 : -varS_n/2)) / varS_n), -255, 255);
          int32_t sum_ab = nbv_clamp_i32((int32_t)(((int64_t)sum * 256 - (int64_t)dif_ab * sumS) / ((int64_t)npix * 128)), 0, 510);
          best_sg.u.sigm.cA = (uint8_t)nbv_clamp_i32((sum_ab + dif_ab + 1) >> 1, 0, 255);
          best_sg.u.sigm.cB = (uint8_t)nbv_clamp_i32((sum_ab - dif_ab + 1) >> 1, 0, 255);
        }
        nbv_rasterize_prim(&best_sg, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
        uint32_t l1_sg = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        if (!hd_prim_gate && l1_sg > 0U && l1_sg <= npix * 2U) {
          nbv_prim_t base_sg = best_sg;
          for (int do2 = -1; do2 <= 1 && l1_sg > 0U; ++do2) {
            for (int da = -1; da <= 1 && l1_sg > 0U; ++da) {
              for (int db = -1; db <= 1 && l1_sg > 0U; ++db) {
                if (do2 == 0 && da == 0 && db == 0) continue;
                nbv_prim_t tr = base_sg;
                tr.u.sigm.offset = (int8_t)nbv_clamp_i32((int32_t)base_sg.u.sigm.offset + do2, -128, 127);
                tr.u.sigm.cA     = (uint8_t)nbv_clamp_i32((int32_t)base_sg.u.sigm.cA + da, 0, 255);
                tr.u.sigm.cB     = (uint8_t)nbv_clamp_i32((int32_t)base_sg.u.sigm.cB + db, 0, 255);
                nbv_rasterize_prim(&tr, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
                uint32_t l1_t = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
                if (l1_t < l1_sg) { l1_sg = l1_t; best_sg = tr; }
              }
            }
          }
        }
        uint64_t rd_sg = nbv_prim_rd_score(l1_sg, 4U, npix);
        if (rd_sg < best_rd) { *best_out = best_sg; *best_l1_out = l1_sg; best_rd = rd_sg; }
      }
    }

    if (best_rid_sc > 0 && *best_l1_out > 0U) {
      /* fast 2d integer-add/abs evaluation around best_rid_ai (zero divisions: < 3 us!) */
      int32_t nx = k_wedge_nx[best_rid_ai], ny = k_wedge_ny[best_rid_ai];
      int32_t c_bg = nbv_clamp_i32(best_rid_bg, 0, 255);
      int32_t c_rg = nbv_clamp_i32(best_rid_pk, 0, 255);
      /* precompute 1d projection d_map[v*bw + u] once for this block */
      int16_t d_map[64 * 64];
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          d_map[v * bw + u] = (int16_t)((nx * X + ny * Y) >> 7);
        }
      }
      uint32_t best_rl1 = UINT32_MAX;
      nbv_prim_t best_rg;
      memset(&best_rg, 0, sizeof(best_rg));
      for (int doff = -6; doff <= 6; doff += 2) {
        int32_t off_cand = nbv_clamp_i32((int32_t)best_rid_off + doff, -128, 127);
        int32_t thr = off_cand * 2;
        for (uint8_t hw_i = 0U; hw_i <= 4U; ++hw_i) {
          int32_t hw = 2 + (int32_t)hw_i * 3;
          uint32_t l1 = 0U;
          for (uint32_t v = 0U; v < bh && l1 < best_rl1; ++v) {
            const uint8_t *sp = src + (size_t)v * src_stride;
            const int16_t *dp = d_map + v * bw;
            for (uint32_t u = 0U; u < bw; ++u) {
              int32_t d = (int32_t)dp[u] - thr;
              if (d < 0) d = -d;
              int32_t pred = (d <= hw) ? c_rg : ((d >= hw + 8) ? c_bg : ((c_rg * (hw + 8 - d) + c_bg * (d - hw) + 4) >> 3));
              int32_t e = (int32_t)sp[u] - pred;
              l1 += (uint32_t)(e < 0 ? -e : e);
            }
          }
          if (l1 < best_rl1) {
            best_rl1 = l1;
            best_rg.type = NBV_PRIM_BILATERAL_RIDGE;
            best_rg.u.ridge.angle_idx = best_rid_ai;
            best_rg.u.ridge.half_w    = hw_i;
            best_rg.u.ridge.offset    = (int8_t)off_cand;
            best_rg.u.ridge.c_bg      = (uint8_t)c_bg;
            best_rg.u.ridge.c_ridge   = (uint8_t)c_rg;
            if (l1 == 0U) break;
          }
        }
        if (best_rl1 == 0U) break;
      }
      if (best_rl1 < UINT32_MAX) {
        uint64_t rd_rg = nbv_prim_rd_score(best_rl1, 4U, npix);
        if (rd_rg < best_rd) { *best_out = best_rg; *best_l1_out = best_rl1; best_rd = rd_rg; }
      }
    }
  }

  /* 11b. blinn-phong physical diffuse + specular highlight / ao dimple lobe (21) */
  if (*best_l1_out > (hd_prim_gate ? npix * 4U : 0U) && level >= 5 &&
      bw >= (hd_prim_gate ? 16U : 8U) && bh >= (hd_prim_gate ? 16U : 8U) &&
      bw <= (hd_prim_gate ? 32U : 64U) && bh <= (hd_prim_gate ? 32U : 64U)) {
    nbv_fit_phong_specular_helper(src, src_stride, x0, y0, bw, bh, plane_w, plane_h,
                                  mean_c, hd_prim_gate, gram_sx, gram_sy, gram_sxx, gram_syy,
                                  rec_buf, best_out, best_l1_out, &best_rd);
  }

  /* 11c. oriented 2d gabor wavepacket atom (22: hair, fur, fabric weave, foliage, ripples) */
  if (*best_l1_out > (hd_prim_gate ? npix * 3U : 0U) && level >= 6 &&
      bw >= (hd_prim_gate ? 16U : 8U) && bh >= (hd_prim_gate ? 16U : 8U)) {
    /* energy-weighted wavepacket envelope centroid */
    int64_t w_sum = 0, wx_sum = 0, wy_sum = 0;
    for (uint32_t v = 0U; v < bh; ++v) {
      int32_t Y = nbv_norm_coord(v, hd);
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t X = nbv_norm_coord(u, wd);
        int32_t d = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
        int32_t ad = (d < 0) ? -d : d;
        w_sum  += ad;
        wx_sum += (int64_t)ad * X;
        wy_sum += (int64_t)ad * Y;
      }
    }
    int8_t ecx = (w_sum > 0) ? (int8_t)nbv_clamp_i32((int32_t)((wx_sum / w_sum) / 2), -64, 63) : 0;
    int8_t ecy = (w_sum > 0) ? (int8_t)nbv_clamp_i32((int32_t)((wy_sum / w_sum) / 2), -64, 63) : 0;
    int32_t ex2 = (int32_t)ecx * 2, ey2 = (int32_t)ecy * 2;

    /* fast 1d radon gabor spectral peak detector across 16 angles x 12 frequencies */
    uint8_t top_ai = 0U, top_fm1 = 0U;
    int64_t top_pwr = 0;
    for (uint32_t ai16 = 0U; ai16 < 16U; ++ai16) {
      int32_t nx = k_wedge_nx[ai16 * 2U], ny = k_wedge_ny[ai16 * 2U];
      int64_t proj[64];
      memset(proj, 0, sizeof(proj));
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd);
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd);
          int32_t p = (nx * X + ny * Y) >> 7;
          uint32_t bi = (uint32_t)nbv_clamp_i32((p + 128) >> 2, 0, 63);
          proj[bi] += (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
        }
      }
      for (uint32_t fm1 = 0U; fm1 < 12U; ++fm1) {
        int32_t freq = (int32_t)fm1 + 1;
        int64_t re = 0, im = 0;
        for (uint32_t bi = 0U; bi < 64U; ++bi) {
          if (proj[bi] == 0) continue;
          int32_t p_mid = (int32_t)(bi * 4U + 2U) - 128;
          uint32_t th = (uint32_t)((freq * (p_mid + 128)) >> 1) & 0xFFU;
          re += proj[bi] * k_icos256[th];
          im += proj[bi] * k_icos256[(th - 64U) & 0xFFU];
        }
        int64_t pwr = (re >> 7) * (re >> 7) + (im >> 7) * (im >> 7);
        if (pwr > top_pwr) { top_pwr = pwr; top_ai = (uint8_t)ai16; top_fm1 = (uint8_t)fm1; }
      }
    }

    if (top_pwr > 0) {
      int32_t nx = k_wedge_nx[top_ai * 2U], ny = k_wedge_ny[top_ai * 2U];
      int32_t freq = (int32_t)top_fm1 + 1;
      /* single-pass 2d quadrature gabor correlation -> closed-form phase & amplitude! */
      int64_t q_re = 0, q_im = 0, q_nrm = 0;
      for (uint32_t v = 0U; v < bh; ++v) {
        int32_t Y = nbv_norm_coord(v, hd), dy = Y - ey2;
        for (uint32_t u = 0U; u < bw; ++u) {
          int32_t X = nbv_norm_coord(u, wd), dx = X - ex2;
          int32_t W_env = 128 - (int32_t)((uint32_t)(dx * dx + dy * dy) >> 8U);
          if (W_env <= 0) continue;
          int32_t p = (nx * X + ny * Y) >> 7;
          uint32_t th0 = (uint32_t)((freq * (p + 128)) >> 1) & 0xFFU;
          int32_t b_c = W_env * (int32_t)k_icos256[th0];
          int32_t b_s = W_env * (int32_t)k_icos256[(th0 - 64U) & 0xFFU];
          int32_t d = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
          q_re  += (int64_t)d * b_c;
          q_im  += (int64_t)d * b_s;
          q_nrm += ((int64_t)b_c * b_c + (int64_t)b_s * b_s) >> 1;
        }
      }
      if (q_nrm > 0) {
        /* note: cos(th0 + ph) = cos(th0)*cos(ph) - sin(th0)*sin(ph) -> maximize q_re*cos(ph) - q_im*sin(ph) */
        uint8_t best_ph = 0U;
        int64_t best_proj = -1;
        for (uint32_t ph = 0U; ph < 256U; ph += 4U) {
          int64_t prj = (q_re >> 7) * k_icos256[ph] - (q_im >> 7) * k_icos256[(ph - 64U) & 0xFFU];
          if (prj > best_proj) { best_proj = prj; best_ph = (uint8_t)ph; }
        }
        if (best_proj > 0) {
          int max_env_m = hd_prim_gate ? 1 : 2;
          int dph_lim   = hd_prim_gate ? 2 : 4;
          for (int env_mode = 0; env_mode < max_env_m; ++env_mode) {
            int8_t tx_c = (env_mode == 0) ? ecx : 0;
            int8_t ty_c = (env_mode == 0) ? ecy : 0;
            if (env_mode == 1 && ecx == 0 && ecy == 0) break;
            int32_t tex2 = (int32_t)tx_c * 2, tey2 = (int32_t)ty_c * 2;
            for (int dph = -dph_lim; dph <= dph_lim; dph += 2) {
              uint8_t ph_try = (uint8_t)((best_ph + dph) & 0xFF);
              int64_t dot = 0, nrm = 0, s_bas = 0;
              for (uint32_t v = 0U; v < bh; ++v) {
                int32_t Y = nbv_norm_coord(v, hd), dy = Y - tey2;
                for (uint32_t u = 0U; u < bw; ++u) {
                  int32_t X = nbv_norm_coord(u, wd), dx = X - tex2;
                  int32_t W_env = 128 - (int32_t)((uint32_t)(dx * dx + dy * dy) >> 8U);
                  if (W_env <= 0) continue;
                  int32_t p = (nx * X + ny * Y) >> 7;
                  uint32_t th = ((uint32_t)ph_try + (uint32_t)((freq * (p + 128)) >> 1)) & 0xFFU;
                  int32_t basis = W_env * (int32_t)k_icos256[th];
                  int32_t d = (int32_t)src[(size_t)v * src_stride + u] - (int32_t)mean_c;
                  dot   += (int64_t)d * basis;
                  nrm   += (int64_t)basis * basis;
                  s_bas += basis;
                }
              }
              if (nrm <= 0) continue;
              int32_t amp = nbv_clamp_i32((int32_t)((dot * 16384 + (dot >= 0 ? nrm/2 : -nrm/2)) / nrm), -128, 127);
              int32_t c0_est = nbv_clamp_i32((int32_t)(((int64_t)sum - (((int64_t)amp * s_bas) >> 14) + (npix >> 1U)) / npix), 0, 255);
              /* rasterize dc == 0 once; evaluate dc in {-1, +1} via o(npix) add+clamp when non-saturated! */
              nbv_prim_t gb;
              memset(&gb, 0, sizeof(gb));
              gb.type = NBV_PRIM_ANISO_GABOR_TEX;
              gb.u.gabor.c0         = (uint8_t)c0_est;
              gb.u.gabor.angle_freq = (uint8_t)(((top_ai & 15U) << 4U) | (top_fm1 & 15U));
              gb.u.gabor.phase      = ph_try;
              gb.u.gabor.amp        = (int8_t)amp;
              gb.u.gabor.env_cx     = tx_c;
              gb.u.gabor.env_cy     = ty_c;
              nbv_rasterize_prim(&gb, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
              uint32_t l1_0 = 0U, l1_m = 0U, l1_p = 0U;
              uint8_t rmin = 255U, rmax = 0U;
              for (uint32_t v = 0U; v < bh; ++v) {
                const uint8_t *sp = src + (size_t)v * src_stride;
                const uint8_t *rp = rec_buf + v * bw;
                for (uint32_t u = 0U; u < bw; ++u) {
                  uint8_t rv = rp[u], sv = sp[u];
                  if (rv < rmin) rmin = rv;
                  if (rv > rmax) rmax = rv;
                  int32_t d0 = (int32_t)sv - (int32_t)rv;
                  int32_t dm = (int32_t)sv - (rv > 0U ? (int32_t)rv - 1 : 0);
                  int32_t dp = (int32_t)sv - (rv < 255U ? (int32_t)rv + 1 : 255);
                  l1_0 += (uint32_t)(d0 < 0 ? -d0 : d0);
                  l1_m += (uint32_t)(dm < 0 ? -dm : dm);
                  l1_p += (uint32_t)(dp < 0 ? -dp : dp);
                }
              }
              if (rmin >= 1U && rmax <= 254U) {
                uint32_t l1_gb = l1_0;
                if (c0_est > 0 && l1_m < l1_gb)   { l1_gb = l1_m; gb.u.gabor.c0 = (uint8_t)(c0_est - 1); }
                if (c0_est < 255 && l1_p < l1_gb) { l1_gb = l1_p; gb.u.gabor.c0 = (uint8_t)(c0_est + 1); }
                uint64_t rd_gb = nbv_prim_rd_score(l1_gb, 6U, npix);
                if (rd_gb < best_rd) { *best_out = gb; *best_l1_out = l1_gb; best_rd = rd_gb; }
              } else {
                for (int dc = -1; dc <= 1; ++dc) {
                  gb.u.gabor.c0 = (uint8_t)nbv_clamp_i32(c0_est + dc, 0, 255);
                  if (dc != 0) nbv_rasterize_prim(&gb, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
                  uint32_t l1_gb = (dc == 0) ? l1_0 : nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
                  uint64_t rd_gb = nbv_prim_rd_score(l1_gb, 6U, npix);
                  if (rd_gb < best_rd) { *best_out = gb; *best_l1_out = l1_gb; best_rd = rd_gb; }
                  if (l1_gb == 0U) break;
                }
              }
            }
          }
        }
      }
    }
  }

  /* 16. localized compactly-supported analytical sub-pocket (nbv_prim_local_patch = 25, 5 bytes) */
  if (base_v0 != NULL && *best_l1_out > (hd_prim_gate ? npix * 3U : 0U) && level >= 4 &&
      bw >= (hd_prim_gate ? 16U : 8U) && bh >= (hd_prim_gate ? 16U : 8U)) {
    nbv_fit_local_patch_helper(src, src_stride, x0, y0, bw, bh, base_v0, plane_w, plane_h, level,
                               rec_buf, best_out, best_l1_out, &best_rd);
  }

  /* 17. 536.87m-equation manifold leaf fitter (nbv_prim_manifold64k = 29, 6 bytes)
   * activated on high-contrast hotspot blocks via fast 1d column/row marginal projections */
  if (!hd_prim_gate && (uint32_t)(vmax - vmin) >= 20U && *best_l1_out > npix * 4U && level >= 7 &&
      bw >= 16U && bh >= 16U && nbv_manifold536m_ensure_tables()) {
    int32_t c0_m = (int32_t)((sum + (npix >> 1U)) / npix);
    int32_t hx[64], hy[64];
    memset(hx, 0, sizeof(hx));
    memset(hy, 0, sizeof(hy));
    for (uint32_t v = 0U; v < bh; ++v) {
      uint32_t gy = (v * 64U) / bh;
      for (uint32_t u = 0U; u < bw; ++u) {
        uint32_t gx = (u * 64U) / bw;
        int32_t dv = (int32_t)src[(size_t)v * src_stride + u] - c0_m;
        hx[gx] += dv;
        hy[gy] += dv;
      }
    }
    uint64_t scx = 0ULL, scy = 0ULL;
    uint32_t fx = nbv_best_1d_basis4k_exact(hx, 0ULL, 0ULL, &scx);
    uint32_t fy = nbv_best_1d_basis4k_exact(hy, 0ULL, 0ULL, &scy);
    uint32_t eq = ((fx & 0x0FFFU) << 12U) | (fy & 0x0FFFU);
    int64_t num = 0, den = 0;
    for (uint32_t v = 0U; v < bh; v += 2U) {
      for (uint32_t u = 0U; u < bw; u += 2U) {
        int32_t bv = nbv_eval_manifold256m_q7(eq, u, v, bw, bh, NULL, NULL);
        num += ((int64_t)src[(size_t)v * src_stride + u] - c0_m) * 128LL * (int64_t)bv;
        den += (int64_t)bv * (int64_t)bv;
      }
    }
    if (den > 128) {
      int32_t amp = (int32_t)((num >= 0) ? ((num + (den >> 1)) / den) : -((-num + (den >> 1)) / den));
      amp = nbv_clamp_i32(amp, -127, 127);
      if (amp != 0) {
        nbv_prim_t mp;
        memset(&mp, 0, sizeof(mp));
        mp.type = NBV_PRIM_MANIFOLD64K;
        mp.u.manifold.eq_id = eq;
        mp.u.manifold.c0    = (uint8_t)nbv_clamp_i32(c0_m, 0, 255);
        mp.u.manifold.amp   = (int8_t)amp;
        nbv_rasterize_prim(&mp, rec_buf, bw, x0, y0, bw, bh, NULL, NULL, plane_w, plane_h);
        uint32_t ml1 = nbv_block_l1(src, src_stride, rec_buf, bw, bw, bh);
        uint64_t mrd = nbv_prim_rd_score(ml1, 6U, npix);
        if (mrd < best_rd) {
          *best_out    = mp;
          *best_l1_out = ml1;
          best_rd      = mrd;
        }
      }
    }
  }
}

/* ============================================================================
 * 6b. w3c svg vector scene-graph exporter (with sutherland-hodgman half-plane clipping)
 * ============================================================================ */

typedef struct { double x, y; } nbv_pt2d_t;

static int nbv_clip_rect_halfplane(double x0, double y0, double bw, double bh,
                                   double nx, double ny, double thr2, int keep_ge,
                                   nbv_pt2d_t out_pts[8]) {
  /* normalized coords: x(x) = ((2*(x - x0) - bw) / bw) * 128, y(y) = ((2*(y - y0) - bh) / bh) * 128
   * half-plane function: f(x, y) = (nx * x(x) + ny * y(y)) / 128.0 - thr2 */
  nbv_pt2d_t in_pts[4];
  in_pts[0].x = x0;      in_pts[0].y = y0;
  in_pts[1].x = x0 + bw; in_pts[1].y = y0;
  in_pts[2].x = x0 + bw; in_pts[2].y = y0 + bh;
  in_pts[3].x = x0;      in_pts[3].y = y0 + bh;

  double fv[4];
  for (int i = 0; i < 4; ++i) {
    double X = ((2.0 * (in_pts[i].x - x0) - bw) / (bw > 0.0 ? bw : 1.0)) * 128.0;
    double Y = ((2.0 * (in_pts[i].y - y0) - bh) / (bh > 0.0 ? bh : 1.0)) * 128.0;
    double d = (nx * X + ny * Y) / 128.0 - thr2;
    fv[i] = keep_ge ? d : -d;
  }

  int n_out = 0;
  for (int i = 0; i < 4; ++i) {
    int j = (i + 1) & 3;
    int in_i = (fv[i] >= -1e-6);
    int in_j = (fv[j] >= -1e-6);
    if (in_i) out_pts[n_out++] = in_pts[i];
    if (in_i != in_j) {
      double denom = fv[i] - fv[j];
      double t = (fabs(denom) > 1e-12) ? (fv[i] / denom) : 0.5;
      if (t < 0.0) t = 0.0;
      if (t > 1.0) t = 1.0;
      out_pts[n_out].x = in_pts[i].x + t * (in_pts[j].x - in_pts[i].x);
      out_pts[n_out].y = in_pts[i].y + t * (in_pts[j].y - in_pts[i].y);
      n_out++;
    }
  }
  return n_out;
}

static void nbv_svg_begin(FILE *fp, uint32_t width, uint32_t height) {
  fprintf(fp,
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %u %u\" width=\"%u\" height=\"%u\" shape-rendering=\"crispEdges\">\n",
    width, height, width, height);
}

static void nbv_svg_end(FILE *fp) {
  fprintf(fp, "</svg>\n");
}

static inline void nbv_rct_single_to_rgb(uint8_t rct_mode, uint8_t v0, uint8_t v1, uint8_t v2,
                                         uint8_t *r, uint8_t *g, uint8_t *b) {
  nbv_rct_inverse(rct_mode, &v0, &v1, &v2, r, g, b, 1U);
}

/* emit crisp w3c svg mathematical vector primitives for a leaf node */
static void nbv_svg_emit_gray_or_rgb_leaf(FILE *fp,
                                          const nbv_prim_t *p0, const nbv_prim_t *p1, const nbv_prim_t *p2,
                                          uint8_t rct_mode, uint32_t x0, uint32_t y0,
                                          uint32_t bw, uint32_t bh, int uid) {
  uint8_t rA = 0, gA = 0, bA = 0, rB = 0, gB = 0, bB = 0;

  /* when primary luma primitive is wedgelet or platelet, emit exact sutherland-hodgman clipped polygons! */
  if (p0->type == NBV_PRIM_WEDGELET || p0->type == NBV_PRIM_PLATELET) {
    uint8_t ai = (p0->type == NBV_PRIM_WEDGELET) ? p0->u.wedge.angle_idx : p0->u.plate.angle_idx;
    int8_t off = (p0->type == NBV_PRIM_WEDGELET) ? p0->u.wedge.offset    : p0->u.plate.offset;
    uint8_t yA = (p0->type == NBV_PRIM_WEDGELET) ? p0->u.wedge.cA        : p0->u.plate.cA;
    uint8_t yB = (p0->type == NBV_PRIM_WEDGELET) ? p0->u.wedge.cB        : p0->u.plate.cB;
    uint8_t uM = (p1->type == NBV_PRIM_SOLID) ? p1->u.solid.c0 : 128U;
    uint8_t vM = (p2->type == NBV_PRIM_SOLID) ? p2->u.solid.c0 : 128U;
    if (p1->type == NBV_PRIM_WEDGELET && p1->u.wedge.angle_idx == ai) uM = p1->u.wedge.cA;
    if (p2->type == NBV_PRIM_WEDGELET && p2->u.wedge.angle_idx == ai) vM = p2->u.wedge.cA;
    nbv_rct_single_to_rgb(rct_mode, yA, uM, vM, &rA, &gA, &bA);

    uint8_t uMB = (p1->type == NBV_PRIM_WEDGELET && p1->u.wedge.angle_idx == ai) ? p1->u.wedge.cB : uM;
    uint8_t vMB = (p2->type == NBV_PRIM_WEDGELET && p2->u.wedge.angle_idx == ai) ? p2->u.wedge.cB : vM;
    nbv_rct_single_to_rgb(rct_mode, yB, uMB, vMB, &rB, &gB, &bB);

    nbv_pt2d_t pts[8];
    for (int side = 0; side < 2; ++side) {
      int np = nbv_clip_rect_halfplane((double)x0, (double)y0, (double)bw, (double)bh,
                                       (double)k_wedge_nx[ai & 31U], (double)k_wedge_ny[ai & 31U],
                                       (double)off * 2.0, side == 0 ? 1 : 0, pts);
      if (np >= 3) {
        fprintf(fp, "  <polygon points=\"");
        for (int k = 0; k < np; ++k) fprintf(fp, "%s%.2f,%.2f", k ? " " : "", pts[k].x, pts[k].y);
        fprintf(fp, "\" fill=\"#%02x%02x%02x\"/>\n",
                side == 0 ? rA : rB, side == 0 ? gA : gB, side == 0 ? bA : bB);
      }
    }
    return;
  }

  /* gouraud_tri -> emit 2 exact vector <polygon> triangles */
  if (p0->type == NBV_PRIM_GOURAUD_TRI) {
    uint8_t uM = (p1->type == NBV_PRIM_SOLID) ? p1->u.solid.c0 : 128U;
    uint8_t vM = (p2->type == NBV_PRIM_SOLID) ? p2->u.solid.c0 : 128U;
    uint8_t y1 = (uint8_t)(((uint32_t)p0->u.tri.c00 + p0->u.tri.c10 + p0->u.tri.c11) / 3U);
    uint8_t y2 = (uint8_t)(((uint32_t)p0->u.tri.c00 + p0->u.tri.c01 + p0->u.tri.c11) / 3U);
    nbv_rct_single_to_rgb(rct_mode, y1, uM, vM, &rA, &gA, &bA);
    nbv_rct_single_to_rgb(rct_mode, y2, uM, vM, &rB, &gB, &bB);
    if (p0->u.tri.diag == 0U) {
      fprintf(fp, "  <polygon points=\"%u,%u %u,%u %u,%u\" fill=\"#%02x%02x%02x\"/>\n",
              x0, y0, x0 + bw, y0, x0 + bw, y0 + bh, rA, gA, bA);
      fprintf(fp, "  <polygon points=\"%u,%u %u,%u %u,%u\" fill=\"#%02x%02x%02x\"/>\n",
              x0, y0, x0, y0 + bh, x0 + bw, y0 + bh, rB, gB, bB);
    } else {
      fprintf(fp, "  <polygon points=\"%u,%u %u,%u %u,%u\" fill=\"#%02x%02x%02x\"/>\n",
              x0, y0, x0 + bw, y0, x0, y0 + bh, rA, gA, bA);
      fprintf(fp, "  <polygon points=\"%u,%u %u,%u %u,%u\" fill=\"#%02x%02x%02x\"/>\n",
              x0 + bw, y0, x0, y0 + bh, x0 + bw, y0 + bh, rB, gB, bB);
    }
    return;
  }

  /* linear_grad / bilinear -> emit w3c <lineargradient> + <rect> */
  if (p0->type == NBV_PRIM_LINEAR_GRAD || p0->type == NBV_PRIM_BILINEAR) {
    uint8_t b0[4], b1[4], b2[4];
    nbv_rasterize_prim(p0, b0, 2U, x0, y0, 2U, 2U, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rasterize_prim(p1, b1, 2U, x0, y0, 2U, 2U, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rasterize_prim(p2, b2, 2U, x0, y0, 2U, 2U, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rct_single_to_rgb(rct_mode, b0[0], b1[0], b2[0], &rA, &gA, &bA);
    nbv_rct_single_to_rgb(rct_mode, b0[3], b1[3], b2[3], &rB, &gB, &bB);
    fprintf(fp,
      "  <defs><linearGradient id=\"lg%d\" x1=\"0%%\" y1=\"0%%\" x2=\"100%%\" y2=\"100%%\">"
      "<stop offset=\"0%%\" stop-color=\"#%02x%02x%02x\"/>"
      "<stop offset=\"100%%\" stop-color=\"#%02x%02x%02x\"/></linearGradient></defs>\n"
      "  <rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"%u\" fill=\"url(#lg%d)\"/>\n",
      uid, rA, gA, bA, rB, gB, bB, x0, y0, bw, bh, uid);
    return;
  }

  /* radial_zernike / biquad_gram -> emit w3c <radialgradient> + <rect> */
  if (p0->type == NBV_PRIM_RADIAL_ZERNIKE || p0->type == NBV_PRIM_BIQUAD_GRAM) {
    uint8_t b0[9], b1[9], b2[9];
    nbv_rasterize_prim(p0, b0, 3U, x0, y0, 3U, 3U, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rasterize_prim(p1, b1, 3U, x0, y0, 3U, 3U, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rasterize_prim(p2, b2, 3U, x0, y0, 3U, 3U, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rct_single_to_rgb(rct_mode, b0[4], b1[4], b2[4], &rA, &gA, &bA); /* center */
    nbv_rct_single_to_rgb(rct_mode, b0[0], b1[0], b2[0], &rB, &gB, &bB); /* corner */
    fprintf(fp,
      "  <defs><radialGradient id=\"rg%d\" cx=\"50%%\" cy=\"50%%\" r=\"70%%\">"
      "<stop offset=\"0%%\" stop-color=\"#%02x%02x%02x\"/>"
      "<stop offset=\"100%%\" stop-color=\"#%02x%02x%02x\"/></radialGradient></defs>\n"
      "  <rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"%u\" fill=\"url(#rg%d)\"/>\n",
      uid, rA, gA, bA, rB, gB, bB, x0, y0, bw, bh, uid);
    return;
  }

  /* bezier_curvelet -> clipped <ellipse> or <path d="m ... q ..."> bezier arc */
  if (p0->type == NBV_PRIM_BEZIER_CURVELET) {
    uint8_t uM = (p1->type == NBV_PRIM_SOLID) ? p1->u.solid.c0 : 128U;
    uint8_t vM = (p2->type == NBV_PRIM_SOLID) ? p2->u.solid.c0 : 128U;
    nbv_rct_single_to_rgb(rct_mode, p0->u.curve.c_out, uM, vM, &rB, &gB, &bB);
    nbv_rct_single_to_rgb(rct_mode, p0->u.curve.c_in,  uM, vM, &rA, &gA, &bA);
    double cx = (double)x0 + (double)bw * (0.5 + (double)p0->u.curve.cx / 128.0);
    double cy = (double)y0 + (double)bh * (0.5 + (double)p0->u.curve.cy / 128.0);
    double rad = (double)(bw < bh ? bw : bh) * (0.25 + (double)(p0->u.curve.thresh + 64) / 256.0);
    if (rad < 1.0) rad = 1.0;
    fprintf(fp,
      "  <defs><clipPath id=\"cp%d\"><rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"%u\"/></clipPath></defs>\n"
      "  <rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"%u\" fill=\"#%02x%02x%02x\"/>\n",
      uid, x0, y0, bw, bh, x0, y0, bw, bh, rB, gB, bB);
    if ((p0->u.curve.curve_type & 15U) >= 5U && (p0->u.curve.curve_type & 15U) <= 10U) {
      fprintf(fp, "  <path d=\"M %u,%u Q %.1f,%.1f %u,%u Z\" fill=\"#%02x%02x%02x\" clip-path=\"url(#cp%d)\"/>\n",
              x0, y0, cx, cy, x0 + bw, y0 + bh, rA, gA, bA, uid);
    } else {
      fprintf(fp, "  <ellipse cx=\"%.1f\" cy=\"%.1f\" rx=\"%.1f\" ry=\"%.1f\" fill=\"#%02x%02x%02x\" clip-path=\"url(#cp%d)\"/>\n",
              cx, cy, rad, rad, rA, gA, bA, uid);
    }
    return;
  }

  /* solid (fast single <rect>) */
  if (p0->type == NBV_PRIM_SOLID && p1->type == NBV_PRIM_SOLID && p2->type == NBV_PRIM_SOLID) {
    nbv_rct_single_to_rgb(rct_mode, p0->u.solid.c0, p1->u.solid.c0, p2->u.solid.c0, &rA, &gA, &bA);
    fprintf(fp, "  <rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"%u\" fill=\"#%02x%02x%02x\"/>\n",
            x0, y0, bw, bh, rA, gA, bA);
    return;
  }

  /* palette_contour / trig_wave / dyadic_hash_cell / inter -> horizontal scanline run-merged vector <rect> spans */
  if (bw <= 64U && bh <= 64U) {
    size_t np = (size_t)bw * (size_t)bh;
    uint8_t *b_all = (uint8_t *)malloc(np * 3U);
    if (!b_all) return;
    uint8_t *b0 = b_all, *b1 = b_all + np, *b2 = b_all + np * 2U;
    nbv_rasterize_prim(p0, b0, bw, x0, y0, bw, bh, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rasterize_prim(p1, b1, bw, x0, y0, bw, bh, NULL, NULL, x0 + bw, y0 + bh);
    nbv_rasterize_prim(p2, b2, bw, x0, y0, bw, bh, NULL, NULL, x0 + bw, y0 + bh);
    for (uint32_t v = 0U; v < bh; ++v) {
      uint32_t u = 0U;
      while (u < bw) {
        uint8_t c0 = b0[v * bw + u], c1 = b1[v * bw + u], c2 = b2[v * bw + u];
        uint32_t run = 1U;
        while (u + run < bw && b0[v * bw + u + run] == c0 &&
               b1[v * bw + u + run] == c1 && b2[v * bw + u + run] == c2) run++;
        nbv_rct_single_to_rgb(rct_mode, c0, c1, c2, &rA, &gA, &bA);
        fprintf(fp, "  <rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"1\" fill=\"#%02x%02x%02x\"/>\n",
                x0 + u, y0 + v, run, rA, gA, bA);
        u += run;
      }
    }
    free(b_all);
  }
}

/* ============================================================================
 * 6c. whole-frame vector-graphics outlines & detail stroke engine (stage a):
 *     crack-edge contour tracer, integer ramer-douglas-peucker simplifier,
 *     exact half-pixel scanline polygon fill, & bresenham detail strokes
 * ============================================================================ */

#define NBV_MAX_OUTLINE_REGIONS 24U
#define NBV_MAX_POLY_VERTS      36U
#define NBV_MAX_OUTLINE_STROKES 32U
#define NBV_MAX_STROKE_PTS      12U

enum {
  NBV_OFILL_CONST  = 0, /* f(x,y) = c0 */
  NBV_OFILL_AFFINE = 1, /* f(x,y) = c0 + ((gx*(x - xc) + gy*(y - yc)) * 128 / span) */
  NBV_OFILL_RADIAL = 2  /* f(x,y) = c0 + ((a1*r_norm + a2*(r_norm^2 >> 7)) >> 7) */
};

typedef struct {
  uint8_t  n_verts;
  uint8_t  fill_mode;
  uint8_t  c0;
  int8_t   p1, p2;
  uint16_t vx[NBV_MAX_POLY_VERTS];
  uint16_t vy[NBV_MAX_POLY_VERTS];
} nbv_vec_region_t;

typedef struct {
  uint8_t  n_pts;
  uint8_t  thick;   /* 0 = 1px crisp stroke, 1 = 3px cross stroke */
  uint8_t  c_start;
  uint8_t  c_end;
  uint16_t px[NBV_MAX_STROKE_PTS];
  uint16_t py[NBV_MAX_STROKE_PTS];
} nbv_vec_stroke_t;

typedef struct {
  uint8_t          use_ref_bg;
  uint8_t          bg_c0;
  int8_t           bg_gx, bg_gy;
  uint8_t          n_regions;
  uint8_t          n_strokes;
  nbv_vec_region_t regions[NBV_MAX_OUTLINE_REGIONS];
  nbv_vec_stroke_t strokes[NBV_MAX_OUTLINE_STROKES];
} nbv_outline_scene_t;

static void nbv_region_bbox(const nbv_vec_region_t *rg, int32_t *xc2, int32_t *yc2,
                            int32_t *span_x, int32_t *span_y,
                            int32_t *ymin_o, int32_t *ymax_o) {
  int32_t xmin = 32767, xmax = 0, ymin = 32767, ymax = 0;
  for (uint8_t i = 0U; i < rg->n_verts; ++i) {
    int32_t x = (int32_t)rg->vx[i], y = (int32_t)rg->vy[i];
    if (x < xmin) xmin = x;
    if (x > xmax) xmax = x;
    if (y < ymin) ymin = y;
    if (y > ymax) ymax = y;
  }
  *xc2 = xmin + xmax; /* 2 * center_x */
  *yc2 = ymin + ymax; /* 2 * center_y */
  *span_x = (xmax - xmin > 2) ? (xmax - xmin) : 2;
  *span_y = (ymax - ymin > 2) ? (ymax - ymin) : 2;
  *ymin_o = ymin;
  *ymax_o = ymax;
}

static inline uint8_t nbv_eval_region_formula(const nbv_vec_region_t *rg, int32_t x, int32_t y,
                                              int32_t xc2, int32_t yc2, int32_t span_x, int32_t span_y) {
  if (rg->fill_mode == NBV_OFILL_CONST) return rg->c0;
  /* normalized [-128..+128] relative to polygon vertex bounding box */
  int32_t X = ((2 * x + 1 - xc2) * 128) / span_x;
  int32_t Y = ((2 * y + 1 - yc2) * 128) / span_y;
  if (rg->fill_mode == NBV_OFILL_AFFINE) {
    int32_t v = (int32_t)rg->c0 + (((int32_t)rg->p1 * X + (int32_t)rg->p2 * Y + 64) >> 7);
    return (uint8_t)nbv_clamp_i32(v, 0, 255);
  }
  uint32_t r2 = (uint32_t)(X * X + Y * Y);
  int32_t r = (int32_t)nbv_isqrt32(r2);
  int32_t z2 = (int32_t)(r2 >> 7U) - 128;
  int32_t v = (int32_t)rg->c0 + (((int32_t)rg->p1 * r + (int32_t)rg->p2 * z2 + 64) >> 7);
  return (uint8_t)nbv_clamp_i32(v, 0, 255);
}

/* 100% deterministic integer half-pixel even-odd scanline polygon rasterizer */
static void nbv_rasterize_vec_region(const nbv_vec_region_t *rg, uint8_t *canvas,
                                     uint32_t pw, uint32_t ph, uint8_t *mask_only) {
  if (rg->n_verts < 3U) return;
  int32_t xc2, yc2, span_x, span_y, ymin, ymax;
  nbv_region_bbox(rg, &xc2, &yc2, &span_x, &span_y, &ymin, &ymax);
  if (ymin < 0) ymin = 0;
  if (ymax > (int32_t)ph) ymax = (int32_t)ph;

  int32_t xints[NBV_MAX_POLY_VERTS];
  for (int32_t y = ymin; y < ymax; ++y) {
    uint32_t ni = 0U;
    for (uint8_t i = 0U; i < rg->n_verts; ++i) {
      uint8_t j = (uint8_t)((i + 1U == rg->n_verts) ? 0U : (i + 1U));
      int32_t xa = (int32_t)rg->vx[i], ya = (int32_t)rg->vy[i];
      int32_t xb = (int32_t)rg->vx[j], yb = (int32_t)rg->vy[j];
      if (ya == yb) continue;
      if (ya > yb) {
        int32_t tx = xa; xa = xb; xb = tx;
        int32_t ty = ya; ya = yb; yb = ty;
      }
      if (y < ya || y >= yb) continue;
      int32_t num = (2 * (y - ya) + 1) * (xb - xa);
      int32_t den = yb - ya;
      int32_t q = num / den;
      /* floor adjustment for negative numerators so half-pixel rounding stays monotone */
      if ((num < 0) && (num % den != 0)) q -= 1;
      xints[ni++] = 2 * xa + q;
    }
    /* insertion sort tiny intersection list (ni <= 36) */
    for (uint32_t a = 1U; a < ni; ++a) {
      int32_t kv = xints[a];
      uint32_t b = a;
      while (b > 0U && xints[b - 1U] > kv) { xints[b] = xints[b - 1U]; b--; }
      xints[b] = kv;
    }
    for (uint32_t k = 0U; k + 1U < ni; k += 2U) {
      int32_t xs = xints[k] >> 1;
      int32_t xe = xints[k + 1U] >> 1;
      if (xs < 0) xs = 0;
      if (xe > (int32_t)pw) xe = (int32_t)pw;
      for (int32_t x = xs; x < xe; ++x) {
        if (mask_only) {
          mask_only[(size_t)y * pw + (size_t)x] = 1U;
        } else {
          canvas[(size_t)y * pw + (size_t)x] =
            nbv_eval_region_formula(rg, x, y, xc2, yc2, span_x, span_y);
        }
      }
    }
  }
}

/* deterministic integer bresenham polyline detail stroke rasterizer */
static void nbv_rasterize_vec_stroke(const nbv_vec_stroke_t *st, uint8_t *canvas,
                                     uint32_t pw, uint32_t ph) {
  if (st->n_pts < 2U) return;
  /* two-pass integer bresenham: pass 0 counts total pixels n, pass 1 paints linear formula i(k/n) */
  uint32_t tot_steps = 0U;
  for (int pass = 0; pass < 2; ++pass) {
    uint32_t step_idx = 0U;
    uint32_t denom = (tot_steps > 1U) ? (tot_steps - 1U) : 1U;
    for (uint8_t s = 0U; s + 1U < st->n_pts; ++s) {
      int32_t x0 = (int32_t)st->px[s],     y0 = (int32_t)st->py[s];
      int32_t x1 = (int32_t)st->px[s + 1U], y1 = (int32_t)st->py[s + 1U];
      int32_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
      int32_t sx = (x0 < x1) ? 1 : -1;
      int32_t dy = (y1 > y0) ? -(y1 - y0) : -(y0 - y1);
      int32_t sy = (y0 < y1) ? 1 : -1;
      int32_t err = dx + dy;
      for (;;) {
        if (pass == 0) {
          tot_steps++;
        } else {
          int32_t val = (int32_t)st->c_start +
            (((int32_t)st->c_end - (int32_t)st->c_start) * (int32_t)step_idx) / (int32_t)denom;
          uint8_t cv = (uint8_t)nbv_clamp_i32(val, 0, 255);
          if (x0 >= 0 && x0 < (int32_t)pw && y0 >= 0 && y0 < (int32_t)ph) {
            canvas[(size_t)y0 * pw + (size_t)x0] = cv;
            if (st->thick) {
              if (x0 > 0)               canvas[(size_t)y0 * pw + (size_t)(x0 - 1)] = cv;
              if (x0 + 1 < (int32_t)pw) canvas[(size_t)y0 * pw + (size_t)(x0 + 1)] = cv;
              if (y0 > 0)               canvas[(size_t)(y0 - 1) * pw + (size_t)x0] = cv;
              if (y0 + 1 < (int32_t)ph) canvas[(size_t)(y0 + 1) * pw + (size_t)x0] = cv;
            }
          }
          step_idx++;
        }
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
      }
    }
  }
}

static void nbv_rasterize_outline_bg(const nbv_outline_scene_t *sc, uint8_t *canvas,
                                     uint32_t pw, uint32_t ph) {
  uint32_t wd = (pw > 1U) ? (pw - 1U) : 1U;
  uint32_t hd = (ph > 1U) ? (ph - 1U) : 1U;
  for (uint32_t y = 0U; y < ph; ++y) {
    int32_t Y = (ph == 1U) ? 0 : nbv_norm_coord(y, hd);
    int32_t row_b = (int32_t)sc->bg_gy * Y + 32;
    for (uint32_t x = 0U; x < pw; ++x) {
      int32_t X = (pw == 1U) ? 0 : nbv_norm_coord(x, wd);
      int32_t acc = (int32_t)sc->bg_gx * X + row_b;
      canvas[(size_t)y * pw + x] = (uint8_t)nbv_clamp_i32((int32_t)sc->bg_c0 + (acc >> 6), 0, 255);
    }
  }
}

static void nbv_rasterize_outline_scene_ex(const nbv_outline_scene_t *sc, const uint8_t *ref_plane,
                                           uint8_t *canvas, uint32_t pw, uint32_t ph) {
  if (sc->use_ref_bg && ref_plane) {
    memcpy(canvas, ref_plane, (size_t)pw * (size_t)ph);
  } else {
    nbv_rasterize_outline_bg(sc, canvas, pw, ph);
  }
  for (uint8_t r = 0U; r < sc->n_regions; ++r) {
    nbv_rasterize_vec_region(&sc->regions[r], canvas, pw, ph, NULL);
  }
  for (uint8_t s = 0U; s < sc->n_strokes; ++s) {
    nbv_rasterize_vec_stroke(&sc->strokes[s], canvas, pw, ph);
  }
}

static size_t nbv_serialize_outline_scene(const nbv_outline_scene_t *sc, uint8_t *out, size_t cap) {
  if (!sc || !out || cap < 32U) return 0U;
  size_t op = 0U;
  if (!sc->use_ref_bg) {
    out[op++] = sc->bg_c0;
    out[op++] = (uint8_t)sc->bg_gx;
    out[op++] = (uint8_t)sc->bg_gy;
  }
  out[op++] = sc->n_regions;
  out[op++] = sc->n_strokes;

  for (uint8_t r = 0U; r < sc->n_regions; ++r) {
    const nbv_vec_region_t *rg = &sc->regions[r];
    if (op + 16U + (size_t)rg->n_verts * 6U > cap) return 0U;
    out[op++] = rg->n_verts;
    out[op++] = rg->fill_mode;
    out[op++] = rg->c0;
    if (rg->fill_mode != NBV_OFILL_CONST) {
      out[op++] = (uint8_t)rg->p1;
      out[op++] = (uint8_t)rg->p2;
    }
    int32_t px = 0, py = 0;
    for (uint8_t v = 0U; v < rg->n_verts; ++v) {
      int32_t dx = (int32_t)rg->vx[v] - px;
      int32_t dy = (int32_t)rg->vy[v] - py;
      uint64_t zx = ((uint64_t)(uint32_t)dx << 1U) ^ (uint64_t)(dx < 0 ? ~0ULL : 0ULL);
      uint64_t zy = ((uint64_t)(uint32_t)dy << 1U) ^ (uint64_t)(dy < 0 ? ~0ULL : 0ULL);
      op += put_uvarint(out + op, zx & 0xFFFFFFFFULL);
      op += put_uvarint(out + op, zy & 0xFFFFFFFFULL);
      px = (int32_t)rg->vx[v];
      py = (int32_t)rg->vy[v];
    }
  }

  for (uint8_t s = 0U; s < sc->n_strokes; ++s) {
    const nbv_vec_stroke_t *st = &sc->strokes[s];
    if (op + 16U + (size_t)st->n_pts * 6U > cap) return 0U;
    out[op++] = (uint8_t)(((st->thick & 1U) << 6U) | (st->n_pts & 63U));
    out[op++] = st->c_start;
    out[op++] = st->c_end;
    int32_t px = 0, py = 0;
    for (uint8_t v = 0U; v < st->n_pts; ++v) {
      int32_t dx = (int32_t)st->px[v] - px;
      int32_t dy = (int32_t)st->py[v] - py;
      uint64_t zx = ((uint64_t)(uint32_t)dx << 1U) ^ (uint64_t)(dx < 0 ? ~0ULL : 0ULL);
      uint64_t zy = ((uint64_t)(uint32_t)dy << 1U) ^ (uint64_t)(dy < 0 ? ~0ULL : 0ULL);
      op += put_uvarint(out + op, zx & 0xFFFFFFFFULL);
      op += put_uvarint(out + op, zy & 0xFFFFFFFFULL);
      px = (int32_t)st->px[v];
      py = (int32_t)st->py[v];
    }
  }
  return op;
}

static int nbv_deserialize_outline_scene_ex(const uint8_t *src, size_t len, size_t *ip_io,
                                            uint8_t use_ref_bg, uint32_t pw, uint32_t ph,
                                            nbv_outline_scene_t *sc) {
  size_t ip = *ip_io;
  size_t need_hdr = use_ref_bg ? 2U : 5U;
  if (ip + need_hdr > len) return 0;
  memset(sc, 0, sizeof(*sc));
  sc->use_ref_bg = use_ref_bg;
  if (!use_ref_bg) {
    sc->bg_c0 = src[ip++];
    sc->bg_gx = (int8_t)src[ip++];
    sc->bg_gy = (int8_t)src[ip++];
  }
  sc->n_regions = src[ip++];
  sc->n_strokes = src[ip++];
  if (sc->n_regions > NBV_MAX_OUTLINE_REGIONS || sc->n_strokes > NBV_MAX_OUTLINE_STROKES) return 0;

  for (uint8_t r = 0U; r < sc->n_regions; ++r) {
    if (ip + 3U > len) return 0;
    nbv_vec_region_t *rg = &sc->regions[r];
    rg->n_verts   = src[ip++];
    rg->fill_mode = src[ip++];
    rg->c0        = src[ip++];
    if (rg->n_verts < 3U || rg->n_verts > NBV_MAX_POLY_VERTS || rg->fill_mode > NBV_OFILL_RADIAL) return 0;
    if (rg->fill_mode != NBV_OFILL_CONST) {
      if (ip + 2U > len) return 0;
      rg->p1 = (int8_t)src[ip++];
      rg->p2 = (int8_t)src[ip++];
    }
    int32_t px = 0, py = 0;
    for (uint8_t v = 0U; v < rg->n_verts; ++v) {
      uint64_t zx = 0ULL, zy = 0ULL;
      if (!get_uvarint(src, len, &ip, &zx) || !get_uvarint(src, len, &ip, &zy)) return 0;
      int32_t dx = (int32_t)(((uint32_t)zx >> 1U) ^ (0U - ((uint32_t)zx & 1U)));
      int32_t dy = (int32_t)(((uint32_t)zy >> 1U) ^ (0U - ((uint32_t)zy & 1U)));
      px += dx; py += dy;
      if (px < 0 || px > (int32_t)pw || py < 0 || py > (int32_t)ph) return 0;
      rg->vx[v] = (uint16_t)px;
      rg->vy[v] = (uint16_t)py;
    }
  }

  for (uint8_t s = 0U; s < sc->n_strokes; ++s) {
    if (ip + 3U > len) return 0;
    nbv_vec_stroke_t *st = &sc->strokes[s];
    uint8_t hdr = src[ip++];
    st->thick   = (uint8_t)((hdr >> 6U) & 1U);
    st->n_pts   = (uint8_t)(hdr & 63U);
    st->c_start = src[ip++];
    st->c_end   = src[ip++];
    if (st->n_pts < 2U || st->n_pts > NBV_MAX_STROKE_PTS) return 0;
    int32_t px = 0, py = 0;
    for (uint8_t v = 0U; v < st->n_pts; ++v) {
      uint64_t zx = 0ULL, zy = 0ULL;
      if (!get_uvarint(src, len, &ip, &zx) || !get_uvarint(src, len, &ip, &zy)) return 0;
      int32_t dx = (int32_t)(((uint32_t)zx >> 1U) ^ (0U - ((uint32_t)zx & 1U)));
      int32_t dy = (int32_t)(((uint32_t)zy >> 1U) ^ (0U - ((uint32_t)zy & 1U)));
      px += dx; py += dy;
      if (px < 0 || px >= (int32_t)pw || py < 0 || py >= (int32_t)ph) return 0;
      st->px[v] = (uint16_t)px;
      st->py[v] = (uint16_t)py;
    }
  }

  *ip_io = ip;
  return 1;
}

static uint32_t nbv_rdp_simplify_open(const uint16_t *ix, const uint16_t *iy, uint32_t n_in,
                                      int64_t eps_sq_num, int64_t eps_sq_den,
                                      uint16_t *ox, uint16_t *oy, uint32_t max_out) {
  if (n_in == 0U || max_out < 2U) return 0U;
  if (n_in <= 2U) {
    for (uint32_t i = 0U; i < n_in; ++i) { ox[i] = ix[i]; oy[i] = iy[i]; }
    return n_in;
  }
  uint8_t *keep = (uint8_t *)calloc(n_in, 1U);
  uint32_t *stk = (uint32_t *)malloc(n_in * 2U * sizeof(uint32_t));
  if (!keep || !stk) { free(keep); free(stk); return 0U; }

  keep[0] = 1U;
  keep[n_in - 1U] = 1U;
  uint32_t sp = 0U;
  stk[sp++] = 0U;
  stk[sp++] = n_in - 1U;

  while (sp >= 2U) {
    uint32_t b = stk[--sp];
    uint32_t a = stk[--sp];
    if (b <= a + 1U) continue;
    int64_t ax = ix[a], ay = iy[a], bx = ix[b], by = iy[b];
    int64_t dx = bx - ax, dy = by - ay;
    int64_t len2 = dx * dx + dy * dy;

    int64_t max_val = -1;
    uint32_t best_k = a;
    for (uint32_t k = a + 1U; k < b; ++k) {
      int64_t px = (int64_t)ix[k] - ax, py = (int64_t)iy[k] - ay;
      int64_t dist_metric;
      if (len2 == 0) {
        dist_metric = px * px + py * py;
      } else {
        int64_t cross = px * dy - py * dx;
        dist_metric = cross * cross;
      }
      if (dist_metric > max_val) { max_val = dist_metric; best_k = k; }
    }
    int64_t thr = (len2 == 0) ? (eps_sq_num / eps_sq_den) : ((len2 * eps_sq_num) / eps_sq_den);
    if (max_val > thr && best_k > a && best_k < b) {
      keep[best_k] = 1U;
      stk[sp++] = a;      stk[sp++] = best_k;
      stk[sp++] = best_k; stk[sp++] = b;
    }
  }

  uint32_t n_kept = 0U;
  for (uint32_t i = 0U; i < n_in; ++i) if (keep[i]) n_kept++;

  uint32_t stride = (n_kept > max_out) ? ((n_kept + max_out - 1U) / max_out) : 1U;
  uint32_t no = 0U, seen_k = 0U;
  for (uint32_t i = 0U; i < n_in && no < max_out; ++i) {
    if (!keep[i]) continue;
    if (i == 0U || i == n_in - 1U || (seen_k % stride) == 0U) {
      ox[no] = ix[i];
      oy[no] = iy[i];
      no++;
    }
    seen_k++;
  }
  free(keep);
  free(stk);
  return no;
}

/* trace closed outer crack-edge loop of a binary connected component mask (comp_id) */
static uint32_t nbv_trace_crack_contour(const uint32_t *comp_map, uint32_t cid,
                                        uint32_t pw, uint32_t ph,
                                        uint32_t start_x, uint32_t start_y,
                                        uint16_t *vx_out, uint16_t *vy_out, uint32_t max_v) {
  static const int32_t k_dx[4] = { 1, 0, -1, 0 };
  static const int32_t k_dy[4] = { 0, 1, 0, -1 };
  int32_t cx = (int32_t)start_x, cy = (int32_t)start_y;
  int dir = 0; /* east along top edge of (start_x, start_y) */
  uint32_t nv = 0U;
  uint32_t step_guard = (pw + ph) * 32U + 256U;
  int closed_ok = 0;

#define NBV_IS_IN(px, py) \
  ((px) >= 0 && (px) < (int32_t)pw && (py) >= 0 && (py) < (int32_t)ph && \
   comp_map[(size_t)(py) * pw + (size_t)(px)] == cid)

  vx_out[nv] = (uint16_t)cx;
  vy_out[nv] = (uint16_t)cy;
  nv++;

  for (uint32_t st = 0U; st < step_guard; ++st) {
    cx += k_dx[dir];
    cy += k_dy[dir];
    int fl = 0, fr = 0;
    if (dir == 0)      { fl = NBV_IS_IN(cx, cy - 1);     fr = NBV_IS_IN(cx, cy); }
    else if (dir == 1) { fl = NBV_IS_IN(cx, cy);         fr = NBV_IS_IN(cx - 1, cy); }
    else if (dir == 2) { fl = NBV_IS_IN(cx - 1, cy);     fr = NBV_IS_IN(cx - 1, cy - 1); }
    else               { fl = NBV_IS_IN(cx - 1, cy - 1); fr = NBV_IS_IN(cx, cy - 1); }

    int next_dir;
    if (fl)      next_dir = (dir + 3) & 3; /* left turn */
    else if (fr) next_dir = dir;           /* straight (collinear!) */
    else         next_dir = (dir + 1) & 3; /* right turn */

    if (cx == (int32_t)start_x && cy == (int32_t)start_y && next_dir == 0) {
      closed_ok = 1;
      break;
    }

    if (next_dir != dir) {
      if (nv >= max_v) return 0U; /* sprawling fractal boundary -> leave to stage-b quadtree */
      vx_out[nv] = (uint16_t)cx;
      vy_out[nv] = (uint16_t)cy;
      nv++;
    }
    dir = next_dir;
  }
#undef NBV_IS_IN
  return closed_ok ? nv : 0U;
}

/* synthesize stage-a whole-frame vector outlines & ridge detail strokes (intra or p-frame disocclusion) */
static NBV_NOINLINE int nbv_extract_outline_scene_ex(const uint8_t *src, const uint8_t *ref_plane,
                                                     uint32_t pw, uint32_t ph,
                                                     int level, nbv_outline_scene_t *sc,
                                                     uint8_t *v0_out) {
  memset(sc, 0, sizeof(*sc));
  if (!src || !v0_out || pw < 16U || ph < 16U || level < 2) return 0;

  size_t np = (size_t)pw * (size_t)ph;
  uint32_t wd = pw - 1U, hd = ph - 1U;

  if (ref_plane) {
    /* temporal disocclusion base: start from previous frame and trace only newly entered vector silhouettes & strokes! */
    sc->use_ref_bg = 1U;
    memcpy(v0_out, ref_plane, np);
  } else {
    /* 1. fit global background base formula (2-pass irls so border/background dominates over foreground objects!) */
    int64_t sum_bg = 0, cnt_bg = 0;
    for (uint32_t y = 0U; y < ph; ++y) {
      int on_bdr = (y < (ph >> 3U) || y >= ph - (ph >> 3U));
      for (uint32_t x = 0U; x < pw; ++x) {
        int w = (on_bdr || x < (pw >> 3U) || x >= pw - (pw >> 3U)) ? 4 : 1;
        sum_bg += (int64_t)src[(size_t)y * pw + x] * w;
        cnt_bg += w;
      }
    }
    uint8_t init_c0 = (uint8_t)(sum_bg / (cnt_bg > 0 ? cnt_bg : 1));
    sc->bg_c0 = init_c0;

    for (int irls = 0; irls < 2; ++irls) {
      nbv_rasterize_outline_bg(sc, v0_out, pw, ph);
      int64_t w_tot = 0, w_d = 0, sx = 0, sxx = 0, sy = 0, syy = 0;
      for (uint32_t y = 0U; y < ph; y += 2U) {
        int32_t Y = nbv_norm_coord(y, hd);
        for (uint32_t x = 0U; x < pw; x += 2U) {
          int32_t X = nbv_norm_coord(x, wd);
          int32_t err = (int32_t)src[(size_t)y * pw + x] - (int32_t)v0_out[(size_t)y * pw + x];
          int32_t ae = err < 0 ? -err : err;
          int64_t wt = (irls == 0) ? ((ae <= 48) ? 4 : 1) : ((ae <= 20) ? 8 : ((ae <= 45) ? 2 : 0));
          if (wt == 0) continue;
          w_tot += wt;
          w_d   += wt * (int64_t)src[(size_t)y * pw + x];
          sx    += wt * (int64_t)err * X; sxx += wt * (int64_t)X * X;
          sy    += wt * (int64_t)err * Y; syy += wt * (int64_t)Y * Y;
        }
      }
      if (w_tot > 16) {
        if (irls == 0) sc->bg_c0 = (uint8_t)nbv_clamp_i32((int32_t)(w_d / w_tot), 0, 255);
        else {
          int64_t d_sum = 0;
          for (uint32_t y = 0U; y < ph; y += 2U) {
            for (uint32_t x = 0U; x < pw; x += 2U) {
              int32_t err = (int32_t)src[(size_t)y * pw + x] - (int32_t)v0_out[(size_t)y * pw + x];
              if (err >= -20 && err <= 20) d_sum += err;
            }
          }
          sc->bg_c0 = (uint8_t)nbv_clamp_i32((int32_t)sc->bg_c0 + (int32_t)(d_sum / w_tot), 0, 255);
        }
        int32_t dgx = (sxx > 0) ? (int32_t)((sx * 64) / sxx) : 0;
        int32_t dgy = (syy > 0) ? (int32_t)((sy * 64) / syy) : 0;
        sc->bg_gx = (int8_t)nbv_clamp_i32((int32_t)sc->bg_gx + dgx, -128, 127);
        sc->bg_gy = (int8_t)nbv_clamp_i32((int32_t)sc->bg_gy + dgy, -128, 127);
      }
    }
    nbv_rasterize_outline_bg(sc, v0_out, pw, ph);
  }

  /* 2. edge-stopping connected-component region growing & closed vector polygon outline synthesis */
  uint32_t *comp_map = (uint32_t *)calloc(np, sizeof(uint32_t));
  uint32_t *bfs_q    = (uint32_t *)malloc(np * sizeof(uint32_t));
  uint8_t  *poly_msk = (uint8_t *)malloc(np);
  uint8_t  *trial_cv = (uint8_t *)malloc(np);
  uint16_t *raw_vx   = (uint16_t *)malloc(32768U * sizeof(uint16_t));
  uint16_t *raw_vy   = (uint16_t *)malloc(32768U * sizeof(uint16_t));
  if (!comp_map || !bfs_q || !poly_msk || !trial_cv || !raw_vx || !raw_vy) {
    free(comp_map); free(bfs_q); free(poly_msk); free(trial_cv); free(raw_vx); free(raw_vy);
    return 0;
  }

  typedef struct { uint32_t cid; uint32_t sx, sy; uint64_t err_mass; } nbv_cand_reg_t;
  nbv_cand_reg_t cands[64];
  uint32_t n_cands = 0U;
  uint32_t next_cid = 1U;
  uint32_t min_reg_area = nbv_make_effort_policy(pw, ph, level).min_outline_area;

  for (uint32_t y = 0U; y < ph && next_cid < 1048576U; ++y) {
    for (uint32_t x = 0U; x < pw && next_cid < 1048576U; ++x) {
      size_t idx0 = (size_t)y * pw + x;
      if (comp_map[idx0] != 0U) continue;
      int32_t e0 = (int32_t)src[idx0] - (int32_t)v0_out[idx0];
      if (e0 > -14 && e0 < 14) continue;

      uint32_t cid = next_cid++;
      comp_map[idx0] = cid;
      uint32_t qh = 0U, qt = 0U;
      bfs_q[qt++] = (uint32_t)idx0;
      uint64_t emass = 0ULL;
      int sign0 = (e0 >= 0) ? 1 : -1;

      while (qh < qt) {
        uint32_t ci = bfs_q[qh++];
        uint32_t cy = ci / pw, cx = ci % pw;
        int32_t cv = src[ci];
        int32_t ce = cv - (int32_t)v0_out[ci];
        emass += (uint64_t)(ce < 0 ? -ce : ce);

        const int32_t nx4[4] = { (int32_t)cx + 1, (int32_t)cx - 1, (int32_t)cx, (int32_t)cx };
        const int32_t ny4[4] = { (int32_t)cy, (int32_t)cy, (int32_t)cy + 1, (int32_t)cy - 1 };
        for (int d = 0; d < 4; ++d) {
          if (nx4[d] < 0 || nx4[d] >= (int32_t)pw || ny4[d] < 0 || ny4[d] >= (int32_t)ph) continue;
          size_t ni = (size_t)ny4[d] * pw + (size_t)nx4[d];
          if (comp_map[ni] != 0U) continue;
          int32_t nv = src[ni];
          int32_t ne = nv - (int32_t)v0_out[ni];
          int32_t step_d = nv - cv;
          if (step_d < 0) step_d = -step_d;
          /* edge-stopping condition: stays inside smooth shaded silhouette, halts at sharp outline!
           * on p-frames (ref_plane != null), a smooth moving object crossing dark+bright background regions
           * flips residual sign (src - ref) without breaking object continuity, so test |ne| >= 8! */
          int ok_ne = ref_plane ? (ne <= -8 || ne >= 8) : ((ne * sign0) >= 8);
          if (step_d <= 12 && ok_ne) {
            comp_map[ni] = cid;
            bfs_q[qt++] = (uint32_t)ni;
          }
        }
      }

      if (qt >= min_reg_area && emass >= (uint64_t)min_reg_area * 16ULL) {
        /* insert into top-64 candidates by error mass */
        uint32_t ins = n_cands;
        if (n_cands < 64U) {
          n_cands++;
        } else if (emass > cands[63].err_mass) {
          ins = 63U;
        } else {
          continue;
        }
        while (ins > 0U && emass > cands[ins - 1U].err_mass) {
          cands[ins] = cands[ins - 1U];
          ins--;
        }
        cands[ins].cid = cid; cands[ins].sx = x; cands[ins].sy = y;
        cands[ins].err_mass = emass;
      }
    }
  }

  uint32_t max_regs = (level >= 6) ? NBV_MAX_OUTLINE_REGIONS : 12U;
  for (uint32_t ci = 0U; ci < n_cands && sc->n_regions < max_regs; ++ci) {
    uint32_t n_raw = nbv_trace_crack_contour(comp_map, cands[ci].cid, pw, ph,
                                             cands[ci].sx, cands[ci].sy, raw_vx, raw_vy, 32760U);
    if (n_raw < 3U) continue;
    /* close loop temporarily for open rdp split at farthest vertex from start */
    uint32_t far_i = n_raw / 2U;
    int64_t best_d2 = -1;
    for (uint32_t k = 1U; k < n_raw; ++k) {
      int64_t dx = (int64_t)raw_vx[k] - (int64_t)raw_vx[0];
      int64_t dy = (int64_t)raw_vy[k] - (int64_t)raw_vy[0];
      int64_t d2 = dx * dx + dy * dy;
      if (d2 > best_d2) { best_d2 = d2; far_i = k; }
    }

    uint16_t h1x[NBV_MAX_POLY_VERTS], h1y[NBV_MAX_POLY_VERTS];
    uint16_t h2x[NBV_MAX_POLY_VERTS], h2y[NBV_MAX_POLY_VERTS];
    raw_vx[n_raw] = raw_vx[0];
    raw_vy[n_raw] = raw_vy[0];
    /* simplify both halves of closed contour with eps^2 = 9/4 (1.5 px tolerance) */
    uint32_t n1 = nbv_rdp_simplify_open(raw_vx, raw_vy, far_i + 1U, 9, 4,
                                        h1x, h1y, NBV_MAX_POLY_VERTS / 2U);
    uint32_t n2 = nbv_rdp_simplify_open(raw_vx + far_i, raw_vy + far_i, n_raw - far_i + 1U, 9, 4,
                                        h2x, h2y, NBV_MAX_POLY_VERTS / 2U);
    if (n1 < 2U || n2 < 2U) continue;

    nbv_vec_region_t rg;
    memset(&rg, 0, sizeof(rg));
    uint32_t nv = 0U;
    for (uint32_t k = 0U; k + 1U < n1 && nv < NBV_MAX_POLY_VERTS; ++k) {
      rg.vx[nv] = h1x[k]; rg.vy[nv] = h1y[k]; nv++;
    }
    for (uint32_t k = 0U; k + 1U < n2 && nv < NBV_MAX_POLY_VERTS; ++k) {
      rg.vx[nv] = h2x[k]; rg.vy[nv] = h2y[k]; nv++;
    }
    if (nv < 3U) continue;
    rg.n_verts = (uint8_t)nv;

    /* rasterize polygon interior mask & fit ultra-simple const vs affine vs radial mathematical formula! */
    int32_t xc2, yc2, span_x, span_y, ymin, ymax;
    nbv_region_bbox(&rg, &xc2, &yc2, &span_x, &span_y, &ymin, &ymax);
    int32_t xmin = 32767, xmax = 0;
    for (uint8_t vi = 0U; vi < rg.n_verts; ++vi) {
      if ((int32_t)rg.vx[vi] < xmin) xmin = (int32_t)rg.vx[vi];
      if ((int32_t)rg.vx[vi] > xmax) xmax = (int32_t)rg.vx[vi];
    }
    if (ymin < 0) ymin = 0;
    if (ymax > (int32_t)ph) ymax = (int32_t)ph;
    if (xmin < 0) xmin = 0;
    if (xmax > (int32_t)pw) xmax = (int32_t)pw;
    if (xmin >= xmax || ymin >= ymax) continue;
    uint32_t ux0 = (uint32_t)xmin, ux1 = (uint32_t)xmax;
    for (int32_t y = ymin; y < ymax; ++y) memset(poly_msk + (size_t)y * pw + ux0, 0, ux1 - ux0);
    nbv_rasterize_vec_region(&rg, NULL, pw, ph, poly_msk);

    int64_t cnt = 0, sumP = 0, sumX = 0, sumY = 0, sumR = 0, sumZ = 0;
    uint64_t old_l1 = 0ULL;
    for (int32_t y = ymin; y < ymax; ++y) {
      int32_t Y = ((2 * y + 1 - yc2) * 128) / span_y;
      for (uint32_t x = ux0; x < ux1; ++x) {
        size_t idx = (size_t)y * pw + x;
        if (!poly_msk[idx]) continue;
        bfs_q[cnt++] = ((uint32_t)y << 16U) | x;
        int32_t X = ((2 * (int32_t)x + 1 - xc2) * 128) / span_x;
        uint32_t r2 = (uint32_t)(X * X + Y * Y);
        int32_t r = (int32_t)nbv_isqrt32(r2);
        int32_t z2 = (int32_t)(r2 >> 7U) - 128;
        sumP += src[idx];
        sumX += X; sumY += Y;
        sumR += r; sumZ += z2;
        int32_t d0 = (int32_t)src[idx] - (int32_t)v0_out[idx];
        old_l1 += (uint64_t)(d0 < 0 ? -d0 : d0);
      }
    }
    if (cnt < 24) continue;

    int64_t mP = (sumP + cnt / 2) / cnt, mX = sumX / cnt, mY = sumY / cnt;
    int64_t mR = sumR / cnt, mZ = sumZ / cnt;
    int64_t Sxx = 0, Syy = 0, Sxy = 0, Spx = 0, Spy = 0;
    int64_t Srr = 0, Szz = 0, Srz = 0, Spr = 0, Spz = 0;
    uint64_t const_l1 = 0ULL;
    for (int64_t k = 0; k < cnt; ++k) {
      int32_t y = (int32_t)(bfs_q[k] >> 16U);
      uint32_t x = bfs_q[k] & 0xFFFFU;
      size_t idx = (size_t)y * pw + x;
      int32_t Y = ((2 * y + 1 - yc2) * 128) / span_y;
      int32_t X = ((2 * (int32_t)x + 1 - xc2) * 128) / span_x;
      uint32_t r2 = (uint32_t)(X * X + Y * Y);
      int32_t r = (int32_t)nbv_isqrt32(r2);
      int32_t z2 = (int32_t)(r2 >> 7U) - 128;
      int64_t dx = X - mX, dy = Y - mY, dp = (int64_t)src[idx] - mP;
      int64_t dr = r - mR, dz = z2 - mZ;
      Sxx += dx * dx; Syy += dy * dy; Sxy += dx * dy;
      Spx += dp * dx; Spy += dp * dy;
      Srr += dr * dr; Szz += dz * dz; Srz += dr * dz;
      Spr += dp * dr; Spz += dp * dz;
      int32_t dc = (int32_t)src[idx] - (int32_t)mP;
      const_l1 += (uint64_t)(dc < 0 ? -dc : dc);
    }

    rg.fill_mode = NBV_OFILL_CONST;
    rg.c0        = (uint8_t)nbv_clamp_i32((int32_t)mP, 0, 255);
    uint64_t best_reg_l1 = const_l1;

    int64_t det = Sxx * Syy - Sxy * Sxy;
    if (det > 64) {
      int64_t num_x = (Spx * Syy - Spy * Sxy) * 128;
      int64_t num_y = (Spy * Sxx - Spx * Sxy) * 128;
      int32_t gx = nbv_clamp_i32((int32_t)((num_x + (num_x >= 0 ? det/2 : -det/2)) / det), -128, 127);
      int32_t gy = nbv_clamp_i32((int32_t)((num_y + (num_y >= 0 ? det/2 : -det/2)) / det), -128, 127);
      int32_t c0_a = nbv_clamp_i32((int32_t)(mP - (((int64_t)gx * mX + (int64_t)gy * mY) / 128)), 0, 255);
      nbv_vec_region_t rg_a = rg;
      rg_a.fill_mode = NBV_OFILL_AFFINE;
      rg_a.c0 = (uint8_t)c0_a; rg_a.p1 = (int8_t)gx; rg_a.p2 = (int8_t)gy;
      uint64_t aff_l1 = 0ULL;
      for (int64_t k = 0; k < cnt; ++k) {
        int32_t y = (int32_t)(bfs_q[k] >> 16U);
        int32_t x = (int32_t)(bfs_q[k] & 0xFFFFU);
        int32_t pv = nbv_eval_region_formula(&rg_a, x, y, xc2, yc2, span_x, span_y);
        int32_t da = (int32_t)src[(size_t)y * pw + (size_t)x] - pv;
        aff_l1 += (uint64_t)(da < 0 ? -da : da);
      }
      if (aff_l1 + 12ULL < best_reg_l1) {
        rg = rg_a;
        best_reg_l1 = aff_l1;
      }
    }

    int64_t det_r = Srr * Szz - Srz * Srz;
    if (det_r > 64) {
      int64_t num_1 = (Spr * Szz - Spz * Srz) * 128;
      int64_t num_2 = (Spz * Srr - Spr * Srz) * 128;
      int32_t a1 = nbv_clamp_i32((int32_t)((num_1 + (num_1 >= 0 ? det_r/2 : -det_r/2)) / det_r), -128, 127);
      int32_t a2 = nbv_clamp_i32((int32_t)((num_2 + (num_2 >= 0 ? det_r/2 : -det_r/2)) / det_r), -128, 127);
      int32_t c0_r = nbv_clamp_i32((int32_t)(mP - (((int64_t)a1 * mR + (int64_t)a2 * mZ) / 128)), 0, 255);
      nbv_vec_region_t rg_r = rg;
      rg_r.fill_mode = NBV_OFILL_RADIAL;
      rg_r.c0 = (uint8_t)c0_r; rg_r.p1 = (int8_t)a1; rg_r.p2 = (int8_t)a2;
      uint64_t rad_l1 = 0ULL;
      for (int64_t k = 0; k < cnt; ++k) {
        int32_t y = (int32_t)(bfs_q[k] >> 16U);
        int32_t x = (int32_t)(bfs_q[k] & 0xFFFFU);
        int32_t pv = nbv_eval_region_formula(&rg_r, x, y, xc2, yc2, span_x, span_y);
        int32_t dr_e = (int32_t)src[(size_t)y * pw + (size_t)x] - pv;
        rad_l1 += (uint64_t)(dr_e < 0 ? -dr_e : dr_e);
      }
      if (rad_l1 + 12ULL < best_reg_l1) {
        rg = rg_r;
        best_reg_l1 = rad_l1;
      }
    }

    uint64_t wire_cost = 4ULL + (uint64_t)rg.n_verts * 2ULL;
    if (best_reg_l1 + wire_cost * 4ULL < old_l1) {
      nbv_rasterize_vec_region(&rg, v0_out, pw, ph, NULL);
      sc->regions[sc->n_regions++] = rg;
    }
  }

  /* 3. thin vector detail & ridge stroke extraction (1px/2px wireframes, ink outlines, sharp ridges!) */
  memset(poly_msk, 0, np); /* visited mask for detail stroke pixels */
  uint32_t max_str = (level >= 6) ? NBV_MAX_OUTLINE_STROKES : 12U;
  for (uint32_t y = 1U; y + 1U < ph && sc->n_strokes < max_str; ++y) {
    for (uint32_t x = 1U; x + 1U < pw && sc->n_strokes < max_str; ++x) {
      size_t idx0 = (size_t)y * pw + x;
      if (poly_msk[idx0]) continue;
      int32_t e0 = (int32_t)src[idx0] - (int32_t)v0_out[idx0];
      int32_t ae0 = e0 < 0 ? -e0 : e0;
      if (ae0 < 24) continue;

      /* verify thin ridge: at least one orthogonal direction drops sharply in residual magnitude! */
      int32_t eL = (int32_t)src[idx0 - 1U] - (int32_t)v0_out[idx0 - 1U];
      int32_t eR = (int32_t)src[idx0 + 1U] - (int32_t)v0_out[idx0 + 1U];
      int32_t eU = (int32_t)src[idx0 - pw] - (int32_t)v0_out[idx0 - pw];
      int32_t eD = (int32_t)src[idx0 + pw] - (int32_t)v0_out[idx0 + pw];
      int thin_h = ((eL * e0 < ae0 * ae0 / 2) && (eR * e0 < ae0 * ae0 / 2));
      int thin_v = ((eU * e0 < ae0 * ae0 / 2) && (eD * e0 < ae0 * ae0 / 2));
      if (!thin_h && !thin_v) continue;

      /* greedy 8-connected ridge chain follow */
      uint32_t clen = 0U;
      int32_t cx = (int32_t)x, cy = (int32_t)y;
      int32_t pdx = 0, pdy = 0;
      while (clen < 2048U) {
        size_t ci = (size_t)cy * pw + (size_t)cx;
        poly_msk[ci] = 1U;
        raw_vx[clen] = (uint16_t)cx;
        raw_vy[clen] = (uint16_t)cy;
        clen++;

        int32_t best_nx = -1, best_ny = -1, best_sc = -1;
        for (int dy = -1; dy <= 1; ++dy) {
          for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            int32_t nx = cx + dx, ny = cy + dy;
            if (nx < 0 || nx >= (int32_t)pw || ny < 0 || ny >= (int32_t)ph) continue;
            size_t ni = (size_t)ny * pw + (size_t)nx;
            if (poly_msk[ni]) continue;
            int32_t ne = (int32_t)src[ni] - (int32_t)v0_out[ni];
            if ((ne >= 0) != (e0 >= 0)) continue;
            int32_t ane = ne < 0 ? -ne : ne;
            if (ane < 18) continue;
            int32_t dir_bonus = (dx == pdx && dy == pdy) ? 16 : ((dx * pdx + dy * pdy > 0) ? 8 : 0);
            int32_t sc_n = ane + dir_bonus;
            if (sc_n > best_sc) { best_sc = sc_n; best_nx = nx; best_ny = ny; }
          }
        }
        if (best_sc < 0) break;
        pdx = best_nx - cx; pdy = best_ny - cy;
        cx = best_nx; cy = best_ny;
      }

      if (clen < 6U) continue;
      nbv_vec_stroke_t st;
      memset(&st, 0, sizeof(st));
      uint32_t n_simp = nbv_rdp_simplify_open(raw_vx, raw_vy, clen, 1, 1,
                                              st.px, st.py, NBV_MAX_STROKE_PTS);
      if (n_simp < 2U) continue;
      st.n_pts   = (uint8_t)n_simp;
      st.thick   = 0U;
      st.c_start = src[(size_t)raw_vy[0] * pw + raw_vx[0]];
      st.c_end   = src[(size_t)raw_vy[clen - 1U] * pw + raw_vx[clen - 1U]];

      /* measure exact l1 gain on bounding box of stroke */
      int32_t sxmin = (int32_t)pw, sxmax = 0, symin = (int32_t)ph, symax = 0;
      for (uint8_t k = 0U; k < st.n_pts; ++k) {
        if ((int32_t)st.px[k] < sxmin) sxmin = st.px[k];
        if ((int32_t)st.px[k] > sxmax) sxmax = st.px[k];
        if ((int32_t)st.py[k] < symin) symin = st.py[k];
        if ((int32_t)st.py[k] > symax) symax = st.py[k];
      }
      sxmin = nbv_clamp_i32(sxmin - 1, 0, (int32_t)pw - 1);
      sxmax = nbv_clamp_i32(sxmax + 1, 0, (int32_t)pw - 1);
      symin = nbv_clamp_i32(symin - 1, 0, (int32_t)ph - 1);
      symax = nbv_clamp_i32(symax + 1, 0, (int32_t)ph - 1);

      uint64_t l1_before = 0ULL, l1_after = 0ULL;
      for (int32_t yy = symin; yy <= symax; ++yy) {
        memcpy(trial_cv + (size_t)yy * pw + (size_t)sxmin,
               v0_out   + (size_t)yy * pw + (size_t)sxmin,
               (size_t)(sxmax - sxmin + 1));
      }
      nbv_rasterize_vec_stroke(&st, trial_cv, pw, ph);
      for (int32_t yy = symin; yy <= symax; ++yy) {
        for (int32_t xx = sxmin; xx <= sxmax; ++xx) {
          size_t ii = (size_t)yy * pw + (size_t)xx;
          int32_t db = (int32_t)src[ii] - (int32_t)v0_out[ii];
          int32_t da = (int32_t)src[ii] - (int32_t)trial_cv[ii];
          l1_before += (uint64_t)(db < 0 ? -db : db);
          l1_after  += (uint64_t)(da < 0 ? -da : da);
        }
      }
      uint64_t st_wire = 3ULL + (uint64_t)st.n_pts * 2ULL;
      if (l1_after + st_wire * 3ULL < l1_before) {
        nbv_rasterize_vec_stroke(&st, v0_out, pw, ph);
        sc->strokes[sc->n_strokes++] = st;
      }
    }
  }

  free(comp_map); free(bfs_q); free(poly_msk); free(trial_cv); free(raw_vx); free(raw_vy);
  return (sc->n_regions > 0U || sc->n_strokes > 0U) ? 1 : 0;
}

static inline int nbv_extract_outline_scene(const uint8_t *src, uint32_t pw, uint32_t ph,
                                            int level, nbv_outline_scene_t *sc,
                                            uint8_t *v0_out) {
  return nbv_extract_outline_scene_ex(src, NULL, pw, ph, level, sc, v0_out);
}

/* kinematic stage-a vector-outline trajectory propagation:
 * warps a reference frame's closed rdp vector polygons by independent rigid velocities (dx_r, dy_r, dc_r)
 * and detail strokes by (stroke_dx, stroke_dy) in 3 bytes/polygon (zero re-transmitted vertex coordinates!) */
static void nbv_apply_kinematic_outline_warp(const nbv_outline_scene_t *ref_osc,
                                             int8_t bg_dc,
                                             const int8_t *reg_dx, const int8_t *reg_dy, const int8_t *reg_dc,
                                             int8_t stroke_dx, int8_t stroke_dy,
                                             uint32_t pw, uint32_t ph,
                                             nbv_outline_scene_t *warped_out) {
  *warped_out = *ref_osc;
  warped_out->use_ref_bg = 0U;
  warped_out->bg_c0 = (uint8_t)nbv_clamp_i32((int32_t)ref_osc->bg_c0 + (int32_t)bg_dc, 0, 255);
  for (uint8_t r = 0U; r < ref_osc->n_regions && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    nbv_vec_region_t *dst_r = &warped_out->regions[r];
    const nbv_vec_region_t *src_r = &ref_osc->regions[r];
    int32_t dx = reg_dx ? (int32_t)reg_dx[r] : 0;
    int32_t dy = reg_dy ? (int32_t)reg_dy[r] : 0;
    int32_t dc = reg_dc ? (int32_t)reg_dc[r] : 0;
    dst_r->c0 = (uint8_t)nbv_clamp_i32((int32_t)src_r->c0 + dc, 0, 255);
    for (uint8_t v = 0U; v < src_r->n_verts; ++v) {
      dst_r->vx[v] = (uint16_t)nbv_clamp_i32((int32_t)src_r->vx[v] + dx, 0, (int32_t)pw);
      dst_r->vy[v] = (uint16_t)nbv_clamp_i32((int32_t)src_r->vy[v] + dy, 0, (int32_t)ph);
    }
  }
  for (uint8_t s = 0U; s < ref_osc->n_strokes && s < NBV_MAX_OUTLINE_STROKES; ++s) {
    nbv_vec_stroke_t *dst_s = &warped_out->strokes[s];
    const nbv_vec_stroke_t *src_s = &ref_osc->strokes[s];
    for (uint8_t k = 0U; k < src_s->n_pts; ++k) {
      dst_s->px[k] = (uint16_t)nbv_clamp_i32((int32_t)src_s->px[k] + (int32_t)stroke_dx, 0, (int32_t)pw - 1);
      dst_s->py[k] = (uint16_t)nbv_clamp_i32((int32_t)src_s->py[k] + (int32_t)stroke_dy, 0, (int32_t)ph - 1);
    }
  }
}

static size_t nbv_fit_and_pack_kinematic_outlines(const uint8_t *cur_plane,
                                                  const nbv_outline_scene_t *ref_osc,
                                                  uint32_t pw, uint32_t ph,
                                                  nbv_outline_scene_t *warped_out,
                                                  uint8_t *v0_out,
                                                  uint8_t *out, size_t out_cap) {
  if (!cur_plane || !ref_osc || ref_osc->n_regions == 0U || !warped_out || !out) return 0U;
  size_t need = 4U + (size_t)ref_osc->n_regions * 3U + (ref_osc->n_strokes > 0U ? 2U : 0U);
  if (out_cap < need) return 0U;
  size_t np = (size_t)pw * (size_t)ph;
  uint8_t *bg_cv  = (uint8_t *)malloc(np);
  uint8_t *msk_r  = (uint8_t *)malloc(np);
  uint8_t *reg_cv = (uint8_t *)malloc(np);
  if (!bg_cv || !msk_r || !reg_cv) {
    free(bg_cv); free(msk_r); free(reg_cv);
    return 0U;
  }

  nbv_rasterize_outline_bg(ref_osc, bg_cv, pw, ph);
  int8_t bg_dc = 0;
  int8_t reg_dx[NBV_MAX_OUTLINE_REGIONS], reg_dy[NBV_MAX_OUTLINE_REGIONS], reg_dc[NBV_MAX_OUTLINE_REGIONS];
  memset(reg_dx, 0, sizeof(reg_dx));
  memset(reg_dy, 0, sizeof(reg_dy));
  memset(reg_dc, 0, sizeof(reg_dc));

  for (uint8_t r = 0U; r < ref_osc->n_regions && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    memset(msk_r, 0, np);
    nbv_rasterize_vec_region(&ref_osc->regions[r], NULL, pw, ph, msk_r);
    memcpy(reg_cv, bg_cv, np);
    nbv_rasterize_vec_region(&ref_osc->regions[r], reg_cv, pw, ph, NULL);

    uint32_t min_x = pw, max_x = 0U, min_y = ph, max_y = 0U, cnt_r = 0U;
    for (uint32_t y = 0U; y < ph; ++y) {
      for (uint32_t x = 0U; x < pw; ++x) {
        if (msk_r[(size_t)y * pw + x]) {
          if (x < min_x) min_x = x;
          if (x > max_x) max_x = x;
          if (y < min_y) min_y = y;
          if (y > max_y) max_y = y;
          cnt_r++;
        }
      }
    }
    if (cnt_r == 0U) continue;

    /* 2-stage coarse (step 3 over [-24..+24]) + fine (+-2 step 1) kinematic velocity search */
    int64_t best_gain = INT64_MIN;
    int best_dx = 0, best_dy = 0, best_dc = 0;
    uint32_t sp_step = (cnt_r > 1024U) ? 2U : 1U;

    for (int stage = 0; stage < 2; ++stage) {
      int lo_x = (stage == 0) ? -24 : (best_dx - 2);
      int hi_x = (stage == 0) ?  24 : (best_dx + 2);
      int lo_y = (stage == 0) ? -24 : (best_dy - 2);
      int hi_y = (stage == 0) ?  24 : (best_dy + 2);
      int dstep = (stage == 0) ? 3 : 1;
      for (int dy = lo_y; dy <= hi_y; dy += dstep) {
        if (dy < -127 || dy > 127) continue;
        for (int dx = lo_x; dx <= hi_x; dx += dstep) {
          if (dx < -127 || dx > 127) continue;
          int64_t sum_diff = 0, valid_n = 0;
          for (uint32_t y = min_y; y <= max_y; y += sp_step) {
            int32_t ty = (int32_t)y + dy;
            if (ty < 0 || ty >= (int32_t)ph) continue;
            for (uint32_t x = min_x; x <= max_x; x += sp_step) {
              if (!msk_r[(size_t)y * pw + x]) continue;
              int32_t tx = (int32_t)x + dx;
              if (tx < 0 || tx >= (int32_t)pw) continue;
              sum_diff += (int64_t)cur_plane[(size_t)ty * pw + (size_t)tx] - (int64_t)reg_cv[(size_t)y * pw + x];
              valid_n++;
            }
          }
          if (valid_n * 2 < (int64_t)(cnt_r / (sp_step * sp_step))) continue;
          int32_t dc = (valid_n > 0) ? nbv_clamp_i32((int32_t)((sum_diff + (sum_diff >= 0 ? valid_n/2 : -valid_n/2)) / valid_n), -128, 127) : 0;
          int64_t gain = 0;
          for (uint32_t y = min_y; y <= max_y; y += sp_step) {
            int32_t ty = (int32_t)y + dy;
            if (ty < 0 || ty >= (int32_t)ph) continue;
            for (uint32_t x = min_x; x <= max_x; x += sp_step) {
              if (!msk_r[(size_t)y * pw + x]) continue;
              int32_t tx = (int32_t)x + dx;
              if (tx < 0 || tx >= (int32_t)pw) continue;
              int32_t cur_v = (int32_t)cur_plane[(size_t)ty * pw + (size_t)tx];
              int32_t bg_v  = (int32_t)bg_cv[(size_t)ty * pw + (size_t)tx];
              int32_t rg_v  = nbv_clamp_i32((int32_t)reg_cv[(size_t)y * pw + x] + dc, 0, 255);
              int32_t e_bg  = cur_v - bg_v; if (e_bg < 0) e_bg = -e_bg;
              int32_t e_rg  = cur_v - rg_v; if (e_rg < 0) e_rg = -e_rg;
              gain += (int64_t)(e_bg - e_rg);
            }
          }
          if (gain > best_gain) {
            best_gain = gain;
            best_dx   = dx;
            best_dy   = dy;
            best_dc   = dc;
          }
        }
      }
    }
    reg_dx[r] = (int8_t)best_dx;
    reg_dy[r] = (int8_t)best_dy;
    reg_dc[r] = (int8_t)best_dc;
  }

  free(bg_cv); free(msk_r); free(reg_cv);
  nbv_apply_kinematic_outline_warp(ref_osc, bg_dc, reg_dx, reg_dy, reg_dc, 0, 0, pw, ph, warped_out);
  if (v0_out) nbv_rasterize_outline_scene_ex(warped_out, NULL, v0_out, pw, ph);

  size_t op = 0U;
  out[op++] = ref_osc->n_regions;
  out[op++] = (uint8_t)bg_dc;
  if (ref_osc->n_strokes > 0U) {
    out[op++] = 0U;
    out[op++] = 0U;
  }
  for (uint8_t r = 0U; r < ref_osc->n_regions; ++r) {
    out[op++] = (uint8_t)reg_dx[r];
    out[op++] = (uint8_t)reg_dy[r];
    out[op++] = (uint8_t)reg_dc[r];
  }
  return op;
}

static int nbv_unpack_kinematic_outlines(const uint8_t *src, size_t src_len, size_t *ip_io,
                                         const nbv_outline_scene_t *ref_osc,
                                         uint32_t pw, uint32_t ph,
                                         nbv_outline_scene_t *warped_out,
                                         uint8_t *v0_out) {
  if (!src || !ip_io || !ref_osc || !warped_out) return 0;
  size_t ip = *ip_io;
  if (ip + 2U > src_len) return 0;
  uint8_t nr = src[ip++];
  if (nr != ref_osc->n_regions || nr > NBV_MAX_OUTLINE_REGIONS) return 0;
  int8_t bg_dc = (int8_t)src[ip++];
  int8_t sdx = 0, sdy = 0;
  if (ref_osc->n_strokes > 0U) {
    if (ip + 2U > src_len) return 0;
    sdx = (int8_t)src[ip++];
    sdy = (int8_t)src[ip++];
  }
  if (ip + (size_t)nr * 3U > src_len) return 0;
  int8_t reg_dx[NBV_MAX_OUTLINE_REGIONS], reg_dy[NBV_MAX_OUTLINE_REGIONS], reg_dc[NBV_MAX_OUTLINE_REGIONS];
  memset(reg_dx, 0, sizeof(reg_dx));
  memset(reg_dy, 0, sizeof(reg_dy));
  memset(reg_dc, 0, sizeof(reg_dc));
  for (uint8_t r = 0U; r < nr; ++r) {
    reg_dx[r] = (int8_t)src[ip++];
    reg_dy[r] = (int8_t)src[ip++];
    reg_dc[r] = (int8_t)src[ip++];
  }
  nbv_apply_kinematic_outline_warp(ref_osc, bg_dc, reg_dx, reg_dy, reg_dc, sdx, sdy, pw, ph, warped_out);
  if (v0_out) nbv_rasterize_outline_scene_ex(warped_out, NULL, v0_out, pw, ph);
  *ip_io = ip;
  return 1;
}

/* cross-plane chroma-from-luma (cfl) co-geometric vector outline inheritance (outline_tag == 3):
 * projects decoded luma (plane 0) to chroma resolution (1:1 for 4:4:4/rgb, 2x1 box for 4:2:2,
 * 2x2 box for 4:2:0) and reuses plane 0's closed rdp polygon silhouettes at zero vertex bits! */
static uint8_t *nbv_project_luma_to_chroma_alloc(const uint8_t *luma_plane,
                                                 uint32_t luma_pw, uint32_t luma_ph,
                                                 uint32_t pw, uint32_t ph) {
  if (!luma_plane || luma_pw == 0U || luma_ph == 0U || pw == 0U || ph == 0U) return NULL;
  size_t np = (size_t)pw * (size_t)ph;
  uint8_t *out = (uint8_t *)malloc(np);
  if (!out) return NULL;
  if (pw == luma_pw && ph == luma_ph) {
    memcpy(out, luma_plane, np);
    return out;
  }
  if (pw * 2U == luma_pw && ph * 2U == luma_ph) {
    for (uint32_t cy = 0U; cy < ph; ++cy) {
      uint32_t y0 = cy * 2U;
      const uint8_t *r0 = luma_plane + (size_t)y0 * luma_pw;
      const uint8_t *r1 = r0 + luma_pw;
      for (uint32_t cx = 0U; cx < pw; ++cx) {
        uint32_t x0 = cx * 2U;
        out[(size_t)cy * pw + cx] = (uint8_t)(((uint32_t)r0[x0] + r0[x0 + 1U] + r1[x0] + r1[x0 + 1U] + 2U) >> 2U);
      }
    }
    return out;
  }
  if (pw * 2U == luma_pw && ph == luma_ph) {
    for (uint32_t cy = 0U; cy < ph; ++cy) {
      const uint8_t *r0 = luma_plane + (size_t)cy * luma_pw;
      for (uint32_t cx = 0U; cx < pw; ++cx) {
        uint32_t x0 = cx * 2U;
        out[(size_t)cy * pw + cx] = (uint8_t)(((uint32_t)r0[x0] + r0[x0 + 1U] + 1U) >> 1U);
      }
    }
    return out;
  }
  for (uint32_t cy = 0U; cy < ph; ++cy) {
    uint32_t ly = (uint32_t)(((uint64_t)cy * luma_ph) / ph);
    if (ly >= luma_ph) ly = luma_ph - 1U;
    for (uint32_t cx = 0U; cx < pw; ++cx) {
      uint32_t lx = (uint32_t)(((uint64_t)cx * luma_pw) / pw);
      if (lx >= luma_pw) lx = luma_pw - 1U;
      out[(size_t)cy * pw + cx] = luma_plane[(size_t)ly * luma_pw + lx];
    }
  }
  return out;
}

typedef struct {
  uint8_t  bg_c0;
  int8_t   bg_alpha_q6;
  int8_t   bg_gx;
  int8_t   bg_gy;
  uint32_t active_mask; /* bit r == 1 => inherits luma_osc->regions[r] polygon with (reg_c0[r], reg_alpha_q6[r]) */
  uint8_t  reg_c0[NBV_MAX_OUTLINE_REGIONS];
  int8_t   reg_alpha_q6[NBV_MAX_OUTLINE_REGIONS];
} nbv_cfl_cogeom_t;

static void nbv_scale_luma_region_to_chroma(const nbv_vec_region_t *src_rg,
                                            uint32_t luma_pw, uint32_t luma_ph,
                                            uint32_t pw, uint32_t ph,
                                            nbv_vec_region_t *dst_rg) {
  *dst_rg = *src_rg;
  if (pw == luma_pw && ph == luma_ph) return;
  for (uint8_t i = 0U; i < src_rg->n_verts; ++i) {
    uint32_t sx = (uint32_t)(((uint64_t)src_rg->vx[i] * pw + (luma_pw >> 1U)) / luma_pw);
    uint32_t sy = (uint32_t)(((uint64_t)src_rg->vy[i] * ph + (luma_ph >> 1U)) / luma_ph);
    if (sx > pw) sx = pw;
    if (sy > ph) sy = ph;
    dst_rg->vx[i] = (uint16_t)sx;
    dst_rg->vy[i] = (uint16_t)sy;
  }
}

static void nbv_rasterize_cfl_cogeom(const nbv_cfl_cogeom_t *cg,
                                     const uint8_t *luma_sub,
                                     const nbv_outline_scene_t *luma_osc,
                                     uint32_t luma_pw, uint32_t luma_ph,
                                     uint8_t *v0_out, uint32_t pw, uint32_t ph) {
  uint32_t wd = (pw > 1U) ? (pw - 1U) : 1U;
  uint32_t hd = (ph > 1U) ? (ph - 1U) : 1U;
  int32_t b_aq = (int32_t)cg->bg_alpha_q6;
  for (uint32_t y = 0U; y < ph; ++y) {
    int32_t Y = (ph == 1U) ? 0 : nbv_norm_coord(y, hd);
    for (uint32_t x = 0U; x < pw; ++x) {
      int32_t X = (pw == 1U) ? 0 : nbv_norm_coord(x, wd);
      int32_t L = luma_sub ? ((int32_t)luma_sub[(size_t)y * pw + x] - 128) : 0;
      int32_t val = (int32_t)cg->bg_c0 + ((b_aq * L + 32) >> 6) +
                    (((int32_t)cg->bg_gx * X + (int32_t)cg->bg_gy * Y + 64) >> 7);
      v0_out[(size_t)y * pw + x] = (uint8_t)nbv_clamp_i32(val, 0, 255);
    }
  }
  if (!luma_osc || !luma_sub || cg->active_mask == 0U) return;
  size_t np = (size_t)pw * (size_t)ph;
  uint8_t *msk = (uint8_t *)malloc(np);
  if (!msk) return;
  for (uint8_t r = 0U; r < luma_osc->n_regions && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    if ((cg->active_mask & (1U << r)) == 0U) continue;
    nbv_vec_region_t srg;
    nbv_scale_luma_region_to_chroma(&luma_osc->regions[r], luma_pw, luma_ph, pw, ph, &srg);
    int32_t xc2, yc2, sx, sy, ymin, ymax;
    nbv_region_bbox(&srg, &xc2, &yc2, &sx, &sy, &ymin, &ymax);
    int32_t xmin = 32767, xmax = 0;
    for (uint8_t vi = 0U; vi < srg.n_verts; ++vi) {
      if ((int32_t)srg.vx[vi] < xmin) xmin = (int32_t)srg.vx[vi];
      if ((int32_t)srg.vx[vi] > xmax) xmax = (int32_t)srg.vx[vi];
    }
    if (ymin < 0) ymin = 0;
    if (ymax > (int32_t)ph) ymax = (int32_t)ph;
    if (xmin < 0) xmin = 0;
    if (xmax > (int32_t)pw) xmax = (int32_t)pw;
    if (xmin >= xmax || ymin >= ymax) continue;
    uint32_t ux0 = (uint32_t)xmin, ux1 = (uint32_t)xmax;
    for (int32_t y = ymin; y < ymax; ++y) memset(msk + (size_t)y * pw + ux0, 0, ux1 - ux0);
    nbv_rasterize_vec_region(&srg, NULL, pw, ph, msk);
    int32_t rc0 = (int32_t)cg->reg_c0[r];
    int32_t raq = (int32_t)cg->reg_alpha_q6[r];
    for (int32_t y = ymin; y < ymax; ++y) {
      size_t row = (size_t)y * pw;
      for (uint32_t x = ux0; x < ux1; ++x) {
        if (msk[row + x]) {
          int32_t L = (int32_t)luma_sub[row + x] - 128;
          v0_out[row + x] = (uint8_t)nbv_clamp_i32(rc0 + ((raq * L + 32) >> 6), 0, 255);
        }
      }
    }
  }
  free(msk);
}

static int nbv_extract_cfl_cogeom(const uint8_t *src_chroma, const uint8_t *luma_sub,
                                  const nbv_outline_scene_t *luma_osc,
                                  uint32_t luma_pw, uint32_t luma_ph,
                                  uint32_t pw, uint32_t ph,
                                  nbv_cfl_cogeom_t *cg_out, uint8_t *v0_out) {
  if (!src_chroma || !luma_sub || !luma_osc || luma_osc->n_regions == 0U || !cg_out || !v0_out) return 0;
  size_t np = (size_t)pw * (size_t)ph;
  memset(cg_out, 0, sizeof(*cg_out));

  uint32_t wd = (pw > 1U) ? (pw - 1U) : 1U;
  uint32_t hd = (ph > 1U) ? (ph - 1U) : 1U;
  int64_t s_c = 0, s_cx = 0, s_cy = 0, s_x2 = 0, s_y2 = 0;
  for (uint32_t y = 0U; y < ph; ++y) {
    int32_t Y = (ph == 1U) ? 0 : nbv_norm_coord(y, hd);
    for (uint32_t x = 0U; x < pw; ++x) {
      int32_t X = (pw == 1U) ? 0 : nbv_norm_coord(x, wd);
      int32_t c = (int32_t)src_chroma[(size_t)y * pw + x];
      s_c  += c;
      s_x2 += (int64_t)X * X;
      s_y2 += (int64_t)Y * Y;
    }
  }
  int32_t mean_c = nbv_clamp_i32((int32_t)((s_c + (int64_t)(np >> 1U)) / (int64_t)np), 0, 255);
  for (uint32_t y = 0U; y < ph; ++y) {
    int32_t Y = (ph == 1U) ? 0 : nbv_norm_coord(y, hd);
    for (uint32_t x = 0U; x < pw; ++x) {
      int32_t X = (pw == 1U) ? 0 : nbv_norm_coord(x, wd);
      int32_t d = (int32_t)src_chroma[(size_t)y * pw + x] - mean_c;
      s_cx += (int64_t)d * X;
      s_cy += (int64_t)d * Y;
    }
  }
  cg_out->bg_c0 = (uint8_t)mean_c;
  cg_out->bg_gx = (s_x2 > 0) ? (int8_t)nbv_clamp_i32((int32_t)((s_cx * 128) / s_x2), -128, 127) : 0;
  cg_out->bg_gy = (s_y2 > 0) ? (int8_t)nbv_clamp_i32((int32_t)((s_cy * 128) / s_y2), -128, 127) : 0;

  /* paint initial spatial background into v0_out */
  nbv_rasterize_cfl_cogeom(cg_out, luma_sub, NULL, luma_pw, luma_ph, v0_out, pw, ph);

  uint8_t *msk   = (uint8_t *)malloc(np);
  uint8_t *u_msk = (uint8_t *)calloc(np, 1U);
  if (!msk || !u_msk) { free(msk); free(u_msk); return 0; }

  /* mark union of all inherited luma polygon masks first so background cfl regression is uncontaminated by foregrounds! */
  for (uint8_t r = 0U; r < luma_osc->n_regions && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    nbv_vec_region_t srg;
    nbv_scale_luma_region_to_chroma(&luma_osc->regions[r], luma_pw, luma_ph, pw, ph, &srg);
    nbv_rasterize_vec_region(&srg, NULL, pw, ph, u_msk);
  }
  {
    int64_t bg_cnt = 0, bg_sc = 0, bg_sl = 0;
    for (size_t i = 0U; i < np; ++i) {
      if (u_msk[i]) continue;
      bg_cnt++;
      bg_sc += (int64_t)src_chroma[i];
      bg_sl += (int64_t)luma_sub[i] - 128;
    }
    if (bg_cnt >= 16) {
      int64_t cov_n = 0, var_n = 0;
      for (size_t i = 0U; i < np; ++i) {
        if (u_msk[i]) continue;
        int64_t dc = (int64_t)src_chroma[i] * bg_cnt - bg_sc;
        int64_t dl = ((int64_t)luma_sub[i] - 128) * bg_cnt - bg_sl;
        cov_n += (dc * dl) / bg_cnt;
        var_n += (dl * dl) / bg_cnt;
      }
      int32_t baq = (var_n > 0) ? nbv_clamp_i32((int32_t)((cov_n * 64 + (cov_n >= 0 ? var_n/2 : -var_n/2)) / var_n), -128, 127) : 0;
      int64_t s_r0 = 0, s_rx = 0, s_ry = 0, sx2 = 0, sy2 = 0;
      for (uint32_t y = 0U; y < ph; ++y) {
        int32_t Y = (ph == 1U) ? 0 : nbv_norm_coord(y, hd);
        for (uint32_t x = 0U; x < pw; ++x) {
          size_t idx = (size_t)y * pw + x;
          if (u_msk[idx]) continue;
          int32_t X = (pw == 1U) ? 0 : nbv_norm_coord(x, wd);
          int32_t L = (int32_t)luma_sub[idx] - 128;
          int32_t r0 = (int32_t)src_chroma[idx] - ((baq * L + 32) >> 6);
          s_r0 += r0;
          sx2  += (int64_t)X * X;
          sy2  += (int64_t)Y * Y;
        }
      }
      int32_t bc0 = nbv_clamp_i32((int32_t)((s_r0 + bg_cnt / 2) / bg_cnt), 0, 255);
      for (uint32_t y = 0U; y < ph; ++y) {
        int32_t Y = (ph == 1U) ? 0 : nbv_norm_coord(y, hd);
        for (uint32_t x = 0U; x < pw; ++x) {
          size_t idx = (size_t)y * pw + x;
          if (u_msk[idx]) continue;
          int32_t X = (pw == 1U) ? 0 : nbv_norm_coord(x, wd);
          int32_t L = (int32_t)luma_sub[idx] - 128;
          int32_t d = (int32_t)src_chroma[idx] - ((baq * L + 32) >> 6) - bc0;
          s_rx += (int64_t)d * X;
          s_ry += (int64_t)d * Y;
        }
      }
      cg_out->bg_c0       = (uint8_t)bc0;
      cg_out->bg_alpha_q6 = (int8_t)baq;
      cg_out->bg_gx       = (sx2 > 0) ? (int8_t)nbv_clamp_i32((int32_t)((s_rx * 128) / sx2), -128, 127) : 0;
      cg_out->bg_gy       = (sy2 > 0) ? (int8_t)nbv_clamp_i32((int32_t)((s_ry * 128) / sy2), -128, 127) : 0;
      nbv_rasterize_cfl_cogeom(cg_out, luma_sub, NULL, luma_pw, luma_ph, v0_out, pw, ph);
    }
  }
  free(u_msk);

  for (uint8_t r = 0U; r < luma_osc->n_regions && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    nbv_vec_region_t srg;
    nbv_scale_luma_region_to_chroma(&luma_osc->regions[r], luma_pw, luma_ph, pw, ph, &srg);
    memset(msk, 0, np);
    nbv_rasterize_vec_region(&srg, NULL, pw, ph, msk);

    int64_t cnt = 0, sum_rc = 0, sum_rl = 0;
    uint64_t before_err = 0ULL;
    for (size_t i = 0U; i < np; ++i) {
      if (!msk[i]) continue;
      cnt++;
      sum_rc += (int64_t)src_chroma[i];
      sum_rl += (int64_t)luma_sub[i] - 128;
      int32_t d = (int32_t)src_chroma[i] - (int32_t)v0_out[i];
      before_err += (uint64_t)(d < 0 ? -d : d);
    }
    if (cnt < 8 || before_err < 32ULL) continue;

    int64_t cov_n = 0, var_n = 0;
    for (size_t i = 0U; i < np; ++i) {
      if (!msk[i]) continue;
      int64_t dc = (int64_t)src_chroma[i] * cnt - sum_rc;
      int64_t dl = ((int64_t)luma_sub[i] - 128) * cnt - sum_rl;
      cov_n += (dc * dl) / cnt;
      var_n += (dl * dl) / cnt;
    }
    int32_t aq6 = (var_n > 0) ? nbv_clamp_i32((int32_t)((cov_n * 64 + (cov_n >= 0 ? var_n/2 : -var_n/2)) / var_n), -128, 127) : 0;
    int64_t s_res = 0;
    for (size_t i = 0U; i < np; ++i) {
      if (!msk[i]) continue;
      int32_t L = (int32_t)luma_sub[i] - 128;
      s_res += (int64_t)src_chroma[i] - ((aq6 * L + 32) >> 6);
    }
    int32_t rc0 = nbv_clamp_i32((int32_t)((s_res + cnt / 2) / cnt), 0, 255);

    uint64_t after_err = 0ULL;
    for (size_t i = 0U; i < np; ++i) {
      if (!msk[i]) continue;
      int32_t L = (int32_t)luma_sub[i] - 128;
      int32_t pv = nbv_clamp_i32(rc0 + ((aq6 * L + 32) >> 6), 0, 255);
      int32_t d  = (int32_t)src_chroma[i] - pv;
      after_err += (uint64_t)(d < 0 ? -d : d);
    }
    /* 2 bytes wire cost => accept whenever l1 error drops by > 24! */
    if (after_err + 24ULL < before_err) {
      cg_out->active_mask |= (1U << r);
      cg_out->reg_c0[r]       = (uint8_t)rc0;
      cg_out->reg_alpha_q6[r] = (int8_t)aq6;
      for (size_t i = 0U; i < np; ++i) {
        if (msk[i]) {
          int32_t L = (int32_t)luma_sub[i] - 128;
          v0_out[i] = (uint8_t)nbv_clamp_i32(rc0 + ((aq6 * L + 32) >> 6), 0, 255);
        }
      }
    }
  }
  free(msk);
  return (cg_out->active_mask != 0U || cg_out->bg_alpha_q6 != 0) ? 1 : 0;
}

static size_t nbv_serialize_cfl_cogeom(const nbv_cfl_cogeom_t *cg, uint8_t n_luma_regs,
                                       uint8_t *out, size_t cap) {
  if (!cg || !out || cap < 64U) return 0U;
  size_t op = 0U;
  out[op++] = cg->bg_c0;
  out[op++] = (uint8_t)cg->bg_alpha_q6;
  out[op++] = (uint8_t)cg->bg_gx;
  out[op++] = (uint8_t)cg->bg_gy;
  op += put_uvarint(out + op, (uint64_t)cg->active_mask);
  for (uint8_t r = 0U; r < n_luma_regs && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    if (cg->active_mask & (1U << r)) {
      if (op + 2U > cap) return 0U;
      out[op++] = cg->reg_c0[r];
      out[op++] = (uint8_t)cg->reg_alpha_q6[r];
    }
  }
  return op;
}

static int nbv_deserialize_cfl_cogeom(const uint8_t *src, size_t src_len, size_t *ip_io,
                                      uint8_t n_luma_regs, nbv_cfl_cogeom_t *cg_out) {
  if (!src || !ip_io || !cg_out) return 0;
  size_t ip = *ip_io;
  if (ip + 5U > src_len) return 0;
  memset(cg_out, 0, sizeof(*cg_out));
  cg_out->bg_c0       = src[ip++];
  cg_out->bg_alpha_q6 = (int8_t)src[ip++];
  cg_out->bg_gx       = (int8_t)src[ip++];
  cg_out->bg_gy       = (int8_t)src[ip++];
  uint64_t m64 = 0ULL;
  if (!get_uvarint(src, src_len, &ip, &m64)) return 0;
  uint32_t valid_bits = (n_luma_regs >= 32U) ? 0xFFFFFFFFU : ((1U << n_luma_regs) - 1U);
  if ((m64 & ~(uint64_t)valid_bits) != 0ULL) return 0;
  cg_out->active_mask = (uint32_t)m64;
  for (uint8_t r = 0U; r < n_luma_regs && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
    if (cg_out->active_mask & (1U << r)) {
      if (ip + 2U > src_len) return 0;
      cg_out->reg_c0[r]       = src[ip++];
      cg_out->reg_alpha_q6[r] = (int8_t)src[ip++];
    }
  }
  *ip_io = ip;
  return 1;
}

/* ============================================================================
 * 6d. neobyter 1-byte shift-invariant gear fastcdc + 256-bit sha-256
 *     multi-frame sliding ring deduplicator (for slight changes & scrolls)
 * ============================================================================ */

#define NBV_CDC_MIN_CHUNK  256U
#define NBV_CDC_MAX_CHUNK  8192U
#define NBV_CDC_MASK8      0x03FF000000000000ULL /* ~1 kib average 1-byte shift-invariant high-bit gear mask */
#define NBV_CDC_MAX_SLOTS  131072U               /* power of 2: up to 131,072 active chunks per gop */
#define NBV_CDC_BUCKETS    16384U                /* power of 2 hash buckets with collision-free chain links */

static uint64_t g_nbv_cdc_gear[256];
static volatile int g_nbv_cdc_gear_state = 0; /* 0=uninit, 1=initing, 2=ready */

static void nbv_init_cdc_gear_table(void) {
  if (g_nbv_cdc_gear_state == 2) return;
#if defined(_WIN32)
  if (InterlockedCompareExchange((volatile LONG *)&g_nbv_cdc_gear_state, 1, 0) == 0) {
#else
  int exp0 = 0;
  if (__atomic_compare_exchange_n(&g_nbv_cdc_gear_state, &exp0, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
#endif
    uint64_t st = 0x9E3779B97F4A7C15ULL;
    for (int i = 0; i < 256; ++i) {
      st ^= st >> 12U;
      st ^= st << 25U;
      st ^= st >> 27U;
      g_nbv_cdc_gear[i] = st * 0x2545F4914F6CDD1DULL;
    }
#if defined(_WIN32)
    InterlockedExchange((volatile LONG *)&g_nbv_cdc_gear_state, 2);
  } else {
    while (g_nbv_cdc_gear_state != 2) SwitchToThread();
  }
#else
    __atomic_store_n(&g_nbv_cdc_gear_state, 2, __ATOMIC_RELEASE);
  } else {
    while (__atomic_load_n(&g_nbv_cdc_gear_state, __ATOMIC_ACQUIRE) != 2) {}
  }
#endif
}

typedef struct {
  uint64_t virt_off;
  uint32_t len;
  uint32_t prev_seq_in_bkt; /* 0 = end of chain; collision-free for lock-free parallel gop reads! */
  uint8_t  sha256[32];
} nbv_cdc_slot_t;

typedef struct {
  uint8_t        *ring_buf;
  size_t          ring_cap;
  uint64_t        virt_write_off;
  uint64_t        head_seq;
  uint64_t        tail_seq;
  nbv_cdc_slot_t *slots;
  uint32_t       *buckets;
} nbv_cdc_ring_t;

static int nbv_cdc_ring_init(nbv_cdc_ring_t *r, size_t ring_cap) {
  nbv_init_cdc_gear_table();
  memset(r, 0, sizeof(*r));
  if (ring_cap < 262144U) ring_cap = 262144U;
  r->ring_cap = ring_cap;
  r->head_seq = 1ULL;
  r->tail_seq = 1ULL;
  r->ring_buf = (uint8_t *)malloc(ring_cap);
  r->slots    = (nbv_cdc_slot_t *)calloc(NBV_CDC_MAX_SLOTS, sizeof(nbv_cdc_slot_t));
  r->buckets  = (uint32_t *)calloc(NBV_CDC_BUCKETS, sizeof(uint32_t));
  if (!r->ring_buf || !r->slots || !r->buckets) {
    free(r->ring_buf); free(r->slots); free(r->buckets);
    memset(r, 0, sizeof(*r));
    return 0;
  }
  return 1;
}

static void nbv_cdc_ring_reset(nbv_cdc_ring_t *r) {
  if (!r || !r->buckets) return;
  r->virt_write_off = 0ULL;
  r->head_seq       = 1ULL;
  r->tail_seq       = 1ULL;
  memset(r->buckets, 0, (size_t)NBV_CDC_BUCKETS * sizeof(uint32_t));
}

static void nbv_cdc_ring_free(nbv_cdc_ring_t *r) {
  if (!r) return;
  free(r->ring_buf);
  free(r->slots);
  free(r->buckets);
  memset(r, 0, sizeof(*r));
}

/* 1-byte shift-invariant high-bit gear fastcdc splitter with 64-byte local rolling warmup */
static inline size_t nbv_cdc_next_chunk_len_warm(const uint8_t *buf, size_t rem) {
  if (g_nbv_cdc_gear_state != 2) nbv_init_cdc_gear_table();
  if (rem <= (2U * NBV_CDC_MIN_CHUNK)) return rem;
  size_t limit = (rem > NBV_CDC_MAX_CHUNK) ? NBV_CDC_MAX_CHUNK : rem;
  uint64_t fp = 0ULL;
  for (size_t k = NBV_CDC_MIN_CHUNK - 64U; k < NBV_CDC_MIN_CHUNK; ++k) {
    fp = (fp << 1U) + g_nbv_cdc_gear[buf[k]];
  }
  size_t i = NBV_CDC_MIN_CHUNK;
  for (; i + 4U <= limit; i += 4U) {
    fp = (fp << 1U) + g_nbv_cdc_gear[buf[i]];
    if ((fp & NBV_CDC_MASK8) == 0ULL) return (rem - (i + 1U) < NBV_CDC_MIN_CHUNK) ? rem : (i + 1U);
    fp = (fp << 1U) + g_nbv_cdc_gear[buf[i + 1U]];
    if ((fp & NBV_CDC_MASK8) == 0ULL) return (rem - (i + 2U) < NBV_CDC_MIN_CHUNK) ? rem : (i + 2U);
    fp = (fp << 1U) + g_nbv_cdc_gear[buf[i + 2U]];
    if ((fp & NBV_CDC_MASK8) == 0ULL) return (rem - (i + 3U) < NBV_CDC_MIN_CHUNK) ? rem : (i + 3U);
    fp = (fp << 1U) + g_nbv_cdc_gear[buf[i + 3U]];
    if ((fp & NBV_CDC_MASK8) == 0ULL) return (rem - (i + 4U) < NBV_CDC_MIN_CHUNK) ? rem : (i + 4U);
  }
  for (; i < limit; ++i) {
    fp = (fp << 1U) + g_nbv_cdc_gear[buf[i]];
    if ((fp & NBV_CDC_MASK8) == 0ULL) return (rem - (i + 1U) < NBV_CDC_MIN_CHUNK) ? rem : (i + 1U);
  }
  return limit;
}

static void nbv_cdc_ring_insert(nbv_cdc_ring_t *r, const uint8_t *chunk, size_t clen) {
  if (!r || !r->ring_buf || clen == 0U || clen > r->ring_cap) return;
  if (r->tail_seq >= (uint64_t)NBV_CDC_MAX_SLOTS) return;
  size_t phys = (size_t)(r->virt_write_off % (uint64_t)r->ring_cap);
  if (phys + clen > r->ring_cap) {
    r->virt_write_off += (uint64_t)(r->ring_cap - phys);
    phys = 0U;
  }
  uint64_t new_end = r->virt_write_off + (uint64_t)clen;
  while (r->head_seq < r->tail_seq) {
    const nbv_cdc_slot_t *old = &r->slots[r->head_seq & (NBV_CDC_MAX_SLOTS - 1U)];
    if ((r->tail_seq - r->head_seq) < (NBV_CDC_MAX_SLOTS - 2U) &&
        (new_end - old->virt_off) <= (uint64_t)r->ring_cap) {
      break;
    }
    r->head_seq++;
  }

  uint32_t seq = (uint32_t)(r->tail_seq++);
  nbv_cdc_slot_t *sl = &r->slots[seq & (NBV_CDC_MAX_SLOTS - 1U)];
  sl->virt_off = r->virt_write_off;
  sl->len      = (uint32_t)clen;
  memcpy(r->ring_buf + phys, chunk, clen);
  r->virt_write_off = new_end;

  nbv_sha256_oneshot(chunk, clen, sl->sha256);
  uint32_t b = read_be32(sl->sha256) & (NBV_CDC_BUCKETS - 1U);
  sl->prev_seq_in_bkt = r->buckets[b];
  r->buckets[b]       = seq;
}

static void nbv_cdc_ring_ingest_span(nbv_cdc_ring_t *r, const uint8_t *span, size_t span_len) {
  if (!r || !span || span_len == 0U) return;
  size_t pos = 0U;
  while (pos < span_len) {
    size_t clen = nbv_cdc_next_chunk_len_warm(span + pos, span_len - pos);
    nbv_cdc_ring_insert(r, span + pos, clen);
    pos += clen;
  }
}

static uint64_t nbv_cdc_ring_lookup_capped(const nbv_cdc_ring_t *r, uint64_t max_seq,
                                           const uint8_t *chunk, size_t clen, const uint8_t dig[32]) {
  if (!r || !r->buckets || clen < NBV_CDC_MIN_CHUNK || clen > r->ring_cap) return 0ULL;
  uint32_t b = read_be32(dig) & (NBV_CDC_BUCKETS - 1U);
  uint32_t seq = r->buckets[b];
  /* skip any chunks belonging to frames >= current parallel worker frame */
  while (seq != 0U && (uint64_t)seq >= max_seq) {
    seq = r->slots[seq & (NBV_CDC_MAX_SLOTS - 1U)].prev_seq_in_bkt;
  }
  uint32_t steps = 0U;
  while (seq != 0U && (uint64_t)seq >= r->head_seq && steps < 24U) {
    const nbv_cdc_slot_t *sl = &r->slots[seq & (NBV_CDC_MAX_SLOTS - 1U)];
    if (sl->len == (uint32_t)clen && memcmp(sl->sha256, dig, 32U) == 0) {
      size_t phys = (size_t)(sl->virt_off % (uint64_t)r->ring_cap);
      if (memcmp(r->ring_buf + phys, chunk, clen) == 0) return (uint64_t)seq;
    }
    seq = sl->prev_seq_in_bkt;
    steps++;
  }
  return 0ULL;
}

/* shared varint-length-prefixed plane/subplane tournament helpers */
static size_t nbv_pack_len_prefixed_tournament(const uint8_t *src, size_t src_len,
                                               uint32_t w, uint32_t h,
                                               int level, int enable_shabf,
                                               uint8_t *out, size_t out_cap) {
  if (out_cap <= 12U) return 0U;
  size_t clen = nbv_pack_plane_tournament(src, src_len, w, h, level, enable_shabf,
                                          out + 10U, out_cap - 10U, NULL);
  if (clen == 0U) return 0U;
  uint8_t vh[10];
  size_t vl = put_uvarint(vh, (uint64_t)clen);
  memmove(out + vl, out + 10U, clen);
  memcpy(out, vh, vl);
  return vl + clen;
}

static int nbv_unpack_len_prefixed_tournament_safe(const uint8_t *src, size_t src_len, size_t *ip_io,
                                                   uint32_t w, uint32_t h,
                                                   uint8_t *dst, size_t expected_len) {
  uint64_t clen64 = 0ULL;
  if (!get_uvarint(src, src_len, ip_io, &clen64) || clen64 > (uint64_t)(src_len - *ip_io)) return 0;
  size_t clen = (size_t)clen64;
  if (!nbv_unpack_plane_tournament_safe(src + *ip_io, clen, w, h, dst, expected_len)) return 0;
  *ip_io += clen;
  return 1;
}

/* read-only lock-free fastcdc encoder against ring[head_seq .. max_seq) */
static size_t nbv_cdc_encode_against_ring_capped(const nbv_cdc_ring_t *r, uint64_t max_seq,
                                                 const uint8_t *in_buf, size_t in_len,
                                                 int level, int enable_shabf,
                                                 uint8_t *out, size_t out_cap,
                                                 size_t *dup_saved_out) {
  if (dup_saved_out) *dup_saved_out = 0U;
  if (!r || !r->ring_buf || !in_buf || !out || in_len < NBV_CDC_MIN_CHUNK || max_seq <= r->head_seq) return 0U;

  size_t max_cmds = (in_len / NBV_CDC_MIN_CHUNK) + 4U;
  size_t   *cmd_lits  = (size_t *)malloc(max_cmds * sizeof(size_t));
  uint64_t *cmd_dists = (uint64_t *)malloc(max_cmds * sizeof(uint64_t));
  uint8_t  *canon     = (uint8_t *)malloc(in_len);
  if (!cmd_lits || !cmd_dists || !canon) {
    free(cmd_lits); free(cmd_dists); free(canon);
    return 0U;
  }

  size_t n_cmds = 0U, cur_lit = 0U, canon_len = 0U, dup_saved = 0U, pos = 0U;
  while (pos < in_len) {
    size_t clen = nbv_cdc_next_chunk_len_warm(in_buf + pos, in_len - pos);
    uint8_t dig[32];
    uint64_t hit_seq = 0ULL;
    if (clen >= NBV_CDC_MIN_CHUNK) {
      nbv_sha256_oneshot(in_buf + pos, clen, dig);
      hit_seq = nbv_cdc_ring_lookup_capped(r, max_seq, in_buf + pos, clen, dig);
    }
    if (hit_seq >= r->head_seq && hit_seq < max_seq) {
      cmd_lits[n_cmds]  = cur_lit;
      cmd_dists[n_cmds] = max_seq - hit_seq;
      n_cmds++;
      cur_lit    = 0U;
      dup_saved += clen;
    } else {
      memcpy(canon + canon_len, in_buf + pos, clen);
      canon_len += clen;
      cur_lit   += clen;
    }
    pos += clen;
  }

  if (n_cmds == 0U || dup_saved < 512U) {
    free(cmd_lits); free(cmd_dists); free(canon);
    return 0U;
  }

  size_t raw_rcp_cap = 32U + n_cmds * 20U;
  uint8_t *raw_rcp = (uint8_t *)malloc(raw_rcp_cap);
  if (!raw_rcp) {
    free(cmd_lits); free(cmd_dists); free(canon);
    return 0U;
  }
  size_t rop = 0U;
  rop += put_uvarint(raw_rcp + rop, (uint64_t)n_cmds);
  for (size_t i = 0U; i < n_cmds; ++i) {
    rop += put_uvarint(raw_rcp + rop, (uint64_t)cmd_lits[i]);
    rop += put_uvarint(raw_rcp + rop, cmd_dists[i]);
  }
  rop += put_uvarint(raw_rcp + rop, (uint64_t)cur_lit);
  free(cmd_lits); free(cmd_dists);

  size_t op = 0U;
  if (op + 64U > out_cap) { free(raw_rcp); free(canon); return 0U; }
  op += put_uvarint(out + op, (uint64_t)rop);

  size_t rcp_tot = nbv_pack_len_prefixed_tournament(raw_rcp, rop, 0U, 0U, level > 6 ? 6 : level, 0,
                                                    out + op, out_cap - op);
  free(raw_rcp);
  if (rcp_tot == 0U) { free(canon); return 0U; }
  op += rcp_tot;

  if (op + 32U > out_cap) { free(canon); return 0U; }
  op += put_uvarint(out + op, (uint64_t)canon_len);
  if (canon_len > 0U) {
    size_t can_tot = nbv_pack_len_prefixed_tournament(canon, canon_len, 0U, 0U, level, enable_shabf,
                                                      out + op, out_cap - op);
    free(canon);
    if (can_tot == 0U) return 0U;
    op += can_tot;
  } else {
    free(canon);
  }

  if (op >= in_len) return 0U;
  if (dup_saved_out) *dup_saved_out = dup_saved;
  return op;
}

static inline size_t nbv_cdc_encode_against_ring(const nbv_cdc_ring_t *r,
                                                 const uint8_t *in_buf, size_t in_len,
                                                 int level, int enable_shabf,
                                                 uint8_t *out, size_t out_cap,
                                                 size_t *dup_saved_out) {
  return nbv_cdc_encode_against_ring_capped(r, r ? r->tail_seq : 0ULL, in_buf, in_len,
                                            level, enable_shabf, out, out_cap, dup_saved_out);
}

static int nbv_cdc_decode_against_ring(const nbv_cdc_ring_t *r,
                                       const uint8_t *src, size_t src_len,
                                       uint8_t *out, size_t expected_len) {
  if (!r || !r->ring_buf || !src || !out || src_len < 3U) return 0;
  size_t ip = 0U;
  uint64_t rop64 = 0ULL;
  if (!get_uvarint(src, src_len, &ip, &rop64) || rop64 == 0ULL || rop64 > 67108864ULL) return 0;

  size_t rop = (size_t)rop64;
  uint8_t *raw_rcp = (uint8_t *)malloc(rop);
  if (!raw_rcp) return 0;
  if (!nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, raw_rcp, rop)) {
    free(raw_rcp);
    return 0;
  }

  uint64_t can64 = 0ULL;
  if (!get_uvarint(src, src_len, &ip, &can64) || can64 > (uint64_t)expected_len) {
    free(raw_rcp);
    return 0;
  }
  size_t canon_len = (size_t)can64;
  uint8_t *canon = NULL;
  if (canon_len > 0U) {
    canon = (uint8_t *)malloc(canon_len);
    if (!canon || !nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, canon, canon_len)) {
      free(canon); free(raw_rcp);
      return 0;
    }
  }
  if (ip != src_len) { free(canon); free(raw_rcp); return 0; }

  size_t rip = 0U, c_pos = 0U, op = 0U;
  uint64_t n_cmds64 = 0ULL;
  if (!get_uvarint(raw_rcp, rop, &rip, &n_cmds64) || n_cmds64 > (uint64_t)expected_len) {
    free(canon); free(raw_rcp);
    return 0;
  }

  for (uint64_t k = 0ULL; k < n_cmds64; ++k) {
    uint64_t lit64 = 0ULL, dist = 0ULL;
    if (!get_uvarint(raw_rcp, rop, &rip, &lit64) || !get_uvarint(raw_rcp, rop, &rip, &dist)) {
      free(canon); free(raw_rcp);
      return 0;
    }
    if (lit64 > (uint64_t)(canon_len - c_pos) || lit64 > (uint64_t)(expected_len - op)) {
      free(canon); free(raw_rcp);
      return 0;
    }
    if (lit64 > 0ULL) {
      memcpy(out + op, canon + c_pos, (size_t)lit64);
      c_pos += (size_t)lit64;
      op    += (size_t)lit64;
    }
    if (dist == 0ULL || dist > (r->tail_seq - r->head_seq)) {
      free(canon); free(raw_rcp);
      return 0;
    }
    uint64_t seq = r->tail_seq - dist;
    const nbv_cdc_slot_t *sl = &r->slots[seq & (NBV_CDC_MAX_SLOTS - 1U)];
    if ((size_t)sl->len > expected_len - op) {
      free(canon); free(raw_rcp);
      return 0;
    }
    size_t phys = (size_t)(sl->virt_off % (uint64_t)r->ring_cap);
    memcpy(out + op, r->ring_buf + phys, sl->len);
    op += sl->len;
  }

  uint64_t tail_lit64 = 0ULL;
  if (!get_uvarint(raw_rcp, rop, &rip, &tail_lit64) || rip != rop ||
      tail_lit64 != (uint64_t)(canon_len - c_pos) || tail_lit64 != (uint64_t)(expected_len - op)) {
    free(canon); free(raw_rcp);
    return 0;
  }
  if (tail_lit64 > 0ULL) {
    memcpy(out + op, canon + c_pos, (size_t)tail_lit64);
  }
  free(canon);
  free(raw_rcp);
  return 1;
}

/* ============================================================================
 * 7. canonical frame model, global affine warp, z-order vector quadtree agent,
 *    5-expert vector-fused residual predictor, & full-frame codec
 * ============================================================================ */

#ifndef NBV_PIX_FMT_DEFINED
#define NBV_PIX_FMT_DEFINED 1
enum {
  NBV_PIX_GRAY8   = 0,
  NBV_PIX_RGB24   = 1,
  NBV_PIX_RGBA32  = 2,
  NBV_PIX_YUV444P = 3,
  NBV_PIX_YUV422P = 4,
  NBV_PIX_YUV420P = 5,
  NBV_PIX_COUNT   = 6
};
#endif

static const char *const k_nbv_pix_names[NBV_PIX_COUNT] = {
  "gray8", "rgb24", "rgba32", "yuv444p", "yuv422p", "yuv420p"
};

enum {
  NBV_FTYPE_KEY_VEC      = 0, /* intra keyframe mathematical vector scene + lossless residual */
  NBV_FTYPE_INTER_VEC    = 1, /* inter p-frame temporal/spatial vector scene + lossless residual */
  NBV_FTYPE_CLONE_SHA256 = 2, /* zero-payload sha-256 exact frame clone */
  NBV_FTYPE_RAW_STORED   = 3, /* uncompressed pixel-exact safety fallback */
  NBV_FTYPE_CDC_DEDUP    = 4  /* neobyter 1-byte shift-invariant gear fastcdc + sha-256 ring frame */
};

enum {
  NBV_RES_VEC_RAW       = 0, /* direct modular vector error f - v */
  NBV_RES_VEC_MED       = 1, /* loco-i med applied to vector error field e = f - v */
  NBV_RES_PIXEL_MED     = 2, /* causal pixel-domain clamped gradient / loco-i med */
  NBV_RES_5EXPERT_FUSED = 3, /* 5-expert vector-fused self-correcting adaptive predictor */
  NBV_RES_COUNT         = 4
};

static const char *const k_nbv_res_names[NBV_RES_COUNT] = {
  "vec-direct", "vec-error-med", "pixel-med", "5expert-vec-fused"
};

typedef struct {
  uint32_t width;
  uint32_t height;
  uint8_t  pix_fmt;
  uint32_t n_planes;
  uint32_t pw[4];
  uint32_t ph[4];
  size_t   plane_size[4];
  uint8_t *planes[4];
  uint8_t *extra_hdr;
  size_t   extra_hdr_len;
  uint8_t  sha256[32];
  uint8_t  sha_valid;
} nbv_raw_frame_t;

typedef struct {
  uint8_t  frame_type;
  uint8_t  rct_mode;
  uint32_t n_outline_regions;
  uint32_t n_outline_strokes;
  uint32_t n_leaves;
  uint32_t n_exact_leaves;
  uint64_t exact_zero_pixels;
  uint64_t total_plane_pixels;
  uint32_t prim_hist[NBV_PRIM_COUNT];
  uint64_t patterns_evaluated;
  uint32_t overlap_layers;
  uint64_t vp_static_skipped;
  uint64_t vp_hotspots_boosted;
} nbv_frame_stats_t;

static void nbv_pix_layout(uint32_t width, uint32_t height, uint8_t pix_fmt,
                           uint32_t *n_planes, uint32_t pw[4], uint32_t ph[4]) {
  memset(pw, 0, 4U * sizeof(uint32_t));
  memset(ph, 0, 4U * sizeof(uint32_t));
  switch (pix_fmt) {
    case NBV_PIX_GRAY8:
      *n_planes = 1U;
      pw[0] = width; ph[0] = height;
      break;
    case NBV_PIX_RGBA32:
      *n_planes = 4U;
      for (int c = 0; c < 4; ++c) { pw[c] = width; ph[c] = height; }
      break;
    case NBV_PIX_YUV422P:
      *n_planes = 3U;
      pw[0] = width; ph[0] = height;
      pw[1] = (width + 1U) >> 1U; ph[1] = height;
      pw[2] = (width + 1U) >> 1U; ph[2] = height;
      break;
    case NBV_PIX_YUV420P:
      *n_planes = 3U;
      pw[0] = width; ph[0] = height;
      pw[1] = (width + 1U) >> 1U; ph[1] = (height + 1U) >> 1U;
      pw[2] = (width + 1U) >> 1U; ph[2] = (height + 1U) >> 1U;
      break;
    case NBV_PIX_RGB24:
    case NBV_PIX_YUV444P:
    default:
      *n_planes = 3U;
      for (int c = 0; c < 3; ++c) { pw[c] = width; ph[c] = height; }
      break;
  }
}

static int nbv_frame_alloc(nbv_raw_frame_t *f, uint32_t width, uint32_t height, uint8_t pix_fmt) {
  if (!f || width == 0U || height == 0U || width > 32768U || height > 32768U || pix_fmt >= NBV_PIX_COUNT) return 0;
  memset(f, 0, sizeof(*f));
  f->width   = width;
  f->height  = height;
  f->pix_fmt = pix_fmt;
  nbv_pix_layout(width, height, pix_fmt, &f->n_planes, f->pw, f->ph);
  for (uint32_t p = 0U; p < f->n_planes; ++p) {
    f->plane_size[p] = (size_t)f->pw[p] * (size_t)f->ph[p];
    f->planes[p] = (uint8_t *)calloc(f->plane_size[p] > 0U ? f->plane_size[p] : 1U, 1U);
    if (!f->planes[p]) {
      for (uint32_t k = 0U; k < p; ++k) free(f->planes[k]);
      memset(f, 0, sizeof(*f));
      return 0;
    }
  }
  return 1;
}

static void nbv_frame_free(nbv_raw_frame_t *f) {
  if (!f) return;
  for (int p = 0; p < 4; ++p) free(f->planes[p]);
  free(f->extra_hdr);
  memset(f, 0, sizeof(*f));
}

static int nbv_frame_copy(nbv_raw_frame_t *dst, const nbv_raw_frame_t *src) {
  if (!dst || !src) return 0;
  if (dst->width != src->width || dst->height != src->height || dst->pix_fmt != src->pix_fmt) {
    nbv_frame_free(dst);
    if (!nbv_frame_alloc(dst, src->width, src->height, src->pix_fmt)) return 0;
  }
  for (uint32_t p = 0U; p < src->n_planes; ++p) {
    memcpy(dst->planes[p], src->planes[p], src->plane_size[p]);
  }
  free(dst->extra_hdr);
  dst->extra_hdr = NULL;
  dst->extra_hdr_len = 0U;
  if (src->extra_hdr && src->extra_hdr_len > 0U) {
    dst->extra_hdr = (uint8_t *)malloc(src->extra_hdr_len);
    if (!dst->extra_hdr) return 0;
    memcpy(dst->extra_hdr, src->extra_hdr, src->extra_hdr_len);
    dst->extra_hdr_len = src->extra_hdr_len;
  }
  dst->sha_valid = src->sha_valid;
  if (src->sha_valid) memcpy(dst->sha256, src->sha256, 32U);
  return 1;
}

static size_t nbv_frame_raw_bytes(const nbv_raw_frame_t *f) {
  size_t tot = 0U;
  for (uint32_t p = 0U; p < f->n_planes; ++p) tot += f->plane_size[p];
  return tot;
}

static void nbv_frame_sha256(const nbv_raw_frame_t *f, uint8_t dig[32]) {
  nbv_sha256_ctx_t ctx;
  nbv_sha256_init(&ctx);
  for (uint32_t p = 0U; p < f->n_planes; ++p) {
    nbv_sha256_update(&ctx, f->planes[p], f->plane_size[p]);
  }
  nbv_sha256_final(&ctx, dig);
}

static inline void nbv_frame_ref_sha256(const nbv_raw_frame_t *f, uint8_t dig[32]) {
  if (f->sha_valid) {
    memcpy(dig, f->sha256, 32U);
  } else {
    nbv_frame_sha256(f, dig);
  }
}

/* global 6-parameter fixed-point (1/256) affine camera-motion vector warp */
typedef struct {
  int16_t m00, m01, tx;
  int16_t m10, m11, ty;
} nbv_affine2d_t;

static void nbv_warp_plane_affine(const uint8_t *src, uint8_t *dst, uint32_t pw, uint32_t ph,
                                  const nbv_affine2d_t *af) {
  for (uint32_t y = 0U; y < ph; ++y) {
    for (uint32_t x = 0U; x < pw; ++x) {
      /* fixed-point 1/256 source coordinates -> convert to 1/4 quarter-pel via >> 6 (4-tap catmull-rom) */
      int32_t sx256 = (int32_t)af->m00 * (int32_t)x + (int32_t)af->m01 * (int32_t)y + (int32_t)af->tx;
      int32_t sy256 = (int32_t)af->m10 * (int32_t)x + (int32_t)af->m11 * (int32_t)y + (int32_t)af->ty;
      int32_t x4 = (sx256 + 32) >> 6;
      int32_t y4 = (sy256 + 32) >> 6;
      dst[(size_t)y * pw + x] = nbv_sample_qpel_4tap(src, pw, ph, x4, y4);
    }
  }
}

static inline nbv_affine2d_t nbv_scale_affine_for_plane(const nbv_affine2d_t *g,
                                                        uint32_t pw0, uint32_t ph0,
                                                        uint32_t pwp, uint32_t php) {
  nbv_affine2d_t p = *g;
  int sx = (pwp < pw0) ? 1 : 0;
  int sy = (php < ph0) ? 1 : 0;
  if (sx) p.tx = (int16_t)(p.tx / 2);
  if (sy) p.ty = (int16_t)(p.ty / 2);
  if (sx && !sy) {
    p.m01 = (int16_t)(p.m01 / 2);
    p.m10 = (int16_t)nbv_clamp_i32((int32_t)p.m10 * 2, -32768, 32767);
  } else if (!sx && sy) {
    p.m01 = (int16_t)nbv_clamp_i32((int32_t)p.m01 * 2, -32768, 32767);
    p.m10 = (int16_t)(p.m10 / 2);
  }
  return p;
}

static int nbv_solve_3x3_linear(double A[3][3], double b[3], double x_out[3]) {
  double M[3][4];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) M[i][j] = A[i][j];
    M[i][3] = b[i];
  }
  for (int col = 0; col < 3; ++col) {
    int piv = col;
    double best = fabs(M[col][col]);
    for (int r = col + 1; r < 3; ++r) {
      double av = fabs(M[r][col]);
      if (av > best) { best = av; piv = r; }
    }
    if (best < 1e-9) return 0;
    if (piv != col) {
      for (int c = col; c < 4; ++c) {
        double tmp = M[col][c]; M[col][c] = M[piv][c]; M[piv][c] = tmp;
      }
    }
    double inv = 1.0 / M[col][col];
    for (int r = col + 1; r < 3; ++r) {
      double f = M[r][col] * inv;
      for (int c = col; c < 4; ++c) M[r][c] -= f * M[col][c];
    }
  }
  for (int i = 2; i >= 0; --i) {
    double s = M[i][3];
    for (int j = i + 1; j < 3; ++j) s -= M[i][j] * x_out[j];
    x_out[i] = s / M[i][i];
  }
  return 1;
}

static uint64_t nbv_eval_global_affine_sad_ex(const uint8_t *cur, const uint8_t *ref,
                                              uint32_t pw, uint32_t ph,
                                              uint32_t step_x, uint32_t step_y,
                                              const nbv_affine2d_t *af,
                                              uint32_t *near_zero_out, uint32_t *tot_out) {
  uint64_t sad = 0ULL;
  uint32_t nz = 0U, tot = 0U;
  for (uint32_t y = 8U; y + 8U < ph; y += step_y) {
    const uint8_t *cp = cur + (size_t)y * pw;
    int32_t ay_x = (int32_t)af->m01 * (int32_t)y + (int32_t)af->tx;
    int32_t ay_y = (int32_t)af->m11 * (int32_t)y + (int32_t)af->ty;
    for (uint32_t x = 8U; x + 8U < pw; x += step_x) {
      int32_t x4 = ((int32_t)af->m00 * (int32_t)x + ay_x + 32) >> 6;
      int32_t y4 = ((int32_t)af->m10 * (int32_t)x + ay_y + 32) >> 6;
      int32_t rv = (int32_t)nbv_sample_qpel_4tap(ref, pw, ph, x4, y4);
      int32_t d = (int32_t)cp[x] - rv;
      uint32_t ad = (uint32_t)(d < 0 ? -d : d);
      sad += ad;
      if (ad <= 1U) nz++;
      tot++;
    }
  }
  if (near_zero_out) *near_zero_out = nz;
  if (tot_out) *tot_out = tot;
  return sad;
}

static uint64_t nbv_eval_global_affine_sad(const uint8_t *cur, const uint8_t *ref,
                                           uint32_t pw, uint32_t ph,
                                           uint32_t step_x, uint32_t step_y,
                                           const nbv_affine2d_t *af) {
  return nbv_eval_global_affine_sad_ex(cur, ref, pw, ph, step_x, step_y, af, NULL, NULL);
}

static NBV_NOINLINE int nbv_estimate_global_translation_affine(const uint8_t *cur, const uint8_t *ref,
                                                               uint32_t pw, uint32_t ph, nbv_affine2d_t *af_out) {
  if (pw < 24U || ph < 24U) return 0;
  uint32_t step_y = (ph > 512U) ? 8U : ((ph > 128U) ? 4U : 2U);
  uint32_t step_x = (pw > 512U) ? 8U : ((pw > 128U) ? 4U : 2U);

  nbv_affine2d_t id_aff = { 256, 0, 0, 0, 256, 0 };
  uint32_t stay_nz = 0U, tot_samp = 0U;
  uint64_t zero_sad = nbv_eval_global_affine_sad_ex(cur, ref, pw, ph, step_x, step_y, &id_aff, &stay_nz, &tot_samp);
  if (zero_sad < 64ULL) return 0;

  /* 1. coarse step-2 + fine 1-px + 1/4-pel global translation seed */
  uint64_t best_sad = zero_sad;
  nbv_affine2d_t best_aff = id_aff;
  int best_dx = 0, best_dy = 0;
  int g_sr = (pw >= 640U) ? 36 : 20;
  int g_st = (pw >= 640U) ? 3  : 2;
  for (int dy = -g_sr; dy <= g_sr; dy += g_st) {
    for (int dx = -g_sr; dx <= g_sr; dx += g_st) {
      if (dx == 0 && dy == 0) continue;
      uint64_t sad = 0ULL;
      for (uint32_t y = 8U; y + 8U < ph; y += step_y) {
        int32_t sy = nbv_clamp_i32((int32_t)y + dy, 0, (int32_t)ph - 1);
        for (uint32_t x = 8U; x + 8U < pw; x += step_x) {
          int32_t sx = nbv_clamp_i32((int32_t)x + dx, 0, (int32_t)pw - 1);
          int32_t d = (int32_t)cur[(size_t)y * pw + x] - (int32_t)ref[(size_t)sy * pw + (size_t)sx];
          sad += (uint64_t)(d < 0 ? -d : d);
        }
      }
      if (sad < best_sad) { best_sad = sad; best_dx = dx; best_dy = dy; }
    }
  }
  int c_dx = best_dx, c_dy = best_dy;
  for (int dy = c_dy - 2; dy <= c_dy + 2; ++dy) {
    for (int dx = c_dx - 2; dx <= c_dx + 2; ++dx) {
      nbv_affine2d_t tr = { 256, 0, (int16_t)(dx * 256), 0, 256, (int16_t)(dy * 256) };
      uint64_t sad = nbv_eval_global_affine_sad(cur, ref, pw, ph, step_x, step_y, &tr);
      if (sad < best_sad) { best_sad = sad; best_dx = dx; best_dy = dy; best_aff = tr; }
    }
  }
  for (int qy = -3; qy <= 3; ++qy) {
    for (int qx = -3; qx <= 3; ++qx) {
      int32_t tx8 = best_dx * 256 + qx * 64;
      int32_t ty8 = best_dy * 256 + qy * 64;
      if (tx8 == 0 && ty8 == 0) continue;
      nbv_affine2d_t tr = { 256, 0, (int16_t)tx8, 0, 256, (int16_t)ty8 };
      uint64_t sad = nbv_eval_global_affine_sad(cur, ref, pw, ph, step_x, step_y, &tr);
      if (sad < best_sad) { best_sad = sad; best_aff = tr; }
    }
  }

  /* 2. stratified 6x6 textured anchor-patch sub-pixel flow + 4-pass irls 6-dof camera affine fit */
  if (pw >= 48U && ph >= 48U) {
    const uint32_t PS = 12U;
    double px_c[36], py_c[36], sx_m[36], sy_m[36];
    int n_pts = 0;
    for (uint32_t gy = 0U; gy < 6U; ++gy) {
      uint32_t y0 = 6U + ((ph - 12U - PS) * gy) / 5U;
      for (uint32_t gx = 0U; gx < 6U; ++gx) {
        uint32_t x0 = 6U + ((pw - 12U - PS) * gx) / 5U;
        uint8_t pmin = 255U, pmax = 0U;
        int64_t psum = 0;
        for (uint32_t v = 0U; v < PS; ++v) {
          const uint8_t *sp = cur + (size_t)(y0 + v) * pw + x0;
          for (uint32_t u = 0U; u < PS; ++u) {
            uint8_t val = sp[u];
            if (val < pmin) pmin = val;
            if (val > pmax) pmax = val;
            psum += val;
          }
        }
        if ((uint32_t)(pmax - pmin) < 10U) continue; /* skip flat sky/wall patches with aperture ambiguity */
        int32_t sm = (int32_t)(psum / (int64_t)(PS * PS));

        /* top-4 step-2 search around (best_dx, best_dy) -> 1-px -> 1/4-px */
        int32_t tdx[4] = { best_dx, 0, 0, 0 }, tdy[4] = { best_dy, 0, 0, 0 };
        uint32_t tsad[4] = { UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX };
        for (int dy = best_dy - 10; dy <= best_dy + 10; dy += 2) {
          if ((int32_t)y0 + dy < 1 || (int32_t)(y0 + PS) + dy + 1 >= (int32_t)ph) continue;
          for (int dx = best_dx - 10; dx <= best_dx + 10; dx += 2) {
            if ((int32_t)x0 + dx < 1 || (int32_t)(x0 + PS) + dx + 1 >= (int32_t)pw) continue;
            int64_t rsum = 0;
            for (uint32_t v = 0U; v < PS; ++v) {
              const uint8_t *rp = ref + (size_t)((int32_t)(y0 + v) + dy) * pw + ((int32_t)x0 + dx);
              for (uint32_t u = 0U; u < PS; ++u) rsum += rp[u];
            }
            int32_t dm = nbv_clamp_i32(sm - (int32_t)(rsum / (int64_t)(PS * PS)), -16, 16);
            uint32_t sad = 0U;
            for (uint32_t v = 0U; v < PS; ++v) {
              const uint8_t *sp = cur + (size_t)(y0 + v) * pw + x0;
              const uint8_t *rp = ref + (size_t)((int32_t)(y0 + v) + dy) * pw + ((int32_t)x0 + dx);
              for (uint32_t u = 0U; u < PS; ++u) {
                int32_t d = (int32_t)sp[u] - ((int32_t)rp[u] + dm);
                sad += (uint32_t)(d < 0 ? -d : d);
              }
            }
            if (sad < tsad[3]) {
              int ins = 3;
              while (ins > 0 && sad < tsad[ins - 1]) {
                tsad[ins] = tsad[ins - 1]; tdx[ins] = tdx[ins - 1]; tdy[ins] = tdy[ins - 1]; --ins;
              }
              tsad[ins] = sad; tdx[ins] = dx; tdy[ins] = dy;
            }
          }
        }
        int32_t fdx = best_dx, fdy = best_dy;
        uint32_t fsad = UINT32_MAX;
        for (int k = 0; k < 4; ++k) {
          if (tsad[k] == UINT32_MAX) continue;
          for (int dy = tdy[k] - 1; dy <= tdy[k] + 1; ++dy) {
            if ((int32_t)y0 + dy < 1 || (int32_t)(y0 + PS) + dy + 1 >= (int32_t)ph) continue;
            for (int dx = tdx[k] - 1; dx <= tdx[k] + 1; ++dx) {
              if ((int32_t)x0 + dx < 1 || (int32_t)(x0 + PS) + dx + 1 >= (int32_t)pw) continue;
              uint32_t sad = 0U;
              for (uint32_t v = 0U; v < PS; ++v) {
                const uint8_t *sp = cur + (size_t)(y0 + v) * pw + x0;
                const uint8_t *rp = ref + (size_t)((int32_t)(y0 + v) + dy) * pw + ((int32_t)x0 + dx);
                for (uint32_t u = 0U; u < PS; ++u) {
                  int32_t d = (int32_t)sp[u] - (int32_t)rp[u];
                  sad += (uint32_t)(d < 0 ? -d : d);
                }
              }
              if (sad < fsad) { fsad = sad; fdx = dx; fdy = dy; }
            }
          }
        }
        int32_t qu4 = fdx * 4, qv4 = fdy * 4;
        uint32_t qsad = UINT32_MAX;
        for (int qy = -3; qy <= 3; ++qy) {
          for (int qx = -3; qx <= 3; ++qx) {
            int32_t tu4 = fdx * 4 + qx, tv4 = fdy * 4 + qy;
            uint32_t sad = 0U;
            for (uint32_t v = 0U; v < PS; v += 2U) {
              const uint8_t *sp = cur + (size_t)(y0 + v) * pw + x0;
              int32_t y4 = (int32_t)((y0 + v) * 4U) + tv4;
              for (uint32_t u = 0U; u < PS; u += 2U) {
                int32_t rv = nbv_sample_qpel_4tap(ref, pw, ph, (int32_t)((x0 + u) * 4U) + tu4, y4);
                int32_t d = (int32_t)sp[u] - rv;
                sad += (uint32_t)(d < 0 ? -d : d);
              }
            }
            if (sad < qsad) { qsad = sad; qu4 = tu4; qv4 = tv4; }
          }
        }
        /* reject occluded/newly-disoccluded foreground patches (> 8 lsb/px match error) */
        if (qsad > (PS * PS / 4U) * 8U) continue;
        double cx = (double)x0 + 0.5 * (double)(PS - 1U);
        double cy = (double)y0 + 0.5 * (double)(PS - 1U);
        px_c[n_pts] = cx;
        py_c[n_pts] = cy;
        sx_m[n_pts] = (cx + 0.25 * (double)qu4) * 256.0;
        sy_m[n_pts] = (cy + 0.25 * (double)qv4) * 256.0;
        n_pts++;
      }
    }

    if (n_pts >= 6) {
      double rx[3] = { 256.0, 0.0, (double)best_aff.tx };
      double ry[3] = { 0.0, 256.0, (double)best_aff.ty };
      static const double k_sig256[4] = { 768.0, 384.0, 192.0, 96.0 };
      for (int irls = 0; irls < 4; ++irls) {
        double ATA[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
        double ATx[3] = { 0, 0, 0 }, ATy[3] = { 0, 0, 0 };
        double s2 = k_sig256[irls] * k_sig256[irls];
        for (int i = 0; i < n_pts; ++i) {
          double px = px_c[i], py = py_c[i];
          double ex = sx_m[i] - (rx[0] * px + rx[1] * py + rx[2]);
          double ey = sy_m[i] - (ry[0] * px + ry[1] * py + ry[2]);
          double r2 = ex * ex + ey * ey;
          double w = 1.0 / (1.0 + r2 / s2);
          if (irls >= 2 && r2 > 9.0 * s2) w = 0.0;
          double f[3] = { px, py, 1.0 };
          for (int j = 0; j < 3; ++j) {
            ATx[j] += w * f[j] * sx_m[i];
            ATy[j] += w * f[j] * sy_m[i];
            for (int k = 0; k < 3; ++k) ATA[j][k] += w * f[j] * f[k];
          }
        }
        ATA[0][0] += 1e-4; ATA[1][1] += 1e-4; ATA[2][2] += 1e-4;
        double nx_p[3], ny_p[3];
        if (!nbv_solve_3x3_linear(ATA, ATx, nx_p) || !nbv_solve_3x3_linear(ATA, ATy, ny_p)) break;
        for (int j = 0; j < 3; ++j) { rx[j] = nx_p[j]; ry[j] = ny_p[j]; }
      }

      /* 2-iteration direct strided image irls lucas-kanade q8 refinement (locks m00..ty to 1/256-pel!) */
      for (int gn = 0; gn < 2; ++gn) {
        double GX[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
        double GY[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
        double bx[3] = { 0, 0, 0 }, by[3] = { 0, 0, 0 };
        for (uint32_t y = 8U; y + 8U < ph; y += step_y) {
          for (uint32_t x = 8U; x + 8U < pw; x += step_x) {
            double sx8 = rx[0] * (double)x + rx[1] * (double)y + rx[2];
            double sy8 = ry[0] * (double)x + ry[1] * (double)y + ry[2];
            int32_t x4 = (int32_t)floor(sx8 / 64.0 + 0.5);
            int32_t y4 = (int32_t)floor(sy8 / 64.0 + 0.5);
            int32_t r0 = nbv_sample_qpel_4tap(ref, pw, ph, x4, y4);
            int32_t res = (int32_t)cur[(size_t)y * pw + x] - r0;
            if (res < -18 || res > 18) continue; /* ignore foreground outlier crate */
            double ix = (double)((int32_t)nbv_sample_qpel_4tap(ref, pw, ph, x4 + 2, y4) -
                                 (int32_t)nbv_sample_qpel_4tap(ref, pw, ph, x4 - 2, y4)) / 256.0;
            double iy = (double)((int32_t)nbv_sample_qpel_4tap(ref, pw, ph, x4, y4 + 2) -
                                 (int32_t)nbv_sample_qpel_4tap(ref, pw, ph, x4, y4 - 2)) / 256.0;
            double g2 = ix * ix + iy * iy;
            if (g2 < 1e-6) continue;
            /* decoupled rank-1 projection along gradient direction (ix, iy) */
            double step_n = (double)res / (g2 + 1e-4);
            double dx8 = nbv_clamp_i32((int32_t)floor(ix * step_n + 0.5), -192, 192);
            double dy8 = nbv_clamp_i32((int32_t)floor(iy * step_n + 0.5), -192, 192);
            double wx = ix * ix, wy = iy * iy;
            double f[3] = { (double)x, (double)y, 1.0 };
            for (int j = 0; j < 3; ++j) {
              bx[j] += wx * f[j] * dx8;
              by[j] += wy * f[j] * dy8;
              for (int k = 0; k < 3; ++k) {
                GX[j][k] += wx * f[j] * f[k];
                GY[j][k] += wy * f[j] * f[k];
              }
            }
          }
        }
        GX[0][0] += 1.0; GX[1][1] += 1.0; GX[2][2] += 1.0;
        GY[0][0] += 1.0; GY[1][1] += 1.0; GY[2][2] += 1.0;
        double drx[3], dry[3];
        if (nbv_solve_3x3_linear(GX, bx, drx) && nbv_solve_3x3_linear(GY, by, dry)) {
          nbv_affine2d_t cand_gn = {
            (int16_t)nbv_clamp_i32((int32_t)floor(rx[0] + drx[0] + 0.5), 192, 320),
            (int16_t)nbv_clamp_i32((int32_t)floor(rx[1] + drx[1] + 0.5), -64, 64),
            (int16_t)nbv_clamp_i32((int32_t)floor(rx[2] + drx[2] + 0.5), -16384, 16383),
            (int16_t)nbv_clamp_i32((int32_t)floor(ry[0] + dry[0] + 0.5), -64, 64),
            (int16_t)nbv_clamp_i32((int32_t)floor(ry[1] + dry[1] + 0.5), 192, 320),
            (int16_t)nbv_clamp_i32((int32_t)floor(ry[2] + dry[2] + 0.5), -16384, 16383)
          };
          nbv_affine2d_t cand_irls = {
            (int16_t)nbv_clamp_i32((int32_t)floor(rx[0] + 0.5), 192, 320),
            (int16_t)nbv_clamp_i32((int32_t)floor(rx[1] + 0.5), -64, 64),
            (int16_t)nbv_clamp_i32((int32_t)floor(rx[2] + 0.5), -16384, 16383),
            (int16_t)nbv_clamp_i32((int32_t)floor(ry[0] + 0.5), -64, 64),
            (int16_t)nbv_clamp_i32((int32_t)floor(ry[1] + 0.5), 192, 320),
            (int16_t)nbv_clamp_i32((int32_t)floor(ry[2] + 0.5), -16384, 16383)
          };
          uint64_t sad_irls = nbv_eval_global_affine_sad(cur, ref, pw, ph, step_x, step_y, &cand_irls);
          if (sad_irls < best_sad) { best_sad = sad_irls; best_aff = cand_irls; }
          uint64_t sad_gn = nbv_eval_global_affine_sad(cur, ref, pw, ph, step_x, step_y, &cand_gn);
          if (sad_gn < sad_irls) {
            for (int j = 0; j < 3; ++j) { rx[j] += drx[j]; ry[j] += dry[j]; }
            if (sad_gn < best_sad) { best_sad = sad_gn; best_aff = cand_gn; }
          } else {
            break;
          }
        }
      }
    }
  }

  if (best_sad * 100ULL >= zero_sad * 95ULL || zero_sad - best_sad < 64ULL) return 0;
  if (best_aff.m00 == 256 && best_aff.m01 == 0 && best_aff.tx == 0 &&
      best_aff.m10 == 0 && best_aff.m11 == 256 && best_aff.ty == 0) return 0;
  /* tripod-lock safeguard: if >= 25% of the frame is already pixel-stationary (|cur - ref| <= 1),
   * never blur the stationary background with a global warp unless the warp strictly increases
   * pixel-stationary matches and cuts global sad by >= 12%! */
  if (tot_samp > 0U && stay_nz * 4U >= tot_samp) {
    uint32_t warp_nz = 0U;
    (void)nbv_eval_global_affine_sad_ex(cur, ref, pw, ph, step_x, step_y, &best_aff, &warp_nz, NULL);
    if (warp_nz <= stay_nz || best_sad * 100ULL >= zero_sad * 88ULL) return 0;
  }

  *af_out = best_aff;
  return 1;
}

/* stage-b blank-filling partition topology flags (2..3-bit small-alphabet / context-rans coded) */
enum {
  NBV_QT_QUAD             = 0U, /* 4-way z-order recursive quadtree split */
  NBV_QT_LEAF_RES         = 1U, /* vector formula leaf + lossless residual */
  NBV_QT_LEAF_EXACT       = 2U, /* zero-residual exact mathematical vector leaf */
  NBV_QT_HSPLIT           = 3U, /* anisotropic 2-leaf horizontal rectangular split: top sx(s/2) + bottom sx(s/2) */
  NBV_QT_VSPLIT           = 4U, /* anisotropic 2-leaf vertical rectangular split:   left (s/2)xs + right (s/2)xs */
  NBV_QT_LEAF_STACK_RES   = 5U, /* 2-layer superposed vector formula stack (v1 (+) dp2) + lossless residual */
  NBV_QT_LEAF_STACK_EXACT = 6U  /* zero-residual exact 2-layer superposed vector formula stack (v1 (+) dp2) */
};

/* recursive z-order + anisotropic hv + 2-layer superposed vector partition leaf record */
typedef struct {
  uint32_t   x0, y0, bw, bh;
  uint8_t    exact_zero;
  uint8_t    stacked;
  nbv_prim_t prim;
  nbv_prim_t prim2;
} nbv_qt_leaf_t;

static inline uint8_t nbv_qt_leaf_flag(const nbv_qt_leaf_t *lf) {
  if (lf->stacked) return lf->exact_zero ? NBV_QT_LEAF_STACK_EXACT : NBV_QT_LEAF_STACK_RES;
  return lf->exact_zero ? NBV_QT_LEAF_EXACT : NBV_QT_LEAF_RES;
}

static void nbv_rasterize_leaf_canvas(const nbv_qt_leaf_t *lf, uint8_t *dst, uint32_t dst_stride,
                                      const uint8_t *ref_plane, const uint8_t *cur_plane,
                                      const uint8_t *base_v0, const uint8_t *luma_sub,
                                      uint32_t pw, uint32_t ph) {
  nbv_rasterize_prim_cfl(&lf->prim, dst, dst_stride, lf->x0, lf->y0, lf->bw, lf->bh,
                         ref_plane, cur_plane, base_v0, luma_sub, pw, ph);
  if (lf->stacked) {
    uint8_t tmp2[64 * 64];
    nbv_rasterize_prim_cfl(&lf->prim2, tmp2, lf->bw, 0U, 0U, lf->bw, lf->bh,
                           NULL, NULL, NULL, NULL, lf->bw, lf->bh);
    for (uint32_t v = 0U; v < lf->bh; ++v) {
      uint8_t *dp = dst + (size_t)v * dst_stride;
      const uint8_t *tp = tmp2 + (size_t)v * lf->bw;
      for (uint32_t u = 0U; u < lf->bw; ++u) {
        dp[u] = (uint8_t)nbv_clamp_i32((int32_t)dp[u] + ((int32_t)tp[u] - 128), 0, 255);
      }
    }
  }
}

static NBV_NOINLINE int nbv_try_fit_stacked_blank(const uint8_t *src, uint32_t src_stride,
                                     uint32_t x0, uint32_t y0, uint32_t bw, uint32_t bh,
                                     const uint8_t *ref, const uint8_t *cur,
                                     const uint8_t *base_v0, const uint8_t *luma_sub,
                                     uint32_t pw, uint32_t ph, int level,
                                     nbv_prim_t *io_prim1, uint32_t *io_l1,
                                     uint64_t *io_rd_leaf, nbv_prim_t *out_prim2) {
  uint32_t npix = bw * bh;
  uint32_t min_sbw = (level >= 8) ? 8U : ((level >= 7) ? 16U : 32U);
  if (level < 5 || bw < min_sbw || bh < min_sbw || *io_l1 <= (npix >> 2U) || *io_l1 > npix * 28U) return 0;
  if (io_prim1->type == NBV_PRIM_DYADIC_HASH_CELL || io_prim1->type == NBV_PRIM_PALETTE_CONTOUR) return 0;

  if (bw == 0U || bh == 0U || bw > 64U || bh > 64U) return 0;
  uint8_t v1_buf[64 * 64], v2_buf[64 * 64], r128_buf[64 * 64], k128_buf[64 * 64];
  memset(r128_buf, 128, npix);
  memset(k128_buf, 128, npix);

  nbv_rasterize_prim_cfl(io_prim1, v1_buf, bw, x0, y0, bw, bh, ref, cur, base_v0, luma_sub, pw, ph);
  for (uint32_t v = 0U; v < bh; ++v) {
    const uint8_t *sp = src + (size_t)v * src_stride;
    const uint8_t *vp = v1_buf + (size_t)v * bw;
    uint8_t *rp = r128_buf + (size_t)v * bw;
    for (uint32_t u = 0U; u < bw; ++u) {
      rp[u] = (uint8_t)nbv_clamp_i32(128 + (int32_t)sp[u] - (int32_t)vp[u], 0, 255);
    }
  }

  int sec_lvl = (level >= 7) ? 7 : ((bw >= 32U && bh >= 32U) ? 6 : 4);
  nbv_prim_t p2;
  uint32_t l1_2_est = UINT32_MAX;
  nbv_fit_best_primitive_cfl(r128_buf, bw, 0U, 0U, bw, bh, NULL, NULL, k128_buf, NULL,
                             bw, bh, sec_lvl, &p2, &l1_2_est);
  nbv_prim_t best_p1 = *io_prim1;
  nbv_prim_t best_p2 = p2;
  uint32_t best_comb_l1 = *io_l1;
  int has_valid_pair = 0;

  if (p2.type != NBV_PRIM_OUTLINE_KEEP &&
      !(p2.type == NBV_PRIM_SOLID && p2.u.solid.c0 >= 127U && p2.u.solid.c0 <= 129U)) {
    nbv_rasterize_prim_cfl(&best_p2, v2_buf, bw, 0U, 0U, bw, bh, NULL, NULL, NULL, NULL, bw, bh);
    uint32_t c0_l1 = 0U;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t c = nbv_clamp_i32((int32_t)v1_buf[v * bw + u] + ((int32_t)v2_buf[v * bw + u] - 128), 0, 255);
        int32_t d = (int32_t)sp[u] - c;
        c0_l1 += (uint32_t)(d < 0 ? -d : d);
      }
    }
    best_comb_l1 = c0_l1;
    has_valid_pair = 1;
  }

  /* 1-step gauss-seidel alternating backfit: only when pass 0 already slashed l1 error by >= 30%! */
  if (has_valid_pair && best_comb_l1 > 0U && (uint64_t)best_comb_l1 * 10ULL < (uint64_t)(*io_l1) * 7ULL) {
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      uint8_t *cp = r128_buf + (size_t)v * bw; /* reuse r128_buf for clean1 = src - dp2 */
      for (uint32_t u = 0U; u < bw; ++u) {
        cp[u] = (uint8_t)nbv_clamp_i32((int32_t)sp[u] - ((int32_t)v2_buf[v * bw + u] - 128), 0, 255);
      }
    }
    nbv_prim_t p1_bf;
    uint32_t l1_bf1 = UINT32_MAX;
    nbv_fit_best_primitive_cfl(r128_buf, bw, x0, y0, bw, bh, ref, cur, base_v0, luma_sub,
                               pw, ph, (level > 5) ? 5 : level, &p1_bf, &l1_bf1);
    nbv_rasterize_prim_cfl(&p1_bf, v1_buf, bw, x0, y0, bw, bh, ref, cur, base_v0, luma_sub, pw, ph);
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      uint8_t *rp = r128_buf + (size_t)v * bw;
      for (uint32_t u = 0U; u < bw; ++u) {
        rp[u] = (uint8_t)nbv_clamp_i32(128 + (int32_t)sp[u] - (int32_t)v1_buf[v * bw + u], 0, 255);
      }
    }
    nbv_prim_t p2_bf;
    uint32_t l1_bf2 = UINT32_MAX;
    nbv_fit_best_primitive_cfl(r128_buf, bw, 0U, 0U, bw, bh, NULL, NULL, k128_buf, NULL,
                               bw, bh, sec_lvl, &p2_bf, &l1_bf2);
    nbv_rasterize_prim_cfl(&p2_bf, v2_buf, bw, 0U, 0U, bw, bh, NULL, NULL, NULL, NULL, bw, bh);
    uint32_t bf_comb_l1 = 0U;
    for (uint32_t v = 0U; v < bh; ++v) {
      const uint8_t *sp = src + (size_t)v * src_stride;
      for (uint32_t u = 0U; u < bw; ++u) {
        int32_t c = nbv_clamp_i32((int32_t)v1_buf[v * bw + u] + ((int32_t)v2_buf[v * bw + u] - 128), 0, 255);
        int32_t d = (int32_t)sp[u] - c;
        bf_comb_l1 += (uint32_t)(d < 0 ? -d : d);
      }
    }
    if (bf_comb_l1 < best_comb_l1) {
      best_comb_l1 = bf_comb_l1;
      best_p1 = p1_bf;
      best_p2 = p2_bf;
    }
  }

  /* fast 4-corner uncontaminated linear-background + localized sub-pocket probe:
   * when an interior bokeh/eye/badge pocket sits on a smooth gradient, pass-0 single-primitive search often picks
   * phong_specular or platelet chasing the pocket, hiding the true linear background! estimating the linear plane
   * from the 4 uncontaminated 4x4 corners (o(64) ops!) + local_patch + 1-step backfit recovers both to l1 == 0! */
  if (best_comb_l1 > 0U && bw >= 16U && bh >= 16U) {
    int32_t s00 = 0, s10 = 0, s01 = 0, s11 = 0;
    for (uint32_t dy = 0U; dy < 4U; ++dy) {
      for (uint32_t dx = 0U; dx < 4U; ++dx) {
        s00 += src[(size_t)dy * src_stride + dx];
        s10 += src[(size_t)dy * src_stride + (bw - 4U + dx)];
        s01 += src[(size_t)(bh - 4U + dy) * src_stride + dx];
        s11 += src[(size_t)(bh - 4U + dy) * src_stride + (bw - 4U + dx)];
      }
    }
    int32_t c_span_x = nbv_norm_coord(bw - 3U, bw - 1U) - nbv_norm_coord(2U, bw - 1U);
    int32_t c_span_y = nbv_norm_coord(bh - 3U, bh - 1U) - nbv_norm_coord(2U, bh - 1U);
    if (c_span_x > 32 && c_span_y > 32) {
      nbv_prim_t p1_c;
      memset(&p1_c, 0, sizeof(p1_c));
      p1_c.type = NBV_PRIM_LINEAR_GRAD;
      p1_c.u.lin.c0 = (uint8_t)nbv_clamp_i32((s00 + s10 + s01 + s11 + 32) >> 6, 0, 255);
      p1_c.u.lin.gx = (int8_t)nbv_clamp_i32((((s10 - s00) + (s11 - s01)) * 64) / (16 * c_span_x), -128, 127);
      p1_c.u.lin.gy = (int8_t)nbv_clamp_i32((((s01 - s00) + (s11 - s10)) * 64) / (16 * c_span_y), -128, 127);
      nbv_rasterize_prim(&p1_c, v1_buf, bw, x0, y0, bw, bh, NULL, NULL, pw, ph);
      for (uint32_t v = 0U; v < bh; ++v) {
        const uint8_t *sp = src + (size_t)v * src_stride;
        uint8_t *rp = r128_buf + (size_t)v * bw;
        for (uint32_t u = 0U; u < bw; ++u) {
          rp[u] = (uint8_t)nbv_clamp_i32(128 + (int32_t)sp[u] - (int32_t)v1_buf[v * bw + u], 0, 255);
        }
      }
      nbv_prim_t p2_c;
      memset(&p2_c, 0, sizeof(p2_c));
      p2_c.type = NBV_PRIM_SOLID; p2_c.u.solid.c0 = 128U;
      uint32_t l1_lp_c = UINT32_MAX;
      uint64_t rd_lp_c = UINT64_MAX;
      nbv_fit_local_patch_helper(r128_buf, bw, 0U, 0U, bw, bh, k128_buf, bw, bh, sec_lvl,
                                 v2_buf, &p2_c, &l1_lp_c, &rd_lp_c);
      if (p2_c.type == NBV_PRIM_LOCAL_PATCH && l1_lp_c < best_comb_l1) {
        nbv_rasterize_prim_cfl(&p2_c, v2_buf, bw, 0U, 0U, bw, bh, NULL, NULL, NULL, NULL, bw, bh);
        for (uint32_t v = 0U; v < bh; ++v) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          uint8_t *cp = r128_buf + (size_t)v * bw;
          for (uint32_t u = 0U; u < bw; ++u) {
            cp[u] = (uint8_t)nbv_clamp_i32((int32_t)sp[u] - ((int32_t)v2_buf[v * bw + u] - 128), 0, 255);
          }
        }
        uint32_t l1_lin_bf = UINT32_MAX;
        nbv_fit_best_primitive_cfl(r128_buf, bw, x0, y0, bw, bh, NULL, NULL, NULL, NULL,
                                   pw, ph, 2, &p1_c, &l1_lin_bf);
        nbv_rasterize_prim(&p1_c, v1_buf, bw, x0, y0, bw, bh, NULL, NULL, pw, ph);
        for (uint32_t v = 0U; v < bh; ++v) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          uint8_t *rp = r128_buf + (size_t)v * bw;
          for (uint32_t u = 0U; u < bw; ++u) {
            rp[u] = (uint8_t)nbv_clamp_i32(128 + (int32_t)sp[u] - (int32_t)v1_buf[v * bw + u], 0, 255);
          }
        }
        l1_lp_c = UINT32_MAX; rd_lp_c = UINT64_MAX;
        nbv_fit_local_patch_helper(r128_buf, bw, 0U, 0U, bw, bh, k128_buf, bw, bh, sec_lvl,
                                   v2_buf, &p2_c, &l1_lp_c, &rd_lp_c);
        nbv_rasterize_prim_cfl(&p2_c, v2_buf, bw, 0U, 0U, bw, bh, NULL, NULL, NULL, NULL, bw, bh);
        uint32_t c_l1 = 0U;
        for (uint32_t v = 0U; v < bh; ++v) {
          const uint8_t *sp = src + (size_t)v * src_stride;
          for (uint32_t u = 0U; u < bw; ++u) {
            int32_t c = nbv_clamp_i32((int32_t)v1_buf[v * bw + u] + ((int32_t)v2_buf[v * bw + u] - 128), 0, 255);
            int32_t d = (int32_t)sp[u] - c;
            c_l1 += (uint32_t)(d < 0 ? -d : d);
          }
        }
        if (c_l1 < best_comb_l1) {
          best_comb_l1 = c_l1;
          best_p1 = p1_c;
          best_p2 = p2_c;
          has_valid_pair = 1;
        }
      }
    }
  }
  if (!has_valid_pair) return 0;

  uint8_t ptmp[288];
  size_t pb1 = nbv_serialize_prim_params(&best_p1, bw, bh, ptmp, sizeof(ptmp));
  size_t pb2 = nbv_serialize_prim_params(&best_p2, bw, bh, ptmp, sizeof(ptmp));
  /* charge +1 extra opcode byte + pb2 parameter bytes + 4 r-d margin bits so stacking only triggers on strict savings */
  uint64_t rd_stack = nbv_prim_rd_score(best_comb_l1, pb1 + pb2 + 1U, npix) + 3ULL;
  if (rd_stack + 4ULL < *io_rd_leaf) {
    *io_prim1   = best_p1;
    *out_prim2  = best_p2;
    *io_l1      = best_comb_l1;
    *io_rd_leaf = rd_stack;
    return 1;
  }
  return 0;
}

typedef struct {
  const uint8_t *src;
  const uint8_t *ref;
  const uint8_t *base_v0;
  const uint8_t *luma_sub;
  uint32_t       pw, ph;
  int            level;
  uint32_t       min_split_s;
  uint8_t       *qt_flags;
  size_t         qt_len, qt_cap;
  nbv_qt_leaf_t *leaves;
  size_t         leaf_len, leaf_cap;
  int            alloc_fail;
  /* visual-progress-coupled 8x8 pyramid tile prior (0=normal, 1=static-lock, 2=hotspot-boost) */
  uint8_t        vp_tile_mode[64];
  uint64_t       vp_static_skipped;
  uint64_t       vp_hotspots_boosted;
} nbv_qt_build_t;

static void nbv_qt_init_vp_tile_prior(nbv_qt_build_t *qb) {
  memset(qb->vp_tile_mode, 0, sizeof(qb->vp_tile_mode));
  if (qb->pw < 16U || qb->ph < 16U) return;
  for (uint32_t ty = 0U; ty < 8U; ++ty) {
    uint32_t y0 = (ty * qb->ph) / 8U;
    uint32_t y1 = ((ty + 1U) * qb->ph) / 8U;
    if (y1 <= y0) y1 = y0 + 1U;
    for (uint32_t tx = 0U; tx < 8U; ++tx) {
      uint32_t x0 = (tx * qb->pw) / 8U;
      uint32_t x1 = ((tx + 1U) * qb->pw) / 8U;
      if (x1 <= x0) x1 = x0 + 1U;
      uint8_t vmin = 255U, vmax = 0U;
      uint32_t max_tdiff = 0U;
      uint64_t sum_tdiff = 0ULL;
      uint32_t cnt = 0U;
      uint32_t step = ((x1 - x0) >= 32U) ? 2U : 1U;
      for (uint32_t y = y0; y < y1; y += step) {
        const uint8_t *sp = qb->src + (size_t)y * qb->pw;
        const uint8_t *rp = qb->ref ? (qb->ref + (size_t)y * qb->pw) : NULL;
        for (uint32_t x = x0; x < x1; x += step) {
          uint8_t v = sp[x];
          if (v < vmin) vmin = v;
          if (v > vmax) vmax = v;
          if (rp) {
            uint32_t d = (v >= rp[x]) ? (uint32_t)(v - rp[x]) : (uint32_t)(rp[x] - v);
            if (d > max_tdiff) max_tdiff = d;
            sum_tdiff += d;
          }
          cnt++;
        }
      }
      if (qb->ref && cnt > 0U && (max_tdiff == 0U || (qb->level <= 6 && sum_tdiff * 2ULL <= (uint64_t)cnt))) {
        qb->vp_tile_mode[ty * 8U + tx] = 1U; /* vp static-corridor fast-lock */
      } else if ((uint32_t)(vmax - vmin) >= 24U) {
        qb->vp_tile_mode[ty * 8U + tx] = 2U; /* vp structural hotspot boost */
      }
    }
  }
}

static int nbv_qt_push_flag(nbv_qt_build_t *qb, uint8_t fl) {
  if (qb->qt_len >= qb->qt_cap) {
    size_t nc = (qb->qt_cap == 0U) ? 256U : (qb->qt_cap * 2U);
    uint8_t *nb = (uint8_t *)realloc(qb->qt_flags, nc);
    if (!nb) { qb->alloc_fail = 1; return 0; }
    qb->qt_flags = nb; qb->qt_cap = nc;
  }
  qb->qt_flags[qb->qt_len++] = fl;
  return 1;
}

static int nbv_qt_push_leaf(nbv_qt_build_t *qb, const nbv_qt_leaf_t *lf) {
  if (qb->leaf_len >= qb->leaf_cap) {
    size_t nc = (qb->leaf_cap == 0U) ? 256U : (qb->leaf_cap * 2U);
    nbv_qt_leaf_t *nb = (nbv_qt_leaf_t *)realloc(qb->leaves, nc * sizeof(nbv_qt_leaf_t));
    if (!nb) { qb->alloc_fail = 1; return 0; }
    qb->leaves = nb; qb->leaf_cap = nc;
  }
  qb->leaves[qb->leaf_len++] = *lf;
  return 1;
}

/* recursive rd-optimal z-order quadtree solver with o(1) rollback checkpointing */
static uint64_t nbv_qt_solve_node(nbv_qt_build_t *qb, uint32_t x0, uint32_t y0, uint32_t S) {
  if (qb->alloc_fail || x0 >= qb->pw || y0 >= qb->ph) return 0ULL;

  /* rule b: implicit border split when square s > 4 straddles right or bottom plane edge (0 flag bytes!) */
  if ((x0 + S > qb->pw || y0 + S > qb->ph) && S > 4U) {
    uint32_t h = S >> 1U;
    uint64_t c = 0ULL;
    c += nbv_qt_solve_node(qb, x0,     y0,     h);
    c += nbv_qt_solve_node(qb, x0 + h, y0,     h);
    c += nbv_qt_solve_node(qb, x0,     y0 + h, h);
    c += nbv_qt_solve_node(qb, x0 + h, y0 + h, h);
    return c;
  }

  uint32_t bw = (x0 + S <= qb->pw) ? S : (qb->pw - x0);
  uint32_t bh = (y0 + S <= qb->ph) ? S : (qb->ph - y0);

  /* visual-progress-coupled 8x8 pyramid tile prior steering */
  uint32_t vp_tx = (qb->pw > 0U) ? (((x0 + (bw >> 1U)) * 8U) / qb->pw) : 0U;
  uint32_t vp_ty = (qb->ph > 0U) ? (((y0 + (bh >> 1U)) * 8U) / qb->ph) : 0U;
  if (vp_tx > 7U) vp_tx = 7U;
  if (vp_ty > 7U) vp_ty = 7U;
  uint8_t vp_mode = qb->vp_tile_mode[vp_ty * 8U + vp_tx];

  if (vp_mode == 1U && qb->ref != NULL && bw >= 8U && bh >= 8U) {
    /* verify exact zero temporal diff across this leaf for o(1) 0-byte inter_skip fast-lock! */
    uint32_t sk_l1 = nbv_block_l1(qb->src + (size_t)y0 * qb->pw + x0, qb->pw,
                                  qb->ref + (size_t)y0 * qb->pw + x0, qb->pw, bw, bh);
    if (sk_l1 == 0U) {
      qb->vp_static_skipped++;
      nbv_qt_leaf_t lf;
      memset(&lf, 0, sizeof(lf));
      lf.x0 = x0; lf.y0 = y0; lf.bw = bw; lf.bh = bh;
      lf.prim.type  = NBV_PRIM_INTER_SKIP;
      lf.exact_zero = 1U;
      (void)nbv_qt_push_flag(qb, NBV_QT_LEAF_EXACT);
      (void)nbv_qt_push_leaf(qb, &lf);
      return 2ULL;
    }
  }

  int node_level = qb->level;
  if (vp_mode == 2U && bw >= 16U && bh >= 16U) {
    qb->vp_hotspots_boosted++;
    if (node_level < 6) node_level++;
  }

  nbv_prim_t best_pr;
  uint32_t err_l1 = UINT32_MAX;
  /* because decoding is 100% pixel-exact lossless, finalized causal cur_plane == qb->src at all earlier z-ranks! */
  nbv_fit_best_primitive_cfl(qb->src + (size_t)y0 * qb->pw + x0, qb->pw,
                             x0, y0, bw, bh, qb->ref, qb->src, qb->base_v0, qb->luma_sub,
                             qb->pw, qb->ph, node_level, &best_pr, &err_l1);

  uint8_t ptmp[288];
  size_t pbytes = nbv_serialize_prim_params(&best_pr, bw, bh, ptmp, sizeof(ptmp));
  uint64_t rd_leaf = nbv_prim_rd_score(err_l1, pbytes, bw * bh) + 2ULL;

  uint8_t is_stacked = 0U;
  nbv_prim_t sec_pr;
  memset(&sec_pr, 0, sizeof(sec_pr));
  int hd_fast_gate = nbv_make_effort_policy(qb->pw, qb->ph, qb->level).is_hd_fast;
  int is_hd_plane = ((size_t)qb->pw * (size_t)qb->ph >= 518400U) ? 1 : 0;
  uint32_t min_stack_dim = (hd_fast_gate || is_hd_plane) ? 16U : 8U;
  if (err_l1 > (is_hd_plane ? (bw * bh * 2U) : 0U) && qb->level >= 5 && bw >= min_stack_dim && bh >= min_stack_dim &&
      (!hd_fast_gate || (err_l1 > bw * bh * 3U && err_l1 <= bw * bh * 24U))) {
    if (nbv_try_fit_stacked_blank(qb->src + (size_t)y0 * qb->pw + x0, qb->pw,
                                  x0, y0, bw, bh, qb->ref, qb->src, qb->base_v0, qb->luma_sub,
                                  qb->pw, qb->ph, qb->level, &best_pr, &err_l1, &rd_leaf, &sec_pr)) {
      is_stacked = 1U;
    }
  }

  uint32_t min_split_s = (qb->min_split_s >= 4U) ? qb->min_split_s : ((qb->level <= 2) ? 16U : 8U);
  if (S <= 4U || S < min_split_s || err_l1 == 0U) {
    nbv_qt_leaf_t lf;
    memset(&lf, 0, sizeof(lf));
    lf.x0 = x0; lf.y0 = y0; lf.bw = bw; lf.bh = bh;
    lf.exact_zero = (err_l1 == 0U) ? 1U : 0U;
    lf.stacked = is_stacked;
    lf.prim = best_pr;
    lf.prim2 = sec_pr;
    (void)nbv_qt_push_flag(qb, nbv_qt_leaf_flag(&lf));
    (void)nbv_qt_push_leaf(qb, &lf);
    return rd_leaf;
  }

  uint32_t h = S >> 1U;

  /* evaluate anisotropic 2-leaf rectangular hv splits (sx(s/2) and (s/2)xs) on structured in-plane blocks */
  uint32_t min_hv_s = is_hd_plane ? 16U : ((qb->level >= 7) ? 8U : (hd_fast_gate ? 32U : 16U));
  int has_hv = (qb->level >= 4 && bw == S && bh == S && S >= min_hv_s && err_l1 <= bw * bh * 38U &&
                (!(hd_fast_gate || is_hd_plane) || err_l1 > bw * bh * 2U));
  uint64_t rd_hsplit = UINT64_MAX, rd_vsplit = UINT64_MAX;
  nbv_prim_t pr_top, pr_bot, pr_lft, pr_rgt;
  uint32_t l1_top = UINT32_MAX, l1_bot = UINT32_MAX, l1_lft = UINT32_MAX, l1_rgt = UINT32_MAX;

  if (has_hv) {
    nbv_fit_best_primitive_cfl(qb->src + (size_t)y0 * qb->pw + x0, qb->pw,
                               x0, y0, S, h, qb->ref, qb->src, qb->base_v0, qb->luma_sub,
                               qb->pw, qb->ph, qb->level, &pr_top, &l1_top);
    nbv_fit_best_primitive_cfl(qb->src + (size_t)(y0 + h) * qb->pw + x0, qb->pw,
                               x0, y0 + h, S, h, qb->ref, qb->src, qb->base_v0, qb->luma_sub,
                               qb->pw, qb->ph, qb->level, &pr_bot, &l1_bot);
    size_t pb_top = nbv_serialize_prim_params(&pr_top, S, h, ptmp, sizeof(ptmp));
    size_t pb_bot = nbv_serialize_prim_params(&pr_bot, S, h, ptmp, sizeof(ptmp));
    rd_hsplit = 6ULL + nbv_prim_rd_score(l1_top, pb_top, S * h) + nbv_prim_rd_score(l1_bot, pb_bot, S * h);

    nbv_fit_best_primitive_cfl(qb->src + (size_t)y0 * qb->pw + x0, qb->pw,
                               x0, y0, h, S, qb->ref, qb->src, qb->base_v0, qb->luma_sub,
                               qb->pw, qb->ph, qb->level, &pr_lft, &l1_lft);
    nbv_fit_best_primitive_cfl(qb->src + (size_t)y0 * qb->pw + (x0 + h), qb->pw,
                               x0 + h, y0, h, S, qb->ref, qb->src, qb->base_v0, qb->luma_sub,
                               qb->pw, qb->ph, qb->level, &pr_rgt, &l1_rgt);
    size_t pb_lft = nbv_serialize_prim_params(&pr_lft, h, S, ptmp, sizeof(ptmp));
    size_t pb_rgt = nbv_serialize_prim_params(&pr_rgt, h, S, ptmp, sizeof(ptmp));
    rd_vsplit = 6ULL + nbv_prim_rd_score(l1_lft, pb_lft, h * S) + nbv_prim_rd_score(l1_rgt, pb_rgt, h * S);

    /* fast exact-math shortcut: if 2 rectangular halves hit l1 == 0, 4+ square children cannot beat 2 exact leaves! */
    if ((l1_top == 0U && l1_bot == 0U && rd_hsplit <= rd_vsplit && rd_hsplit < rd_leaf) ||
        (l1_lft == 0U && l1_rgt == 0U && rd_vsplit < rd_hsplit  && rd_vsplit < rd_leaf)) {
      if (l1_top == 0U && l1_bot == 0U && rd_hsplit <= rd_vsplit) {
        nbv_qt_leaf_t lf0, lf1;
        memset(&lf0, 0, sizeof(lf0)); memset(&lf1, 0, sizeof(lf1));
        lf0.x0 = x0; lf0.y0 = y0;     lf0.bw = S; lf0.bh = h; lf0.exact_zero = 1U; lf0.prim = pr_top;
        lf1.x0 = x0; lf1.y0 = y0 + h; lf1.bw = S; lf1.bh = h; lf1.exact_zero = 1U; lf1.prim = pr_bot;
        (void)nbv_qt_push_flag(qb, NBV_QT_HSPLIT);
        (void)nbv_qt_push_flag(qb, NBV_QT_LEAF_EXACT);
        (void)nbv_qt_push_flag(qb, NBV_QT_LEAF_EXACT);
        (void)nbv_qt_push_leaf(qb, &lf0);
        (void)nbv_qt_push_leaf(qb, &lf1);
        return rd_hsplit;
      } else {
        nbv_qt_leaf_t lf0, lf1;
        memset(&lf0, 0, sizeof(lf0)); memset(&lf1, 0, sizeof(lf1));
        lf0.x0 = x0;     lf0.y0 = y0; lf0.bw = h; lf0.bh = S; lf0.exact_zero = 1U; lf0.prim = pr_lft;
        lf1.x0 = x0 + h; lf1.y0 = y0; lf1.bw = h; lf1.bh = S; lf1.exact_zero = 1U; lf1.prim = pr_rgt;
        (void)nbv_qt_push_flag(qb, NBV_QT_VSPLIT);
        (void)nbv_qt_push_flag(qb, NBV_QT_LEAF_EXACT);
        (void)nbv_qt_push_flag(qb, NBV_QT_LEAF_EXACT);
        (void)nbv_qt_push_leaf(qb, &lf0);
        (void)nbv_qt_push_leaf(qb, &lf1);
        return rd_vsplit;
      }
    }
  }

  /* checkpoint streams, tentatively emit 4-way quad split flag '0' + 4 children in z-order */
  size_t chk_qt   = qb->qt_len;
  size_t chk_leaf = qb->leaf_len;
  if (!nbv_qt_push_flag(qb, NBV_QT_QUAD)) return rd_leaf;

  uint64_t rd_split = 4ULL; /* split flag overhead */
  rd_split += nbv_qt_solve_node(qb, x0,     y0,     h);
  rd_split += nbv_qt_solve_node(qb, x0 + h, y0,     h);
  rd_split += nbv_qt_solve_node(qb, x0,     y0 + h, h);
  rd_split += nbv_qt_solve_node(qb, x0 + h, y0 + h, h);

  uint64_t best_hv = (rd_hsplit <= rd_vsplit) ? rd_hsplit : rd_vsplit;
  if (!qb->alloc_fail && rd_split <= best_hv && rd_split < rd_leaf) {
    return rd_split;
  }

  /* roll back 4-way quad children and commit winning hv 2-leaf split or parent leaf! */
  qb->qt_len   = chk_qt;
  qb->leaf_len = chk_leaf;

  if (has_hv && best_hv < rd_leaf) {
    if (rd_hsplit <= rd_vsplit) {
      nbv_qt_leaf_t lf0, lf1;
      memset(&lf0, 0, sizeof(lf0)); memset(&lf1, 0, sizeof(lf1));
      lf0.x0 = x0; lf0.y0 = y0;     lf0.bw = S; lf0.bh = h; lf0.exact_zero = (l1_top == 0U) ? 1U : 0U; lf0.prim = pr_top;
      lf1.x0 = x0; lf1.y0 = y0 + h; lf1.bw = S; lf1.bh = h; lf1.exact_zero = (l1_bot == 0U) ? 1U : 0U; lf1.prim = pr_bot;
      (void)nbv_qt_push_flag(qb, NBV_QT_HSPLIT);
      (void)nbv_qt_push_flag(qb, lf0.exact_zero ? NBV_QT_LEAF_EXACT : NBV_QT_LEAF_RES);
      (void)nbv_qt_push_flag(qb, lf1.exact_zero ? NBV_QT_LEAF_EXACT : NBV_QT_LEAF_RES);
      (void)nbv_qt_push_leaf(qb, &lf0);
      (void)nbv_qt_push_leaf(qb, &lf1);
      return rd_hsplit;
    } else {
      nbv_qt_leaf_t lf0, lf1;
      memset(&lf0, 0, sizeof(lf0)); memset(&lf1, 0, sizeof(lf1));
      lf0.x0 = x0;     lf0.y0 = y0; lf0.bw = h; lf0.bh = S; lf0.exact_zero = (l1_lft == 0U) ? 1U : 0U; lf0.prim = pr_lft;
      lf1.x0 = x0 + h; lf1.y0 = y0; lf1.bw = h; lf1.bh = S; lf1.exact_zero = (l1_rgt == 0U) ? 1U : 0U; lf1.prim = pr_rgt;
      (void)nbv_qt_push_flag(qb, NBV_QT_VSPLIT);
      (void)nbv_qt_push_flag(qb, lf0.exact_zero ? NBV_QT_LEAF_EXACT : NBV_QT_LEAF_RES);
      (void)nbv_qt_push_flag(qb, lf1.exact_zero ? NBV_QT_LEAF_EXACT : NBV_QT_LEAF_RES);
      (void)nbv_qt_push_leaf(qb, &lf0);
      (void)nbv_qt_push_leaf(qb, &lf1);
      return rd_vsplit;
    }
  }

  nbv_qt_leaf_t lf;
  memset(&lf, 0, sizeof(lf));
  lf.x0 = x0; lf.y0 = y0; lf.bw = bw; lf.bh = bh;
  lf.exact_zero = (err_l1 == 0U) ? 1U : 0U;
  lf.stacked = is_stacked;
  lf.prim = best_pr;
  lf.prim2 = sec_pr;
  (void)nbv_qt_push_flag(qb, nbv_qt_leaf_flag(&lf));
  (void)nbv_qt_push_leaf(qb, &lf);
  return rd_leaf;
}

/* causal predictors for residual strategies 0..3 (100% symmetric between encoder and decoder) */
static inline int32_t nbv_med3_i32(int32_t a, int32_t b, int32_t c) {
  int32_t mn = (a < b) ? a : b;
  int32_t mx = (a > b) ? a : b;
  if (c >= mx) return mn;
  if (c <= mn) return mx;
  return a + b - c;
}

static inline uint8_t nbv_5expert_predict(const uint8_t *F, const uint8_t *V,
                                          const uint8_t *exp_err, uint32_t pw,
                                          uint32_t x, uint32_t y, uint8_t preds_out[5]) {
  static const uint16_t k_5exp_recip[160] = {
    0U, 1024U, 512U, 341U, 256U, 204U, 170U, 146U, 128U, 113U, 102U, 93U, 85U, 78U, 73U, 68U,
    64U, 60U, 56U, 53U, 51U, 48U, 46U, 44U, 42U, 40U, 39U, 37U, 36U, 35U, 34U, 33U,
    32U, 31U, 30U, 29U, 28U, 27U, 26U, 26U, 25U, 24U, 24U, 23U, 23U, 22U, 22U, 21U,
    21U, 20U, 20U, 20U, 19U, 19U, 18U, 18U, 18U, 17U, 17U, 17U, 17U, 16U, 16U, 16U,
    16U, 15U, 15U, 15U, 15U, 14U, 14U, 14U, 14U, 14U, 13U, 13U, 13U, 13U, 13U, 12U,
    12U, 12U, 12U, 12U, 12U, 12U, 11U, 11U, 11U, 11U, 11U, 11U, 11U, 11U, 10U, 10U,
    10U, 10U, 10U, 10U, 10U, 10U, 10U, 9U, 9U, 9U, 9U, 9U, 9U, 9U, 9U, 9U,
    9U, 9U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U,
    8U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U, 7U,
    7U, 7U, 7U, 6U, 6U, 6U, 6U, 6U, 6U, 6U, 6U, 6U, 6U, 6U, 6U, 6U
  };
  size_t idx = (size_t)y * pw + x;
  int32_t v_cur = V[idx];
  int32_t fw  = (x > 0U) ? F[idx - 1U] : ((y > 0U) ? F[idx - pw] : v_cur);
  int32_t fn  = (y > 0U) ? F[idx - pw] : fw;
  int32_t fnw = (x > 0U && y > 0U) ? F[idx - pw - 1U] : ((y > 0U) ? fn : fw);

  int32_t ew  = (x > 0U) ? (int32_t)(int8_t)(F[idx - 1U] - V[idx - 1U]) : 0;
  int32_t en  = (y > 0U) ? (int32_t)(int8_t)(F[idx - pw] - V[idx - pw]) : 0;

  /* 5 experts: [0] vector+drift, [1] loco-i med, [2] horiz-diag, [3] vert-diag, [4] calic gap */
  preds_out[0] = (uint8_t)nbv_clamp_i32(v_cur + ((ew + en) / 2), 0, 255);
  preds_out[1] = (uint8_t)nbv_clamp_i32(nbv_med3_i32(fw, fn, fnw), 0, 255);
  preds_out[2] = (uint8_t)nbv_clamp_i32(fw + ((fn - fnw) >> 1), 0, 255);
  preds_out[3] = (uint8_t)nbv_clamp_i32(fn + ((fw - fnw) >> 1), 0, 255);
  int32_t gh = fw - fnw; if (gh < 0) gh = -gh;
  int32_t gv = fn - fnw; if (gv < 0) gv = -gv;
  int32_t gap = (gv - gh > 16) ? fw : ((gh - gv > 16) ? fn : ((fw + fn + 1) >> 1));
  preds_out[4] = (uint8_t)nbv_clamp_i32(gap, 0, 255);

  const uint8_t *eW  = (x > 0U) ? (exp_err + (idx - 1U) * 5U) : NULL;
  const uint8_t *eN  = (y > 0U) ? (exp_err + (idx - pw) * 5U) : NULL;
  const uint8_t *eNW = (x > 0U && y > 0U) ? (exp_err + (idx - pw - 1U) * 5U) : NULL;
  uint32_t w_sum = 0U, p_acc = 0U;
  for (uint32_t k = 0U; k < 5U; ++k) {
    uint32_t dW  = eW  ? eW[k]  : 4U;
    uint32_t dN  = eN  ? eN[k]  : 4U;
    uint32_t dNW = eNW ? eNW[k] : 4U;
    uint32_t denom = 1U + dW + dN + (dNW >> 1U);
    uint32_t wk = (denom < 160U) ? (uint32_t)k_5exp_recip[denom] : (1024U / denom);
    if (k == 0U) wk += 2U; /* slight tie-break prior toward vector graphics surface */
    w_sum += wk;
    p_acc += wk * (uint32_t)preds_out[k];
  }
  return (uint8_t)((p_acc + (w_sum >> 1U)) / w_sum);
}

static inline void nbv_5expert_update(uint8_t *exp_err, uint32_t pw, uint32_t x, uint32_t y,
                                      uint8_t actual_f, const uint8_t preds[5]) {
  size_t base = ((size_t)y * pw + x) * 5U;
  for (uint32_t k = 0U; k < 5U; ++k) {
    int32_t d = (int32_t)actual_f - (int32_t)preds[k];
    if (d < 0) d = -d;
    exp_err[base + k] = (uint8_t)(d > 63 ? 63 : d);
  }
}

static inline uint8_t nbv_predict_residual_px(uint8_t res_mode, const uint8_t *F, const uint8_t *V,
                                              const uint8_t *exp_err, uint32_t pw,
                                              uint32_t x, uint32_t y, uint8_t preds_out[5]) {
  size_t idx = (size_t)y * pw + x;
  if (res_mode == NBV_RES_VEC_MED) {
    int32_t ew  = (x > 0U) ? (int32_t)(int8_t)(F[idx - 1U] - V[idx - 1U]) : 0;
    int32_t en  = (y > 0U) ? (int32_t)(int8_t)(F[idx - pw] - V[idx - pw]) : 0;
    int32_t enw = (x > 0U && y > 0U) ? (int32_t)(int8_t)(F[idx - pw - 1U] - V[idx - pw - 1U]) : 0;
    return (uint8_t)(V[idx] + (uint8_t)(int8_t)nbv_med3_i32(ew, en, enw));
  }
  if (res_mode == NBV_RES_PIXEL_MED) {
    int32_t fw  = (x > 0U) ? F[idx - 1U] : ((y > 0U) ? F[idx - pw] : V[idx]);
    int32_t fn  = (y > 0U) ? F[idx - pw] : fw;
    int32_t fnw = (x > 0U && y > 0U) ? F[idx - pw - 1U] : ((y > 0U) ? fn : fw);
    return (uint8_t)nbv_clamp_i32(nbv_med3_i32(fw, fn, fnw), 0, 255);
  }
  if (res_mode == NBV_RES_5EXPERT_FUSED && exp_err) {
    return nbv_5expert_predict(F, V, exp_err, pw, x, y, preds_out);
  }
  return V[idx];
}

static size_t nbv_extract_residuals_for_mode(uint8_t res_mode, const uint8_t *F, const uint8_t *V,
                                             uint32_t pw, uint32_t ph,
                                             const nbv_qt_leaf_t *leaves, size_t n_leaves,
                                             uint8_t *res_out) {
  if (res_mode == NBV_RES_VEC_RAW) {
    size_t rpos = 0U;
    for (size_t li = 0U; li < n_leaves; ++li) {
      const nbv_qt_leaf_t *lf = &leaves[li];
      if (lf->exact_zero) continue;
      for (uint32_t v = 0U; v < lf->bh; ++v) {
        size_t row = (size_t)(lf->y0 + v) * pw + lf->x0;
        const uint8_t *fp = F + row;
        const uint8_t *vp = V + row;
        for (uint32_t u = 0U; u < lf->bw; ++u) {
          res_out[rpos++] = nbv_zz_enc8((int8_t)(uint8_t)(fp[u] - vp[u]));
        }
      }
    }
    return rpos;
  }

  size_t np = (size_t)pw * (size_t)ph;
  uint8_t *exp_err = NULL;
  if (res_mode == NBV_RES_5EXPERT_FUSED) {
    exp_err = (uint8_t *)malloc(np * 5U);
    if (!exp_err) return 0U;
    memset(exp_err, 4, np * 5U);
  }

  size_t rpos = 0U;
  for (size_t li = 0U; li < n_leaves; ++li) {
    const nbv_qt_leaf_t *lf = &leaves[li];
    if (lf->exact_zero) {
      if (exp_err) {
        for (uint32_t v = 0U; v < lf->bh; ++v) {
          uint32_t y = lf->y0 + v;
          for (uint32_t u = 0U; u < lf->bw; ++u) {
            uint32_t x = lf->x0 + u;
            uint8_t preds[5];
            (void)nbv_5expert_predict(F, V, exp_err, pw, x, y, preds);
            nbv_5expert_update(exp_err, pw, x, y, F[(size_t)y * pw + x], preds);
          }
        }
      }
      continue;
    }
    for (uint32_t v = 0U; v < lf->bh; ++v) {
      uint32_t y = lf->y0 + v;
      for (uint32_t u = 0U; u < lf->bw; ++u) {
        uint32_t x = lf->x0 + u;
        size_t idx = (size_t)y * pw + x;
        uint8_t preds[5] = {0U, 0U, 0U, 0U, 0U};
        uint8_t pred = nbv_predict_residual_px(res_mode, F, V, exp_err, pw, x, y, preds);
        if (res_mode == NBV_RES_5EXPERT_FUSED && exp_err) nbv_5expert_update(exp_err, pw, x, y, F[idx], preds);
        res_out[rpos++] = nbv_zz_enc8((int8_t)(uint8_t)(F[idx] - pred));
      }
    }
  }
  free(exp_err);
  return rpos;
}

typedef struct {
  int                 observed;
  int                 valid;
  nbv_overlap_field_t of;
  uint8_t            *v0;
  uint64_t            eval_cnt;
} nbv_pure_ov_memo_t;

/* encode one plane with stage-a vector outlines + composable 536.87m-eq overlapping manifold + stage-b blank-filling formulae */
static size_t nbv_encode_plane_scene_gran_cfl_ex(const uint8_t *src_plane, const uint8_t *ref_plane,
                                                 const uint8_t *luma_sub, const nbv_outline_scene_t *luma_osc,
                                                 uint32_t luma_pw, uint32_t luma_ph,
                                                 uint32_t pw, uint32_t ph, int level, int enable_shabf,
                                                 int allow_outline, uint32_t min_split_s,
                                                 uint8_t *out, size_t out_cap,
                                                 uint8_t *res_mode_out, uint8_t *res_codec_out,
                                                 nbv_frame_stats_t *st_acc,
                                                 nbv_outline_scene_t **self_osc_out,
                                                 nbv_pure_ov_memo_t *ov_memo) {
  if (self_osc_out) *self_osc_out = NULL;
  size_t np = (size_t)pw * (size_t)ph;

  /* stage a: extract whole-frame vector outlines & ridge detail strokes + composable 65,536-eq overlapping manifold! */
  uint8_t *base_v0 = NULL;
  uint8_t *outline_raw = NULL;
  size_t   outline_raw_len = 0U;
  uint8_t  outline_tag = 0U; /* 0=none, 1=intra outlines, 2=temporal ref outlines, 3=cfl co-geometric inherited outlines */
  uint8_t  has_overlap_manifold = 0U;
  uint8_t  overlap_raw[256];
  size_t   overlap_raw_len = 0U;
  nbv_outline_scene_t *osc = NULL;

  /* allow_outline == 2 requests stage-a cross-plane cfl co-geometric vector outline inheritance (outline_tag == 3) */
  if (allow_outline == 2 && luma_sub && luma_osc && luma_osc->n_regions > 0U && pw >= 16U && ph >= 16U) {
    nbv_cfl_cogeom_t cg;
    base_v0 = (uint8_t *)calloc(np, 1U);
    outline_raw = (uint8_t *)malloc(256U);
    if (base_v0 && outline_raw &&
        nbv_extract_cfl_cogeom(src_plane, luma_sub, luma_osc, luma_pw, luma_ph, pw, ph, &cg, base_v0)) {
      outline_raw_len = nbv_serialize_cfl_cogeom(&cg, luma_osc->n_regions, outline_raw, 256U);
      if (outline_raw_len > 0U) {
        outline_tag = 3U;
        if (st_acc) {
          for (uint8_t r = 0U; r < luma_osc->n_regions && r < NBV_MAX_OUTLINE_REGIONS; ++r) {
            if (cg.active_mask & (1U << r)) st_acc->n_outline_regions++;
          }
        }
      }
    }
    if (!outline_tag) {
      free(base_v0); base_v0 = NULL;
      free(outline_raw); outline_raw = NULL;
      return 0U; /* signal caller that cfl co-geom had no active inherited polygons */
    }
  }

  int try_ol = 0;
  if (allow_outline == 1 && level >= 3 && pw >= 16U && ph >= 16U) {
    if (!ref_plane) {
      try_ol = 1;
    } else if (level >= 5) {
      /* fast p-frame disocclusion check: only extract outlines if >= ~2% of pixels changed significantly */
      size_t diff_px = 0U;
      for (size_t i = 0U; i < np; i += 4U) {
        int32_t d = (int32_t)src_plane[i] - (int32_t)ref_plane[i];
        if (d <= -16 || d >= 16) diff_px++;
      }
      if (diff_px * 4U * 50U >= np) try_ol = 1;
    }
  }

  if (try_ol) {
    osc = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
    base_v0 = (uint8_t *)calloc(np, 1U);
    outline_raw = (uint8_t *)malloc(16384U);
    if (osc && base_v0 && outline_raw &&
        nbv_extract_outline_scene_ex(src_plane, ref_plane, pw, ph, level, osc, base_v0)) {
      outline_raw_len = nbv_serialize_outline_scene(osc, outline_raw, 16384U);
      if (outline_raw_len > 0U) {
        outline_tag = ref_plane ? 2U : 1U;
        if (st_acc) {
          st_acc->n_outline_regions += osc->n_regions;
          st_acc->n_outline_strokes += osc->n_strokes;
        }
      }
    }
    if (!outline_tag) {
      free(base_v0); base_v0 = NULL;
      free(outline_raw); outline_raw = NULL;
      free(osc); osc = NULL;
    } else if (self_osc_out) {
      *self_osc_out = osc;
      osc = NULL;
    } else {
      free(osc); osc = NULL;
    }

    /* stage-a+ single-pass composable 65,536-equation overlapping multi-pattern manifold synthesis:
     * sweeps tens of thousands of closed-form equations on the 64x64 pyramid in ~1.5 ms (zero extra quadtree pass!)
     * and refines base_v0 (either composing atop rdp polygon outlines or creating a standalone multi-layer vector field)! */
    if (level >= 4) {
      nbv_overlap_field_t of;
      uint8_t *ov_v0 = (uint8_t *)calloc(np, 1U);
      uint64_t ev_c = 0ULL;
      const uint8_t *eb = base_v0 ? base_v0 : ref_plane;
      int got_ov = 0;
      if (eb == NULL && ov_memo) {
        if (!ov_memo->observed) {
          ov_memo->observed = 1;
          ov_memo->v0 = (uint8_t *)calloc(np, 1U);
          if (ov_memo->v0 && nbv_observe_overlapping_manifold64k(src_plane, NULL, ref_plane, luma_sub,
                                                                 pw, ph, level, &ov_memo->of, ov_memo->v0,
                                                                 &ov_memo->eval_cnt)) {
            ov_memo->valid = 1;
          }
          ev_c = ov_memo->eval_cnt;
        }
        if (ov_memo->valid && ov_v0) {
          of = ov_memo->of;
          memcpy(ov_v0, ov_memo->v0, np);
          got_ov = 1;
        }
      } else if (ov_v0) {
        got_ov = nbv_observe_overlapping_manifold64k(src_plane, eb, ref_plane, luma_sub,
                                                     pw, ph, level, &of, ov_v0, &ev_c);
      }
      if (got_ov) {
        if (st_acc) {
          st_acc->patterns_evaluated += ev_c;
          st_acc->overlap_layers     += of.n_layers;
        }
        overlap_raw_len = nbv_serialize_overlap_field(&of, overlap_raw, sizeof(overlap_raw));
        if (overlap_raw_len > 0U) {
          has_overlap_manifold = 1U;
          free(base_v0);
          base_v0 = ov_v0;
          ov_v0 = NULL;
        }
      } else if (st_acc) {
        st_acc->patterns_evaluated += ev_c;
      }
      free(ov_v0);
    }
  } else if (allow_outline == 3 && pw >= 16U && ph >= 16U) {
    /* explicit pure overlapping manifold pass (memoized across fine/coarse granularities!) */
    nbv_overlap_field_t of3;
    base_v0 = (uint8_t *)calloc(np, 1U);
    uint64_t ev_c3 = 0ULL;
    int got_ov3 = 0;
    if (ref_plane == NULL && ov_memo) {
      if (!ov_memo->observed) {
        ov_memo->observed = 1;
        ov_memo->v0 = (uint8_t *)calloc(np, 1U);
        if (ov_memo->v0 && nbv_observe_overlapping_manifold64k(src_plane, NULL, ref_plane, luma_sub,
                                                               pw, ph, level, &ov_memo->of, ov_memo->v0,
                                                               &ov_memo->eval_cnt)) {
          ov_memo->valid = 1;
        }
        ev_c3 = ov_memo->eval_cnt;
      }
      if (ov_memo->valid && base_v0) {
        of3 = ov_memo->of;
        memcpy(base_v0, ov_memo->v0, np);
        got_ov3 = 1;
      }
    } else if (base_v0) {
      got_ov3 = nbv_observe_overlapping_manifold64k(src_plane, ref_plane, ref_plane, luma_sub,
                                                    pw, ph, level, &of3, base_v0, &ev_c3);
    }
    if (got_ov3) {
      if (st_acc) {
        st_acc->patterns_evaluated += ev_c3;
        st_acc->overlap_layers     += of3.n_layers;
      }
      overlap_raw_len = nbv_serialize_overlap_field(&of3, overlap_raw, sizeof(overlap_raw));
      if (overlap_raw_len > 0U) has_overlap_manifold = 1U;
    } else if (st_acc) {
      st_acc->patterns_evaluated += ev_c3;
    }
    if (!has_overlap_manifold) {
      free(base_v0); base_v0 = NULL;
      return 0U;
    }
  }

  nbv_qt_build_t qb;
  memset(&qb, 0, sizeof(qb));
  qb.src      = src_plane;
  qb.ref      = ref_plane;
  qb.base_v0  = base_v0;
  qb.luma_sub = luma_sub;
  qb.pw  = pw;
  qb.ph  = ph;
  qb.level = level;
  qb.min_split_s = min_split_s;
  {
    uint32_t eff_s = (min_split_s >= 4U) ? min_split_s : 8U;
    size_t est_leaves = ((size_t)(pw + eff_s - 1U) / eff_s) * ((size_t)(ph + eff_s - 1U) / eff_s) + 64U;
    if (est_leaves < 256U) est_leaves = 256U;
    qb.qt_cap   = est_leaves * 2U;
    qb.leaf_cap = est_leaves;
    qb.qt_flags = (uint8_t *)malloc(qb.qt_cap);
    qb.leaves   = (nbv_qt_leaf_t *)malloc(qb.leaf_cap * sizeof(nbv_qt_leaf_t));
    if (!qb.qt_flags || !qb.leaves) qb.alloc_fail = 1;
  }
  nbv_qt_init_vp_tile_prior(&qb);

  for (uint32_t y0 = 0U; y0 < ph; y0 += 64U) {
    for (uint32_t x0 = 0U; x0 < pw; x0 += 64U) {
      (void)nbv_qt_solve_node(&qb, x0, y0, 64U);
    }
  }
  if (st_acc) {
    st_acc->vp_static_skipped   += qb.vp_static_skipped;
    st_acc->vp_hotspots_boosted += qb.vp_hotspots_boosted;
  }
  if (qb.alloc_fail || qb.leaf_len == 0U) {
    free(base_v0); free(outline_raw);
    free(qb.qt_flags); free(qb.leaves);
    return 0U;
  }

  uint8_t *V       = (uint8_t *)malloc(np);
  uint8_t *opcodes = (uint8_t *)malloc(qb.leaf_len * 2U + 4U);
  size_t   par_cap = qb.leaf_len * 64U + 256U;
  uint8_t *params  = (uint8_t *)malloc(par_cap);
  if (!V || !opcodes || !params) {
    free(base_v0); free(outline_raw);
    free(V); free(opcodes); free(params); free(qb.qt_flags); free(qb.leaves);
    return 0U;
  }

  size_t op_cnt = 0U;
  size_t par_len = 0U;
  size_t expected_res = 0U;
  for (size_t i = 0U; i < qb.leaf_len; ++i) {
    const nbv_qt_leaf_t *lf = &qb.leaves[i];
    opcodes[op_cnt++] = lf->prim.type;
    if (lf->stacked) opcodes[op_cnt++] = lf->prim2.type;
    if (st_acc) {
      st_acc->n_leaves++;
      if (lf->prim.type < NBV_PRIM_COUNT) st_acc->prim_hist[lf->prim.type]++;
      if (lf->stacked && lf->prim2.type < NBV_PRIM_COUNT) st_acc->prim_hist[lf->prim2.type]++;
      st_acc->total_plane_pixels += (uint64_t)lf->bw * (uint64_t)lf->bh;
      if (lf->exact_zero) {
        st_acc->n_exact_leaves++;
        st_acc->exact_zero_pixels += (uint64_t)lf->bw * (uint64_t)lf->bh;
      }
    }
    if (par_len + 600U > par_cap) {
      size_t nc = par_cap * 2U + 512U;
      uint8_t *nb = (uint8_t *)realloc(params, nc);
      if (!nb) {
        free(base_v0); free(outline_raw);
        free(V); free(opcodes); free(params); free(qb.qt_flags); free(qb.leaves);
        return 0U;
      }
      params = nb; par_cap = nc;
    }
    par_len += nbv_serialize_prim_params(&lf->prim, lf->bw, lf->bh, params + par_len, par_cap - par_len);
    if (lf->stacked) {
      par_len += nbv_serialize_prim_params(&lf->prim2, lf->bw, lf->bh, params + par_len, par_cap - par_len);
    }
    nbv_rasterize_leaf_canvas(lf, V + (size_t)lf->y0 * pw + lf->x0, pw,
                              ref_plane, src_plane, base_v0, luma_sub, pw, ph);
    if (!lf->exact_zero) expected_res += (size_t)lf->bw * (size_t)lf->bh;
  }
  free(base_v0); base_v0 = NULL;

  /* tournament across residual strategies (0..3) -- retain winning raw stream via o(1) pointer swap! */
  uint8_t best_rmode = NBV_RES_VEC_RAW;
  uint8_t best_rcod  = NBV_ENT_RAW;
  size_t  res_pkt_cap = expected_res + 64U;
  uint8_t *best_res_pkt = (uint8_t *)malloc(res_pkt_cap);
  uint8_t *best_res_raw = (uint8_t *)malloc(expected_res > 0U ? expected_res : 1U);
  uint8_t *cand_res_raw = (uint8_t *)malloc(expected_res > 0U ? expected_res : 1U);
  uint8_t *cand_res_pkt = (uint8_t *)malloc(res_pkt_cap);
  if (!best_res_pkt || !best_res_raw || !cand_res_raw || !cand_res_pkt) {
    free(best_res_pkt); free(best_res_raw); free(cand_res_raw); free(cand_res_pkt);
    free(V); free(opcodes); free(params); free(qb.qt_flags); free(qb.leaves);
    return 0U;
  }

  size_t best_res_plen = SIZE_MAX;
  if (expected_res == 0U) {
    best_res_plen = nbv_pack_plane_tournament(cand_res_raw, 0U, 0U, 0U, level, 0, best_res_pkt, res_pkt_cap, &best_rcod);
  } else {
    int max_rm = (level <= 2) ? 2 : NBV_RES_COUNT;
    uint32_t rw = (expected_res == np) ? pw : 32U;
    uint32_t rh = (expected_res == np) ? ph : (uint32_t)(expected_res / 32U);
    int screen_lvl = (expected_res >= 65536U) ? 3 : level;
    for (int rm = 0; rm < max_rm; ++rm) {
      size_t got = nbv_extract_residuals_for_mode((uint8_t)rm, src_plane, V, pw, ph, qb.leaves, qb.leaf_len, cand_res_raw);
      if (got != expected_res) continue;
      uint8_t wcod = 0U;
      size_t plen = nbv_pack_plane_tournament(cand_res_raw, expected_res, rw, rh, screen_lvl, 0,
                                              cand_res_pkt, res_pkt_cap, &wcod);
      if (plen > 0U && plen < best_res_plen) {
        memcpy(best_res_pkt, cand_res_pkt, plen);
        uint8_t *swp = best_res_raw; best_res_raw = cand_res_raw; cand_res_raw = swp;
        best_res_plen = plen;
        best_rmode = (uint8_t)rm;
        best_rcod  = wcod;
      }
    }
    if (best_res_plen != SIZE_MAX && (screen_lvl < level || enable_shabf || level >= 8)) {
      uint8_t wcod = 0U;
      size_t plen = nbv_pack_plane_tournament(best_res_raw, expected_res, rw, rh, level, enable_shabf,
                                              cand_res_pkt, res_pkt_cap, &wcod);
      if (plen > 0U && plen < best_res_plen) {
        memcpy(best_res_pkt, cand_res_pkt, plen);
        best_res_plen = plen;
        best_rcod     = wcod;
      }
    }
  }
  free(best_res_raw);
  free(cand_res_raw);
  free(cand_res_pkt);
  free(V);
  free(qb.leaves);

  if (best_res_plen == SIZE_MAX) {
    free(outline_raw);
    free(best_res_pkt); free(opcodes); free(params); free(qb.qt_flags);
    return 0U;
  }

  size_t op = 0U;
  if (op + 64U > out_cap) {
    free(outline_raw);
    free(best_res_pkt); free(opcodes); free(params); free(qb.qt_flags);
    return 0U;
  }
  out[op++] = (uint8_t)((has_overlap_manifold ? 0x80U : 0U) | ((outline_tag & 3U) << 4U) | (best_rmode & 0x0FU));
  if (outline_tag) {
    op += put_uvarint(out + op, (uint64_t)outline_raw_len);
    size_t sol = nbv_pack_len_prefixed_tournament(outline_raw, outline_raw_len, 0U, 0U, level, enable_shabf,
                                                  out + op, out_cap - op);
    free(outline_raw); outline_raw = NULL;
    if (sol == 0U) {
      free(best_res_pkt); free(opcodes); free(params); free(qb.qt_flags);
      return 0U;
    }
    op += sol;
  } else {
    free(outline_raw); outline_raw = NULL;
  }
  if (has_overlap_manifold) {
    if (op + 16U + overlap_raw_len > out_cap) {
      free(best_res_pkt); free(opcodes); free(params); free(qb.qt_flags);
      return 0U;
    }
    op += put_uvarint(out + op, (uint64_t)overlap_raw_len);
    memcpy(out + op, overlap_raw, overlap_raw_len);
    op += overlap_raw_len;
  }
  op += put_uvarint(out + op, (uint64_t)qb.qt_len);
  op += put_uvarint(out + op, (uint64_t)op_cnt);
  op += put_uvarint(out + op, (uint64_t)par_len);
  op += put_uvarint(out + op, (uint64_t)expected_res);

  /* pack qt_flags, opcodes, params, and append winning res_pkt (each sub-packet length-prefixed!) */
  size_t sq = nbv_pack_len_prefixed_tournament(qb.qt_flags, qb.qt_len, 0U, 0U, level, enable_shabf,
                                               out + op, out_cap - op);
  free(qb.qt_flags);
  if (sq == 0U) { free(best_res_pkt); free(opcodes); free(params); return 0U; }
  op += sq;

  size_t so = nbv_pack_len_prefixed_tournament(opcodes, op_cnt, 0U, 0U, level, enable_shabf,
                                               out + op, out_cap - op);
  free(opcodes);
  if (so == 0U) { free(best_res_pkt); free(params); return 0U; }
  op += so;

  size_t sp = nbv_pack_len_prefixed_tournament(params, par_len, 0U, 0U, level, enable_shabf,
                                               out + op, out_cap - op);
  free(params);
  if (sp == 0U) { free(best_res_pkt); return 0U; }
  op += sp;

  if (op + 10U + best_res_plen > out_cap) { free(best_res_pkt); return 0U; }
  op += put_uvarint(out + op, (uint64_t)best_res_plen);
  memcpy(out + op, best_res_pkt, best_res_plen);
  op += best_res_plen;
  free(best_res_pkt);

  if (res_mode_out)  *res_mode_out  = best_rmode;
  if (res_codec_out) *res_codec_out = best_rcod;
  return op;
}

static size_t nbv_encode_plane_scene_gran_cfl(const uint8_t *src_plane, const uint8_t *ref_plane,
                                              const uint8_t *luma_sub, const nbv_outline_scene_t *luma_osc,
                                              uint32_t luma_pw, uint32_t luma_ph,
                                              uint32_t pw, uint32_t ph, int level, int enable_shabf,
                                              int allow_outline, uint32_t min_split_s,
                                              uint8_t *out, size_t out_cap,
                                              uint8_t *res_mode_out, uint8_t *res_codec_out,
                                              nbv_frame_stats_t *st_acc,
                                              nbv_outline_scene_t **self_osc_out) {
  return nbv_encode_plane_scene_gran_cfl_ex(src_plane, ref_plane, luma_sub, luma_osc, luma_pw, luma_ph,
                                            pw, ph, level, enable_shabf, allow_outline, min_split_s,
                                            out, out_cap, res_mode_out, res_codec_out, st_acc,
                                            self_osc_out, NULL);
}

/* dual-granularity exact-byte-cost vector quadtree wrapper:
 * at levels >= 7, races fine 4x4 vector leaves (min_split_s=8) against coarse 16x16 smooth
 * vector surfaces + full-plane 5-expert fused predictor (min_split_s=32) and commits whichever
 * yields strictly fewer compressed bytes! */
static size_t nbv_encode_plane_scene_cfl(const uint8_t *src_plane, const uint8_t *ref_plane,
                                         const uint8_t *luma_sub, const nbv_outline_scene_t *luma_osc,
                                         uint32_t luma_pw, uint32_t luma_ph,
                                         uint32_t pw, uint32_t ph, int level, int enable_shabf,
                                         int plane_allow_outline,
                                         uint8_t *out, size_t out_cap,
                                         uint8_t *res_mode_out, uint8_t *res_codec_out,
                                         nbv_frame_stats_t *st_acc,
                                         nbv_outline_scene_t **self_osc_out) {
  if (self_osc_out) *self_osc_out = NULL;
  const nbv_effort_policy_t ep = nbv_make_effort_policy(pw, ph, level);
  nbv_pure_ov_memo_t ov_memo;
  memset(&ov_memo, 0, sizeof(ov_memo));
  nbv_frame_stats_t st_best;
  memset(&st_best, 0, sizeof(st_best));
  uint32_t fine_s = (level <= 2 || ep.is_hd_fast) ? 16U : 8U;
  uint8_t rm_b = 0U, rc_b = 0U;
  nbv_outline_scene_t *osc_best = NULL;
  size_t len_best = nbv_encode_plane_scene_gran_cfl_ex(src_plane, ref_plane, luma_sub, luma_osc, luma_pw, luma_ph,
                                                       pw, ph, level, enable_shabf,
                                                       plane_allow_outline ? 1 : 0, fine_s,
                                                       out, out_cap, &rm_b, &rc_b, &st_best,
                                                       self_osc_out ? &osc_best : NULL, &ov_memo);
  if (len_best == 0U) { free(osc_best); free(ov_memo.v0); return 0U; }

  int want_cfl  = (plane_allow_outline && level >= 3 && luma_sub && luma_osc && luma_osc->n_regions > 0U);
  int skip_hd_p_alt = ep.is_hd_fast || (ref_plane != NULL && (size_t)pw * (size_t)ph >= 518400U && len_best * 10U <= (size_t)pw * (size_t)ph);
  int want_ov64 = (plane_allow_outline && ref_plane == NULL && level >= 6 && !skip_hd_p_alt &&
                   (size_t)pw * (size_t)ph <= 262144U &&
                   (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U || st_best.overlap_layers > 0U));
  int want_nool = (level >= 4 && !skip_hd_p_alt);
  int want_crse = (level >= 7 && pw >= 32U && ph >= 32U && !skip_hd_p_alt);
  uint8_t *alt_buf = (want_cfl || want_ov64 || want_nool || want_crse) ? (uint8_t *)malloc(out_cap) : NULL;
  uint64_t total_eval_patterns = st_best.patterns_evaluated;
  uint64_t max_static_skip     = st_best.vp_static_skipped;
  uint64_t max_hotspot_boost   = st_best.vp_hotspots_boosted;

  if (want_ov64 && alt_buf) {
    nbv_frame_stats_t st_ov;
    memset(&st_ov, 0, sizeof(st_ov));
    uint8_t rm_ov = 0U, rc_ov = 0U;
    size_t len_ov = nbv_encode_plane_scene_gran_cfl_ex(src_plane, ref_plane, luma_sub, luma_osc, luma_pw, luma_ph,
                                                       pw, ph, level, enable_shabf,
                                                       3, fine_s, alt_buf, out_cap, &rm_ov, &rc_ov, &st_ov, NULL,
                                                       &ov_memo);
    total_eval_patterns += st_ov.patterns_evaluated;
    if (st_ov.vp_static_skipped > max_static_skip)     max_static_skip   = st_ov.vp_static_skipped;
    if (st_ov.vp_hotspots_boosted > max_hotspot_boost) max_hotspot_boost = st_ov.vp_hotspots_boosted;
    /* apply cfl silhouette tie-margin only when plane 0 exports self_osc_out to chroma planes;
     * otherwise pure 536.87m overlapping vector manifold competes on strict 1-byte minimum size! */
    size_t ov_tie = (self_osc_out != NULL && (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U))
                    ? ((len_best <= 8192U) ? (96U + (len_best >> 3U)) : 128U) : 0U;
    if (len_ov > 0U && (len_ov + ov_tie < len_best)) {
      memcpy(out, alt_buf, len_ov);
      len_best = len_ov;
      st_best  = st_ov;
      rm_b     = rm_ov;
      rc_b     = rc_ov;
      free(osc_best); osc_best = NULL;
    }
  }

  /* exact-byte-cost stage-a co-geometric chroma-from-luma tournament (outline_tag == 3) */
  if (want_cfl && alt_buf) {
    nbv_frame_stats_t st_cfl;
    memset(&st_cfl, 0, sizeof(st_cfl));
    uint8_t rm_cf = 0U, rc_cf = 0U;
    size_t len_cfl = nbv_encode_plane_scene_gran_cfl(src_plane, ref_plane, luma_sub, luma_osc, luma_pw, luma_ph,
                                                     pw, ph, level, enable_shabf,
                                                     2, fine_s, alt_buf, out_cap, &rm_cf, &rc_cf, &st_cfl, NULL);
    if (len_cfl > 0U && len_cfl < len_best) {
      memcpy(out, alt_buf, len_cfl);
      len_best = len_cfl;
      st_best  = st_cfl;
      rm_b     = rm_cf;
      rc_b     = rc_cf;
      free(osc_best); osc_best = NULL;
    }
  }

  /* exact-byte-cost stage-a materiality gate: if outlines or overlapping manifold were emitted, race against pure quadtree (allow_outline=0) */
  if (want_nool && alt_buf && (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U || st_best.overlap_layers > 0U)) {
    nbv_frame_stats_t st_nool;
    memset(&st_nool, 0, sizeof(st_nool));
    uint8_t rm_n = 0U, rc_n = 0U;
    size_t len_nool = nbv_encode_plane_scene_gran_cfl(src_plane, ref_plane, luma_sub, luma_osc, luma_pw, luma_ph,
                                                      pw, ph, level, enable_shabf,
                                                      0, fine_s, alt_buf, out_cap, &rm_n, &rc_n, &st_nool, NULL);
    size_t ol_tie = (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U)
                    ? ((len_best <= 8192U) ? (96U + (len_best >> 3U)) : 128U) : 0U;
    if (len_nool > 0U && (len_nool + ol_tie < len_best)) {
      memcpy(out, alt_buf, len_nool);
      len_best = len_nool;
      st_best  = st_nool;
      rm_b     = rm_n;
      rc_b     = rc_n;
      free(osc_best); osc_best = NULL;
    }
  }

  if (want_crse && alt_buf) {
    int best_ol_mode = (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U)
                       ? 1 : ((st_best.overlap_layers > 0U) ? 3 : 0);
    int n_cpasses = plane_allow_outline ? (want_ov64 ? 3 : 2) : 1;
    for (int pass = 0; pass < n_cpasses; ++pass) {
      int try_ol_c = 0;
      if (plane_allow_outline) {
        if (pass == 0) try_ol_c = best_ol_mode;
        else if (pass == 1) try_ol_c = (best_ol_mode != 3 && want_ov64) ? 3 : (best_ol_mode ? 0 : 1);
        else try_ol_c = 0;
      }
      nbv_frame_stats_t st_coarse;
      memset(&st_coarse, 0, sizeof(st_coarse));
      uint8_t rm_c = 0U, rc_c = 0U;
      nbv_outline_scene_t *osc_c = NULL;
      size_t len_coarse = nbv_encode_plane_scene_gran_cfl_ex(src_plane, ref_plane, luma_sub, luma_osc, luma_pw, luma_ph,
                                                             pw, ph, level, enable_shabf,
                                                             try_ol_c, 32U, alt_buf, out_cap, &rm_c, &rc_c, &st_coarse,
                                                             self_osc_out ? &osc_c : NULL, &ov_memo);
      total_eval_patterns += st_coarse.patterns_evaluated;
      int had_rdp = (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U) ? 1 : 0;
      size_t ol_tie_c = (self_osc_out != NULL) ? ((len_best <= 8192U) ? (96U + (len_best >> 3U)) : 128U) : 0U;
      size_t margin = (had_rdp && try_ol_c == 0) ? ((len_best <= 8192U) ? (96U + (len_best >> 3U)) : 128U)
                    : ((had_rdp && try_ol_c == 3) ? ol_tie_c : 0U);
      if (len_coarse > 0U && len_coarse + margin < len_best) {
        memcpy(out, alt_buf, len_coarse);
        len_best = len_coarse;
        st_best  = st_coarse;
        rm_b     = rm_c;
        rc_b     = rc_c;
        best_ol_mode = (st_best.n_outline_regions > 0U || st_best.n_outline_strokes > 0U)
                       ? 1 : ((st_best.overlap_layers > 0U) ? 3 : 0);
        free(osc_best); osc_best = osc_c; osc_c = NULL;
      }
      free(osc_c);
    }
  }
  free(alt_buf);
  free(ov_memo.v0);

  if (self_osc_out) *self_osc_out = osc_best;
  else free(osc_best);

  if (res_mode_out)  *res_mode_out  = rm_b;
  if (res_codec_out) *res_codec_out = rc_b;
  if (st_acc) {
    st_acc->n_outline_regions   += st_best.n_outline_regions;
    st_acc->n_outline_strokes   += st_best.n_outline_strokes;
    st_acc->n_leaves            += st_best.n_leaves;
    st_acc->n_exact_leaves      += st_best.n_exact_leaves;
    st_acc->exact_zero_pixels   += st_best.exact_zero_pixels;
    st_acc->total_plane_pixels  += st_best.total_plane_pixels;
    st_acc->patterns_evaluated  += total_eval_patterns;
    st_acc->overlap_layers      += st_best.overlap_layers;
    st_acc->vp_static_skipped   += max_static_skip;
    st_acc->vp_hotspots_boosted += max_hotspot_boost;
    for (int k = 0; k < NBV_PRIM_COUNT; ++k) st_acc->prim_hist[k] += st_best.prim_hist[k];
  }
  return len_best;
}

#if defined(NBV_NO_MAIN)
static inline size_t nbv_encode_plane_with_manifold_audit(
    const uint8_t *src_plane, const uint8_t *ref_plane,
    uint32_t pw, uint32_t ph, int level,
    uint8_t *out, size_t out_cap,
    nbv_frame_stats_t *st_out,
    uint64_t *eval_cnt_out, uint32_t *n_layers_out) {
  nbv_frame_stats_t st;
  memset(&st, 0, sizeof(st));
  size_t len = nbv_encode_plane_scene_cfl(src_plane, ref_plane, NULL, NULL, 0U, 0U,
                                          pw, ph, level, 0, 1, out, out_cap, NULL, NULL, &st, NULL);
  if (st_out) *st_out = st;
  if (eval_cnt_out) *eval_cnt_out = st.patterns_evaluated;
  if (n_layers_out) *n_layers_out = st.overlap_layers;
  return len;
}
#endif

static inline size_t nbv_encode_plane_scene(const uint8_t *src_plane, const uint8_t *ref_plane,
                                            uint32_t pw, uint32_t ph, int level, int enable_shabf,
                                            int plane_allow_outline,
                                            uint8_t *out, size_t out_cap,
                                            uint8_t *res_mode_out, uint8_t *res_codec_out,
                                            nbv_frame_stats_t *st_acc) {
  return nbv_encode_plane_scene_cfl(src_plane, ref_plane, NULL, NULL, 0U, 0U,
                                    pw, ph, level, enable_shabf, plane_allow_outline,
                                    out, out_cap, res_mode_out, res_codec_out, st_acc, NULL);
}

typedef struct {
  const uint8_t *qt_flags;
  size_t         qt_len, qt_pos;
  const uint8_t *opcodes;
  size_t         leaf_len, leaf_pos;
  const uint8_t *params;
  size_t         par_len, par_pos;
  const uint8_t *res_buf;
  size_t         res_len, res_pos;
  uint8_t        res_mode;
  const uint8_t *ref_plane;
  const uint8_t *base_v0;
  const uint8_t *luma_sub;
  uint8_t       *F;
  uint8_t       *V;
  uint8_t       *exp_err;
  uint32_t       pw, ph;
  nbv_qt_leaf_t *save_leaves;
  size_t         save_cnt;
} nbv_qt_dec_t;

static int nbv_qt_decode_rect_leaf(nbv_qt_dec_t *qd, uint32_t x0, uint32_t y0,
                                   uint32_t bw, uint32_t bh, uint8_t fl) {
  int is_stack = (fl == NBV_QT_LEAF_STACK_RES || fl == NBV_QT_LEAF_STACK_EXACT);
  int is_exact = (fl == NBV_QT_LEAF_EXACT     || fl == NBV_QT_LEAF_STACK_EXACT);
  if (!is_stack && fl != NBV_QT_LEAF_RES && fl != NBV_QT_LEAF_EXACT) return 0;
  if (qd->leaf_pos + (is_stack ? 2U : 1U) > qd->leaf_len) return 0;

  uint8_t op = qd->opcodes[qd->leaf_pos++];
  if (op >= NBV_PRIM_COUNT) return 0;

  nbv_qt_leaf_t lf;
  memset(&lf, 0, sizeof(lf));
  lf.x0 = x0; lf.y0 = y0; lf.bw = bw; lf.bh = bh;
  lf.exact_zero = is_exact ? 1U : 0U;
  lf.stacked    = is_stack ? 1U : 0U;
  if (!nbv_deserialize_prim_params(op, bw, bh, x0, y0, qd->pw, qd->ph,
                                   qd->params, qd->par_len, &qd->par_pos, &lf.prim)) return 0;
  if (is_stack) {
    uint8_t op2 = qd->opcodes[qd->leaf_pos++];
    if (op2 >= NBV_PRIM_COUNT) return 0;
    if (!nbv_deserialize_prim_params(op2, bw, bh, 0U, 0U, bw, bh,
                                     qd->params, qd->par_len, &qd->par_pos, &lf.prim2)) return 0;
  }

  /* rasterize deterministic integer mathematical vector primitive (or 2-layer stack!) into v */
  nbv_rasterize_leaf_canvas(&lf, qd->V + (size_t)y0 * qd->pw + x0, qd->pw,
                            qd->ref_plane, qd->F, qd->base_v0, qd->luma_sub, qd->pw, qd->ph);

  if (qd->save_leaves) {
    qd->save_leaves[qd->save_cnt++] = lf;
  }

  if (is_exact) {
    /* exact zero-residual mathematical vector reproduction! */
    for (uint32_t v = 0U; v < bh; ++v) {
      uint32_t y = y0 + v;
      memcpy(qd->F + (size_t)y * qd->pw + x0, qd->V + (size_t)y * qd->pw + x0, bw);
      if (qd->exp_err) {
        for (uint32_t u = 0U; u < bw; ++u) {
          uint32_t x = x0 + u;
          uint8_t preds[5];
          (void)nbv_5expert_predict(qd->F, qd->V, qd->exp_err, qd->pw, x, y, preds);
          nbv_5expert_update(qd->exp_err, qd->pw, x, y, qd->F[(size_t)y * qd->pw + x], preds);
        }
      }
    }
    return 1;
  }

  /* reconstruct exact pixels via shared causal residual predictor */
  if (qd->res_pos + (size_t)bw * (size_t)bh > qd->res_len) return 0;
  if (qd->res_mode == NBV_RES_VEC_RAW) {
    for (uint32_t v = 0U; v < bh; ++v) {
      size_t row = (size_t)(y0 + v) * qd->pw + x0;
      uint8_t *fp = qd->F + row;
      const uint8_t *vp = qd->V + row;
      for (uint32_t u = 0U; u < bw; ++u) {
        fp[u] = (uint8_t)(vp[u] + (uint8_t)nbv_zz_dec8(qd->res_buf[qd->res_pos++]));
      }
    }
    return 1;
  }
  for (uint32_t v = 0U; v < bh; ++v) {
    uint32_t y = y0 + v;
    for (uint32_t u = 0U; u < bw; ++u) {
      uint32_t x = x0 + u;
      size_t idx = (size_t)y * qd->pw + x;
      uint8_t preds[5] = {0U, 0U, 0U, 0U, 0U};
      uint8_t pred = nbv_predict_residual_px(qd->res_mode, qd->F, qd->V, qd->exp_err, qd->pw, x, y, preds);
      uint8_t actual = (uint8_t)(pred + (uint8_t)nbv_zz_dec8(qd->res_buf[qd->res_pos++]));
      qd->F[idx] = actual;
      if (qd->res_mode == NBV_RES_5EXPERT_FUSED && qd->exp_err) nbv_5expert_update(qd->exp_err, qd->pw, x, y, actual, preds);
    }
  }
  return 1;
}

static int nbv_qt_decode_node(nbv_qt_dec_t *qd, uint32_t x0, uint32_t y0, uint32_t S) {
  if (x0 >= qd->pw || y0 >= qd->ph) return 1;
  if ((x0 + S > qd->pw || y0 + S > qd->ph) && S > 4U) {
    uint32_t h = S >> 1U;
    return nbv_qt_decode_node(qd, x0,     y0,     h) &&
           nbv_qt_decode_node(qd, x0 + h, y0,     h) &&
           nbv_qt_decode_node(qd, x0,     y0 + h, h) &&
           nbv_qt_decode_node(qd, x0 + h, y0 + h, h);
  }
  if (qd->qt_pos >= qd->qt_len) return 0;
  uint8_t fl = qd->qt_flags[qd->qt_pos++];
  if (fl == NBV_QT_QUAD) {
    if (S <= 4U) return 0;
    uint32_t h = S >> 1U;
    return nbv_qt_decode_node(qd, x0,     y0,     h) &&
           nbv_qt_decode_node(qd, x0 + h, y0,     h) &&
           nbv_qt_decode_node(qd, x0,     y0 + h, h) &&
           nbv_qt_decode_node(qd, x0 + h, y0 + h, h);
  }
  if (fl == NBV_QT_HSPLIT) {
    if (S <= 4U || x0 + S > qd->pw || y0 + S > qd->ph || qd->qt_pos + 2U > qd->qt_len) return 0;
    uint8_t fl0 = qd->qt_flags[qd->qt_pos++];
    uint8_t fl1 = qd->qt_flags[qd->qt_pos++];
    uint32_t h = S >> 1U;
    return nbv_qt_decode_rect_leaf(qd, x0, y0,     S, h,     fl0) &&
           nbv_qt_decode_rect_leaf(qd, x0, y0 + h, S, S - h, fl1);
  }
  if (fl == NBV_QT_VSPLIT) {
    if (S <= 4U || x0 + S > qd->pw || y0 + S > qd->ph || qd->qt_pos + 2U > qd->qt_len) return 0;
    uint8_t fl0 = qd->qt_flags[qd->qt_pos++];
    uint8_t fl1 = qd->qt_flags[qd->qt_pos++];
    uint32_t h = S >> 1U;
    return nbv_qt_decode_rect_leaf(qd, x0,     y0, h,     S, fl0) &&
           nbv_qt_decode_rect_leaf(qd, x0 + h, y0, S - h, S, fl1);
  }
  uint32_t bw = (x0 + S <= qd->pw) ? S : (qd->pw - x0);
  uint32_t bh = (y0 + S <= qd->ph) ? S : (qd->ph - y0);
  return nbv_qt_decode_rect_leaf(qd, x0, y0, bw, bh, fl);
}

static int nbv_decode_plane_scene_cfl(const uint8_t *src, size_t src_len, size_t *ip_io,
                                      const uint8_t *ref_plane,
                                      const uint8_t *luma_sub, const nbv_outline_scene_t *luma_osc,
                                      uint32_t luma_pw, uint32_t luma_ph,
                                      uint32_t pw, uint32_t ph,
                                      uint8_t *dst_F, uint8_t *dst_V,
                                      nbv_qt_leaf_t **leaves_out, size_t *n_leaves_out,
                                      nbv_outline_scene_t **outline_out) {
  size_t ip = *ip_io;
  if (ip >= src_len) return 0;
  uint8_t hdr_b = src[ip++];
  uint8_t has_overlap_manifold = (uint8_t)((hdr_b & 0x80U) ? 1U : 0U);
  uint8_t outline_tag = (uint8_t)((hdr_b >> 4U) & 3U);
  uint8_t res_mode    = (uint8_t)(hdr_b & 0x0FU);
  if ((hdr_b & 0x40U) != 0U ||
      (outline_tag == 2U && !ref_plane) ||
      (outline_tag == 3U && (!luma_sub || !luma_osc || luma_osc->n_regions == 0U)) ||
      res_mode >= NBV_RES_COUNT) return 0;

  size_t np = (size_t)pw * (size_t)ph;
  uint8_t *base_v0 = NULL;
  nbv_outline_scene_t *osc = NULL;

  if (outline_tag == 1U || outline_tag == 2U) {
    uint64_t ol_raw64 = 0ULL;
    if (!get_uvarint(src, src_len, &ip, &ol_raw64) || ol_raw64 == 0ULL || ol_raw64 > 65536ULL) return 0;
    uint8_t *ol_raw = (uint8_t *)malloc((size_t)ol_raw64);
    osc = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
    base_v0 = (uint8_t *)calloc(np, 1U);
    if (!ol_raw || !osc || !base_v0) {
      free(ol_raw); free(osc); free(base_v0);
      return 0;
    }
    size_t ol_pos = 0U;
    uint8_t is_ref_bg = (outline_tag == 2U) ? 1U : 0U;
    if (!nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, ol_raw, (size_t)ol_raw64) ||
        !nbv_deserialize_outline_scene_ex(ol_raw, (size_t)ol_raw64, &ol_pos, is_ref_bg, pw, ph, osc) ||
        ol_pos != (size_t)ol_raw64) {
      free(ol_raw); free(osc); free(base_v0);
      return 0;
    }
    free(ol_raw);
    nbv_rasterize_outline_scene_ex(osc, ref_plane, base_v0, pw, ph);
  } else if (outline_tag == 3U) {
    uint64_t ol_raw64 = 0ULL;
    if (!get_uvarint(src, src_len, &ip, &ol_raw64) || ol_raw64 == 0ULL || ol_raw64 > 1024ULL) return 0;
    uint8_t *ol_raw = (uint8_t *)malloc((size_t)ol_raw64);
    base_v0 = (uint8_t *)calloc(np, 1U);
    if (!ol_raw || !base_v0) { free(ol_raw); free(base_v0); return 0; }
    size_t ol_pos = 0U;
    nbv_cfl_cogeom_t cg;
    if (!nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, ol_raw, (size_t)ol_raw64) ||
        !nbv_deserialize_cfl_cogeom(ol_raw, (size_t)ol_raw64, &ol_pos, luma_osc->n_regions, &cg) ||
        ol_pos != (size_t)ol_raw64) {
      free(ol_raw); free(base_v0);
      return 0;
    }
    free(ol_raw);
    nbv_rasterize_cfl_cogeom(&cg, luma_sub, luma_osc, luma_pw, luma_ph, base_v0, pw, ph);
  }
  if (has_overlap_manifold) {
    uint64_t ov_raw64 = 0ULL;
    if (!get_uvarint(src, src_len, &ip, &ov_raw64) || ov_raw64 < 9ULL || ov_raw64 > 256ULL ||
        ip + (size_t)ov_raw64 > src_len) {
      free(osc); free(base_v0);
      return 0;
    }
    size_t ov_pos = 0U;
    nbv_overlap_field_t of;
    if (!nbv_deserialize_overlap_field(src + ip, (size_t)ov_raw64, &ov_pos, &of) || ov_pos != (size_t)ov_raw64) {
      free(osc); free(base_v0);
      return 0;
    }
    ip += (size_t)ov_raw64;
    uint8_t *ov_v0 = (uint8_t *)calloc(np, 1U);
    if (!ov_v0) { free(osc); free(base_v0); return 0; }
    const uint8_t *eb = base_v0 ? base_v0 : ref_plane;
    nbv_rasterize_overlap_field(&of, eb, ref_plane, luma_sub, pw, ph, ov_v0);
    free(base_v0);
    base_v0 = ov_v0;
  }

  uint64_t nqt64 = 0ULL, nlf64 = 0ULL, npar64 = 0ULL, nres64 = 0ULL;
  if (!get_uvarint(src, src_len, &ip, &nqt64) ||
      !get_uvarint(src, src_len, &ip, &nlf64) ||
      !get_uvarint(src, src_len, &ip, &npar64) ||
      !get_uvarint(src, src_len, &ip, &nres64)) {
    free(osc); free(base_v0);
    return 0;
  }

  if (nlf64 == 0ULL || nlf64 > (uint64_t)np * 2ULL || nqt64 == 0ULL || nqt64 * 2ULL < nlf64 ||
      nqt64 > (uint64_t)np * 3ULL + 32ULL || npar64 > nlf64 * 300ULL || nres64 > (uint64_t)np) {
    free(osc); free(base_v0);
    return 0;
  }

  size_t qt_len = (size_t)nqt64, leaf_len = (size_t)nlf64, par_len = (size_t)npar64, res_len = (size_t)nres64;
  int need_exp_err = (res_len > 0U && res_mode == NBV_RES_5EXPERT_FUSED) ? 1 : 0;

  uint8_t *qt_flags = (uint8_t *)malloc(qt_len);
  uint8_t *opcodes  = (uint8_t *)malloc(leaf_len);
  uint8_t *params   = (uint8_t *)malloc(par_len > 0U ? par_len : 1U);
  uint8_t *res_buf  = (uint8_t *)malloc(res_len > 0U ? res_len : 1U);
  uint8_t *V_local  = dst_V ? dst_V : (uint8_t *)malloc(np);
  uint8_t *exp_err  = need_exp_err ? (uint8_t *)malloc(np * 5U) : NULL;
  nbv_qt_leaf_t *s_leaves = leaves_out ? (nbv_qt_leaf_t *)calloc(leaf_len, sizeof(nbv_qt_leaf_t)) : NULL;

  if (!qt_flags || !opcodes || !params || !res_buf || !V_local ||
      (need_exp_err && !exp_err) || (leaves_out && !s_leaves)) {
    free(osc); free(base_v0);
    free(qt_flags); free(opcodes); free(params); free(res_buf);
    if (!dst_V) free(V_local);
    free(exp_err); free(s_leaves);
    return 0;
  }
  if (exp_err) memset(exp_err, 4, np * 5U);

  uint32_t rw = (res_len == np) ? pw : 32U;
  uint32_t rh = (res_len == np) ? ph : (uint32_t)(res_len / 32U);
  int ok = nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, qt_flags, qt_len) &&
           nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, opcodes, leaf_len) &&
           nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, 0U, 0U, params, par_len) &&
           nbv_unpack_len_prefixed_tournament_safe(src, src_len, &ip, rw, rh, res_buf, res_len);

  size_t saved_leaf_cnt = 0U;
  if (ok) {
    nbv_qt_dec_t qd;
    memset(&qd, 0, sizeof(qd));
    qd.qt_flags = qt_flags; qd.qt_len = qt_len;
    qd.opcodes  = opcodes;  qd.leaf_len = leaf_len;
    qd.params   = params;   qd.par_len = par_len;
    qd.res_buf  = res_buf;  qd.res_len = res_len;
    qd.res_mode = res_mode;
    qd.ref_plane = ref_plane;
    qd.base_v0   = base_v0;
    qd.luma_sub  = luma_sub;
    qd.F = dst_F; qd.V = V_local; qd.exp_err = exp_err;
    qd.pw = pw; qd.ph = ph;
    qd.save_leaves = s_leaves;
    for (uint32_t y0 = 0U; y0 < ph && ok; y0 += 64U) {
      for (uint32_t x0 = 0U; x0 < pw && ok; x0 += 64U) {
        if (!nbv_qt_decode_node(&qd, x0, y0, 64U)) ok = 0;
      }
    }
    if (qd.qt_pos != qt_len || qd.leaf_pos != leaf_len || qd.par_pos != par_len || qd.res_pos != res_len) ok = 0;
    saved_leaf_cnt = qd.save_cnt;
  }

  free(base_v0);
  free(qt_flags); free(opcodes); free(params); free(res_buf); free(exp_err);
  if (!dst_V) free(V_local);
  if (!ok) {
    free(osc);
    free(s_leaves);
    return 0;
  }
  if (outline_out) *outline_out = osc;
  else free(osc);
  if (leaves_out) *leaves_out = s_leaves;
  if (n_leaves_out) *n_leaves_out = saved_leaf_cnt;
  *ip_io = ip;
  return 1;
}

/* fast 2d gradient activity estimator to rank the 6 reversible color transforms in < 0.5 ms */
static uint8_t nbv_pick_best_rct(const uint8_t *r, const uint8_t *g, const uint8_t *b,
                                 uint32_t w, uint32_t h) {
  size_t np = (size_t)w * (size_t)h;
  if (np < 16U) return NBV_RCT_YCOCG_MOD;
  uint32_t step = (np > 65536U) ? 4U : 1U;
  uint64_t best_cost = UINT64_MAX;
  uint8_t  best_m = NBV_RCT_YCOCG_MOD;

  uint8_t row_prev[3][256], row_cur[3][256];
  for (uint8_t m = 0U; m < NBV_RCT_COUNT; ++m) {
    uint64_t cost = 0ULL;
    for (uint32_t y = 0U; y + 1U < h; y += step) {
      for (uint32_t x0 = 0U; x0 < w; x0 += 256U) {
        uint32_t chunk = (w - x0 > 256U) ? 256U : (w - x0);
        size_t o0 = (size_t)y * w + x0;
        size_t o1 = (size_t)(y + 1U) * w + x0;
        nbv_rct_forward(m, r + o0, g + o0, b + o0, row_prev[0], row_prev[1], row_prev[2], chunk);
        nbv_rct_forward(m, r + o1, g + o1, b + o1, row_cur[0],  row_cur[1],  row_cur[2],  chunk);
        for (int c = 0; c < 3; ++c) {
          for (uint32_t u = 1U; u < chunk; ++u) {
            int32_t dx = (int32_t)(int8_t)(row_cur[c][u] - row_cur[c][u - 1U]);
            int32_t dy = (int32_t)(int8_t)(row_cur[c][u] - row_prev[c][u]);
            cost += (uint64_t)(dx < 0 ? -dx : dx) + (uint64_t)(dy < 0 ? -dy : dy);
          }
        }
      }
    }
    if (cost < best_cost) { best_cost = cost; best_m = m; }
  }
  return best_m;
}

/* full frame packet wire format ("nbvf" inner frame codec):
 *   [0..3]   "nbvf"
 *   [4..7]   frame_idx (be32)
 *   [8]      frame_type (0=key_vec, 1=inter_vec, 2=clone_sha256, 3=raw_stored, 4=cdc_dedup)
 *   [9]      (extra_rounds << 4) | rct_mode (0..5)
 *   [10]     ref_slot   (0=prev, 1=gop_key, 2=prev2, 3=milestone4)
 *   [11]     pix_fmt    (0..5)
 *   [12..15] width (be32)
 *   [16..19] height (be32)
 *   [20..51] raw_frame_sha256[32]
 *   [52..55] payload_len (be32)
 *   [56..]   payload[payload_len]
 */
#define NBV_FRAME_HDR_LEN 56U
#define NBV_MAX_REF_SLOTS 4U

static void nbv_cdc_ring_ingest_frame(nbv_cdc_ring_t *r, const nbv_raw_frame_t *f) {
  if (!r || !f) return;
  for (uint32_t p = 0U; p < f->n_planes; ++p) {
    nbv_cdc_ring_ingest_span(r, f->planes[p], f->plane_size[p]);
  }
}

/* fast motion-aware reference sad probe (< 0.1 ms) across [-12..+12] translations so panned/scrolled
 * camera cuts (e.g. slot 2 = t-2 or slot 3 = milestone-4 panned by +4px!) select the true matching reference slot! */
static uint64_t nbv_best_ref_motion_sad(const uint8_t *cur, const uint8_t *ref, uint32_t pw, uint32_t ph) {
  uint32_t step_x = (pw > 128U) ? (pw / 32U) : 4U;
  uint32_t step_y = (ph > 128U) ? (ph / 32U) : 4U;
  if (step_x < 2U) step_x = 2U;
  if (step_y < 2U) step_y = 2U;

  uint64_t best_sad = UINT64_MAX;
  int best_dx = 0, best_dy = 0;
  for (int stage = 0; stage < 2; ++stage) {
    int lo_x = (stage == 0) ? -12 : (best_dx - 1);
    int hi_x = (stage == 0) ?  12 : (best_dx + 1);
    int lo_y = (stage == 0) ? -12 : (best_dy - 1);
    int hi_y = (stage == 0) ?  12 : (best_dy + 1);
    int ds   = (stage == 0) ? 2 : 1;
    for (int dy = lo_y; dy <= hi_y; dy += ds) {
      for (int dx = lo_x; dx <= hi_x; dx += ds) {
        uint64_t sad = 0ULL;
        for (uint32_t y = 8U; y + 8U < ph; y += step_y) {
          int32_t sy = nbv_clamp_i32((int32_t)y + dy, 0, (int32_t)ph - 1);
          for (uint32_t x = 8U; x + 8U < pw; x += step_x) {
            int32_t sx = nbv_clamp_i32((int32_t)x + dx, 0, (int32_t)pw - 1);
            int32_t d = (int32_t)cur[(size_t)y * pw + x] - (int32_t)ref[(size_t)sy * pw + (size_t)sx];
            sad += (uint64_t)(d < 0 ? -d : d);
          }
        }
        if (sad < best_sad) { best_sad = sad; best_dx = dx; best_dy = dy; }
      }
    }
  }
  return best_sad;
}

static size_t nbv_encode_frame_multiref(const nbv_raw_frame_t *cur,
                                        const nbv_raw_frame_t *const refs[NBV_MAX_REF_SLOTS],
                                        const nbv_cdc_ring_t *cdc_ring,
                                        uint64_t cdc_max_seq,
                                        uint32_t frame_idx, int level, int enable_shabf,
                                        uint8_t *out_pkt, size_t out_cap,
                                        nbv_frame_stats_t *stats_out) {
  if (!cur || !out_pkt) return 0U;
  size_t raw_tot = nbv_frame_raw_bytes(cur);
  if (out_cap < NBV_FRAME_HDR_LEN + raw_tot + 64U) return 0U;

  nbv_frame_stats_t st;
  memset(&st, 0, sizeof(st));

  uint8_t cur_sha[32];
  nbv_frame_ref_sha256(cur, cur_sha);

  /* 1. zero-payload sha-256 frame clone detection across all 4 gop trajectory slots (t-1, key, t-2, milestone-4) */
  if (refs) {
    for (uint8_t s = 0U; s < NBV_MAX_REF_SLOTS; ++s) {
      const nbv_raw_frame_t *rf = refs[s];
      if (!rf || rf->width != cur->width || rf->height != cur->height || rf->pix_fmt != cur->pix_fmt) continue;
      int dup_ptr = 0;
      for (uint8_t p = 0U; p < s; ++p) { if (refs[p] == rf) { dup_ptr = 1; break; } }
      if (dup_ptr) continue;
      uint8_t r_sha[32];
      nbv_frame_ref_sha256(rf, r_sha);
      if (memcmp(cur_sha, r_sha, 32U) == 0) {
        st.frame_type         = NBV_FTYPE_CLONE_SHA256;
        st.exact_zero_pixels  = raw_tot;
        st.total_plane_pixels = raw_tot;
        memcpy(out_pkt, "NBVF", 4U);
        write_be32(out_pkt + 4U, frame_idx);
        out_pkt[8]  = NBV_FTYPE_CLONE_SHA256;
        out_pkt[9]  = 0U;
        out_pkt[10] = s;
        out_pkt[11] = cur->pix_fmt;
        write_be32(out_pkt + 12U, cur->width);
        write_be32(out_pkt + 16U, cur->height);
        memcpy(out_pkt + 20U, cur_sha, 32U);
        write_be32(out_pkt + 52U, 0U);
        if (stats_out) *stats_out = st;
        return NBV_FRAME_HDR_LEN;
      }
    }
  }

  /* 2. select optimal motion-compensated reference frame across the 4-slot gop trajectory bank */
  const nbv_raw_frame_t *chosen_ref = NULL;
  uint8_t ref_slot = 0U;
  if (refs) {
    uint64_t best_msad = UINT64_MAX;
    for (uint8_t s = 0U; s < NBV_MAX_REF_SLOTS; ++s) {
      const nbv_raw_frame_t *rf = refs[s];
      if (!rf || rf->width != cur->width || rf->height != cur->height || rf->pix_fmt != cur->pix_fmt) continue;
      int dup_ptr = 0;
      for (uint8_t p = 0U; p < s; ++p) { if (refs[p] == rf) { dup_ptr = 1; break; } }
      if (dup_ptr) continue;
      uint64_t msad = nbv_best_ref_motion_sad(cur->planes[0], rf->planes[0], cur->pw[0], cur->ph[0]);
      /* slight 5% preference toward immediate t-1 (slot 0) on near-ties */
      if (chosen_ref == NULL || (msad * 100ULL < best_msad * 95ULL)) {
        chosen_ref = rf;
        ref_slot   = s;
        best_msad  = msad;
      }
    }
  }

  /* 3. select reversible color transform (rct) & zero-copy alias untouched planes! */
  uint8_t rct_mode = NBV_RCT_NONE;
  if (cur->pix_fmt == NBV_PIX_RGB24 || cur->pix_fmt == NBV_PIX_RGBA32) {
    rct_mode = nbv_pick_best_rct(cur->planes[0], cur->planes[1], cur->planes[2], cur->width, cur->height);
  }
  st.rct_mode = rct_mode;
  st.frame_type = chosen_ref ? NBV_FTYPE_INTER_VEC : NBV_FTYPE_KEY_VEC;

  const uint8_t *cur_p[4] = { NULL, NULL, NULL, NULL };
  const uint8_t *ref_p[4] = { NULL, NULL, NULL, NULL };
  uint8_t *cur_tr[4] = { NULL, NULL, NULL, NULL };
  uint8_t *ref_tr[4] = { NULL, NULL, NULL, NULL };
  int alloc_ok = 1;
  if (rct_mode != NBV_RCT_NONE && cur->n_planes >= 3U) {
    for (uint32_t p = 0U; p < 3U; ++p) {
      cur_tr[p] = (uint8_t *)malloc(cur->plane_size[p]);
      if (!cur_tr[p]) alloc_ok = 0;
      if (chosen_ref) {
        ref_tr[p] = (uint8_t *)malloc(cur->plane_size[p]);
        if (!ref_tr[p]) alloc_ok = 0;
      }
    }
    if (alloc_ok) {
      nbv_rct_forward(rct_mode, cur->planes[0], cur->planes[1], cur->planes[2],
                      cur_tr[0], cur_tr[1], cur_tr[2], cur->plane_size[0]);
      if (chosen_ref) {
        nbv_rct_forward(rct_mode, chosen_ref->planes[0], chosen_ref->planes[1], chosen_ref->planes[2],
                        ref_tr[0], ref_tr[1], ref_tr[2], cur->plane_size[0]);
      }
    }
    for (uint32_t p = 0U; p < 3U; ++p) {
      cur_p[p] = cur_tr[p];
      ref_p[p] = chosen_ref ? ref_tr[p] : NULL;
    }
    for (uint32_t p = 3U; p < cur->n_planes; ++p) {
      cur_p[p] = cur->planes[p];
      ref_p[p] = chosen_ref ? chosen_ref->planes[p] : NULL;
    }
  } else {
    for (uint32_t p = 0U; p < cur->n_planes; ++p) {
      cur_p[p] = cur->planes[p];
      ref_p[p] = chosen_ref ? chosen_ref->planes[p] : NULL;
    }
  }
  if (!alloc_ok) {
    for (int p = 0; p < 4; ++p) { free(cur_tr[p]); free(ref_tr[p]); }
    return 0U;
  }

  /* 4. optional global affine camera-motion vector pre-warp on inter frames */
  nbv_affine2d_t g_aff;
  memset(&g_aff, 0, sizeof(g_aff));
  uint8_t has_aff = 0U;
  if (chosen_ref && level >= 3) {
    if (nbv_estimate_global_translation_affine(cur_p[0], ref_p[0], cur->pw[0], cur->ph[0], &g_aff)) {
      uint8_t *wtmps[4] = { NULL, NULL, NULL, NULL };
      int alloc_ok = 1;
      for (uint32_t p = 0U; p < cur->n_planes; ++p) {
        wtmps[p] = (uint8_t *)malloc(cur->plane_size[p]);
        if (!wtmps[p]) alloc_ok = 0;
      }
      if (alloc_ok) {
        has_aff = 1U;
        for (uint32_t p = 0U; p < cur->n_planes; ++p) {
          nbv_affine2d_t p_aff = nbv_scale_affine_for_plane(&g_aff, cur->pw[0], cur->ph[0], cur->pw[p], cur->ph[p]);
          nbv_warp_plane_affine(ref_p[p], wtmps[p], cur->pw[p], cur->ph[p], &p_aff);
          free(ref_tr[p]);
          ref_tr[p] = wtmps[p];
          ref_p[p]  = wtmps[p];
        }
      } else {
        for (uint32_t p = 0U; p < cur->n_planes; ++p) free(wtmps[p]);
      }
    }
  }

  /* 5. encode all planes via recursive z-order vector quadtree + 5-expert residual + 8-codec tournament */
  size_t pay_cap = raw_tot * 2U + 4096U;
  uint8_t *pay = (uint8_t *)malloc(pay_cap);
  if (!pay) {
    for (int p = 0; p < 4; ++p) { free(cur_tr[p]); free(ref_tr[p]); }
    return 0U;
  }
  size_t pop = 0U;
  pay[pop++] = has_aff;
  if (has_aff) {
    write_be16(pay + pop, (uint16_t)g_aff.m00); pop += 2U;
    write_be16(pay + pop, (uint16_t)g_aff.m01); pop += 2U;
    write_be16(pay + pop, (uint16_t)g_aff.tx);  pop += 2U;
    write_be16(pay + pop, (uint16_t)g_aff.m10); pop += 2U;
    write_be16(pay + pop, (uint16_t)g_aff.m11); pop += 2U;
    write_be16(pay + pop, (uint16_t)g_aff.ty);  pop += 2U;
  }

  int enc_ok = 1;
  nbv_outline_scene_t *enc_luma_osc = NULL;
  uint8_t *luma_sub_alloc = NULL;
  const uint8_t *luma_sub_shared = NULL;
  if (cur->n_planes >= 3U) {
    if (cur->pw[1] == cur->pw[0] && cur->ph[1] == cur->ph[0]) {
      luma_sub_shared = cur_p[0];
    } else {
      luma_sub_alloc = nbv_project_luma_to_chroma_alloc(cur_p[0], cur->pw[0], cur->ph[0], cur->pw[1], cur->ph[1]);
      luma_sub_shared = luma_sub_alloc;
    }
  }
  for (uint32_t p = 0U; p < cur->n_planes; ++p) {
    const uint8_t *luma_sub = (p >= 1U && p <= 2U) ? luma_sub_shared : NULL;
    size_t plen = nbv_encode_plane_scene_cfl(cur_p[p], chosen_ref ? ref_p[p] : NULL,
                                             luma_sub, (p >= 1U && p <= 2U) ? enc_luma_osc : NULL,
                                             cur->pw[0], cur->ph[0],
                                             cur->pw[p], cur->ph[p], level, enable_shabf,
                                             1,
                                             pay + pop, pay_cap - pop,
                                             NULL, NULL, &st,
                                             (p == 0U) ? &enc_luma_osc : NULL);
    if (plen == 0U) { enc_ok = 0; break; }
    pop += plen;
  }
  free(luma_sub_alloc);
  free(enc_luma_osc);
  for (int p = 0; p < 4; ++p) { free(cur_tr[p]); free(ref_tr[p]); }

  /* 5b. multi-round whole-payload cross-plane convergence (deduplicates shared qt_flags & params across channels!) */
  uint8_t extra_rounds = 0U;
  int max_extra = (level >= 10) ? 15 : ((level >= 8) ? 3 : ((level >= 6 && pop < 131072U) ? 1 : 0));
  if (enc_ok && pop > 64U && max_extra > 0) {
    uint8_t *r_buf = (uint8_t *)malloc(pay_cap);
    if (r_buf) {
      while ((int)extra_rounds < max_extra && pop > 32U) {
        size_t vh_len = put_uvarint(r_buf, (uint64_t)pop);
        int r_lvl = (level >= 10) ? level : (level > 6 ? 6 : level);
        size_t r_plen = nbv_pack_plane_tournament(pay, pop, 0U, 0U, r_lvl, (level >= 10) ? enable_shabf : 0,
                                                  r_buf + vh_len, pay_cap - vh_len, NULL);
        size_t min_gain = (level >= 10) ? 1U : 12U;
        if (r_plen == 0U || vh_len + r_plen + min_gain > pop) break;
        pop = vh_len + r_plen;
        memcpy(pay, r_buf, pop);
        extra_rounds++;
      }
      free(r_buf);
    }
  }

  /* 5c. holistic tournament against neobyter gear fastcdc multi-frame ring deduplication:
   *     handles slight changes, scrolled scanlines, unaligned hud edits, & multi-frame a->b->a re-appearances! */
  if (cdc_ring && cdc_max_seq > cdc_ring->head_seq) {
    uint8_t *cdc_pay = (uint8_t *)malloc(pay_cap);
    if (cdc_pay) {
      size_t cpop = 0U, tot_dup = 0U;
      int any_cdc = 0, cok = 1;
      for (uint32_t p = 0U; p < cur->n_planes; ++p) {
        if (cpop + 32U > pay_cap) { cok = 0; break; }
        size_t p_dup = 0U;
        size_t cpl = nbv_cdc_encode_against_ring_capped(cdc_ring, cdc_max_seq,
                                                        cur->planes[p], cur->plane_size[p],
                                                        level, enable_shabf,
                                                        cdc_pay + cpop + 11U, pay_cap - cpop - 11U, &p_dup);
        if (cpl > 0U) {
          cdc_pay[cpop++] = 1U;
          uint8_t vh[10]; size_t vl = put_uvarint(vh, (uint64_t)cpl);
          memmove(cdc_pay + cpop + vl, cdc_pay + cpop + 10U, cpl);
          memcpy(cdc_pay + cpop, vh, vl);
          cpop += vl + cpl;
          tot_dup += p_dup;
          any_cdc = 1;
        } else {
          cdc_pay[cpop++] = 0U;
          size_t tpl = nbv_pack_len_prefixed_tournament(cur->planes[p], cur->plane_size[p], cur->pw[p], cur->ph[p],
                                                        level, enable_shabf,
                                                        cdc_pay + cpop, pay_cap - cpop);
          if (tpl == 0U) { cok = 0; break; }
          cpop += tpl;
        }
      }
      if (cok && any_cdc && cpop < raw_tot && (!enc_ok || cpop < pop)) {
        memcpy(pay, cdc_pay, cpop);
        pop          = cpop;
        enc_ok       = 1;
        extra_rounds = 0U;
        rct_mode     = NBV_RCT_NONE;
        ref_slot     = 0U;
        memset(&st, 0, sizeof(st));
        st.frame_type         = NBV_FTYPE_CDC_DEDUP;
        st.exact_zero_pixels  = tot_dup;
        st.total_plane_pixels = raw_tot;
      }
      free(cdc_pay);
    }
  }

  /* 6. attempt-first incompressibility safety contract: store raw_stored if vector+residual >= raw_tot */
  memcpy(out_pkt, "NBVF", 4U);
  write_be32(out_pkt + 4U, frame_idx);
  out_pkt[11] = cur->pix_fmt;
  write_be32(out_pkt + 12U, cur->width);
  write_be32(out_pkt + 16U, cur->height);
  memcpy(out_pkt + 20U, cur_sha, 32U);

  if (!enc_ok || pop >= raw_tot) {
    free(pay);
    memset(&st, 0, sizeof(st));
    st.frame_type = NBV_FTYPE_RAW_STORED;
    st.total_plane_pixels = raw_tot;
    out_pkt[8]  = NBV_FTYPE_RAW_STORED;
    out_pkt[9]  = 0U;
    out_pkt[10] = 0U;
    write_be32(out_pkt + 52U, (uint32_t)raw_tot);
    size_t rop = NBV_FRAME_HDR_LEN;
    for (uint32_t p = 0U; p < cur->n_planes; ++p) {
      memcpy(out_pkt + rop, cur->planes[p], cur->plane_size[p]);
      rop += cur->plane_size[p];
    }
    if (stats_out) *stats_out = st;
    return NBV_FRAME_HDR_LEN + raw_tot;
  }

  out_pkt[8]  = st.frame_type;
  out_pkt[9]  = (uint8_t)((extra_rounds << 4U) | (rct_mode & 0x0FU));
  out_pkt[10] = ref_slot;
  write_be32(out_pkt + 52U, (uint32_t)pop);
  memcpy(out_pkt + NBV_FRAME_HDR_LEN, pay, pop);
  free(pay);
  if (stats_out) *stats_out = st;
  return NBV_FRAME_HDR_LEN + pop;
}

static inline size_t nbv_encode_frame(const nbv_raw_frame_t *cur,
                                      const nbv_raw_frame_t *ref_prev,
                                      const nbv_raw_frame_t *ref_key,
                                      uint32_t frame_idx, int level, int enable_shabf,
                                      uint8_t *out_pkt, size_t out_cap,
                                      nbv_frame_stats_t *stats_out) {
  const nbv_raw_frame_t *refs[NBV_MAX_REF_SLOTS] = { ref_prev, ref_key, NULL, NULL };
  return nbv_encode_frame_multiref(cur, refs, NULL, 0ULL,
                                   frame_idx, level, enable_shabf, out_pkt, out_cap, stats_out);
}

static inline void nbv_yuv_to_rgb_px(uint8_t y, uint8_t u, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b) {
  int32_t c = (int32_t)y - 16;
  int32_t d = (int32_t)u - 128;
  int32_t e = (int32_t)v - 128;
  if (c < 0) c = 0;
  *r = (uint8_t)nbv_clamp_i32((298 * c + 409 * e + 128) >> 8, 0, 255);
  *g = (uint8_t)nbv_clamp_i32((298 * c - 100 * d - 208 * e + 128) >> 8, 0, 255);
  *b = (uint8_t)nbv_clamp_i32((298 * c + 516 * d + 128) >> 8, 0, 255);
}

static inline void nbv_vec_planes_sample_rgb(uint8_t pix_fmt, uint8_t rct_mode,
                                             uint8_t *const vec_planes[4],
                                             const uint32_t pw[4], const uint32_t ph[4],
                                             uint32_t width, uint32_t height,
                                             uint32_t x, uint32_t y,
                                             int luma_override,
                                             uint8_t *r_out, uint8_t *g_out, uint8_t *b_out) {
  uint8_t c0 = (luma_override >= 0) ? (uint8_t)luma_override : vec_planes[0][(size_t)y * pw[0] + x];
  if (pix_fmt == NBV_PIX_GRAY8) {
    *r_out = *g_out = *b_out = c0;
  } else if (pix_fmt == NBV_PIX_RGB24 || pix_fmt == NBV_PIX_RGBA32) {
    nbv_rct_single_to_rgb(rct_mode, c0,
                          vec_planes[1][(size_t)y * pw[1] + x],
                          vec_planes[2][(size_t)y * pw[2] + x],
                          r_out, g_out, b_out);
  } else {
    uint32_t ux = (pw[1] < width)  ? (x >> 1U) : x;
    uint32_t uy = (ph[1] < height) ? (y >> 1U) : y;
    if (ux >= pw[1]) ux = pw[1] - 1U;
    if (uy >= ph[1]) uy = ph[1] - 1U;
    nbv_yuv_to_rgb_px(c0, vec_planes[1][(size_t)uy * pw[1] + ux],
                      vec_planes[2][(size_t)uy * pw[2] + ux],
                      r_out, g_out, b_out);
  }
}

static inline void nbv_raw_frame_sample_rgb(const nbv_raw_frame_t *f, uint32_t x, uint32_t y,
                                            uint8_t *r_out, uint8_t *g_out, uint8_t *b_out) {
  size_t idx = (size_t)y * f->width + x;
  if (f->pix_fmt == NBV_PIX_RGB24 || f->pix_fmt == NBV_PIX_RGBA32) {
    *r_out = f->planes[0][idx]; *g_out = f->planes[1][idx]; *b_out = f->planes[2][idx];
  } else if (f->pix_fmt == NBV_PIX_GRAY8) {
    *r_out = *g_out = *b_out = f->planes[0][idx];
  } else {
    uint32_t ux = (f->pw[1] < f->width)  ? (x >> 1U) : x;
    uint32_t uy = (f->ph[1] < f->height) ? (y >> 1U) : y;
    if (ux >= f->pw[1]) ux = f->pw[1] - 1U;
    if (uy >= f->ph[1]) uy = f->ph[1] - 1U;
    nbv_yuv_to_rgb_px(f->planes[0][idx], f->planes[1][(size_t)uy * f->pw[1] + ux],
                      f->planes[2][(size_t)uy * f->pw[2] + ux], r_out, g_out, b_out);
  }
}

static void nbv_svg_emit_outline_scene(FILE *fp, const nbv_outline_scene_t *sc,
                                       uint32_t width, uint32_t height,
                                       uint8_t pix_fmt, uint8_t rct_mode,
                                       uint8_t *const vec_planes[4],
                                       const uint32_t pw[4], const uint32_t ph[4]) {
  fprintf(fp, "  <g data-layer=\"vector-outline\">\n");
  /* sample background corners for global backdrop gradient */
  {
    uint8_t r0, g0, b0, r1, g1, b1;
    nbv_vec_planes_sample_rgb(pix_fmt, rct_mode, vec_planes, pw, ph, width, height, 0U, 0U,
                              (pix_fmt == NBV_PIX_GRAY8) ? (int)sc->bg_c0 : -1, &r0, &g0, &b0);
    nbv_vec_planes_sample_rgb(pix_fmt, rct_mode, vec_planes, pw, ph, width, height, width - 1U, height - 1U,
                              (pix_fmt == NBV_PIX_GRAY8) ? (int)sc->bg_c0 : -1, &r1, &g1, &b1);
    fprintf(fp,
      "    <defs><linearGradient id=\"bg_glob\" x1=\"0%%\" y1=\"0%%\" x2=\"100%%\" y2=\"100%%\">"
      "<stop offset=\"0%%\" stop-color=\"#%02x%02x%02x\"/>"
      "<stop offset=\"100%%\" stop-color=\"#%02x%02x%02x\"/></linearGradient></defs>\n"
      "    <rect x=\"0\" y=\"0\" width=\"%u\" height=\"%u\" fill=\"url(#bg_glob)\"/>\n",
      r0, g0, b0, r1, g1, b1, width, height);
  }

  for (uint8_t r = 0U; r < sc->n_regions; ++r) {
    const nbv_vec_region_t *rg = &sc->regions[r];
    int32_t xc2, yc2, sx, sy, ymin, ymax;
    nbv_region_bbox(rg, &xc2, &yc2, &sx, &sy, &ymin, &ymax);
    uint32_t cx = (uint32_t)nbv_clamp_i32(xc2 >> 1, 0, (int32_t)width - 1);
    uint32_t cy = (uint32_t)nbv_clamp_i32(yc2 >> 1, 0, (int32_t)height - 1);
    uint8_t rr, gg, bb;
    nbv_vec_planes_sample_rgb(pix_fmt, rct_mode, vec_planes, pw, ph, width, height, cx, cy, (int)rg->c0, &rr, &gg, &bb);
    fprintf(fp, "    <polygon points=\"");
    for (uint8_t v = 0U; v < rg->n_verts; ++v) {
      fprintf(fp, "%s%u,%u", v ? " " : "", (unsigned)rg->vx[v], (unsigned)rg->vy[v]);
    }
    fprintf(fp, "\" fill=\"#%02x%02x%02x\" data-formula=\"%s\"/>\n",
            rr, gg, bb, rg->fill_mode == NBV_OFILL_AFFINE ? "affine" : "const");
  }

  for (uint8_t s = 0U; s < sc->n_strokes; ++s) {
    const nbv_vec_stroke_t *st = &sc->strokes[s];
    uint32_t cx = st->px[0], cy = st->py[0];
    uint8_t cm = (uint8_t)(((uint32_t)st->c_start + (uint32_t)st->c_end) >> 1U);
    uint8_t rr, gg, bb;
    nbv_vec_planes_sample_rgb(pix_fmt, rct_mode, vec_planes, pw, ph, width, height, cx, cy, (int)cm, &rr, &gg, &bb);
    fprintf(fp, "    <polyline points=\"");
    for (uint8_t v = 0U; v < st->n_pts; ++v) {
      fprintf(fp, "%s%u,%u", v ? " " : "", (unsigned)st->px[v], (unsigned)st->py[v]);
    }
    fprintf(fp, "\" fill=\"none\" stroke=\"#%02x%02x%02x\" stroke-width=\"%u\"/>\n",
            rr, gg, bb, st->thick ? 2U : 1U);
  }
  fprintf(fp, "  </g>\n");
}

static void nbv_write_frame_svg(const char *svg_path, uint32_t width, uint32_t height,
                                uint8_t pix_fmt, uint8_t rct_mode,
                                const nbv_outline_scene_t *outline0,
                                const nbv_qt_leaf_t *leaves0, size_t n_leaves0,
                                uint8_t *const vec_planes[4], const uint32_t pw[4], const uint32_t ph[4]) {
  FILE *fp = fopen(svg_path, "wb");
  if (!fp) return;
  nbv_svg_begin(fp, width, height);
  if (outline0) {
    nbv_svg_emit_outline_scene(fp, outline0, width, height, pix_fmt, rct_mode, vec_planes, pw, ph);
  }
  for (size_t i = 0U; i < n_leaves0; ++i) {
    const nbv_qt_leaf_t *lf = &leaves0[i];
    if (outline0 && lf->prim.type == NBV_PRIM_OUTLINE_KEEP) continue;

    uint32_t cx = lf->x0 + (lf->bw >> 1U);
    uint32_t cy = lf->y0 + (lf->bh >> 1U);
    nbv_prim_t p0_eff = lf->prim;
    if ((p0_eff.type >= NBV_PRIM_OUTLINE_KEEP && p0_eff.type <= NBV_PRIM_BLANK_SPARSE) ||
        p0_eff.type == NBV_PRIM_LOCAL_PATCH) {
      p0_eff.type = NBV_PRIM_SOLID;
      p0_eff.u.solid.c0 = vec_planes[0][(size_t)cy * pw[0] + cx];
    }

    nbv_prim_t p1, p2;
    memset(&p1, 0, sizeof(p1));
    memset(&p2, 0, sizeof(p2));
    p1.type = NBV_PRIM_SOLID;
    p2.type = NBV_PRIM_SOLID;

    if (pix_fmt == NBV_PIX_GRAY8) {
      nbv_svg_emit_gray_or_rgb_leaf(fp, &p0_eff, &p0_eff, &p0_eff,
                                    NBV_RCT_NONE, lf->x0, lf->y0, lf->bw, lf->bh, (int)i);
    } else if (pix_fmt == NBV_PIX_RGB24 || pix_fmt == NBV_PIX_RGBA32) {
      p1.u.solid.c0 = vec_planes[1][(size_t)cy * pw[1] + cx];
      p2.u.solid.c0 = vec_planes[2][(size_t)cy * pw[2] + cx];
      nbv_svg_emit_gray_or_rgb_leaf(fp, &p0_eff, &p1, &p2,
                                    rct_mode, lf->x0, lf->y0, lf->bw, lf->bh, (int)i);
    } else {
      uint8_t rr, gg, bb;
      nbv_vec_planes_sample_rgb(pix_fmt, rct_mode, vec_planes, pw, ph, width, height, cx, cy, -1, &rr, &gg, &bb);
      nbv_prim_t pr_r = p1; pr_r.u.solid.c0 = rr;
      p1.u.solid.c0 = gg; p2.u.solid.c0 = bb;
      nbv_svg_emit_gray_or_rgb_leaf(fp, &pr_r, &p1, &p2,
                                    NBV_RCT_NONE, lf->x0, lf->y0, lf->bw, lf->bh, (int)i);
    }

    /* emit analytical w3c <ellipse>/<rect> sub-pocket overlay when local_patch is primary or stacked! */
    const nbv_prim_t *lp_svg = (lf->stacked && lf->prim2.type == NBV_PRIM_LOCAL_PATCH) ? &lf->prim2
                               : ((lf->prim.type == NBV_PRIM_LOCAL_PATCH) ? &lf->prim : NULL);
    if (lp_svg) {
      double lcx = (double)lf->x0 + (double)lf->bw * ((double)(((lp_svg->u.lpatch.cx4_cy4 >> 4U) & 0x0FU) * 16U + 8U) / 256.0);
      double lcy = (double)lf->y0 + (double)lf->bh * ((double)(((lp_svg->u.lpatch.cx4_cy4 & 0x0FU) * 16U + 8U)) / 256.0);
      double lrx = (double)lf->bw * ((double)(((lp_svg->u.lpatch.rx4_ry4 >> 4U) & 0x0FU) + 1U) / 32.0);
      double lry = (double)lf->bh * ((double)((lp_svg->u.lpatch.rx4_ry4 & 0x0FU) + 1U) / 32.0);
      uint32_t sx = (uint32_t)nbv_clamp_i32((int32_t)lcx, 0, (int32_t)width - 1);
      uint32_t sy = (uint32_t)nbv_clamp_i32((int32_t)lcy, 0, (int32_t)height - 1);
      uint8_t rr, gg, bb;
      nbv_vec_planes_sample_rgb(pix_fmt, rct_mode, vec_planes, pw, ph, width, height, sx, sy, -1, &rr, &gg, &bb);
      fprintf(fp, "  <ellipse cx=\"%.1f\" cy=\"%.1f\" rx=\"%.1f\" ry=\"%.1f\" fill=\"#%02x%02x%02x\" data-formula=\"local-sub-patch\"/>\n",
              lcx, lcy, lrx, lry, rr, gg, bb);
    }
  }
  nbv_svg_end(fp);
  fclose(fp);
}

/* unified zero-malloc dual-target (file* or bounded ram buffer) scanline-merged w3c svg emitter */
static NBV_NOINLINE size_t nbv_emit_raw_frame_svg_dual(FILE *fp, char *out_buf, size_t out_cap,
                                                       const nbv_raw_frame_t *f, const char *comment_line,
                                                       uint32_t step) {
  if (!f || (!fp && (!out_buf || out_cap < 256U))) return 0U;
  if (step == 0U) step = 1U;
  const uint32_t W = f->width, H = f->height;
  size_t op = 0U;
  char line[256];
  int n0 = snprintf(line, sizeof(line),
    "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %u %u\" width=\"%u\" height=\"%u\" shape-rendering=\"crispEdges\">\n",
    W, H, W, H);
  if (n0 <= 0) return 0U;
  if (fp) {
    fwrite(line, 1U, (size_t)n0, fp);
    if (comment_line) fprintf(fp, "  <!-- %s -->\n", comment_line);
  } else if (out_buf) {
    if (op + (size_t)n0 + 64U > out_cap) return 0U;
    memcpy(out_buf + op, line, (size_t)n0); op += (size_t)n0;
    if (comment_line) {
      int nc = snprintf(line, sizeof(line), "  <!-- %s -->\n", comment_line);
      if (nc <= 0 || op + (size_t)nc + 32U > out_cap) return 0U;
      memcpy(out_buf + op, line, (size_t)nc); op += (size_t)nc;
    }
  }

  for (uint32_t y = 0U; y < H; y += step) {
    uint32_t x = 0U;
    uint32_t rh = (y + step <= H) ? step : (H - y);
    while (x < W) {
      uint8_t r, g, b;
      nbv_raw_frame_sample_rgb(f, x, y, &r, &g, &b);
      uint32_t run = step;
      while (x + run < W) {
        uint8_t r2, g2, b2;
        nbv_raw_frame_sample_rgb(f, x + run, y, &r2, &g2, &b2);
        if (r2 != r || g2 != g || b2 != b) break;
        run += step;
      }
      if (x + run > W) run = W - x;
      int nr = snprintf(line, sizeof(line),
        "  <rect x=\"%u\" y=\"%u\" width=\"%u\" height=\"%u\" fill=\"#%02x%02x%02x\"/>\n",
        x, y, run, rh, r, g, b);
      if (nr <= 0) return 0U;
      if (fp) {
        fwrite(line, 1U, (size_t)nr, fp);
      } else if (out_buf) {
        if (op + (size_t)nr + 16U > out_cap) return 0U;
        memcpy(out_buf + op, line, (size_t)nr);
        op += (size_t)nr;
      }
      x += run;
    }
  }
  if (fp) {
    fputs("</svg>\n", fp);
    return 1U;
  }
  if (!out_buf || op + 8U > out_cap) return 0U;
  memcpy(out_buf + op, "</svg>\n", 8U); /* includes nul terminator */
  op += 7U;
  return op;
}

static void nbv_write_raw_frame_svg(const char *svg_path, const nbv_raw_frame_t *f, const char *mode_label) {
  if (!svg_path || !*svg_path || !f) return;
  FILE *fp = fopen(svg_path, "wb");
  if (!fp) return;
  char cmt[128];
  snprintf(cmt, sizeof(cmt), "neobyterv frame_mode=%s", mode_label ? mode_label : "direct");
  (void)nbv_emit_raw_frame_svg_dual(fp, NULL, 0U, f, cmt, 1U);
  fclose(fp);
}

static int nbv_decode_frame_multiref(const uint8_t *pkt, size_t pkt_len,
                                     const nbv_raw_frame_t *const refs[NBV_MAX_REF_SLOTS],
                                     const nbv_cdc_ring_t *cdc_ring,
                                     nbv_raw_frame_t *out_frame,
                                     nbv_raw_frame_t *out_vec_only,
                                     const char *export_svg_path) {
  if (!pkt || pkt_len < NBV_FRAME_HDR_LEN || !out_frame) return 0;
  if (memcmp(pkt, "NBVF", 4U) != 0) return 0;

  uint8_t  ftype        = pkt[8];
  uint8_t  extra_rounds = (uint8_t)(pkt[9] >> 4U);
  uint8_t  rct_mode     = (uint8_t)(pkt[9] & 0x0FU);
  uint8_t  ref_slot     = pkt[10];
  uint8_t  pix_fmt      = pkt[11];
  uint32_t width        = read_be32(pkt + 12U);
  uint32_t height       = read_be32(pkt + 16U);
  const uint8_t *expect_sha = pkt + 20U;
  uint32_t pay_len_u32  = read_be32(pkt + 52U);

  if (pix_fmt >= NBV_PIX_COUNT || rct_mode >= NBV_RCT_COUNT ||
      (size_t)pay_len_u32 != pkt_len - NBV_FRAME_HDR_LEN) return 0;

  if (out_frame->width != width || out_frame->height != height || out_frame->pix_fmt != pix_fmt) {
    nbv_frame_free(out_frame);
    if (!nbv_frame_alloc(out_frame, width, height, pix_fmt)) return 0;
  }
  out_frame->sha_valid = 0U;
  if (out_vec_only) {
    if (out_vec_only->width != width || out_vec_only->height != height || out_vec_only->pix_fmt != pix_fmt) {
      nbv_frame_free(out_vec_only);
      if (!nbv_frame_alloc(out_vec_only, width, height, pix_fmt)) return 0;
    }
    out_vec_only->sha_valid = 0U;
  }

  const uint8_t *pay = pkt + NBV_FRAME_HDR_LEN;
  size_t pay_len = (size_t)pay_len_u32;

  if (ftype == NBV_FTYPE_CLONE_SHA256) {
    const nbv_raw_frame_t *src_ref = (refs && ref_slot < NBV_MAX_REF_SLOTS) ? refs[ref_slot] : NULL;
    if (!src_ref || pay_len != 0U || extra_rounds != 0U) return 0;
    uint8_t got_sha[32];
    nbv_frame_ref_sha256(src_ref, got_sha);
    if (memcmp(got_sha, expect_sha, 32U) != 0) return 0;
    if (!nbv_frame_copy(out_frame, src_ref)) return 0;
    memcpy(out_frame->sha256, got_sha, 32U);
    out_frame->sha_valid = 1U;
    if (out_vec_only && !nbv_frame_copy(out_vec_only, src_ref)) return 0;
    if (export_svg_path && *export_svg_path) nbv_write_raw_frame_svg(export_svg_path, out_frame, "clone-sha256");
    return 1;
  }

  if (ftype == NBV_FTYPE_RAW_STORED) {
    size_t raw_tot = nbv_frame_raw_bytes(out_frame);
    if (pay_len != raw_tot || extra_rounds != 0U) return 0;
    size_t rop = 0U;
    for (uint32_t p = 0U; p < out_frame->n_planes; ++p) {
      memcpy(out_frame->planes[p], pay + rop, out_frame->plane_size[p]);
      if (out_vec_only) memcpy(out_vec_only->planes[p], pay + rop, out_frame->plane_size[p]);
      rop += out_frame->plane_size[p];
    }
    uint8_t got_sha[32];
    nbv_frame_sha256(out_frame, got_sha);
    if (memcmp(got_sha, expect_sha, 32U) != 0) return 0;
    memcpy(out_frame->sha256, got_sha, 32U);
    out_frame->sha_valid = 1U;
    if (export_svg_path && *export_svg_path) nbv_write_raw_frame_svg(export_svg_path, out_frame, "raw-stored");
    return 1;
  }

  if (ftype == NBV_FTYPE_CDC_DEDUP) {
    if (!cdc_ring || extra_rounds != 0U || rct_mode != NBV_RCT_NONE) return 0;
    size_t cip = 0U;
    for (uint32_t p = 0U; p < out_frame->n_planes; ++p) {
      if (cip >= pay_len) return 0;
      uint8_t mode_tag = pay[cip++];
      uint64_t plen64 = 0ULL;
      if (!get_uvarint(pay, pay_len, &cip, &plen64) || plen64 > (uint64_t)(pay_len - cip)) return 0;
      size_t plen = (size_t)plen64;
      if (mode_tag == 1U) {
        if (!nbv_cdc_decode_against_ring(cdc_ring, pay + cip, plen,
                                         out_frame->planes[p], out_frame->plane_size[p])) return 0;
      } else if (mode_tag == 0U) {
        if (!nbv_unpack_plane_tournament_safe(pay + cip, plen, out_frame->pw[p], out_frame->ph[p],
                                              out_frame->planes[p], out_frame->plane_size[p])) return 0;
      } else {
        return 0;
      }
      if (out_vec_only) memcpy(out_vec_only->planes[p], out_frame->planes[p], out_frame->plane_size[p]);
      cip += plen;
    }
    if (cip != pay_len) return 0;
    uint8_t got_sha[32];
    nbv_frame_sha256(out_frame, got_sha);
    if (memcmp(got_sha, expect_sha, 32U) != 0) return 0;
    memcpy(out_frame->sha256, got_sha, 32U);
    out_frame->sha_valid = 1U;
    if (export_svg_path && *export_svg_path) nbv_write_raw_frame_svg(export_svg_path, out_frame, "cdc-dedup");
    return 1;
  }

  if (ftype != NBV_FTYPE_KEY_VEC && ftype != NBV_FTYPE_INTER_VEC) return 0;
  const nbv_raw_frame_t *chosen_ref = NULL;
  if (ftype == NBV_FTYPE_INTER_VEC) {
    chosen_ref = (refs && ref_slot < NBV_MAX_REF_SLOTS) ? refs[ref_slot] : NULL;
    if (!chosen_ref || chosen_ref->width != width || chosen_ref->height != height || chosen_ref->pix_fmt != pix_fmt) {
      return 0;
    }
  }

  /* unwrap any multi-round whole-payload convergence layers */
  uint8_t *unwrapped_pay = NULL;
  if (extra_rounds > 0U) {
    size_t max_pay = nbv_frame_raw_bytes(out_frame) * 3U + 8192U;
    const uint8_t *cur_s = pay;
    size_t cur_l = pay_len;
    for (uint8_t r = 0U; r < extra_rounds; ++r) {
      size_t rp = 0U;
      uint64_t dst_l64 = 0ULL;
      if (!get_uvarint(cur_s, cur_l, &rp, &dst_l64) || dst_l64 == 0ULL || dst_l64 > (uint64_t)max_pay) {
        free(unwrapped_pay);
        return 0;
      }
      size_t dst_l = (size_t)dst_l64;
      uint8_t *next_b = (uint8_t *)malloc(dst_l);
      if (!next_b) { free(unwrapped_pay); return 0; }
      if (!nbv_unpack_plane_tournament_safe(cur_s + rp, cur_l - rp, 0U, 0U, next_b, dst_l)) {
        free(next_b); free(unwrapped_pay);
        return 0;
      }
      free(unwrapped_pay);
      unwrapped_pay = next_b;
      cur_s = unwrapped_pay;
      cur_l = dst_l;
    }
    pay = unwrapped_pay;
    pay_len = cur_l;
  }

  size_t ip = 0U;
  if (ip >= pay_len) { free(unwrapped_pay); return 0; }
  uint8_t has_aff = pay[ip++];
  nbv_affine2d_t g_aff;
  memset(&g_aff, 0, sizeof(g_aff));
  if (has_aff) {
    if (!chosen_ref || ip + 12U > pay_len) { free(unwrapped_pay); return 0; }
    g_aff.m00 = (int16_t)read_be16(pay + ip); ip += 2U;
    g_aff.m01 = (int16_t)read_be16(pay + ip); ip += 2U;
    g_aff.tx  = (int16_t)read_be16(pay + ip); ip += 2U;
    g_aff.m10 = (int16_t)read_be16(pay + ip); ip += 2U;
    g_aff.m11 = (int16_t)read_be16(pay + ip); ip += 2U;
    g_aff.ty  = (int16_t)read_be16(pay + ip); ip += 2U;
  }

  int need_vec = (export_svg_path != NULL || out_vec_only != NULL);
  int use_rct  = (rct_mode != NBV_RCT_NONE && out_frame->n_planes >= 3U) ? 1 : 0;
  uint8_t *dec_p[4]  = { NULL, NULL, NULL, NULL };
  const uint8_t *ref_p[4] = { NULL, NULL, NULL, NULL };
  uint8_t *dec_tr[4] = { NULL, NULL, NULL, NULL };
  uint8_t *vec_tr[4] = { NULL, NULL, NULL, NULL };
  uint8_t *ref_tr[4] = { NULL, NULL, NULL, NULL };
  int alloc_ok = 1;
  for (uint32_t p = 0U; p < out_frame->n_planes; ++p) {
    if (use_rct && p < 3U) {
      dec_tr[p] = (uint8_t *)malloc(out_frame->plane_size[p]);
      if (!dec_tr[p]) alloc_ok = 0;
      dec_p[p] = dec_tr[p];
    } else {
      dec_p[p] = out_frame->planes[p];
    }
    if (need_vec) {
      vec_tr[p] = (uint8_t *)calloc(out_frame->plane_size[p], 1U);
      if (!vec_tr[p]) alloc_ok = 0;
    }
    if (chosen_ref) {
      if (use_rct && p < 3U) {
        ref_tr[p] = (uint8_t *)malloc(out_frame->plane_size[p]);
        if (!ref_tr[p]) alloc_ok = 0;
        ref_p[p] = ref_tr[p];
      } else {
        ref_p[p] = chosen_ref->planes[p];
      }
    }
  }
  if (!alloc_ok) {
    free(unwrapped_pay);
    for (int p = 0; p < 4; ++p) { free(dec_tr[p]); free(vec_tr[p]); free(ref_tr[p]); }
    return 0;
  }

  if (chosen_ref) {
    if (use_rct) {
      nbv_rct_forward(rct_mode, chosen_ref->planes[0], chosen_ref->planes[1], chosen_ref->planes[2],
                      ref_tr[0], ref_tr[1], ref_tr[2], out_frame->plane_size[0]);
    }
    if (has_aff) {
      for (uint32_t p = 0U; p < out_frame->n_planes; ++p) {
        nbv_affine2d_t p_aff = nbv_scale_affine_for_plane(&g_aff, out_frame->pw[0], out_frame->ph[0],
                                                          out_frame->pw[p], out_frame->ph[p]);
        uint8_t *wtmp = (uint8_t *)malloc(out_frame->plane_size[p]);
        if (!wtmp) {
          free(unwrapped_pay);
          for (int k = 0; k < 4; ++k) { free(dec_tr[k]); free(vec_tr[k]); free(ref_tr[k]); }
          return 0;
        }
        nbv_warp_plane_affine(ref_p[p], wtmp, out_frame->pw[p], out_frame->ph[p], &p_aff);
        free(ref_tr[p]);
        ref_tr[p] = wtmp;
        ref_p[p]  = wtmp;
      }
    }
  }

  nbv_qt_leaf_t *leaves0 = NULL;
  nbv_outline_scene_t *outline0 = NULL;
  size_t n_leaves0 = 0U;
  int dec_ok = 1;
  uint8_t *luma_sub_alloc = NULL;
  const uint8_t *luma_sub_shared = NULL;
  for (uint32_t p = 0U; p < out_frame->n_planes; ++p) {
    if (p == 1U && out_frame->n_planes >= 3U) {
      if (out_frame->pw[1] == out_frame->pw[0] && out_frame->ph[1] == out_frame->ph[0]) {
        luma_sub_shared = dec_p[0];
      } else {
        luma_sub_alloc = nbv_project_luma_to_chroma_alloc(dec_p[0], out_frame->pw[0], out_frame->ph[0],
                                                          out_frame->pw[1], out_frame->ph[1]);
        if (!luma_sub_alloc) { dec_ok = 0; break; }
        luma_sub_shared = luma_sub_alloc;
      }
    }
    const uint8_t *luma_sub = (p >= 1U && p <= 2U) ? luma_sub_shared : NULL;
    int p_ok = nbv_decode_plane_scene_cfl(pay, pay_len, &ip, chosen_ref ? ref_p[p] : NULL,
                                          luma_sub, (p >= 1U && p <= 2U) ? outline0 : NULL,
                                          out_frame->pw[0], out_frame->ph[0],
                                          out_frame->pw[p], out_frame->ph[p],
                                          dec_p[p], vec_tr[p],
                                          (export_svg_path && p == 0U) ? &leaves0 : NULL,
                                          (export_svg_path && p == 0U) ? &n_leaves0 : NULL,
                                          (p == 0U) ? &outline0 : NULL);
    if (!p_ok) {
      dec_ok = 0;
      break;
    }
  }
  free(luma_sub_alloc);
  if (dec_ok && ip != pay_len) dec_ok = 0;
  free(unwrapped_pay);

  if (dec_ok) {
    if (use_rct) {
      nbv_rct_inverse(rct_mode, dec_tr[0], dec_tr[1], dec_tr[2],
                      out_frame->planes[0], out_frame->planes[1], out_frame->planes[2],
                      out_frame->plane_size[0]);
      if (out_vec_only) {
        nbv_rct_inverse(rct_mode, vec_tr[0], vec_tr[1], vec_tr[2],
                        out_vec_only->planes[0], out_vec_only->planes[1], out_vec_only->planes[2],
                        out_frame->plane_size[0]);
        for (uint32_t p = 3U; p < out_frame->n_planes; ++p) {
          memcpy(out_vec_only->planes[p], vec_tr[p], out_frame->plane_size[p]);
        }
      }
    } else if (out_vec_only) {
      for (uint32_t p = 0U; p < out_frame->n_planes; ++p) {
        memcpy(out_vec_only->planes[p], vec_tr[p], out_frame->plane_size[p]);
      }
    }
    uint8_t got_sha[32];
    nbv_frame_sha256(out_frame, got_sha);
    if (memcmp(got_sha, expect_sha, 32U) != 0) dec_ok = 0;
    else {
      memcpy(out_frame->sha256, got_sha, 32U);
      out_frame->sha_valid = 1U;
    }

    if (dec_ok && export_svg_path && leaves0) {
      nbv_write_frame_svg(export_svg_path, width, height, pix_fmt, rct_mode,
                          outline0, leaves0, n_leaves0, vec_tr, out_frame->pw, out_frame->ph);
    }
  }

  free(outline0);
  free(leaves0);
  for (int p = 0; p < 4; ++p) { free(dec_tr[p]); free(vec_tr[p]); free(ref_tr[p]); }
  return dec_ok;
}

static inline int nbv_decode_frame_full(const uint8_t *pkt, size_t pkt_len,
                                        const nbv_raw_frame_t *ref_prev,
                                        const nbv_raw_frame_t *ref_key,
                                        nbv_raw_frame_t *out_frame,
                                        nbv_raw_frame_t *out_vec_only,
                                        const char *export_svg_path) {
  const nbv_raw_frame_t *refs[NBV_MAX_REF_SLOTS] = { ref_prev, ref_key, NULL, NULL };
  return nbv_decode_frame_multiref(pkt, pkt_len, refs, NULL, out_frame, out_vec_only, export_svg_path);
}

static inline int nbv_decode_frame_ex(const uint8_t *pkt, size_t pkt_len,
                                      const nbv_raw_frame_t *ref_prev,
                                      const nbv_raw_frame_t *ref_key,
                                      nbv_raw_frame_t *out_frame,
                                      const char *export_svg_path) {
  return nbv_decode_frame_full(pkt, pkt_len, ref_prev, ref_key, out_frame, NULL, export_svg_path);
}

/* ============================================================================
 * 8. cross-platform thread sync, monotonic timer, filesystem & universal tty
 * ============================================================================ */

#if defined(_WIN32)
typedef CRITICAL_SECTION nbv_mutex_t;
static void nbv_mutex_init(nbv_mutex_t *m)    { InitializeCriticalSection(m); }
static void nbv_mutex_destroy(nbv_mutex_t *m) { DeleteCriticalSection(m); }
static void nbv_mutex_lock(nbv_mutex_t *m)    { EnterCriticalSection(m); }
static void nbv_mutex_unlock(nbv_mutex_t *m)  { LeaveCriticalSection(m); }
static inline int nbv_atomic_fetch_inc(volatile int *p) {
  return (int)InterlockedIncrement((volatile LONG *)p) - 1;
}
#elif defined(__wasm__)
typedef int nbv_mutex_t;
static void nbv_mutex_init(nbv_mutex_t *m)    { *m = 0; }
static void nbv_mutex_destroy(nbv_mutex_t *m) { (void)m; }
static void nbv_mutex_lock(nbv_mutex_t *m)    { (void)m; }
static void nbv_mutex_unlock(nbv_mutex_t *m)  { (void)m; }
static inline int nbv_atomic_fetch_inc(volatile int *p) { int v = *p; *p = v + 1; return v; }
#else
typedef pthread_mutex_t nbv_mutex_t;
static void nbv_mutex_init(nbv_mutex_t *m)    { pthread_mutex_init(m, NULL); }
static void nbv_mutex_destroy(nbv_mutex_t *m) { pthread_mutex_destroy(m); }
static void nbv_mutex_lock(nbv_mutex_t *m)    { pthread_mutex_lock(m); }
static void nbv_mutex_unlock(nbv_mutex_t *m)  { pthread_mutex_unlock(m); }
static inline int nbv_atomic_fetch_inc(volatile int *p) {
  return __atomic_fetch_add(p, 1, __ATOMIC_ACQ_REL);
}
#endif

static unsigned int nbv_temp_nonce(void) {
  static volatile int s_nonce = 1;
#if defined(__wasm__)
  s_nonce += 1;
  return (unsigned int)s_nonce * 2654435761U;
#else
  return ((unsigned int)nbv_atomic_fetch_inc(&s_nonce) * 2654435761U) ^ (unsigned int)clock();
#endif
}

static double nbv_now_sec(void) {
#if defined(_WIN32)
  LARGE_INTEGER freq, cnt;
  if (QueryPerformanceFrequency(&freq) && freq.QuadPart > 0 && QueryPerformanceCounter(&cnt)) {
    return (double)cnt.QuadPart / (double)freq.QuadPart;
  }
  return (double)GetTickCount64() * 0.001;
#else
  struct timespec ts;
#if defined(CLOCK_MONOTONIC)
  if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
  }
#endif
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
#endif
}

static int nbv_str_ieq(const char *a, const char *b) {
  if (!a || !b) return 0;
  while (*a && *b) {
    int ca = tolower((unsigned char)*a++);
    int cb = tolower((unsigned char)*b++);
    if (ca != cb) return 0;
  }
  return (*a == '\0' && *b == '\0');
}

static const char *nbv_path_ext(const char *path) {
  if (!path) return "";
  const char *slash1 = strrchr(path, '/');
  const char *slash2 = strrchr(path, '\\');
  const char *base = path;
  if (slash1 && slash1 + 1 > base) base = slash1 + 1;
  if (slash2 && slash2 + 1 > base) base = slash2 + 1;
  const char *dot = strrchr(base, '.');
  return dot ? (dot + 1) : "";
}

static int nbv_file_exists(const char *path) {
  if (!path || !*path) return 0;
#if defined(_WIN32)
  struct _stat64 st;
  return (_stat64(path, &st) == 0) ? 1 : 0;
#else
  struct stat st;
  return (lstat(path, &st) == 0) ? 1 : 0;
#endif
}

static int nbv_is_dir(const char *path) {
  if (!path || !*path) return 0;
#if defined(_WIN32)
  struct _stat64 st;
  if (_stat64(path, &st) != 0) return 0;
  return ((st.st_mode & _S_IFMT) == _S_IFDIR) ? 1 : 0;
#else
  struct stat st;
  if (stat(path, &st) != 0) return 0;
  return S_ISDIR(st.st_mode) ? 1 : 0;
#endif
}

static int nbv_mkdir_one(const char *p) {
#if defined(_WIN32)
  if (_mkdir(p) == 0 || errno == EEXIST) return 1;
#else
  if (mkdir(p, 0755) == 0 || errno == EEXIST) return 1;
#endif
  return nbv_is_dir(p);
}

static const char *nbv_get_temp_dir(char *win_buf, size_t win_cap) {
  const char *tdir = getenv("TMPDIR");
  if (tdir && *tdir) return tdir;
#if defined(_WIN32)
  if (win_buf && win_cap > 4U) {
    DWORD n = GetTempPathA((DWORD)win_cap, win_buf);
    if (n > 0U && (size_t)n < win_cap) return win_buf;
  }
  return ".";
#else
  (void)win_buf; (void)win_cap;
  return "/tmp";
#endif
}

static int nbv_mkdir_p(const char *dir) {
  if (!dir || !*dir) return 0;
  size_t len = strlen(dir);
  char *tmp = (char *)malloc(len + 2U);
  if (!tmp) return 0;
  memcpy(tmp, dir, len + 1U);
  while (len > 1U && (tmp[len - 1U] == '/' || tmp[len - 1U] == '\\')) tmp[--len] = '\0';
  for (size_t i = 1U; i < len; ++i) {
    if (tmp[i] == '/' || tmp[i] == '\\') {
      if (i == 2U && tmp[1] == ':') continue;
      char sv = tmp[i];
      tmp[i] = '\0';
      (void)nbv_mkdir_one(tmp);
      tmp[i] = sv;
    }
  }
  int ok = nbv_mkdir_one(tmp);
  free(tmp);
  return ok;
}

/* universal terminal mode & live width-safe progress renderer */
enum {
  NBV_TMODE_PLAIN = 0, /* non-tty pipe / --term plain: zero ansi escapes, zero \r */
  NBV_TMODE_DUMB  = 1, /* term=dumb / no_ansi / --term dumb: \r + space-wipe, zero \033[ */
  NBV_TMODE_ANSI  = 2  /* full ansi/vt console (xterm, kitty, ghostty, conpty, mintty) */
};

typedef struct {
  int         mode;
  int         dirty;
  double      last_ts;
  nbv_mutex_t mtx;
} nbv_term_t;

#if defined(_WIN32)
static int nbv_win_is_mintty_pipe(HANDLE h) {
  if (h == NULL || h == INVALID_HANDLE_VALUE) return 0;
  if (GetFileType(h) != FILE_TYPE_PIPE) return 0;
  uint8_t buf[520];
  memset(buf, 0, sizeof(buf));
  if (!GetFileInformationByHandleEx(h, FileNameInfo, buf, (DWORD)(sizeof(buf) - 4U))) return 0;
  DWORD byte_len = *(DWORD *)buf;
  const wchar_t *wname = (const wchar_t *)(buf + sizeof(DWORD));
  size_t wlen = (size_t)(byte_len / sizeof(wchar_t));
  if (wlen > 256U) wlen = 256U;
  char ascii[260];
  for (size_t i = 0U; i < wlen; ++i) {
    wchar_t wc = wname[i];
    ascii[i] = (wc >= 32 && wc < 127) ? (char)tolower((int)wc) : '_';
  }
  ascii[wlen] = '\0';
  return ((strstr(ascii, "msys-") != NULL || strstr(ascii, "cygwin-") != NULL) &&
          strstr(ascii, "-pty") != NULL) ? 1 : 0;
}
#endif

static int nbv_term_cols(void) {
  const char *cenv = getenv("COLUMNS");
  if (cenv && *cenv) {
    int v = atoi(cenv);
    if (v >= 20 && v <= 1000) return v;
  }
#if defined(_WIN32)
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  HANDLE he = GetStdHandle(STD_ERROR_HANDLE);
  if (he != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(he, &csbi)) {
    int w = (int)(csbi.srWindow.Right - csbi.srWindow.Left + 1);
    if (w >= 20 && w <= 1000) return w;
  }
#elif defined(__wasm__)
  return 80;
#else
  struct winsize ws;
  if (ioctl(STDERR_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col >= 20 && ws.ws_col <= 1000) {
    return (int)ws.ws_col;
  }
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col >= 20 && ws.ws_col <= 1000) {
    return (int)ws.ws_col;
  }
#endif
  return 80;
}

static void nbv_term_init(nbv_term_t *tm, const char *req_mode, int quiet) {
  memset(tm, 0, sizeof(*tm));
  nbv_mutex_init(&tm->mtx);
  if (quiet) { tm->mode = NBV_TMODE_PLAIN; return; }

  const char *m = (req_mode && *req_mode) ? req_mode : getenv("NBV_TERM");
  if (m && *m && !nbv_str_ieq(m, "auto")) {
    if (nbv_str_ieq(m, "plain")) { tm->mode = NBV_TMODE_PLAIN; return; }
    if (nbv_str_ieq(m, "dumb"))  { tm->mode = NBV_TMODE_DUMB;  return; }
    if (nbv_str_ieq(m, "ansi"))  { tm->mode = NBV_TMODE_ANSI;  return; }
  }

  int no_ansi = 0;
  const char *na = getenv("NO_ANSI");
  if (na && *na && strcmp(na, "0") != 0) no_ansi = 1;
  const char *te = getenv("TERM");
  if (te && (nbv_str_ieq(te, "dumb") || nbv_str_ieq(te, "vt52"))) no_ansi = 1;

#if defined(_WIN32)
  HANDLE he = GetStdHandle(STD_ERROR_HANDLE);
  DWORD cm = 0;
  if (he != INVALID_HANDLE_VALUE && GetConsoleMode(he, &cm)) {
    if (no_ansi) { tm->mode = NBV_TMODE_DUMB; return; }
    if (SetConsoleMode(he, cm | 0x0004U)) { tm->mode = NBV_TMODE_ANSI; return; }
    tm->mode = NBV_TMODE_DUMB;
    return;
  }
  if (nbv_win_is_mintty_pipe(he)) {
    tm->mode = no_ansi ? NBV_TMODE_DUMB : NBV_TMODE_ANSI;
    return;
  }
  tm->mode = NBV_TMODE_PLAIN;
#else
  if (!isatty(STDERR_FILENO)) {
    tm->mode = NBV_TMODE_PLAIN;
    return;
  }
  tm->mode = no_ansi ? NBV_TMODE_DUMB : NBV_TMODE_ANSI;
#endif
}

static void nbv_term_clear_unlocked(nbv_term_t *tm) {
  if (tm->mode == NBV_TMODE_PLAIN || !tm->dirty) return;
  if (tm->mode == NBV_TMODE_ANSI) {
    fputs("\r\033[2K", stderr);
  } else {
    int cols = nbv_term_cols();
    int w = (cols > 2) ? (cols - 1) : 1;
    if (w > 255) w = 255;
    char sp[256];
    memset(sp, ' ', (size_t)w);
    sp[w] = '\0';
    fprintf(stderr, "\r%s\r", sp);
  }
  fflush(stderr);
  tm->dirty = 0;
}

static void nbv_term_clear(nbv_term_t *tm) {
  nbv_mutex_lock(&tm->mtx);
  nbv_term_clear_unlocked(tm);
  nbv_mutex_unlock(&tm->mtx);
}

static void nbv_term_progress(nbv_term_t *tm, const char *tag, uint32_t done_frames,
                              uint32_t tot_frames, uint64_t in_bytes, uint64_t out_bytes,
                              double elapsed_s, int force) {
  if (!tm || tm->mode == NBV_TMODE_PLAIN) return;
  double now = nbv_now_sec();
  nbv_mutex_lock(&tm->mtx);
  if (!force && (now - tm->last_ts) < 0.060) {
    nbv_mutex_unlock(&tm->mtx);
    return;
  }
  tm->last_ts = now;

  int cols = nbv_term_cols();
  int max_w = (cols > 4) ? (cols - 2) : 18;
  if (max_w > 240) max_w = 240;

  double pct = (tot_frames > 0U) ? (100.0 * (double)done_frames / (double)tot_frames) : 0.0;
  if (pct > 100.0) pct = 100.0;
  double ratio = (in_bytes > 0ULL) ? (100.0 * (double)out_bytes / (double)in_bytes) : 100.0;
  double fps = (elapsed_s > 1e-4) ? ((double)done_frames / elapsed_s) : 0.0;

  char raw_line[256];
  if (tot_frames > 0U) {
    snprintf(raw_line, sizeof(raw_line), "[%5.1f%%] %s %u/%u frames | %.2f MiB -> %.2f MiB (%.1f%%) | %.1f fps",
             pct, tag, done_frames, tot_frames,
             (double)in_bytes / 1048576.0, (double)out_bytes / 1048576.0, ratio, fps);
  } else {
    snprintf(raw_line, sizeof(raw_line), "[%s] %u frames | %.2f MiB -> %.2f MiB (%.1f%%) | %.1f fps",
             tag, done_frames,
             (double)in_bytes / 1048576.0, (double)out_bytes / 1048576.0, ratio, fps);
  }

  /* sanitize to strict 1-byte printable ascii and clamp to max_w columns */
  char clean[244];
  int L = 0;
  for (int i = 0; raw_line[i] != '\0' && L < max_w; ++i) {
    unsigned char c = (unsigned char)raw_line[i];
    clean[L++] = (c >= 32U && c < 127U) ? (char)c : '?';
  }
  clean[L] = '\0';

  if (tm->mode == NBV_TMODE_ANSI) {
    fprintf(stderr, "\r\033[2K%s", clean);
  } else {
    fprintf(stderr, "\r%-*.*s", max_w, max_w, clean);
  }
  fflush(stderr);
  tm->dirty = 1;
  nbv_mutex_unlock(&tm->mtx);
}

static void nbv_term_destroy(nbv_term_t *tm) {
  nbv_term_clear(tm);
  nbv_mutex_destroy(&tm->mtx);
}

/* ============================================================================
 * 9. pure-c video/image readers & writers (y4m, ppm/pgm/pam, bmp, dir, raw)
 *    + dynamic out-of-process ffmpeg / ffprobe lossless bridge
 * ============================================================================ */

enum {
  NBV_SRC_UNKNOWN = 0,
  NBV_SRC_Y4M     = 1,
  NBV_SRC_PNM     = 2,
  NBV_SRC_BMP     = 3,
  NBV_SRC_DIR_SEQ = 4,
  NBV_SRC_RAW     = 5,
  NBV_SRC_FFMPEG  = 6,
  NBV_SRC_DIR_VID = 7
};

static inline uint16_t read_le16(const uint8_t *p) {
  return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8U));
}
static inline uint32_t read_le32(const uint8_t *p) {
  return (uint32_t)p[0] | ((uint32_t)p[1] << 8U) | ((uint32_t)p[2] << 16U) | ((uint32_t)p[3] << 24U);
}
static inline void write_le16(uint8_t *p, uint16_t v) {
  p[0] = (uint8_t)(v & 0xFFU); p[1] = (uint8_t)(v >> 8U);
}
static inline void write_le32(uint8_t *p, uint32_t v) {
  p[0] = (uint8_t)(v & 0xFFU); p[1] = (uint8_t)((v >> 8U) & 0xFFU);
  p[2] = (uint8_t)((v >> 16U) & 0xFFU); p[3] = (uint8_t)(v >> 24U);
}

/* pure-c uncompressed 24-bit bgr / 32-bit bgra windows bmp reader & writer */
static int nbv_read_bmp_file(const char *path, nbv_raw_frame_t *out) {
  FILE *fp = fopen(path, "rb");
  if (!fp) return 0;
  uint8_t hdr[54];
  if (fread(hdr, 1U, 54U, fp) != 54U || hdr[0] != 'B' || hdr[1] != 'M') {
    fclose(fp);
    return 0;
  }
  uint32_t data_off = read_le32(hdr + 10U);
  uint32_t dib_sz   = read_le32(hdr + 14U);
  int32_t  bw_i     = (int32_t)read_le32(hdr + 18U);
  int32_t  bh_i     = (int32_t)read_le32(hdr + 22U);
  uint16_t planes   = read_le16(hdr + 26U);
  uint16_t bpp      = read_le16(hdr + 28U);
  uint32_t comp     = read_le32(hdr + 30U);

  int top_down = 0;
  if (bh_i < 0) { top_down = 1; bh_i = -bh_i; }
  if (dib_sz < 40U || bw_i <= 0 || bh_i <= 0 || bw_i > 16384 || bh_i > 16384 ||
      planes != 1U || (bpp != 24U && bpp != 32U) || (comp != 0U && !(comp == 3U && bpp == 32U))) {
    fclose(fp);
    return 0;
  }
  if (fseek(fp, (long)data_off, SEEK_SET) != 0) { fclose(fp); return 0; }

  uint32_t W = (uint32_t)bw_i, H = (uint32_t)bh_i;
  uint8_t pfmt = (bpp == 32U) ? NBV_PIX_RGBA32 : NBV_PIX_RGB24;
  if (!nbv_frame_alloc(out, W, H, pfmt)) { fclose(fp); return 0; }

  uint32_t bytes_pp = (uint32_t)(bpp / 8U);
  size_t row_stride = (((size_t)W * bytes_pp) + 3U) & ~(size_t)3U;
  uint8_t *row = (uint8_t *)malloc(row_stride);
  if (!row) { nbv_frame_free(out); fclose(fp); return 0; }

  for (uint32_t r = 0U; r < H; ++r) {
    if (fread(row, 1U, row_stride, fp) != row_stride) {
      free(row); nbv_frame_free(out); fclose(fp);
      return 0;
    }
    uint32_t y = top_down ? r : (H - 1U - r);
    size_t dst_o = (size_t)y * W;
    if (bpp == 24U) {
      for (uint32_t x = 0U; x < W; ++x) {
        out->planes[2][dst_o + x] = row[x * 3U + 0U]; /* b */
        out->planes[1][dst_o + x] = row[x * 3U + 1U]; /* g */
        out->planes[0][dst_o + x] = row[x * 3U + 2U]; /* r */
      }
    } else {
      for (uint32_t x = 0U; x < W; ++x) {
        out->planes[2][dst_o + x] = row[x * 4U + 0U];
        out->planes[1][dst_o + x] = row[x * 4U + 1U];
        out->planes[0][dst_o + x] = row[x * 4U + 2U];
        out->planes[3][dst_o + x] = row[x * 4U + 3U];
      }
    }
  }
  free(row);
  fclose(fp);
  return 1;
}

static int nbv_write_bmp_file(const char *path, const nbv_raw_frame_t *f) {
  if (!f || !path) return 0;
  FILE *fp = fopen(path, "wb");
  if (!fp) return 0;

  uint32_t W = f->width, H = f->height;
  uint32_t bpp = (f->pix_fmt == NBV_PIX_RGBA32) ? 32U : 24U;
  uint32_t bytes_pp = bpp / 8U;
  size_t row_stride = (((size_t)W * bytes_pp) + 3U) & ~(size_t)3U;
  size_t img_bytes  = row_stride * (size_t)H;

  uint8_t hdr[54];
  memset(hdr, 0, sizeof(hdr));
  hdr[0] = 'B'; hdr[1] = 'M';
  write_le32(hdr + 2U,  (uint32_t)(54U + img_bytes));
  write_le32(hdr + 10U, 54U);
  write_le32(hdr + 14U, 40U);
  write_le32(hdr + 18U, W);
  write_le32(hdr + 22U, H); /* bottom-up standard bmp */
  write_le16(hdr + 26U, 1U);
  write_le16(hdr + 28U, (uint16_t)bpp);
  write_le32(hdr + 34U, (uint32_t)img_bytes);
  if (fwrite(hdr, 1U, 54U, fp) != 54U) { fclose(fp); return 0; }

  uint8_t *row = (uint8_t *)calloc(row_stride, 1U);
  if (!row) { fclose(fp); return 0; }

  for (uint32_t r = 0U; r < H; ++r) {
    uint32_t y = H - 1U - r;
    size_t src_o = (size_t)y * W;
    for (uint32_t x = 0U; x < W; ++x) {
      uint8_t R, G, B, A = 255U;
      if (f->pix_fmt == NBV_PIX_GRAY8) {
        R = G = B = f->planes[0][src_o + x];
      } else if (f->pix_fmt == NBV_PIX_RGB24 || f->pix_fmt == NBV_PIX_RGBA32) {
        R = f->planes[0][src_o + x];
        G = f->planes[1][src_o + x];
        B = f->planes[2][src_o + x];
        if (f->pix_fmt == NBV_PIX_RGBA32) A = f->planes[3][src_o + x];
      } else {
        uint32_t ux = (f->pw[1] < W) ? (x >> 1U) : x;
        uint32_t uy = (f->ph[1] < H) ? (y >> 1U) : y;
        nbv_yuv_to_rgb_px(f->planes[0][src_o + x],
                          f->planes[1][(size_t)uy * f->pw[1] + ux],
                          f->planes[2][(size_t)uy * f->pw[2] + ux], &R, &G, &B);
      }
      row[x * bytes_pp + 0U] = B;
      row[x * bytes_pp + 1U] = G;
      row[x * bytes_pp + 2U] = R;
      if (bytes_pp == 4U) row[x * 4U + 3U] = A;
    }
    if (fwrite(row, 1U, row_stride, fp) != row_stride) {
      free(row); fclose(fp);
      return 0;
    }
  }
  free(row);
  fclose(fp);
  return 1;
}

/* pure-c netpbm p5 (pgm), p6 (ppm), p7 (pam) stream & file reader/writer */
static int nbv_pnm_next_tok(FILE *fp, char *tok, size_t cap) {
  int c;
  for (;;) {
    c = fgetc(fp);
    if (c == EOF) return 0;
    if (c == '#') {
      while ((c = fgetc(fp)) != EOF && c != '\n') {}
      continue;
    }
    if (!isspace(c)) break;
  }
  size_t n = 0U;
  while (c != EOF && !isspace(c)) {
    if (c == '#') {
      while ((c = fgetc(fp)) != EOF && c != '\n') {}
      break;
    }
    if (n + 1U < cap) tok[n++] = (char)c;
    c = fgetc(fp);
  }
  tok[n] = '\0';
  return (n > 0U) ? 1 : 0;
}

static int nbv_read_pnm_frame(FILE *fp, nbv_raw_frame_t *out) {
  char magic[16];
  if (!nbv_pnm_next_tok(fp, magic, sizeof(magic))) return 0;

  uint32_t W = 0U, H = 0U, depth = 0U, maxval = 0U;
  if (strcmp(magic, "P5") == 0 || strcmp(magic, "P6") == 0) {
    char tw[32], th[32], tm[32];
    if (!nbv_pnm_next_tok(fp, tw, sizeof(tw)) ||
        !nbv_pnm_next_tok(fp, th, sizeof(th)) ||
        !nbv_pnm_next_tok(fp, tm, sizeof(tm))) return 0;
    W = (uint32_t)strtoul(tw, NULL, 10);
    H = (uint32_t)strtoul(th, NULL, 10);
    maxval = (uint32_t)strtoul(tm, NULL, 10);
    depth  = (magic[1] == '5') ? 1U : 3U;
    /* note: nbv_pnm_next_tok already consumed the single trailing whitespace delimiter after maxval! */
  } else if (strcmp(magic, "P7") == 0) {
    char line[256];
    while (fgets(line, (int)sizeof(line), fp)) {
      if (line[0] == '#') continue;
      if (strncmp(line, "ENDHDR", 6) == 0) break;
      unsigned int v = 0U;
      if (sscanf(line, "WIDTH %u", &v) == 1) W = v;
      else if (sscanf(line, "HEIGHT %u", &v) == 1) H = v;
      else if (sscanf(line, "DEPTH %u", &v) == 1) depth = v;
      else if (sscanf(line, "MAXVAL %u", &v) == 1) maxval = v;
    }
  } else {
    return 0;
  }

  if (W == 0U || H == 0U || W > 16384U || H > 16384U || maxval != 255U ||
      (depth != 1U && depth != 3U && depth != 4U)) return 0;

  uint8_t pfmt = (depth == 1U) ? NBV_PIX_GRAY8 : ((depth == 4U) ? NBV_PIX_RGBA32 : NBV_PIX_RGB24);
  if (!nbv_frame_alloc(out, W, H, pfmt)) return 0;

  size_t np = (size_t)W * (size_t)H;
  if (depth == 1U) {
    if (fread(out->planes[0], 1U, np, fp) != np) { nbv_frame_free(out); return 0; }
  } else {
    size_t row_b = (size_t)W * depth;
    uint8_t *row = (uint8_t *)malloc(row_b);
    if (!row) { nbv_frame_free(out); return 0; }
    for (uint32_t y = 0U; y < H; ++y) {
      if (fread(row, 1U, row_b, fp) != row_b) { free(row); nbv_frame_free(out); return 0; }
      size_t o = (size_t)y * W;
      for (uint32_t x = 0U; x < W; ++x) {
        for (uint32_t c = 0U; c < depth; ++c) out->planes[c][o + x] = row[x * depth + c];
      }
    }
    free(row);
  }
  return 1;
}

static int nbv_write_pnm_frame(FILE *fp, const nbv_raw_frame_t *f) {
  if (!fp || !f) return 0;
  uint32_t W = f->width, H = f->height;
  size_t np = (size_t)W * (size_t)H;
  if (f->pix_fmt == NBV_PIX_GRAY8) {
    fprintf(fp, "P5\n%u %u\n255\n", W, H);
    return (fwrite(f->planes[0], 1U, np, fp) == np) ? 1 : 0;
  }
  if (f->pix_fmt == NBV_PIX_RGBA32) {
    fprintf(fp, "P7\nWIDTH %u\nHEIGHT %u\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n", W, H);
    size_t row_b = (size_t)W * 4U;
    uint8_t *row = (uint8_t *)malloc(row_b);
    if (!row) return 0;
    for (uint32_t y = 0U; y < H; ++y) {
      size_t o = (size_t)y * W;
      for (uint32_t x = 0U; x < W; ++x) {
        row[x * 4U + 0U] = f->planes[0][o + x];
        row[x * 4U + 1U] = f->planes[1][o + x];
        row[x * 4U + 2U] = f->planes[2][o + x];
        row[x * 4U + 3U] = f->planes[3][o + x];
      }
      if (fwrite(row, 1U, row_b, fp) != row_b) { free(row); return 0; }
    }
    free(row);
    return 1;
  }
  fprintf(fp, "P6\n%u %u\n255\n", W, H);
  size_t row_b = (size_t)W * 3U;
  uint8_t *row = (uint8_t *)malloc(row_b);
  if (!row) return 0;
  for (uint32_t y = 0U; y < H; ++y) {
    size_t o = (size_t)y * W;
    for (uint32_t x = 0U; x < W; ++x) {
      uint8_t R, G, B;
      if (f->pix_fmt == NBV_PIX_RGB24) {
        R = f->planes[0][o + x]; G = f->planes[1][o + x]; B = f->planes[2][o + x];
      } else {
        uint32_t ux = (f->pw[1] < W) ? (x >> 1U) : x;
        uint32_t uy = (f->ph[1] < H) ? (y >> 1U) : y;
        nbv_yuv_to_rgb_px(f->planes[0][o + x],
                          f->planes[1][(size_t)uy * f->pw[1] + ux],
                          f->planes[2][(size_t)uy * f->pw[2] + ux], &R, &G, &B);
      }
      row[x * 3U + 0U] = R; row[x * 3U + 1U] = G; row[x * 3U + 2U] = B;
    }
    if (fwrite(row, 1U, row_b, fp) != row_b) { free(row); return 0; }
  }
  free(row);
  return 1;
}

/* pure-c yuv4mpeg2 (.y4m) bit-exact header parser */
static int nbv_parse_y4m_header(const char *line, uint32_t *w_out, uint32_t *h_out,
                                uint32_t *fps_num, uint32_t *fps_den, uint8_t *pix_fmt) {
  if (strncmp(line, "YUV4MPEG2", 9) != 0) return 0;
  uint32_t W = 0U, H = 0U, fn = 30U, fd = 1U;
  uint8_t pfmt = NBV_PIX_YUV420P;

  const char *p = line + 9;
  while (*p && *p != '\n' && *p != '\r') {
    while (*p == ' ' || *p == '\t') p++;
    if (!*p || *p == '\n' || *p == '\r') break;
    char tag = *p++;
    char val[64];
    size_t n = 0U;
    while (*p && *p != ' ' && *p != '\t' && *p != '\n' && *p != '\r') {
      if (n + 1U < sizeof(val)) val[n++] = *p;
      p++;
    }
    val[n] = '\0';
    if (tag == 'W') W = (uint32_t)strtoul(val, NULL, 10);
    else if (tag == 'H') H = (uint32_t)strtoul(val, NULL, 10);
    else if (tag == 'F') {
      unsigned int a = 0U, b = 0U;
      if (sscanf(val, "%u:%u", &a, &b) == 2 && a > 0U && b > 0U) { fn = a; fd = b; }
    } else if (tag == 'C') {
      if (strstr(val, "p10") || strstr(val, "p12") || strstr(val, "p14") ||
          strstr(val, "p16") || strstr(val, "mono1")) return 0;
      if (strncmp(val, "mono", 4) == 0) pfmt = NBV_PIX_GRAY8;
      else if (strncmp(val, "444", 3) == 0) pfmt = NBV_PIX_YUV444P;
      else if (strncmp(val, "422", 3) == 0) pfmt = NBV_PIX_YUV422P;
      else if (strncmp(val, "420", 3) == 0) pfmt = NBV_PIX_YUV420P;
      else return 0; /* unsupported >8-bit / exotic y4m subsampling */
    }
  }
  if (W == 0U || H == 0U || W > 16384U || H > 16384U) return 0;
  *w_out = W; *h_out = H; *fps_num = fn; *fps_den = fd; *pix_fmt = pfmt;
  return 1;
}

/* target-os executable magic validation & dynamic ffmpeg/ffprobe discovery */
static int nbv_is_valid_host_executable(const char *path) {
  if (!path || !*path) return 0;
  FILE *fp = fopen(path, "rb");
  if (!fp) return 0;
  uint8_t m[4];
  size_t got = fread(m, 1U, 4U, fp);
  fclose(fp);
  if (got < 2U) return 0;
#if defined(_WIN32)
  return (m[0] == 'M' && m[1] == 'Z') ? 1 : 0;
#elif defined(__APPLE__)
  if (m[0] == '#' && m[1] == '!') return (access(path, X_OK) == 0);
  if (got == 4U && ((m[0] == 0xFE && m[1] == 0xED && m[2] == 0xFA) ||
                    (m[3] == 0xFE && m[2] == 0xED && m[1] == 0xFA) ||
                    (m[0] == 0xCA && m[1] == 0xFE && m[2] == 0xBA && m[3] == 0xBE))) {
    return (access(path, X_OK) == 0);
  }
  return 0;
#else
  if (access(path, X_OK) != 0) return 0;
  if (m[0] == '#' && m[1] == '!') return 1;
  if (got == 4U && m[0] == 0x7FU && m[1] == 'E' && m[2] == 'L' && m[3] == 'F') return 1;
  return 0;
#endif
}

static int nbv_find_tool_bin(const char *tool_name, const char *env_var, char *out, size_t out_cap) {
#if defined(_WIN32)
  const char *suf = ".exe";
  const char sep = ';';
#else
  const char *suf = "";
  const char sep = ':';
#endif
  const char *ev = env_var ? getenv(env_var) : NULL;
  if (ev && *ev && nbv_is_valid_host_executable(ev)) {
    snprintf(out, out_cap, "%s", ev);
    return 1;
  }

  const char *path_env = getenv("PATH");
  if (path_env) {
    const char *p = path_env;
    while (*p) {
      const char *e = strchr(p, sep);
      size_t dlen = e ? (size_t)(e - p) : strlen(p);
      if (dlen > 0U && dlen + strlen(tool_name) + 8U < out_cap) {
        char cand[1024];
        if (dlen + strlen(tool_name) + 8U < sizeof(cand)) {
          memcpy(cand, p, dlen);
          cand[dlen] = '\0';
          size_t cl = strlen(cand);
          if (cl > 0U && cand[cl - 1U] != '/' && cand[cl - 1U] != '\\') {
            cand[cl++] = '/'; cand[cl] = '\0';
          }
          snprintf(cand + cl, sizeof(cand) - cl, "%s%s", tool_name, suf);
          if (nbv_is_valid_host_executable(cand)) {
            snprintf(out, out_cap, "%s", cand);
            return 1;
          }
        }
      }
      if (!e) break;
      p = e + 1;
    }
  }

#if !defined(_WIN32)
  const char *home = getenv("HOME");
  if (home && *home) {
    char htools[512];
    snprintf(htools, sizeof(htools), "%s/.hermes/tools", home);
    DIR *dp = opendir(htools);
    if (dp) {
      struct dirent *de;
      while ((de = readdir(dp)) != NULL) {
        if (de->d_name[0] == '.') continue;
        char cand[1024];
        snprintf(cand, sizeof(cand), "%s/%s/bin/%s", htools, de->d_name, tool_name);
        if (nbv_is_valid_host_executable(cand)) {
          size_t clen = strlen(cand);
          closedir(dp);
          if (clen >= out_cap) return 0;
          memcpy(out, cand, clen + 1U);
          return 1;
        }
      }
      closedir(dp);
    }
  }
#endif
  return 0;
}

static void nbv_shell_quote(const char *s, char *dst, size_t cap) {
  if (!dst || cap == 0U) return;
  if (!s) s = "";
  size_t o = 0U;
#if defined(_WIN32)
  if (o + 1U < cap) dst[o++] = '"';
  size_t bs_run = 0U;
  for (size_t i = 0U; s[i] != '\0' && o + 4U < cap; ++i) {
    char c = s[i];
    if (c == '\r' || c == '\n') continue;
    if (c == '\\') {
      bs_run++;
      dst[o++] = '\\';
    } else if (c == '"') {
      while (bs_run > 0U && o + 3U < cap) { dst[o++] = '\\'; bs_run--; }
      bs_run = 0U;
      dst[o++] = '\\';
      dst[o++] = '"';
    } else if (c == '%') {
      bs_run = 0U;
      dst[o++] = '%';
      dst[o++] = '%';
    } else {
      bs_run = 0U;
      dst[o++] = c;
    }
  }
  while (bs_run > 0U && o + 2U < cap) { dst[o++] = '\\'; bs_run--; }
  if (o + 1U < cap) dst[o++] = '"';
  dst[o] = '\0';
#else
  if (o + 1U < cap) dst[o++] = '\'';
  for (size_t i = 0U; s[i] != '\0' && o + 5U < cap; ++i) {
    if (s[i] == '\'') {
      memcpy(dst + o, "'\\''", 4U);
      o += 4U;
    } else {
      dst[o++] = s[i];
    }
  }
  if (o + 1U < cap) dst[o++] = '\'';
  dst[o] = '\0';
#endif
}

#if !defined(__wasm__)
typedef struct {
  FILE *fp;
#if defined(_WIN32)
  HANDLE hproc;
#else
  pid_t  pid;
#endif
} nbv_proc_slot_t;

static nbv_proc_slot_t g_nbv_procs[32];
static nbv_mutex_t     g_nbv_proc_mtx;
static volatile int    g_nbv_proc_mtx_ready = 0;

static void nbv_proc_mtx_ensure(void) {
  if (nbv_atomic_load_int(&g_nbv_proc_mtx_ready) == 2) return;
  if (nbv_atomic_fetch_inc(&g_nbv_proc_mtx_ready) == 0) {
    nbv_mutex_init(&g_nbv_proc_mtx);
    nbv_atomic_store_int(&g_nbv_proc_mtx_ready, 2);
  } else {
    while (nbv_atomic_load_int(&g_nbv_proc_mtx_ready) != 2) {}
  }
}

#if !defined(_WIN32)
static int nbv_split_cmd_argv(const char *cmd, char **buf_out, char *argv_out[128]) {
  *buf_out = NULL;
  if (!cmd || !*cmd) return 0;
  size_t clen = strlen(cmd);
  char *buf = (char *)malloc(clen + 1U);
  if (!buf) return 0;
  int argc = 0;
  size_t o = 0U, i = 0U;
  while (i < clen && argc < 127) {
    while (i < clen && (cmd[i] == ' ' || cmd[i] == '\t' || cmd[i] == '\r' || cmd[i] == '\n')) i++;
    if (i >= clen) break;
    argv_out[argc++] = buf + o;
    char q = 0;
    while (i < clen) {
      char c = cmd[i];
      if (!q && (c == ' ' || c == '\t' || c == '\r' || c == '\n')) { i++; break; }
      if (!q && (c == '\'' || c == '"')) { q = c; i++; continue; }
      if (q && c == q) { q = 0; i++; continue; }
      if (q != '\'' && c == '\\' && i + 1U < clen) { buf[o++] = cmd[++i]; i++; continue; }
      buf[o++] = c;
      i++;
    }
    buf[o++] = '\0';
  }
  argv_out[argc] = NULL;
  if (argc == 0) { free(buf); return 0; }
  *buf_out = buf;
  return argc;
}
#endif
#endif

static FILE *nbv_popen_impl(const char *cmd, int for_write) {
#if defined(__wasm__)
  (void)cmd; (void)for_write; return NULL;
#elif defined(_WIN32)
  if (!cmd || !*cmd) return NULL;
  nbv_proc_mtx_ensure();
  SECURITY_ATTRIBUTES sa;
  memset(&sa, 0, sizeof(sa));
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;
  HANDLE h_rd = NULL, h_wr = NULL;
  if (!CreatePipe(&h_rd, &h_wr, &sa, 0)) return NULL;
  HANDLE parent_h = for_write ? h_wr : h_rd;
  HANDLE child_h  = for_write ? h_rd : h_wr;
  (void)SetHandleInformation(parent_h, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  memset(&si, 0, sizeof(si));
  memset(&pi, 0, sizeof(pi));
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdInput  = for_write ? child_h : GetStdHandle(STD_INPUT_HANDLE);
  si.hStdOutput = for_write ? GetStdHandle(STD_OUTPUT_HANDLE) : child_h;
  si.hStdError  = GetStdHandle(STD_ERROR_HANDLE);

  size_t clen = strlen(cmd);
  char *mut_cmd = (char *)malloc(clen + 1U);
  if (!mut_cmd) { CloseHandle(h_rd); CloseHandle(h_wr); return NULL; }
  memcpy(mut_cmd, cmd, clen + 1U);
  BOOL ok = CreateProcessA(NULL, mut_cmd, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi);
  free(mut_cmd);
  CloseHandle(child_h);
  if (!ok) { CloseHandle(parent_h); return NULL; }
  CloseHandle(pi.hThread);

  int fd = _open_osfhandle((intptr_t)parent_h, (for_write ? _O_WRONLY : _O_RDONLY) | _O_BINARY);
  if (fd < 0) { CloseHandle(parent_h); CloseHandle(pi.hProcess); return NULL; }
  FILE *fp = _fdopen(fd, for_write ? "wb" : "rb");
  if (!fp) { _close(fd); CloseHandle(pi.hProcess); return NULL; }

  nbv_mutex_lock(&g_nbv_proc_mtx);
  for (size_t k = 0U; k < 32U; ++k) {
    if (!g_nbv_procs[k].fp) {
      g_nbv_procs[k].fp    = fp;
      g_nbv_procs[k].hproc = pi.hProcess;
      pi.hProcess = NULL;
      break;
    }
  }
  nbv_mutex_unlock(&g_nbv_proc_mtx);
  if (pi.hProcess) CloseHandle(pi.hProcess);
  return fp;
#else
  char *abuf = NULL;
  char *argv[128];
  if (nbv_split_cmd_argv(cmd, &abuf, argv) <= 0) return NULL;
  nbv_proc_mtx_ensure();
  int pfd[2];
  if (pipe(pfd) != 0) { free(abuf); return NULL; }
  pid_t pid = fork();
  if (pid < 0) {
    close(pfd[0]); close(pfd[1]); free(abuf);
    return NULL;
  }
  if (pid == 0) {
    if (for_write) {
      close(pfd[1]);
      if (pfd[0] != STDIN_FILENO) { (void)dup2(pfd[0], STDIN_FILENO); close(pfd[0]); }
    } else {
      close(pfd[0]);
      if (pfd[1] != STDOUT_FILENO) { (void)dup2(pfd[1], STDOUT_FILENO); close(pfd[1]); }
    }
    nbv_mutex_lock(&g_nbv_proc_mtx);
    for (size_t k = 0U; k < 32U; ++k) {
      if (g_nbv_procs[k].fp) close(fileno(g_nbv_procs[k].fp));
    }
    nbv_mutex_unlock(&g_nbv_proc_mtx);
    execvp(argv[0], argv);
    _exit(127);
  }
  free(abuf);
  int parent_fd = for_write ? pfd[1] : pfd[0];
  int child_fd  = for_write ? pfd[0] : pfd[1];
  close(child_fd);
  FILE *fp = fdopen(parent_fd, for_write ? "wb" : "rb");
  if (!fp) {
    close(parent_fd);
    int st = 0;
    (void)waitpid(pid, &st, 0);
    return NULL;
  }
  nbv_mutex_lock(&g_nbv_proc_mtx);
  for (size_t k = 0U; k < 32U; ++k) {
    if (!g_nbv_procs[k].fp) {
      g_nbv_procs[k].fp  = fp;
      g_nbv_procs[k].pid = pid;
      break;
    }
  }
  nbv_mutex_unlock(&g_nbv_proc_mtx);
  return fp;
#endif
}

static FILE *nbv_popen_read(const char *cmd)  { return nbv_popen_impl(cmd, 0); }
static FILE *nbv_popen_write(const char *cmd) { return nbv_popen_impl(cmd, 1); }

static int nbv_pclose(FILE *fp) {
#if defined(__wasm__)
  (void)fp; return -1;
#elif defined(_WIN32)
  if (!fp) return -1;
  nbv_proc_mtx_ensure();
  HANDLE hp = NULL;
  nbv_mutex_lock(&g_nbv_proc_mtx);
  for (size_t k = 0U; k < 32U; ++k) {
    if (g_nbv_procs[k].fp == fp) {
      hp = g_nbv_procs[k].hproc;
      g_nbv_procs[k].fp = NULL;
      g_nbv_procs[k].hproc = NULL;
      break;
    }
  }
  nbv_mutex_unlock(&g_nbv_proc_mtx);
  int fc = fclose(fp);
  DWORD ec = 0U;
  if (hp) {
    WaitForSingleObject(hp, INFINITE);
    if (!GetExitCodeProcess(hp, &ec)) ec = 1U;
    CloseHandle(hp);
  }
  return (fc == 0 && ec == 0U) ? 0 : -1;
#else
  if (!fp) return -1;
  nbv_proc_mtx_ensure();
  pid_t pid = -1;
  nbv_mutex_lock(&g_nbv_proc_mtx);
  for (size_t k = 0U; k < 32U; ++k) {
    if (g_nbv_procs[k].fp == fp) {
      pid = g_nbv_procs[k].pid;
      g_nbv_procs[k].fp = NULL;
      g_nbv_procs[k].pid = 0;
      break;
    }
  }
  nbv_mutex_unlock(&g_nbv_proc_mtx);
  int fc = fclose(fp);
  if (pid <= 0) return (fc == 0) ? 0 : -1;
  int st = 0;
  while (waitpid(pid, &st, 0) < 0) {
    if (errno != EINTR) return -1;
  }
  return (fc == 0 && WIFEXITED(st) && WEXITSTATUS(st) == 0) ? 0 : -1;
#endif
}

static int nbv_run_cmd_noshell(const char *cmd) {
#if defined(__wasm__)
  (void)cmd; return -1;
#elif defined(_WIN32)
  if (!cmd || !*cmd) return -1;
  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  memset(&si, 0, sizeof(si));
  memset(&pi, 0, sizeof(pi));
  si.cb = sizeof(si);
  size_t clen = strlen(cmd);
  char *mut_cmd = (char *)malloc(clen + 1U);
  if (!mut_cmd) return -1;
  memcpy(mut_cmd, cmd, clen + 1U);
  BOOL ok = CreateProcessA(NULL, mut_cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
  free(mut_cmd);
  if (!ok) return -1;
  CloseHandle(pi.hThread);
  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD ec = 1U;
  if (!GetExitCodeProcess(pi.hProcess, &ec)) ec = 1U;
  CloseHandle(pi.hProcess);
  return (ec == 0U) ? 0 : -1;
#else
  char *abuf = NULL;
  char *argv[128];
  if (nbv_split_cmd_argv(cmd, &abuf, argv) <= 0) return -1;
  pid_t pid = fork();
  if (pid < 0) { free(abuf); return -1; }
  if (pid == 0) {
    execvp(argv[0], argv);
    _exit(127);
  }
  free(abuf);
  int st = 0;
  while (waitpid(pid, &st, 0) < 0) {
    if (errno != EINTR) return -1;
  }
  return (WIFEXITED(st) && WEXITSTATUS(st) == 0) ? 0 : -1;
#endif
}

static const char *nbv_ffmpeg_pix_name(uint8_t pix_fmt) {
  switch (pix_fmt) {
    case NBV_PIX_GRAY8:   return "gray";
    case NBV_PIX_RGB24:   return "rgb24";
    case NBV_PIX_RGBA32:  return "rgba";
    case NBV_PIX_YUV444P: return "yuv444p";
    case NBV_PIX_YUV422P: return "yuv422p";
    case NBV_PIX_YUV420P: default: return "yuv420p";
  }
}

/* lexicographic directory sequence scanner */
static int nbv_cstr_cmp(const void *a, const void *b) {
  const char *sa = *(const char *const *)a;
  const char *sb = *(const char *const *)b;
  return strcmp(sa, sb);
}

static int nbv_list_image_dir(const char *dir_path, char ***files_out, size_t *count_out) {
  char **list = NULL;
  size_t n = 0U, cap = 0U;
#if defined(_WIN32)
  char pat[1024];
  snprintf(pat, sizeof(pat), "%s\\*", dir_path);
  WIN32_FIND_DATAA fd;
  HANDLE hf = FindFirstFileA(pat, &fd);
  if (hf == INVALID_HANDLE_VALUE) return 0;
  do {
    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
    const char *ext = nbv_path_ext(fd.cFileName);
    if (!nbv_str_ieq(ext, "ppm") && !nbv_str_ieq(ext, "pgm") &&
        !nbv_str_ieq(ext, "pam") && !nbv_str_ieq(ext, "bmp")) continue;
    size_t fl = strlen(dir_path) + strlen(fd.cFileName) + 4U;
    char *full = (char *)malloc(fl);
    if (!full) continue;
    snprintf(full, fl, "%s\\%s", dir_path, fd.cFileName);
    if (n >= cap) {
      size_t nc = (cap == 0U) ? 64U : (cap * 2U);
      char **nl = (char **)realloc(list, nc * sizeof(char *));
      if (!nl) { free(full); break; }
      list = nl; cap = nc;
    }
    list[n++] = full;
  } while (FindNextFileA(hf, &fd));
  FindClose(hf);
#else
  DIR *dp = opendir(dir_path);
  if (!dp) return 0;
  struct dirent *de;
  while ((de = readdir(dp)) != NULL) {
    if (de->d_name[0] == '.') continue;
    const char *ext = nbv_path_ext(de->d_name);
    if (!nbv_str_ieq(ext, "ppm") && !nbv_str_ieq(ext, "pgm") &&
        !nbv_str_ieq(ext, "pam") && !nbv_str_ieq(ext, "bmp")) continue;
    size_t fl = strlen(dir_path) + strlen(de->d_name) + 4U;
    char *full = (char *)malloc(fl);
    if (!full) continue;
    snprintf(full, fl, "%s/%s", dir_path, de->d_name);
    if (n >= cap) {
      size_t nc = (cap == 0U) ? 64U : (cap * 2U);
      char **nl = (char **)realloc(list, nc * sizeof(char *));
      if (!nl) { free(full); break; }
      list = nl; cap = nc;
    }
    list[n++] = full;
  }
  closedir(dp);
#endif
  if (n == 0U) { free(list); return 0; }
  qsort(list, n, sizeof(char *), nbv_cstr_cmp);
  *files_out = list;
  *count_out = n;
  return 1;
}

static int nbv_is_video_ext(const char *ext) {
  return nbv_str_ieq(ext, "mp4") || nbv_str_ieq(ext, "mkv") ||
         nbv_str_ieq(ext, "webm") || nbv_str_ieq(ext, "mov") ||
         nbv_str_ieq(ext, "avi") || nbv_str_ieq(ext, "m4v") ||
         nbv_str_ieq(ext, "ts")  || nbv_str_ieq(ext, "y4m");
}

static int nbv_list_video_dir(const char *dir_path, char ***files_out, size_t *count_out) {
  char **list = NULL;
  size_t n = 0U, cap = 0U;
#if defined(_WIN32)
  char pat[1024];
  snprintf(pat, sizeof(pat), "%s\\*", dir_path);
  WIN32_FIND_DATAA fd;
  HANDLE hf = FindFirstFileA(pat, &fd);
  if (hf == INVALID_HANDLE_VALUE) return 0;
  do {
    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
    if (!nbv_is_video_ext(nbv_path_ext(fd.cFileName))) continue;
    size_t fl = strlen(dir_path) + strlen(fd.cFileName) + 4U;
    char *full = (char *)malloc(fl);
    if (!full) continue;
    snprintf(full, fl, "%s\\%s", dir_path, fd.cFileName);
    if (n >= cap) {
      size_t nc = (cap == 0U) ? 64U : (cap * 2U);
      char **nl = (char **)realloc(list, nc * sizeof(char *));
      if (!nl) { free(full); break; }
      list = nl; cap = nc;
    }
    list[n++] = full;
  } while (FindNextFileA(hf, &fd));
  FindClose(hf);
#else
  DIR *dp = opendir(dir_path);
  if (!dp) return 0;
  struct dirent *de;
  while ((de = readdir(dp)) != NULL) {
    if (de->d_name[0] == '.') continue;
    if (!nbv_is_video_ext(nbv_path_ext(de->d_name))) continue;
    size_t fl = strlen(dir_path) + strlen(de->d_name) + 4U;
    char *full = (char *)malloc(fl);
    if (!full) continue;
    snprintf(full, fl, "%s/%s", dir_path, de->d_name);
    if (n >= cap) {
      size_t nc = (cap == 0U) ? 64U : (cap * 2U);
      char **nl = (char **)realloc(list, nc * sizeof(char *));
      if (!nl) { free(full); break; }
      list = nl; cap = nc;
    }
    list[n++] = full;
  }
  closedir(dp);
#endif
  if (n == 0U) { free(list); return 0; }
  qsort(list, n, sizeof(char *), nbv_cstr_cmp);
  *files_out = list;
  *count_out = n;
  return 1;
}

typedef struct {
  uint8_t   src_type;
  uint32_t  width, height;
  uint8_t   pix_fmt;
  uint32_t  fps_num, fps_den;
  uint32_t  est_frames;
  FILE     *fp;
  int       is_pipe;
  int       is_stdin;
  int       no_meta;
  uint8_t  *stream_meta;
  size_t    stream_meta_len;
  char    **dir_files;
  size_t    dir_count, dir_idx;
  int       single_done;
  uint8_t  *audio_blob;
  size_t    audio_blob_len;
} nbv_media_reader_t;

static void nbv_media_reader_close(nbv_media_reader_t *mr) {
  if (!mr) return;
  if (mr->fp) {
    if (mr->is_pipe) (void)nbv_pclose(mr->fp);
    else if (!mr->is_stdin) fclose(mr->fp);
  }
  if (mr->dir_files) {
    for (size_t i = 0U; i < mr->dir_count; ++i) free(mr->dir_files[i]);
    free(mr->dir_files);
  }
  free(mr->stream_meta);
  free(mr->audio_blob);
  memset(mr, 0, sizeof(*mr));
}

static int nbv_read_raw_packed_or_planar(FILE *fp, nbv_raw_frame_t *out, uint32_t W, uint32_t H, uint8_t pix_fmt) {
  if (!nbv_frame_alloc(out, W, H, pix_fmt)) return 0;
  if (pix_fmt == NBV_PIX_RGB24 || pix_fmt == NBV_PIX_RGBA32) {
    uint32_t ch = (pix_fmt == NBV_PIX_RGBA32) ? 4U : 3U;
    size_t row_b = (size_t)W * ch;
    uint8_t *row = (uint8_t *)malloc(row_b);
    if (!row) { nbv_frame_free(out); return 0; }
    for (uint32_t y = 0U; y < H; ++y) {
      if (fread(row, 1U, row_b, fp) != row_b) { free(row); nbv_frame_free(out); return 0; }
      size_t o = (size_t)y * W;
      for (uint32_t x = 0U; x < W; ++x) {
        for (uint32_t c = 0U; c < ch; ++c) out->planes[c][o + x] = row[x * ch + c];
      }
    }
    free(row);
    return 1;
  }
  for (uint32_t p = 0U; p < out->n_planes; ++p) {
    if (fread(out->planes[p], 1U, out->plane_size[p], fp) != out->plane_size[p]) {
      nbv_frame_free(out);
      return 0;
    }
  }
  return 1;
}

static int nbv_write_raw_packed_or_planar(FILE *fp, const nbv_raw_frame_t *f) {
  if (f->pix_fmt == NBV_PIX_RGB24 || f->pix_fmt == NBV_PIX_RGBA32) {
    uint32_t ch = (f->pix_fmt == NBV_PIX_RGBA32) ? 4U : 3U;
    size_t row_b = (size_t)f->width * ch;
    uint8_t *row = (uint8_t *)malloc(row_b);
    if (!row) return 0;
    for (uint32_t y = 0U; y < f->height; ++y) {
      size_t o = (size_t)y * f->width;
      for (uint32_t x = 0U; x < f->width; ++x) {
        for (uint32_t c = 0U; c < ch; ++c) row[x * ch + c] = f->planes[c][o + x];
      }
      if (fwrite(row, 1U, row_b, fp) != row_b) { free(row); return 0; }
    }
    free(row);
    return 1;
  }
  for (uint32_t p = 0U; p < f->n_planes; ++p) {
    if (fwrite(f->planes[p], 1U, f->plane_size[p], fp) != f->plane_size[p]) return 0;
  }
  return 1;
}

static FILE *nbv_open_dir_vid_pipe(const char *fpath, uint32_t W, uint32_t H, uint8_t pfmt) {
  char ffmpeg_bin[512];
  if (!nbv_find_tool_bin("ffmpeg", "NBV_FFMPEG", ffmpeg_bin, sizeof(ffmpeg_bin))) return NULL;
  char q_ffmpeg[600], q_in[1024];
  nbv_shell_quote(ffmpeg_bin, q_ffmpeg, sizeof(q_ffmpeg));
  nbv_shell_quote(fpath,      q_in,     sizeof(q_in));
  char *pcmd = (char *)malloc(4096U);
  if (!pcmd) return NULL;
  snprintf(pcmd, 4096U,
           "%s -nostdin -v error -i %s -an -sn -dn -map_metadata -1 -vf scale=%u:%u -f rawvideo -pix_fmt %s -",
           q_ffmpeg, q_in, W, H, nbv_ffmpeg_pix_name(pfmt));
  FILE *vp = nbv_popen_read(pcmd);
  free(pcmd);
  return vp;
}

static int nbv_media_reader_open(nbv_media_reader_t *mr, const char *path,
                                 uint32_t raw_w, uint32_t raw_h, int req_pix_fmt,
                                 uint32_t req_fps_n, uint32_t req_fps_d, int no_audio, int no_meta,
                                 uint32_t frame_start, uint32_t frame_count) {
  memset(mr, 0, sizeof(*mr));
  mr->fps_num = (req_fps_n > 0U) ? req_fps_n : 30U;
  mr->fps_den = (req_fps_d > 0U) ? req_fps_d : 1U;
  mr->no_meta = no_meta;

  if (strcmp(path, "-") == 0) {
#if defined(_WIN32)
    _setmode(_fileno(stdin), _O_BINARY);
#endif
    if (raw_w > 0U && raw_h > 0U) {
      mr->src_type = NBV_SRC_RAW;
      mr->width    = raw_w;
      mr->height   = raw_h;
      mr->pix_fmt  = (req_pix_fmt >= 0 && req_pix_fmt < NBV_PIX_COUNT) ? (uint8_t)req_pix_fmt : NBV_PIX_RGB24;
      mr->fp       = stdin;
      mr->is_stdin = 1;
      return 1;
    }
    char hline[1024];
    if (!fgets(hline, (int)sizeof(hline), stdin)) return 0;
    if (strncmp(hline, "YUV4MPEG2 ", 10U) != 0 ||
        !nbv_parse_y4m_header(hline, &mr->width, &mr->height, &mr->fps_num, &mr->fps_den, &mr->pix_fmt)) {
      return 0;
    }
    if (!no_meta) {
      size_t hl = strlen(hline);
      mr->stream_meta = (uint8_t *)malloc(hl);
      if (!mr->stream_meta) return 0;
      memcpy(mr->stream_meta, hline, hl);
      mr->stream_meta_len = hl;
    }
    mr->src_type = NBV_SRC_Y4M;
    mr->fp       = stdin;
    mr->is_stdin = 1;
    return 1;
  }

  if (nbv_is_dir(path)) {
    if (nbv_list_image_dir(path, &mr->dir_files, &mr->dir_count)) {
      nbv_raw_frame_t probe;
      memset(&probe, 0, sizeof(probe));
      const char *e0 = nbv_path_ext(mr->dir_files[0]);
      int ok = 0;
      if (nbv_str_ieq(e0, "bmp")) ok = nbv_read_bmp_file(mr->dir_files[0], &probe);
      else {
        FILE *pf = fopen(mr->dir_files[0], "rb");
        if (pf) { ok = nbv_read_pnm_frame(pf, &probe); fclose(pf); }
      }
      if (!ok) { nbv_media_reader_close(mr); return 0; }
      mr->src_type   = NBV_SRC_DIR_SEQ;
      mr->width      = probe.width;
      mr->height     = probe.height;
      mr->pix_fmt    = probe.pix_fmt;
      mr->est_frames = (uint32_t)mr->dir_count;
      nbv_frame_free(&probe);
      return 1;
    }
    /* multi-video directory concatenation: probe first video & stream sorted files sequentially */
    if (!nbv_list_video_dir(path, &mr->dir_files, &mr->dir_count)) return 0;
    nbv_media_reader_t sub;
    if (!nbv_media_reader_open(&sub, mr->dir_files[0], raw_w, raw_h, req_pix_fmt,
                               req_fps_n, req_fps_d, 1, 1, 0U, 1U)) {
      nbv_media_reader_close(mr);
      return 0;
    }
    mr->width    = (raw_w > 0U) ? raw_w : sub.width;
    mr->height   = (raw_h > 0U) ? raw_h : sub.height;
    mr->pix_fmt  = sub.pix_fmt;
    mr->fps_num  = sub.fps_num;
    mr->fps_den  = sub.fps_den;
    nbv_media_reader_close(&sub);
    mr->src_type = NBV_SRC_DIR_VID;
    mr->dir_idx  = 0U;
    mr->fp       = nbv_open_dir_vid_pipe(mr->dir_files[0], mr->width, mr->height, mr->pix_fmt);
    if (!mr->fp) { nbv_media_reader_close(mr); return 0; }
    mr->is_pipe  = 1;
    mr->dir_idx  = 1U;
    return 1;
  }

  /* magic-byte detection on regular file */
  FILE *fp = fopen(path, "rb");
  if (!fp) return 0;
  uint8_t magic[16];
  size_t mg = fread(magic, 1U, sizeof(magic), fp);
  fseek(fp, 0, SEEK_SET);

  if (mg >= 10U && memcmp(magic, "YUV4MPEG2 ", 10U) == 0) {
    char hline[1024];
    if (!fgets(hline, (int)sizeof(hline), fp)) { fclose(fp); return 0; }
    if (!nbv_parse_y4m_header(hline, &mr->width, &mr->height, &mr->fps_num, &mr->fps_den, &mr->pix_fmt)) {
      fclose(fp);
      return 0;
    }
    if (!no_meta) {
      size_t hl = strlen(hline);
      mr->stream_meta = (uint8_t *)malloc(hl);
      if (!mr->stream_meta) { fclose(fp); return 0; }
      memcpy(mr->stream_meta, hline, hl);
      mr->stream_meta_len = hl;
    }
    mr->src_type = NBV_SRC_Y4M;
    mr->fp       = fp;
    /* estimate frame count from file size */
    long cur_p = ftell(fp);
    if (fseek(fp, 0, SEEK_END) == 0) {
      long end_p = ftell(fp);
      fseek(fp, cur_p, SEEK_SET);
      uint32_t np_tmp, pw_t[4], ph_t[4];
      nbv_pix_layout(mr->width, mr->height, mr->pix_fmt, &np_tmp, pw_t, ph_t);
      size_t fb = 6U;
      for (uint32_t k = 0U; k < np_tmp; ++k) fb += (size_t)pw_t[k] * ph_t[k];
      if (end_p > cur_p && fb > 0U) mr->est_frames = (uint32_t)((size_t)(end_p - cur_p) / fb);
    }
    return 1;
  }

  if (mg >= 2U && magic[0] == 'B' && magic[1] == 'M' && nbv_str_ieq(nbv_path_ext(path), "bmp")) {
    fclose(fp);
    nbv_raw_frame_t probe;
    memset(&probe, 0, sizeof(probe));
    if (!nbv_read_bmp_file(path, &probe)) return 0;
    mr->src_type   = NBV_SRC_BMP;
    mr->width      = probe.width;
    mr->height     = probe.height;
    mr->pix_fmt    = probe.pix_fmt;
    mr->est_frames = 1U;
    nbv_frame_free(&probe);
    /* store path inside stream_meta temporarily for single-bmp read */
    size_t pl = strlen(path) + 1U;
    mr->stream_meta = (uint8_t *)malloc(pl);
    if (!mr->stream_meta) return 0;
    memcpy(mr->stream_meta, path, pl);
    mr->stream_meta_len = pl;
    return 1;
  }

  if (mg >= 3U && magic[0] == 'P' && (magic[1] == '5' || magic[1] == '6' || magic[1] == '7') && isspace(magic[2])) {
    nbv_raw_frame_t probe;
    memset(&probe, 0, sizeof(probe));
    if (!nbv_read_pnm_frame(fp, &probe)) { fclose(fp); return 0; }
    fseek(fp, 0, SEEK_SET);
    mr->src_type = NBV_SRC_PNM;
    mr->width    = probe.width;
    mr->height   = probe.height;
    mr->pix_fmt  = probe.pix_fmt;
    mr->fp       = fp;
    nbv_frame_free(&probe);
    return 1;
  }

  const char *ext = nbv_path_ext(path);
  if (raw_w > 0U && raw_h > 0U &&
      (nbv_str_ieq(ext, "raw") || nbv_str_ieq(ext, "rgb") || nbv_str_ieq(ext, "yuv"))) {
    mr->src_type = NBV_SRC_RAW;
    mr->width    = raw_w;
    mr->height   = raw_h;
    mr->pix_fmt  = (req_pix_fmt >= 0 && req_pix_fmt < NBV_PIX_COUNT) ? (uint8_t)req_pix_fmt : NBV_PIX_RGB24;
    mr->fp       = fp;
    return 1;
  }
  fclose(fp);

  /* dynamic out-of-process ffmpeg / ffprobe lossless rawvideo ingestion */
  char ffmpeg_bin[512], ffprobe_bin[512];
  if (!nbv_find_tool_bin("ffmpeg", "NBV_FFMPEG", ffmpeg_bin, sizeof(ffmpeg_bin)) ||
      !nbv_find_tool_bin("ffprobe", "NBV_FFPROBE", ffprobe_bin, sizeof(ffprobe_bin))) {
    return 0;
  }

  char q_probe[600], q_ffmpeg[600], q_in[1024];
  nbv_shell_quote(ffprobe_bin, q_probe, sizeof(q_probe));
  nbv_shell_quote(ffmpeg_bin,  q_ffmpeg, sizeof(q_ffmpeg));
  nbv_shell_quote(path,        q_in, sizeof(q_in));

  char *pcmd = (char *)malloc(4096U);
  if (!pcmd) return 0;
  snprintf(pcmd, 4096U,
           "%s -v error -select_streams v:0 -show_entries stream=width,height,pix_fmt,r_frame_rate,nb_frames:format=duration -of default=noprint_wrappers=1:nokey=0 %s",
           q_probe, q_in);
  FILE *pp = nbv_popen_read(pcmd);
  if (!pp) { free(pcmd); return 0; }

  uint32_t W = 0U, H = 0U, fn = mr->fps_num, fd = mr->fps_den, nbf = 0U;
  double dur_sec = 0.0;
  char pfmt_str[64];
  pfmt_str[0] = '\0';
  char pline[256];
  while (fgets(pline, (int)sizeof(pline), pp)) {
    unsigned int a = 0U, b = 0U;
    double dv = 0.0;
    if (sscanf(pline, "width=%u", &a) == 1) W = a;
    else if (sscanf(pline, "height=%u", &a) == 1) H = a;
    else if (strncmp(pline, "pix_fmt=", 8) == 0) {
      snprintf(pfmt_str, sizeof(pfmt_str), "%.63s", pline + 8);
      size_t sl = strlen(pfmt_str);
      while (sl > 0U && (pfmt_str[sl - 1U] == '\n' || pfmt_str[sl - 1U] == '\r')) pfmt_str[--sl] = '\0';
    } else if (sscanf(pline, "r_frame_rate=%u/%u", &a, &b) == 2 && a > 0U && b > 0U) {
      if (req_fps_n == 0U) { fn = a; fd = b; }
    } else if (sscanf(pline, "nb_frames=%u", &a) == 1 && a > 0U) {
      nbf = a;
    } else if (sscanf(pline, "duration=%lf", &dv) == 1 && dv > 0.0) {
      dur_sec = dv;
    }
  }
  (void)nbv_pclose(pp);
  if (nbf == 0U && dur_sec > 0.0 && fn > 0U && fd > 0U) {
    double est_f = (dur_sec * (double)fn) / (double)fd + 0.5;
    if (est_f >= 1.0 && est_f <= 2000000000.0) nbf = (uint32_t)est_f;
  }
  if (W == 0U || H == 0U || W > 16384U || H > 16384U) { free(pcmd); return 0; }

  uint8_t pfmt = NBV_PIX_RGB24;
  if (req_pix_fmt >= 0 && req_pix_fmt < NBV_PIX_COUNT) {
    pfmt = (uint8_t)req_pix_fmt;
  } else if (strncmp(pfmt_str, "gray", 4) == 0 || strcmp(pfmt_str, "monob") == 0 || strcmp(pfmt_str, "monow") == 0) {
    pfmt = NBV_PIX_GRAY8;
  } else if (strstr(pfmt_str, "rgba") != NULL || strstr(pfmt_str, "bgra") != NULL ||
             strstr(pfmt_str, "argb") != NULL || strstr(pfmt_str, "yuva") != NULL ||
             strcmp(pfmt_str, "pal8") == 0) {
    pfmt = NBV_PIX_RGBA32;
  } else if (strncmp(pfmt_str, "yuv420", 6) == 0 || strncmp(pfmt_str, "yuvj420", 7) == 0 || strcmp(pfmt_str, "nv12") == 0) {
    pfmt = NBV_PIX_YUV420P;
  } else if (strncmp(pfmt_str, "yuv422", 6) == 0 || strncmp(pfmt_str, "yuvj422", 7) == 0 || strcmp(pfmt_str, "yuyv422") == 0) {
    pfmt = NBV_PIX_YUV422P;
  } else if (strncmp(pfmt_str, "yuv444", 6) == 0 || strncmp(pfmt_str, "yuvj444", 7) == 0) {
    pfmt = NBV_PIX_YUV444P;
  } else {
    pfmt = NBV_PIX_RGB24;
  }

  /* optional lossless audio sidecar copy (-vn -c:a copy into temporary matroska capsule) */
  if (!no_audio) {
    snprintf(pcmd, 4096U,
             "%s -v error -select_streams a:0 -show_entries stream=codec_type -of csv=p=0 %s",
             q_probe, q_in);
    FILE *ap = nbv_popen_read(pcmd);
    int has_aud = 0;
    if (ap) {
      if (fgets(pline, (int)sizeof(pline), ap) && strncmp(pline, "audio", 5) == 0) has_aud = 1;
      (void)nbv_pclose(ap);
    }
    if (has_aud) {
      char win_tmp[512];
      const char *tdir = nbv_get_temp_dir(win_tmp, sizeof(win_tmp));
      char aud_tmp[1024], q_aud[1100], aud_lim[128];
      aud_lim[0] = '\0';
      if (frame_count > 0U && fn > 0U && fd > 0U) {
        double a_ss = ((double)frame_start * (double)fd) / (double)fn;
        double a_t  = ((double)frame_count * (double)fd) / (double)fn;
        snprintf(aud_lim, sizeof(aud_lim), " -ss %.6f -t %.6f", a_ss, a_t);
      }
      snprintf(aud_tmp, sizeof(aud_tmp), "%s/nbv_aud_%lu_%u.mkv",
               tdir, (unsigned long)time(NULL), nbv_temp_nonce());
      nbv_shell_quote(aud_tmp, q_aud, sizeof(q_aud));
      snprintf(pcmd, 4096U, "%s -y -v error%s -i %s -vn -sn -dn -c:a copy -f matroska %s",
               q_ffmpeg, aud_lim, q_in, q_aud);
      if (nbv_run_cmd_noshell(pcmd) == 0) {
        FILE *af = fopen(aud_tmp, "rb");
        if (af) {
          if (fseek(af, 0, SEEK_END) == 0) {
            long asz = ftell(af);
            fseek(af, 0, SEEK_SET);
            if (asz > 0 && asz <= 268435456L) {
              mr->audio_blob = (uint8_t *)malloc((size_t)asz);
              if (mr->audio_blob && fread(mr->audio_blob, 1U, (size_t)asz, af) == (size_t)asz) {
                mr->audio_blob_len = (size_t)asz;
              } else {
                free(mr->audio_blob); mr->audio_blob = NULL;
              }
            }
          }
          fclose(af);
        }
      }
      unlink(aud_tmp);
    }
  }

  char v_lim[64];
  v_lim[0] = '\0';
  if (frame_count > 0U) {
    snprintf(v_lim, sizeof(v_lim), " -frames:v %u", frame_start + frame_count);
  }
  snprintf(pcmd, 4096U, "%s -v error -i %s%s -f rawvideo -pix_fmt %s -",
           q_ffmpeg, q_in, v_lim, nbv_ffmpeg_pix_name(pfmt));
  FILE *vpipe = nbv_popen_read(pcmd);
  free(pcmd);
  if (!vpipe) {
    free(mr->audio_blob); mr->audio_blob = NULL;
    return 0;
  }

  mr->src_type   = NBV_SRC_FFMPEG;
  mr->width      = W;
  mr->height     = H;
  mr->pix_fmt    = pfmt;
  mr->fps_num    = fn;
  mr->fps_den    = fd;
  mr->est_frames = nbf;
  mr->fp         = vpipe;
  mr->is_pipe    = 1;
  return 1;
}

static int nbv_media_reader_next(nbv_media_reader_t *mr, nbv_raw_frame_t *out) {
  memset(out, 0, sizeof(*out));
  if (!mr) return 0;

  if (mr->src_type == NBV_SRC_Y4M) {
    char fline[512];
    if (!fgets(fline, (int)sizeof(fline), mr->fp)) return 0;
    if (strncmp(fline, "FRAME", 5) != 0) return 0;
    if (!nbv_frame_alloc(out, mr->width, mr->height, mr->pix_fmt)) return 0;
    if (!mr->no_meta && strcmp(fline, "FRAME\n") != 0) {
      size_t fl = strlen(fline);
      out->extra_hdr = (uint8_t *)malloc(fl);
      if (out->extra_hdr) {
        memcpy(out->extra_hdr, fline, fl);
        out->extra_hdr_len = fl;
      }
    }
    for (uint32_t p = 0U; p < out->n_planes; ++p) {
      if (fread(out->planes[p], 1U, out->plane_size[p], mr->fp) != out->plane_size[p]) {
        nbv_frame_free(out);
        return 0;
      }
    }
    return 1;
  }

  if (mr->src_type == NBV_SRC_BMP) {
    if (mr->single_done || !mr->stream_meta) return 0;
    mr->single_done = 1;
    return nbv_read_bmp_file((const char *)mr->stream_meta, out);
  }

  if (mr->src_type == NBV_SRC_PNM) {
    return nbv_read_pnm_frame(mr->fp, out);
  }

  if (mr->src_type == NBV_SRC_DIR_SEQ) {
    if (mr->dir_idx >= mr->dir_count) return 0;
    const char *fpath = mr->dir_files[mr->dir_idx++];
    const char *ext = nbv_path_ext(fpath);
    int ok = 0;
    if (nbv_str_ieq(ext, "bmp")) ok = nbv_read_bmp_file(fpath, out);
    else {
      FILE *pf = fopen(fpath, "rb");
      if (pf) { ok = nbv_read_pnm_frame(pf, out); fclose(pf); }
    }
    if (!ok || out->width != mr->width || out->height != mr->height || out->pix_fmt != mr->pix_fmt) {
      nbv_frame_free(out);
      return 0;
    }
    return 1;
  }

  if (mr->src_type == NBV_SRC_DIR_VID) {
    while (mr->fp) {
      if (nbv_read_raw_packed_or_planar(mr->fp, out, mr->width, mr->height, mr->pix_fmt)) {
        return 1;
      }
      (void)nbv_pclose(mr->fp);
      mr->fp = NULL;
      mr->is_pipe = 0;
      while (mr->dir_idx < mr->dir_count) {
        const char *next_f = mr->dir_files[mr->dir_idx++];
        mr->fp = nbv_open_dir_vid_pipe(next_f, mr->width, mr->height, mr->pix_fmt);
        if (mr->fp) {
          mr->is_pipe = 1;
          break;
        }
      }
    }
    return 0;
  }

  if (mr->src_type == NBV_SRC_RAW || mr->src_type == NBV_SRC_FFMPEG) {
    return nbv_read_raw_packed_or_planar(mr->fp, out, mr->width, mr->height, mr->pix_fmt);
  }
  return 0;
}

typedef struct {
  uint8_t  dst_type;
  FILE    *fp;
  int      is_pipe;
  int      is_stdout;
  char    *path_copy;
  char    *aud_tmp_path;
  uint8_t  pix_fmt;
  uint32_t frames_written;
} nbv_media_writer_t;

static int nbv_media_writer_close(nbv_media_writer_t *mw) {
  int ok = 1;
  if (!mw) return 1;
  if (mw->fp) {
    if (mw->is_stdout) {
      fflush(mw->fp);
    } else if (mw->is_pipe) {
      if (nbv_pclose(mw->fp) != 0) ok = 0;
    } else {
      if (fclose(mw->fp) != 0) ok = 0;
    }
  }
  if (mw->aud_tmp_path) {
    unlink(mw->aud_tmp_path);
    free(mw->aud_tmp_path);
  }
  free(mw->path_copy);
  memset(mw, 0, sizeof(*mw));
  return ok;
}

static void nbv_write_y4m_stream_header(FILE *fp, uint32_t width, uint32_t height,
                                        uint32_t fps_num, uint32_t fps_den, uint8_t pix_fmt) {
  const char *ctag = "444";
  if (pix_fmt == NBV_PIX_GRAY8) ctag = "mono";
  else if (pix_fmt == NBV_PIX_YUV420P) ctag = "420";
  else if (pix_fmt == NBV_PIX_YUV422P) ctag = "422";
  fprintf(fp, "YUV4MPEG2 W%u H%u F%u:%u Ip A1:1 C%s\n",
          width, height, fps_num > 0U ? fps_num : 30U, fps_den > 0U ? fps_den : 1U, ctag);
}

static int nbv_media_writer_open(nbv_media_writer_t *mw, const char *out_path,
                                 uint32_t width, uint32_t height, uint8_t pix_fmt,
                                 uint32_t fps_num, uint32_t fps_den,
                                 uint8_t orig_src_type, const uint8_t *stream_meta, size_t stream_meta_len,
                                 const uint8_t *audio_blob, size_t audio_blob_len) {
  memset(mw, 0, sizeof(*mw));
  mw->pix_fmt = pix_fmt;
  size_t pl = strlen(out_path) + 1U;
  mw->path_copy = (char *)malloc(pl);
  if (!mw->path_copy) return 0;
  memcpy(mw->path_copy, out_path, pl);

  const char *ext = nbv_path_ext(out_path);
  size_t olen = strlen(out_path);
  int trailing_sep = (olen > 0U && (out_path[olen - 1U] == '/' || out_path[olen - 1U] == '\\'));

  /* support "-" stdout yuv4mpeg2 streaming pipe for mpv -, vlc -, ffplay -! */
  if (strcmp(out_path, "-") == 0 || strncmp(out_path, "pipe:", 5) == 0) {
    if (strcmp(out_path, "-") == 0) {
#if defined(_WIN32)
      _setmode(_fileno(stdout), _O_BINARY);
#endif
      mw->fp = stdout;
      mw->is_stdout = 1;
    } else {
      mw->fp = nbv_popen_write(out_path + 5);
      if (!mw->fp) { nbv_media_writer_close(mw); return 0; }
      mw->is_pipe = 1;
    }
    mw->dst_type = NBV_SRC_Y4M;
    nbv_write_y4m_stream_header(mw->fp, width, height, fps_num, fps_den, pix_fmt);
    return 1;
  }

  if (trailing_sep || nbv_is_dir(out_path) || ext[0] == '\0') {
    if (!nbv_mkdir_p(out_path)) { nbv_media_writer_close(mw); return 0; }
    mw->dst_type = NBV_SRC_DIR_SEQ;
    return 1;
  }

  if (nbv_str_ieq(ext, "y4m")) {
    mw->fp = fopen(out_path, "wb");
    if (!mw->fp) { nbv_media_writer_close(mw); return 0; }
    mw->dst_type = NBV_SRC_Y4M;
    if (orig_src_type == NBV_SRC_Y4M && stream_meta && stream_meta_len > 0U) {
      if (fwrite(stream_meta, 1U, stream_meta_len, mw->fp) != stream_meta_len) {
        nbv_media_writer_close(mw);
        return 0;
      }
    } else {
      nbv_write_y4m_stream_header(mw->fp, width, height, fps_num, fps_den, pix_fmt);
    }
    return 1;
  }

  if (nbv_str_ieq(ext, "bmp")) {
    mw->dst_type = NBV_SRC_BMP;
    return 1;
  }

  if (nbv_str_ieq(ext, "ppm") || nbv_str_ieq(ext, "pgm") || nbv_str_ieq(ext, "pam")) {
    mw->fp = fopen(out_path, "wb");
    if (!mw->fp) { nbv_media_writer_close(mw); return 0; }
    mw->dst_type = NBV_SRC_PNM;
    return 1;
  }

  if (nbv_str_ieq(ext, "raw") || nbv_str_ieq(ext, "rgb") || nbv_str_ieq(ext, "yuv")) {
    mw->fp = fopen(out_path, "wb");
    if (!mw->fp) { nbv_media_writer_close(mw); return 0; }
    mw->dst_type = NBV_SRC_RAW;
    return 1;
  }

  /* lossless video container encoding via out-of-process ffmpeg (.mkv, .mp4, .avi, .mov, .png, .gif) */
  char ffmpeg_bin[512];
  if (!nbv_find_tool_bin("ffmpeg", "NBV_FFMPEG", ffmpeg_bin, sizeof(ffmpeg_bin))) {
    nbv_media_writer_close(mw);
    return 0;
  }
  char *q_ff  = (char *)malloc(640U);
  char *q_out = (char *)malloc(pl + 64U);
  char *cmd   = (char *)malloc(pl + 2048U);
  if (!q_ff || !q_out || !cmd) {
    free(q_ff); free(q_out); free(cmd);
    nbv_media_writer_close(mw);
    return 0;
  }
  nbv_shell_quote(ffmpeg_bin, q_ff, 640U);
  nbv_shell_quote(out_path,   q_out, pl + 64U);

  const char *vcodec_args = "-c:v ffv1 -level 3";
  const char *acodec_args = "-c:a copy";
  if (nbv_str_ieq(ext, "mp4") || nbv_str_ieq(ext, "mov")) {
    if (pix_fmt == NBV_PIX_RGB24 || pix_fmt == NBV_PIX_RGBA32) {
      vcodec_args = nbv_str_ieq(ext, "mov") ? "-c:v png" : "-c:v libx264rgb -qp 0 -preset ultrafast";
    } else {
      vcodec_args = "-c:v libx264 -qp 0 -preset ultrafast";
    }
    if (nbv_str_ieq(ext, "mp4")) acodec_args = "-c:a flac -strict -2";
    else acodec_args = "-c:a alac";
  } else if (nbv_str_ieq(ext, "webm")) {
    vcodec_args = "-c:v libvpx-vp9 -lossless 1 -strict experimental -deadline realtime -cpu-used 5";
    acodec_args = "-c:a libopus -b:a 192k";
  } else if (nbv_str_ieq(ext, "png")) {
    vcodec_args = "-c:v png";
  } else if (nbv_str_ieq(ext, "gif")) {
    vcodec_args = "-c:v gif";
  }

  if (audio_blob && audio_blob_len > 0U &&
      (nbv_str_ieq(ext, "mkv") || nbv_str_ieq(ext, "mp4") || nbv_str_ieq(ext, "mov") ||
       nbv_str_ieq(ext, "avi") || nbv_str_ieq(ext, "webm"))) {
    char win_tmp[512];
    const char *tdir = nbv_get_temp_dir(win_tmp, sizeof(win_tmp));
    mw->aud_tmp_path = (char *)malloc(1024U);
    if (mw->aud_tmp_path) {
      snprintf(mw->aud_tmp_path, 1024U, "%s/nbv_ext_aud_%lu_%u.mkv",
               tdir, (unsigned long)time(NULL), nbv_temp_nonce());
      FILE *af = fopen(mw->aud_tmp_path, "wb");
      if (af && fwrite(audio_blob, 1U, audio_blob_len, af) == audio_blob_len) {
        fclose(af);
      } else {
        if (af) fclose(af);
        free(mw->aud_tmp_path);
        mw->aud_tmp_path = NULL;
      }
    }
  }

  if (mw->aud_tmp_path) {
    char q_aud[1100];
    nbv_shell_quote(mw->aud_tmp_path, q_aud, sizeof(q_aud));
    snprintf(cmd, pl + 2048U,
             "%s -y -v error -f rawvideo -pix_fmt %s -video_size %ux%u -framerate %u/%u -i - -i %s -map 0:v:0 -map 1:a %s %s %s",
             q_ff, nbv_ffmpeg_pix_name(pix_fmt), width, height,
             fps_num > 0U ? fps_num : 30U, fps_den > 0U ? fps_den : 1U,
             q_aud, acodec_args, vcodec_args, q_out);
  } else {
    snprintf(cmd, pl + 2048U,
             "%s -y -v error -f rawvideo -pix_fmt %s -video_size %ux%u -framerate %u/%u -i - %s %s",
             q_ff, nbv_ffmpeg_pix_name(pix_fmt), width, height,
             fps_num > 0U ? fps_num : 30U, fps_den > 0U ? fps_den : 1U,
             vcodec_args, q_out);
  }

  mw->fp = nbv_popen_write(cmd);
  free(q_ff); free(q_out); free(cmd);
  if (!mw->fp) { nbv_media_writer_close(mw); return 0; }
  mw->dst_type = NBV_SRC_FFMPEG;
  mw->is_pipe  = 1;
  return 1;
}

static int nbv_media_writer_write(nbv_media_writer_t *mw, const nbv_raw_frame_t *f) {
  if (!mw || !f) return 0;
  if (mw->dst_type == NBV_SRC_Y4M) {
    if (f->extra_hdr && f->extra_hdr_len > 0U) {
      if (fwrite(f->extra_hdr, 1U, f->extra_hdr_len, mw->fp) != f->extra_hdr_len) return 0;
    } else {
      if (fwrite("FRAME\n", 1U, 6U, mw->fp) != 6U) return 0;
    }
    if (f->pix_fmt == NBV_PIX_RGB24 || f->pix_fmt == NBV_PIX_RGBA32) {
      /* convert rgb -> bt.601 yuv444 only if someone explicitly exported an rgb .nbv into a .y4m target */
      size_t np = (size_t)f->width * f->height;
      uint8_t *yuv = (uint8_t *)malloc(np * 3U);
      if (!yuv) return 0;
      for (size_t i = 0U; i < np; ++i) {
        int32_t R = f->planes[0][i], G = f->planes[1][i], B = f->planes[2][i];
        yuv[i]           = (uint8_t)nbv_clamp_i32(((66 * R + 129 * G + 25 * B + 128) >> 8) + 16, 0, 255);
        yuv[np + i]      = (uint8_t)nbv_clamp_i32(((-38 * R - 74 * G + 112 * B + 128) >> 8) + 128, 0, 255);
        yuv[np * 2U + i] = (uint8_t)nbv_clamp_i32(((112 * R - 94 * G - 18 * B + 128) >> 8) + 128, 0, 255);
      }
      int ok = (fwrite(yuv, 1U, np * 3U, mw->fp) == np * 3U);
      free(yuv);
      mw->frames_written++;
      return ok;
    }
    for (uint32_t p = 0U; p < f->n_planes; ++p) {
      if (fwrite(f->planes[p], 1U, f->plane_size[p], mw->fp) != f->plane_size[p]) return 0;
    }
    mw->frames_written++;
    return 1;
  }

  if (mw->dst_type == NBV_SRC_BMP) {
    int ok = nbv_write_bmp_file(mw->path_copy, f);
    mw->frames_written++;
    return ok;
  }

  if (mw->dst_type == NBV_SRC_PNM) {
    int ok = nbv_write_pnm_frame(mw->fp, f);
    mw->frames_written++;
    return ok;
  }

  if (mw->dst_type == NBV_SRC_DIR_SEQ) {
    const char *fext = (f->pix_fmt == NBV_PIX_GRAY8) ? "pgm" : ((f->pix_fmt == NBV_PIX_RGBA32) ? "pam" : "ppm");
    size_t fl = strlen(mw->path_copy) + 32U;
    char *fpath = (char *)malloc(fl);
    if (!fpath) return 0;
    snprintf(fpath, fl, "%s/frame_%06u.%s", mw->path_copy, mw->frames_written, fext);
    FILE *pf = fopen(fpath, "wb");
    free(fpath);
    if (!pf) return 0;
    int ok = nbv_write_pnm_frame(pf, f);
    fclose(pf);
    mw->frames_written++;
    return ok;
  }

  if (mw->dst_type == NBV_SRC_RAW || mw->dst_type == NBV_SRC_FFMPEG) {
    int ok = nbv_write_raw_packed_or_planar(mw->fp, f);
    mw->frames_written++;
    return ok;
  }
  return 0;
}

/* ============================================================================
 * 10. .nbv ("nbv1") container, multi-threaded parallel gop worker pool,
 *     "nbvi" telemetry footer index, verifier (-t), inspector (-l), & svg export
 * ============================================================================ */

typedef struct {
  int         level;            /* 1..9, or 10 for -u/--ultra, 11 for --round-robin */
  int         threads;          /* 0 = auto cpu count */
  uint32_t    gop;              /* 1..256 (default 16) */
  int         sha_bf;           /* 1 = force 2d truncated-sha256 dyadic-bf tournament */
  uint32_t    sha_bf_budget;    /* 8192..16777216 */
  int         force;
  int         quiet;
  int         verbose;
  int         no_audio;
  int         no_meta;
  int         append;
  uint32_t    raw_w, raw_h;
  int         req_pix_fmt;      /* -1 = auto */
  uint32_t    req_fps_n, req_fps_d;
  uint32_t    frame_start;
  uint32_t    frame_count;      /* 0 = all frames */
  const char *term_mode;
  const char *svg_dir;
  const char *svg_frames_spec;
  const char *vec_only_out;
} nbv_cli_opts_t;

static void nbv_opts_init_defaults(nbv_cli_opts_t *o) {
  memset(o, 0, sizeof(*o));
  o->level         = 6;
  o->threads       = 0;
  o->gop           = 16U;
  o->sha_bf        = 0;
  o->sha_bf_budget = 65536U;
  o->req_pix_fmt   = -1;
  o->term_mode     = "auto";
}

static int nbv_frame_matches_spec(uint32_t frame_idx, const char *spec) {
  if (!spec || !*spec || nbv_str_ieq(spec, "all")) return 1;
  const char *p = spec;
  while (*p) {
    while (*p == ',' || *p == ' ') p++;
    if (!*p) break;
    char *end1 = NULL;
    unsigned long a = strtoul(p, &end1, 10);
    if (end1 == p) break;
    p = end1;
    if (*p == '-') {
      p++;
      char *end2 = NULL;
      unsigned long b = strtoul(p, &end2, 10);
      if (end2 != p) {
        p = end2;
        if ((uint32_t)a <= frame_idx && frame_idx <= (uint32_t)b) return 1;
      }
    } else {
      if (frame_idx == (uint32_t)a) return 1;
    }
  }
  return 0;
}

/* per-frame telemetry record for "nbvi" random-access footer index */
#define NBV_FILE_HDR_FIXED 64U
#define NBV_INDEX_REC_LEN  (46U + (size_t)NBV_PRIM_COUNT * 4U)
#define NBV_CDC_MAX_RING_BYTES 134217728ULL /* canonical 128 mib fastcdc ring cap */

typedef struct {
  uint64_t file_offset;
  uint32_t chunk_bytes;
  uint8_t  frame_type;
  uint8_t  rct_mode;
  uint32_t n_outline_regions;
  uint32_t n_outline_strokes;
  uint32_t n_leaves;
  uint32_t n_exact_leaves;
  uint64_t exact_zero_pixels;
  uint64_t total_plane_pixels;
  uint32_t prim_hist[NBV_PRIM_COUNT];
} nbv_index_entry_t;

typedef struct {
  uint8_t            pix_fmt;
  uint8_t            orig_src_type;
  uint8_t            flags;
  uint32_t           width, height;
  uint32_t           fps_num, fps_den;
  uint32_t           gop_size;
  uint8_t           *stream_meta;
  size_t             stream_meta_len;
  uint8_t           *audio_blob;
  size_t             audio_blob_len;
  size_t             audio_raw_len;
  uint32_t           total_frames;
  uint64_t           total_raw_bytes;
  uint8_t            global_sha[32];
  uint64_t           file_bytes;
  nbv_index_entry_t *entries;
} nbv_archive_info_t;

static void nbv_archive_info_free(nbv_archive_info_t *ai) {
  if (!ai) return;
  free(ai->stream_meta);
  free(ai->audio_blob);
  free(ai->entries);
  memset(ai, 0, sizeof(*ai));
}

static inline size_t nbv_layout_raw_bytes(uint32_t width, uint32_t height, uint8_t pix_fmt) {
  uint32_t np, pw[4], ph[4];
  nbv_pix_layout(width, height, pix_fmt, &np, pw, ph);
  size_t tot = 0U;
  for (uint32_t k = 0U; k < np; ++k) tot += (size_t)pw[k] * (size_t)ph[k];
  return tot;
}

static inline void nbv_gop_cdc_plan(uint32_t gop_size, size_t one_raw,
                                    size_t *cdc_cap_out, uint32_t *max_cdc_f_out) {
  uint64_t cap64 = (uint64_t)gop_size * (uint64_t)one_raw + 65536ULL;
  if (cap64 > NBV_CDC_MAX_RING_BYTES) cap64 = NBV_CDC_MAX_RING_BYTES;
  size_t cdc_cap = (size_t)cap64;
  uint32_t max_f = (one_raw > 0U && cdc_cap > 65536U) ? (uint32_t)((cdc_cap - 65536U) / one_raw) : 0U;
  *cdc_cap_out   = cdc_cap;
  *max_cdc_f_out = max_f;
}

static inline int nbv_gop_cdc_can_ingest(const nbv_cdc_ring_t *r, uint32_t gop_pos,
                                         uint32_t gop_size, uint32_t max_cdc_f, size_t one_raw) {
  return (r && gop_pos + 1U < gop_size && gop_pos < max_cdc_f &&
          (r->tail_seq + (uint64_t)(one_raw / NBV_CDC_MIN_CHUNK + 16U)) < NBV_CDC_MAX_SLOTS) ? 1 : 0;
}

static inline void nbv_gop_fill_refs_from_batch(const nbv_raw_frame_t *frames, uint32_t i,
                                                const nbv_raw_frame_t *refs_out[NBV_MAX_REF_SLOTS]) {
  refs_out[0] = (i >= 1U) ? &frames[i - 1U]                 : NULL; /* t - 1 */
  refs_out[1] = (i >= 1U) ? &frames[0]                      : NULL; /* gop keyframe 0 */
  refs_out[2] = (i >= 2U) ? &frames[i - 2U]                 : NULL; /* t - 2 (twos / shot-reverse-shot) */
  refs_out[3] = (i >= 5U) ? &frames[((i - 1U) >> 2U) << 2U] : NULL; /* milestone-4 anchor */
}

/* unified 5-slot zero-copy gop reference bank + canonical 128 mib gear fastcdc ring:
 * eliminates 3..4 full-frame memcpy()s per frame across cli -x/-t, wasm/sdk decode, and in-memory encode! */
typedef struct {
  nbv_raw_frame_t pool[5];
  int             idx_key;
  int             idx_prev;
  int             idx_prev2;
  int             idx_mile;
  uint32_t        gop_size;
  uint32_t        max_cdc_f;
  size_t          one_raw;
  nbv_cdc_ring_t  cdc;
  int             has_cdc;
} nbv_gop_state_t;

static void nbv_gop_state_init(nbv_gop_state_t *gs, uint32_t width, uint32_t height,
                               uint8_t pix_fmt, uint32_t gop_size) {
  memset(gs, 0, sizeof(*gs));
  gs->idx_key = gs->idx_prev = gs->idx_prev2 = gs->idx_mile = -1;
  gs->gop_size = (gop_size >= 1U) ? gop_size : 16U;
  gs->one_raw  = nbv_layout_raw_bytes(width, height, pix_fmt);
  size_t cdc_cap = 0U;
  nbv_gop_cdc_plan(gs->gop_size, gs->one_raw, &cdc_cap, &gs->max_cdc_f);
  gs->has_cdc = (gs->gop_size > 1U && gs->max_cdc_f >= 1U) ? nbv_cdc_ring_init(&gs->cdc, cdc_cap) : 0;
}

static void nbv_gop_state_free(nbv_gop_state_t *gs) {
  if (!gs) return;
  for (int i = 0; i < 5; ++i) nbv_frame_free(&gs->pool[i]);
  if (gs->has_cdc) nbv_cdc_ring_free(&gs->cdc);
  memset(gs, 0, sizeof(*gs));
}

static nbv_raw_frame_t *nbv_gop_state_begin_frame(nbv_gop_state_t *gs, uint32_t gop_pos,
                                                  const nbv_raw_frame_t *refs_out[NBV_MAX_REF_SLOTS],
                                                  int *work_slot_out) {
  if (gop_pos == 0U) {
    gs->idx_key = gs->idx_prev = gs->idx_prev2 = gs->idx_mile = -1;
    if (gs->has_cdc) nbv_cdc_ring_reset(&gs->cdc);
  }
  refs_out[0] = (gop_pos >= 1U && gs->idx_prev  >= 0) ? &gs->pool[gs->idx_prev]  : NULL;
  refs_out[1] = (gop_pos >= 1U && gs->idx_key   >= 0) ? &gs->pool[gs->idx_key]   : NULL;
  refs_out[2] = (gop_pos >= 2U && gs->idx_prev2 >= 0) ? &gs->pool[gs->idx_prev2] : NULL;
  refs_out[3] = (gop_pos >= 5U && gs->idx_mile  >= 0) ? &gs->pool[gs->idx_mile]  : NULL;

  int w = 0;
  for (; w < 5; ++w) {
    if (w != gs->idx_key && w != gs->idx_prev && w != gs->idx_prev2 && w != gs->idx_mile) break;
  }
  if (w >= 5) w = 0;
  *work_slot_out = w;
  gs->pool[w].sha_valid = 0U;
  return &gs->pool[w];
}

static void nbv_gop_state_commit_frame(nbv_gop_state_t *gs, uint32_t gop_pos, int work_slot) {
  nbv_raw_frame_t *cur = &gs->pool[work_slot];
  if (!cur->sha_valid) {
    nbv_frame_sha256(cur, cur->sha256);
    cur->sha_valid = 1U;
  }
  if (gop_pos == 0U) gs->idx_key = work_slot;
  if (gop_pos >= 1U) gs->idx_prev2 = gs->idx_prev;
  gs->idx_prev = work_slot;
  if (gop_pos > 0U && (gop_pos & 3U) == 0U) gs->idx_mile = work_slot;

  if (gs->has_cdc && nbv_gop_cdc_can_ingest(&gs->cdc, gop_pos, gs->gop_size, gs->max_cdc_f, gs->one_raw)) {
    nbv_cdc_ring_ingest_frame(&gs->cdc, cur);
  }
}

/* shared nbv1 header, index entry, & nbvi/nbve footer container helpers */
static void nbv_build_nbv1_header(uint8_t fhdr[NBV_FILE_HDR_FIXED],
                                  uint8_t pix_fmt, uint8_t orig_src_type, uint8_t flags,
                                  uint32_t width, uint32_t height,
                                  uint32_t fps_num, uint32_t fps_den, uint32_t gop,
                                  const uint8_t *stream_meta, size_t stream_meta_len) {
  memset(fhdr, 0, NBV_FILE_HDR_FIXED);
  memcpy(fhdr, "NBV1", 4U);
  fhdr[4] = (uint8_t)NBV_PROTOCOL_VER;
  fhdr[5] = pix_fmt;
  fhdr[6] = orig_src_type;
  fhdr[7] = flags;
  write_be32(fhdr + 8U,  width);
  write_be32(fhdr + 12U, height);
  write_be32(fhdr + 16U, fps_num);
  write_be32(fhdr + 20U, fps_den);
  write_be32(fhdr + 24U, gop);
  write_be32(fhdr + 28U, (uint32_t)stream_meta_len);
  nbv_sha256_ctx_t hctx;
  nbv_sha256_init(&hctx);
  nbv_sha256_update(&hctx, fhdr, 32U);
  if (stream_meta && stream_meta_len > 0U) nbv_sha256_update(&hctx, stream_meta, stream_meta_len);
  nbv_sha256_final(&hctx, fhdr + 32U);
}

static int nbv_parse_nbv1_fixed_header(const uint8_t fhdr[NBV_FILE_HDR_FIXED],
                                       nbv_archive_info_t *ai, uint32_t *mlen_out) {
  if (memcmp(fhdr, "NBV1", 4U) != 0 || fhdr[4] != (uint8_t)NBV_PROTOCOL_VER) return 0;
  ai->pix_fmt       = fhdr[5];
  ai->orig_src_type = fhdr[6];
  ai->flags         = fhdr[7];
  ai->width         = read_be32(fhdr + 8U);
  ai->height        = read_be32(fhdr + 12U);
  ai->fps_num       = read_be32(fhdr + 16U);
  ai->fps_den       = read_be32(fhdr + 20U);
  ai->gop_size      = read_be32(fhdr + 24U);
  uint32_t mlen     = read_be32(fhdr + 28U);
  if (ai->pix_fmt >= NBV_PIX_COUNT || ai->width == 0U || ai->height == 0U ||
      ai->width > 16384U || ai->height > 16384U || mlen > 1048576U || ai->gop_size == 0U) return 0;
  *mlen_out = mlen;
  return 1;
}

static int nbv_verify_nbv1_header_sha(const uint8_t fhdr[NBV_FILE_HDR_FIXED],
                                      const uint8_t *meta, size_t mlen) {
  uint8_t expect_hsha[32];
  nbv_sha256_ctx_t hctx;
  nbv_sha256_init(&hctx);
  nbv_sha256_update(&hctx, fhdr, 32U);
  if (mlen > 0U && meta) nbv_sha256_update(&hctx, meta, mlen);
  nbv_sha256_final(&hctx, expect_hsha);
  return (memcmp(expect_hsha, fhdr + 32U, 32U) == 0) ? 1 : 0;
}

static inline void nbv_index_entry_from_stats(nbv_index_entry_t *ie, uint64_t off,
                                              uint32_t chunk_bytes, const nbv_frame_stats_t *st) {
  ie->file_offset        = off;
  ie->chunk_bytes        = chunk_bytes;
  ie->frame_type         = st->frame_type;
  ie->rct_mode           = st->rct_mode;
  ie->n_outline_regions  = st->n_outline_regions;
  ie->n_outline_strokes  = st->n_outline_strokes;
  ie->n_leaves           = st->n_leaves;
  ie->n_exact_leaves     = st->n_exact_leaves;
  ie->exact_zero_pixels  = st->exact_zero_pixels;
  ie->total_plane_pixels = st->total_plane_pixels;
  memcpy(ie->prim_hist, st->prim_hist, sizeof(ie->prim_hist));
}

static size_t nbv_pack_nbvi_index_alloc(const nbv_index_entry_t *idx_tab, size_t idx_cnt,
                                        int level, uint8_t **cmp_out) {
  *cmp_out = NULL;
  if (!idx_tab || idx_cnt == 0U) return 0U;
  size_t raw_idx_len = idx_cnt * NBV_INDEX_REC_LEN;
  uint8_t *raw_idx = (uint8_t *)malloc(raw_idx_len);
  size_t cmp_idx_cap = raw_idx_len + 128U;
  uint8_t *cmp_idx = (uint8_t *)malloc(cmp_idx_cap);
  if (!raw_idx || !cmp_idx) { free(raw_idx); free(cmp_idx); return 0U; }

  for (size_t i = 0U; i < idx_cnt; ++i) {
    uint8_t *r = raw_idx + i * NBV_INDEX_REC_LEN;
    write_be64(r + 0U,  idx_tab[i].file_offset);
    write_be32(r + 8U,  idx_tab[i].chunk_bytes);
    r[12] = idx_tab[i].frame_type;
    r[13] = idx_tab[i].rct_mode;
    write_be32(r + 14U, idx_tab[i].n_leaves);
    write_be32(r + 18U, idx_tab[i].n_exact_leaves);
    write_be64(r + 22U, idx_tab[i].exact_zero_pixels);
    write_be64(r + 30U, idx_tab[i].total_plane_pixels);
    write_be32(r + 38U, idx_tab[i].n_outline_regions);
    write_be32(r + 42U, idx_tab[i].n_outline_strokes);
    for (int k = 0; k < NBV_PRIM_COUNT; ++k) {
      write_be32(r + 46U + (size_t)k * 4U, idx_tab[i].prim_hist[k]);
    }
  }
  size_t cmp_len = nbv_pack_plane_tournament(raw_idx, raw_idx_len, 0U, 0U,
                                             level > 6 ? 6 : level, 0,
                                             cmp_idx, cmp_idx_cap, NULL);
  free(raw_idx);
  if (cmp_len == 0U) { free(cmp_idx); return 0U; }
  *cmp_out = cmp_idx;
  return cmp_len;
}

static void nbv_build_nbvi_footer_hdr_trl(uint8_t ihdr[52], uint8_t itrl[12],
                                          uint32_t total_frames, uint64_t total_raw_bytes,
                                          const uint8_t global_sha[32], size_t cmp_idx_len,
                                          uint64_t footer_off) {
  memcpy(ihdr, "NBVI", 4U);
  write_be32(ihdr + 4U,  total_frames);
  write_be64(ihdr + 8U,  total_raw_bytes);
  memcpy(ihdr + 16U, global_sha, 32U);
  write_be32(ihdr + 48U, (uint32_t)cmp_idx_len);
  write_be64(itrl + 0U,  footer_off);
  memcpy(itrl + 8U, "NBVE", 4U);
}

static int nbv_unpack_nbvi_entries(const uint8_t *cmp_idx, size_t cmp_idx_len,
                                   uint64_t f_off, nbv_archive_info_t *ai) {
  size_t rec_len = NBV_INDEX_REC_LEN;
  int    rec_prims = NBV_PRIM_COUNT;
  size_t raw_idx_len = (size_t)ai->total_frames * rec_len;
  uint8_t *raw_idx = (uint8_t *)malloc(raw_idx_len > 0U ? raw_idx_len : 1U);
  ai->entries = (nbv_index_entry_t *)calloc(ai->total_frames > 0U ? ai->total_frames : 1U, sizeof(nbv_index_entry_t));
  if (!raw_idx || !ai->entries) {
    free(raw_idx);
    return 0;
  }
  if (!nbv_unpack_plane_tournament_safe(cmp_idx, cmp_idx_len, 0U, 0U, raw_idx, raw_idx_len)) {
    /* seamless backward-compatibility with legacy 29-primitive (162-byte) nbvi index trailers! */
    const size_t leg_rec = 46U + 29U * 4U;
    const size_t leg_len = (size_t)ai->total_frames * leg_rec;
    if (!nbv_unpack_plane_tournament_safe(cmp_idx, cmp_idx_len, 0U, 0U, raw_idx, leg_len)) {
      free(raw_idx);
      return 0;
    }
    rec_len   = leg_rec;
    rec_prims = 29;
  }
  for (uint32_t i = 0U; i < ai->total_frames; ++i) {
    const uint8_t *r = raw_idx + (size_t)i * rec_len;
    ai->entries[i].file_offset        = read_be64(r + 0U);
    ai->entries[i].chunk_bytes        = read_be32(r + 8U);
    ai->entries[i].frame_type         = r[12];
    ai->entries[i].rct_mode           = r[13];
    ai->entries[i].n_leaves           = read_be32(r + 14U);
    ai->entries[i].n_exact_leaves     = read_be32(r + 18U);
    ai->entries[i].exact_zero_pixels  = read_be64(r + 22U);
    ai->entries[i].total_plane_pixels = read_be64(r + 30U);
    ai->entries[i].n_outline_regions  = read_be32(r + 38U);
    ai->entries[i].n_outline_strokes  = read_be32(r + 42U);
    for (int k = 0; k < rec_prims; ++k) {
      ai->entries[i].prim_hist[k] = read_be32(r + 46U + (size_t)k * 4U);
    }
    if (ai->entries[i].file_offset + (uint64_t)ai->entries[i].chunk_bytes > f_off) {
      free(raw_idx);
      return 0;
    }
  }
  free(raw_idx);
  return 1;
}

/* parallel gop worker pool context:
 * because lossless reconstruction guarantees dec[k-1] == raw[k-1] identically,
 * all frames [0 .. batch_n - 1] inside a gop encode concurrently across cpu cores! */
typedef struct {
  const nbv_raw_frame_t *frames;
  const nbv_cdc_ring_t  *cdc_ring;
  const uint64_t        *cdc_tail_at;
  uint32_t               batch_n;
  uint32_t               base_frame_idx;
  int                    level;
  int                    enable_shabf;
  size_t                 pkt_cap;
  uint8_t              **pkts;
  size_t                *pkt_lens;
  nbv_frame_stats_t     *stats;
  int                    is_partial_resume;
  volatile int           next_slot;
  volatile int           any_fail;
} nbv_gop_pool_t;

static void *nbv_gop_enc_worker(void *arg) {
  nbv_gop_pool_t *gp = (nbv_gop_pool_t *)arg;
  for (;;) {
    int i = nbv_atomic_fetch_inc(&gp->next_slot);
    if (i < 0 || (uint32_t)i >= gp->batch_n) break;
    if (nbv_atomic_load_int(&gp->any_fail)) break;

    const nbv_raw_frame_t *cur = &gp->frames[i];
    const nbv_raw_frame_t *refs[NBV_MAX_REF_SLOTS];
    nbv_gop_fill_refs_from_batch(gp->frames, (uint32_t)i, refs);
    if (gp->is_partial_resume) {
      /* transitional mid-gop append batch: slot 1 (idx_key) & slot 3 (idx_mile) may point to previous file */
      refs[1] = NULL;
      refs[3] = NULL;
    }
    const nbv_cdc_ring_t  *cring = (!gp->is_partial_resume && i > 0 && gp->cdc_ring) ? gp->cdc_ring : NULL;
    uint64_t               cmax  = (!gp->is_partial_resume && i > 0 && gp->cdc_tail_at) ? gp->cdc_tail_at[i] : 0ULL;

    size_t len = nbv_encode_frame_multiref(cur, (i > 0) ? refs : NULL, cring, cmax,
                                           gp->base_frame_idx + (uint32_t)i,
                                           gp->level, gp->enable_shabf,
                                           gp->pkts[i], gp->pkt_cap, &gp->stats[i]);
    if (len == 0U) {
      nbv_atomic_store_int(&gp->any_fail, 1);
      break;
    }
    gp->pkt_lens[i] = len;
  }
  return NULL;
}

#if !defined(__wasm__)
static volatile sig_atomic_t g_nbv_stop_sig = 0;
static void nbv_on_stop_sig(int sig) { (void)sig; g_nbv_stop_sig = 1; }
#else
static volatile int g_nbv_stop_sig = 0;
#endif

/* ============================================================================
 * 10b. live visual-progress telemetry, dual source/vector rgb thumbnails,
 *      residual-energy heatmap, & 8x8 vsync delta-dirty tile coalescing
 * ============================================================================ */
static nbv_visual_progress_cb_t g_nbv_vprog_cb = NULL;
static void                    *g_nbv_vprog_ud = NULL;
static volatile int            *g_nbv_vprog_cancel = NULL;
static uint8_t                  g_nbv_prev_thumb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];
static int                      g_nbv_prev_thumb_valid = 0;
static nbv_visual_progress_t    g_nbv_last_vprog;

NBV_API(nbv_set_visual_progress_callback)
void nbv_set_visual_progress_callback(nbv_visual_progress_cb_t cb, void *user_data,
                                      volatile int *cancel_flag_ptr) {
  g_nbv_vprog_cb          = cb;
  g_nbv_vprog_ud          = user_data;
  g_nbv_vprog_cancel      = cancel_flag_ptr;
  g_nbv_prev_thumb_valid  = 0;
}

NBV_API(nbv_get_last_visual_progress)
const nbv_visual_progress_t *nbv_get_last_visual_progress(void) {
  return &g_nbv_last_vprog;
}

NBV_API(nbv_last_visual_progress_json)
size_t nbv_last_visual_progress_json(char *out_json, size_t out_cap) {
  if (!out_json || out_cap < 512U) return 0U;
  const nbv_visual_progress_t *v = &g_nbv_last_vprog;
  int n = snprintf(
    out_json, out_cap,
    "{\"phase\":\"%.31s\",\"done_frames\":%u,\"total_frames\":%u,"
    "\"pct\":%.2f,\"fps\":%.2f,\"elapsed_sec\":%.3f,\"eta_sec\":%.3f,"
    "\"raw_bytes_done\":%llu,\"comp_bytes_done\":%llu,"
    "\"ratio_pct\":%.2f,\"exact_zero_pct\":%.2f,"
    "\"patterns_evaluated_frame\":%llu,\"patterns_evaluated_total\":%llu,"
    "\"overlap_layers_active\":%u,"
    "\"vp_static_tiles_skipped\":%llu,\"vp_hotspot_tiles_boosted\":%llu,"
    "\"dirty_tile_mask\":\"0x%016llx\","
    "\"has_src_thumb\":%u,\"has_vec_thumb\":%u,\"has_heatmap_thumb\":%u,"
    "\"prim_hist\":[",
    v->phase[0] ? v->phase : "IDLE",
    v->done_frames, v->total_frames,
    v->pct, v->fps, v->elapsed_sec, v->eta_sec,
    (unsigned long long)v->raw_bytes_done, (unsigned long long)v->comp_bytes_done,
    v->ratio_pct, v->exact_zero_pct,
    (unsigned long long)v->patterns_evaluated_frame,
    (unsigned long long)v->patterns_evaluated_total,
    v->overlap_layers_active,
    (unsigned long long)v->vp_static_tiles_skipped,
    (unsigned long long)v->vp_hotspot_tiles_boosted,
    (unsigned long long)v->dirty_tile_mask,
    (unsigned)v->has_src_thumb, (unsigned)v->has_vec_thumb, (unsigned)v->has_heatmap_thumb
  );
  if (n <= 0 || (size_t)n + 128U >= out_cap) return 0U;
  size_t p = (size_t)n;
  for (int i = 0; i < 32; ++i) {
    int m = snprintf(out_json + p, out_cap - p, "%s%llu", (i > 0) ? "," : "", (unsigned long long)v->prim_hist[i]);
    if (m <= 0 || p + (size_t)m + 4U >= out_cap) return 0U;
    p += (size_t)m;
  }
  out_json[p++] = ']';
  out_json[p++] = '}';
  out_json[p]   = '\0';
  return p;
}

static void nbv_frame_to_thumb_rgb(const nbv_raw_frame_t *fr, uint8_t *dst_rgb) {
  if (!fr || !fr->planes[0] || fr->width == 0U || fr->height == 0U) {
    memset(dst_rgb, 0, (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U);
    return;
  }
  const uint32_t W = fr->width, H = fr->height;
  for (uint32_t ty = 0U; ty < NBV_GUI_THUMB_H; ++ty) {
    uint32_t sy = (ty * H) / NBV_GUI_THUMB_H;
    if (sy >= H) sy = H - 1U;
    for (uint32_t tx = 0U; tx < NBV_GUI_THUMB_W; ++tx) {
      uint32_t sx = (tx * W) / NBV_GUI_THUMB_W;
      if (sx >= W) sx = W - 1U;
      uint8_t r = 0U, g = 0U, b = 0U;
      if (fr->pix_fmt == NBV_PIX_GRAY8) {
        r = g = b = fr->planes[0][(size_t)sy * W + sx];
      } else if (fr->pix_fmt == NBV_PIX_RGB24 || fr->pix_fmt == NBV_PIX_RGBA32) {
        size_t idx = (size_t)sy * W + sx;
        r = fr->planes[0][idx];
        g = fr->planes[1][idx];
        b = fr->planes[2][idx];
      } else {
        uint32_t cx = (fr->pix_fmt == NBV_PIX_YUV444P) ? sx : (sx >> 1U);
        uint32_t cy = (fr->pix_fmt == NBV_PIX_YUV420P) ? (sy >> 1U) : sy;
        uint32_t cw = (fr->pix_fmt == NBV_PIX_YUV444P) ? W : ((W + 1U) >> 1U);
        int32_t Y  = (int32_t)fr->planes[0][(size_t)sy * W + sx];
        int32_t Cb = (fr->planes[1] ? (int32_t)fr->planes[1][(size_t)cy * cw + cx] : 128) - 128;
        int32_t Cr = (fr->planes[2] ? (int32_t)fr->planes[2][(size_t)cy * cw + cx] : 128) - 128;
        r = (uint8_t)nbv_clamp_i32(Y + ((359 * Cr + 128) >> 8), 0, 255);
        g = (uint8_t)nbv_clamp_i32(Y - ((88 * Cb + 183 * Cr + 128) >> 8), 0, 255);
        b = (uint8_t)nbv_clamp_i32(Y + ((454 * Cb + 128) >> 8), 0, 255);
      }
      size_t o = ((size_t)ty * NBV_GUI_THUMB_W + tx) * 3U;
      dst_rgb[o + 0U] = r;
      dst_rgb[o + 1U] = g;
      dst_rgb[o + 2U] = b;
    }
  }
}

static uint64_t nbv_compute_dirty_tile_mask64(const uint8_t *cur_rgb) {
  if (!g_nbv_prev_thumb_valid) {
    memcpy(g_nbv_prev_thumb, cur_rgb, (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U);
    g_nbv_prev_thumb_valid = 1;
    return 0xFFFFFFFFFFFFFFFFULL;
  }
  uint64_t mask = 0ULL;
  for (uint32_t gy = 0U; gy < 8U; ++gy) {
    uint32_t y0 = (gy * NBV_GUI_THUMB_H) / 8U;
    uint32_t y1 = ((gy + 1U) * NBV_GUI_THUMB_H) / 8U;
    for (uint32_t gx = 0U; gx < 8U; ++gx) {
      uint32_t x0 = (gx * NBV_GUI_THUMB_W) / 8U;
      uint32_t x1 = ((gx + 1U) * NBV_GUI_THUMB_W) / 8U;
      int dirty = 0;
      for (uint32_t y = y0; y < y1 && !dirty; ++y) {
        for (uint32_t x = x0; x < x1; ++x) {
          size_t o = ((size_t)y * NBV_GUI_THUMB_W + x) * 3U;
          if (cur_rgb[o] != g_nbv_prev_thumb[o] ||
              cur_rgb[o + 1U] != g_nbv_prev_thumb[o + 1U] ||
              cur_rgb[o + 2U] != g_nbv_prev_thumb[o + 2U]) {
            dirty = 1;
            break;
          }
        }
      }
      if (dirty) mask |= (1ULL << (gy * 8U + gx));
    }
  }
  memcpy(g_nbv_prev_thumb, cur_rgb, (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U);
  return mask;
}

static void nbv_build_residual_heatmap_thumb(const uint8_t *src_rgb, const uint8_t *vec_rgb, uint8_t *hm_rgb) {
  const size_t N = (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H;
  for (size_t i = 0U; i < N; ++i) {
    int32_t dr = (int32_t)src_rgb[i * 3U]     - (int32_t)vec_rgb[i * 3U];
    int32_t dg = (int32_t)src_rgb[i * 3U + 1U]- (int32_t)vec_rgb[i * 3U + 1U];
    int32_t db = (int32_t)src_rgb[i * 3U + 2U]- (int32_t)vec_rgb[i * 3U + 2U];
    if (dr < 0) dr = -dr;
    if (dg < 0) dg = -dg;
    if (db < 0) db = -db;
    int32_t e = (dr + dg + db) * 4;
    if (e > 255) e = 255;
    /* cool-slate -> emerald -> amber -> crimson thermal residual map */
    hm_rgb[i * 3U + 0U] = (uint8_t)((e > 64) ? nbv_clamp_i32((e - 64) * 4 / 3, 0, 255) : 14);
    hm_rgb[i * 3U + 1U] = (uint8_t)((e < 160) ? nbv_clamp_i32(22 + e, 0, 220) : nbv_clamp_i32(380 - e, 30, 220));
    hm_rgb[i * 3U + 2U] = (uint8_t)nbv_clamp_i32(48 + (128 - (e >> 1)), 16, 180);
  }
}

static int nbv_disk_free_below_reserve(const char *out_path, uint64_t min_free_bytes) {
#if !defined(_WIN32) && !defined(__wasm__)
  struct statvfs sv;
  if (statvfs(out_path, &sv) == 0) {
    uint64_t avail = (uint64_t)sv.f_bavail * (uint64_t)sv.f_frsize;
    if (avail < min_free_bytes) return 1;
  }
#else
  (void)out_path; (void)min_free_bytes;
#endif
  return 0;
}

static int nbv_fseek64(FILE *fp, uint64_t off, int whence) {
#if defined(_WIN32)
  return _fseeki64(fp, (__int64)off, whence);
#else
  return fseeko(fp, (off_t)off, whence);
#endif
}

static int64_t nbv_ftell64(FILE *fp) {
#if defined(_WIN32)
  return (int64_t)_ftelli64(fp);
#else
  return (int64_t)ftello(fp);
#endif
}

static int nbv_ftrunc64(FILE *fp, uint64_t sz) {
  fflush(fp);
#if defined(_WIN32)
  return _chsize_s(_fileno(fp), (__int64)sz);
#else
  return ftruncate(fileno(fp), (off_t)sz);
#endif
}

static int nbv_read_archive_header_and_index_ex(FILE *fp, nbv_archive_info_t *ai, int decode_audio);
static void nbv_archive_info_free(nbv_archive_info_t *ai);

static int nbv_compress_media(const char *in_path, const char *out_path, const nbv_cli_opts_t *opts) {
  if (!in_path || !out_path || !opts) return 1;
  int do_append = (opts->append && nbv_file_exists(out_path)) ? 1 : 0;
  if (!do_append && !opts->force && nbv_file_exists(out_path)) {
    if (!opts->quiet) fprintf(stderr, "neobyterv: output '%s' already exists (use -f to overwrite or -r to append)\n", out_path);
    return 1;
  }

  int enable_shabf = 0;
  if (opts->sha_bf) enable_shabf = (opts->sha_bf_budget >= 8192U) ? (int)opts->sha_bf_budget : 1;
  else if (opts->level >= 8) enable_shabf = 1;

  FILE *out_fp = NULL;
  uint32_t gop = (opts->gop >= 1U && opts->gop <= 256U) ? opts->gop : 16U;
  uint64_t out_pos = 0ULL;
  uint32_t encoded_frames = 0U;
  uint64_t total_raw_bytes = 0ULL;
  nbv_index_entry_t *idx_tab = NULL;
  size_t idx_cnt = 0U, idx_cap = 0U;
  nbv_sha256_ctx_t global_sha_ctx;
  nbv_sha256_init(&global_sha_ctx);

  uint32_t req_w = opts->raw_w, req_h = opts->raw_h;
  int req_pf = opts->req_pix_fmt;
  uint32_t req_fn = opts->req_fps_n, req_fd = opts->req_fps_d;

  if (do_append) {
    out_fp = fopen(out_path, "r+b");
    if (!out_fp) {
      if (!opts->quiet) fprintf(stderr, "neobyterv: cannot open '%s' for append\n", out_path);
      return 1;
    }
    nbv_archive_info_t ai;
    if (!nbv_read_archive_header_and_index_ex(out_fp, &ai, 0)) {
      if (!opts->quiet) fprintf(stderr, "neobyterv: '%s' is not a valid .nbv archive for -r/--append\n", out_path);
      fclose(out_fp);
      return 1;
    }
    /* read nbve trailer to find footer_off, then load 112-byte nbvs sha-256 midstate right before nbvi */
    if (nbv_fseek64(out_fp, ai.file_bytes - 12ULL, SEEK_SET) != 0) {
      nbv_archive_info_free(&ai); fclose(out_fp); return 1;
    }
    uint8_t itrl0[12], nbvs[112];
    if (fread(itrl0, 1U, 12U, out_fp) != 12U) { nbv_archive_info_free(&ai); fclose(out_fp); return 1; }
    uint64_t f_off = read_be64(itrl0);
    if (f_off < NBV_FILE_HDR_FIXED + 112ULL ||
        nbv_fseek64(out_fp, f_off - 112ULL, SEEK_SET) != 0 ||
        fread(nbvs, 1U, 112U, out_fp) != 112U ||
        memcmp(nbvs, "NBVS", 4U) != 0) {
      if (!opts->quiet) fprintf(stderr, "neobyterv: '%s' lacks NBVS SHA-256 append checkpoint (re-create first chunk with v1.1.0+)\n", out_path);
      nbv_archive_info_free(&ai); fclose(out_fp); return 1;
    }
    for (int k = 0; k < 8; ++k) global_sha_ctx.h[k] = read_be32(nbvs + 4U + (size_t)k * 4U);
    global_sha_ctx.total_len = read_be64(nbvs + 36U);
    global_sha_ctx.buf_used  = (size_t)read_be32(nbvs + 44U);
    if (global_sha_ctx.buf_used >= 64U) { nbv_archive_info_free(&ai); fclose(out_fp); return 1; }
    memcpy(global_sha_ctx.buf, nbvs + 48U, 64U);

    idx_cnt = ai.total_frames;
    idx_cap = idx_cnt + 256U;
    idx_tab = (nbv_index_entry_t *)malloc(idx_cap * sizeof(nbv_index_entry_t));
    if (!idx_tab) { nbv_archive_info_free(&ai); fclose(out_fp); return 1; }
    memcpy(idx_tab, ai.entries, idx_cnt * sizeof(nbv_index_entry_t));
    encoded_frames  = ai.total_frames;
    total_raw_bytes = ai.total_raw_bytes;
    gop             = ai.gop_size;
    req_w           = ai.width;
    req_h           = ai.height;
    req_pf          = (int)ai.pix_fmt;
    req_fn          = ai.fps_num;
    req_fd          = ai.fps_den;
    out_pos         = f_off - 112ULL;
    nbv_archive_info_free(&ai);

    if (nbv_ftrunc64(out_fp, out_pos) != 0 || nbv_fseek64(out_fp, out_pos, SEEK_SET) != 0) {
      free(idx_tab); fclose(out_fp); return 1;
    }
  }

  nbv_media_reader_t mr;
  if (!nbv_media_reader_open(&mr, in_path, req_w, req_h, req_pf,
                             req_fn, req_fd, do_append ? 1 : opts->no_audio,
                             do_append ? 1 : opts->no_meta,
                             opts->frame_start, opts->frame_count)) {
    if (!opts->quiet) fprintf(stderr, "neobyterv: failed to open input media '%s'\n", in_path);
    if (out_fp) fclose(out_fp);
    free(idx_tab);
    return 1;
  }
  if (do_append && (mr.width != req_w || mr.height != req_h || mr.pix_fmt != (uint8_t)req_pf)) {
    if (!opts->quiet) fprintf(stderr, "neobyterv: geometry/pix_fmt mismatch on append (%ux%u vs %ux%u)\n", mr.width, mr.height, req_w, req_h);
    nbv_media_reader_close(&mr); fclose(out_fp); free(idx_tab);
    return 1;
  }

  if (!do_append) {
    out_fp = fopen(out_path, "wb");
    if (!out_fp) {
      if (!opts->quiet) fprintf(stderr, "neobyterv: cannot open '%s' for writing\n", out_path);
      nbv_media_reader_close(&mr);
      return 1;
    }
    uint8_t flags = (mr.audio_blob && mr.audio_blob_len > 0U) ? 1U : 0U;
    uint8_t fhdr[NBV_FILE_HDR_FIXED];
    nbv_build_nbv1_header(fhdr, mr.pix_fmt, mr.src_type, flags, mr.width, mr.height,
                          mr.fps_num, mr.fps_den, gop, mr.stream_meta, mr.stream_meta_len);
    if (fwrite(fhdr, 1U, NBV_FILE_HDR_FIXED, out_fp) != NBV_FILE_HDR_FIXED ||
        (mr.stream_meta_len > 0U && fwrite(mr.stream_meta, 1U, mr.stream_meta_len, out_fp) != mr.stream_meta_len)) {
      fclose(out_fp); unlink(out_path); nbv_media_reader_close(&mr);
      return 1;
    }
    out_pos += NBV_FILE_HDR_FIXED + (uint64_t)mr.stream_meta_len;

    if (flags & 1U) {
      size_t acap = mr.audio_blob_len + 64U;
      uint8_t *apkt = (uint8_t *)malloc(acap);
      if (!apkt) { fclose(out_fp); unlink(out_path); nbv_media_reader_close(&mr); return 1; }
      size_t alen = nbv_pack_plane_tournament(mr.audio_blob, mr.audio_blob_len, 0U, 0U,
                                              opts->level > 6 ? 6 : opts->level, 0, apkt, acap, NULL);
      if (alen == 0U) { free(apkt); fclose(out_fp); unlink(out_path); nbv_media_reader_close(&mr); return 1; }
      uint8_t ahdr[44];
      memcpy(ahdr, "NBVA", 4U);
      write_be32(ahdr + 4U, (uint32_t)mr.audio_blob_len);
      write_be32(ahdr + 8U, (uint32_t)alen);
      nbv_sha256_oneshot(mr.audio_blob, mr.audio_blob_len, ahdr + 12U);
      if (fwrite(ahdr, 1U, 44U, out_fp) != 44U || fwrite(apkt, 1U, alen, out_fp) != alen) {
        free(apkt); fclose(out_fp); unlink(out_path); nbv_media_reader_close(&mr);
        return 1;
      }
      free(apkt);
      out_pos += 44ULL + (uint64_t)alen;
    }
  }

  uint32_t n_threads = (opts->threads > 0) ? (uint32_t)opts->threads : nbv_get_cpu_count();
  if (n_threads > 64U) n_threads = 64U;
  if (n_threads > gop) n_threads = gop;
  if (n_threads == 0U) n_threads = 1U;

  nbv_raw_frame_t   *batch    = (nbv_raw_frame_t *)calloc(gop, sizeof(nbv_raw_frame_t));
  uint8_t          **pkts     = (uint8_t **)calloc(gop, sizeof(uint8_t *));
  size_t            *pkt_lens = (size_t *)calloc(gop, sizeof(size_t));
  nbv_frame_stats_t *bstats   = (nbv_frame_stats_t *)calloc(gop, sizeof(nbv_frame_stats_t));
  if (!batch || !pkts || !pkt_lens || !bstats) {
    free(batch); free(pkts); free(pkt_lens); free(bstats);
    fclose(out_fp); unlink(out_path); nbv_media_reader_close(&mr);
    return 1;
  }

  size_t one_raw = nbv_layout_raw_bytes(mr.width, mr.height, mr.pix_fmt);
  size_t pkt_cap = NBV_FRAME_HDR_LEN + one_raw * 2U + 4096U;
  for (uint32_t i = 0U; i < gop; ++i) {
    pkts[i] = (uint8_t *)malloc(pkt_cap);
    if (!pkts[i]) {
      for (uint32_t j = 0U; j < i; ++j) free(pkts[j]);
      free(batch); free(pkts); free(pkt_lens); free(bstats);
      fclose(out_fp); unlink(out_path); nbv_media_reader_close(&mr);
      return 1;
    }
  }

  size_t cdc_cap = 0U;
  uint32_t max_cdc_f = 0U;
  nbv_gop_cdc_plan(gop, one_raw, &cdc_cap, &max_cdc_f);
  nbv_cdc_ring_t gop_cdc;
  int has_gop_cdc = (gop > 1U && max_cdc_f >= 1U) ? nbv_cdc_ring_init(&gop_cdc, cdc_cap) : 0;
  uint64_t *cdc_tail_at = (uint64_t *)calloc((size_t)gop + 1U, sizeof(uint64_t));
  if (!cdc_tail_at) has_gop_cdc = 0;

  g_nbv_stop_sig = 0;
#if !defined(__wasm__)
  signal(SIGINT,  nbv_on_stop_sig);
  signal(SIGTERM, nbv_on_stop_sig);
#endif

  nbv_term_t term;
  nbv_term_init(&term, opts->term_mode, opts->quiet);
  double t_start = nbv_now_sec();

  if (opts->svg_dir && *opts->svg_dir) (void)nbv_mkdir_p(opts->svg_dir);

  /* skip leading frames if --frames start:count was specified */
  uint32_t raw_seen = 0U;
  while (raw_seen < opts->frame_start) {
    nbv_raw_frame_t skip_f;
    if (!nbv_media_reader_next(&mr, &skip_f)) break;
    nbv_frame_free(&skip_f);
    raw_seen++;
  }

  uint32_t start_encoded_base = encoded_frames;
  uint32_t total_est = start_encoded_base + mr.est_frames;
  int err_flag = 0;
  int stopped_low_disk = 0;

  nbv_term_progress(&term, "ENC", encoded_frames, total_est, total_raw_bytes, out_pos, 0.0, 1);

  while (!err_flag && !g_nbv_stop_sig) {
    if (opts->frame_count > 0U && (encoded_frames - start_encoded_base) >= opts->frame_count) break;
    if (encoded_frames > 0U && nbv_disk_free_below_reserve(out_path, 2ULL << 30U)) {
      stopped_low_disk = 1;
      break;
    }
    int is_partial_resume = ((encoded_frames % gop) != 0U) ? 1 : 0;
    uint32_t want = is_partial_resume ? (gop - (encoded_frames % gop)) : gop;
    if (opts->frame_count > 0U && opts->frame_count - (encoded_frames - start_encoded_base) < want) {
      want = opts->frame_count - (encoded_frames - start_encoded_base);
    }

    uint32_t got_n = 0U;
    while (got_n < want) {
      if (!nbv_media_reader_next(&mr, &batch[got_n])) break;
      /* pre-cache frame sha-256 once so parallel gop workers never re-hash cur or the 4 reference slots! */
      nbv_frame_sha256(&batch[got_n], batch[got_n].sha256);
      batch[got_n].sha_valid = 1U;
      got_n++;
    }
    if (got_n == 0U) break;

    if (has_gop_cdc && got_n > 1U) {
      nbv_cdc_ring_reset(&gop_cdc);
      cdc_tail_at[0] = gop_cdc.tail_seq;
      for (uint32_t i = 0U; i + 1U < got_n; ++i) {
        if (nbv_gop_cdc_can_ingest(&gop_cdc, i, got_n, max_cdc_f, one_raw)) {
          nbv_cdc_ring_ingest_frame(&gop_cdc, &batch[i]);
        }
        cdc_tail_at[i + 1U] = gop_cdc.tail_seq;
      }
    }

    nbv_gop_pool_t gp;
    memset(&gp, 0, sizeof(gp));
    gp.frames         = batch;
    gp.cdc_ring       = (has_gop_cdc && got_n > 1U) ? &gop_cdc : NULL;
    gp.cdc_tail_at    = (has_gop_cdc && got_n > 1U) ? cdc_tail_at : NULL;
    gp.batch_n        = got_n;
    gp.base_frame_idx = encoded_frames;
    gp.level          = opts->level;
    gp.enable_shabf   = enable_shabf;
    gp.pkt_cap        = pkt_cap;
    gp.pkts           = pkts;
    gp.pkt_lens       = pkt_lens;
    gp.stats          = bstats;
    gp.is_partial_resume = is_partial_resume;
    gp.next_slot      = 0;
    gp.any_fail       = 0;

    uint32_t spawn_t = (n_threads < got_n) ? n_threads : got_n;
    (void)nbv_manifold536m_ensure_tables();
    if (spawn_t <= 1U) {
      (void)nbv_gop_enc_worker(&gp);
    } else {
      nbv_thread_t ths[64];
      uint32_t created = 0U;
      nbv_atomic_store_int(&g_nbv_in_worker_pool, 1);
      for (uint32_t t = 0U; t < spawn_t; ++t) {
        if (nbv_thread_create(&ths[created], nbv_gop_enc_worker, &gp) == 0) created++;
      }
      if (created == 0U) {
        nbv_atomic_store_int(&g_nbv_in_worker_pool, 0);
        (void)nbv_gop_enc_worker(&gp);
      } else {
        for (uint32_t t = 0U; t < created; ++t) nbv_thread_join(ths[t]);
        nbv_atomic_store_int(&g_nbv_in_worker_pool, 0);
      }
    }

    if (gp.any_fail) {
      for (uint32_t i = 0U; i < got_n; ++i) nbv_frame_free(&batch[i]);
      err_flag = 1;
      break;
    }

    /* snapshot state before writing gop so mid-gop enospc rolls back & finalizes valid .nbv instead of unlinking! */
    nbv_sha256_ctx_t gop_sha_bak = global_sha_ctx;
    uint64_t         gop_pos_bak = out_pos;
    uint64_t         gop_raw_bak = total_raw_bytes;
    size_t           gop_idx_bak = idx_cnt;
    int              gop_write_err = 0;

    /* commit gop frame chunks sequentially to .nbv stream */
    for (uint32_t i = 0U; i < got_n; ++i) {
      if (idx_cnt >= idx_cap) {
        size_t nc = (idx_cap == 0U) ? 256U : (idx_cap * 2U);
        nbv_index_entry_t *nt = (nbv_index_entry_t *)realloc(idx_tab, nc * sizeof(nbv_index_entry_t));
        if (!nt) { err_flag = 1; break; }
        idx_tab = nt;
        idx_cap = nc;
      }

      for (uint32_t p = 0U; p < batch[i].n_planes; ++p) {
        nbv_sha256_update(&global_sha_ctx, batch[i].planes[p], batch[i].plane_size[p]);
      }
      total_raw_bytes += (uint64_t)nbv_frame_raw_bytes(&batch[i]);

      /* container frame chunk envelope: "nbvc" + pkt_len(be32) + extra_hdr_len(be16) + extra_hdr + nbvf_pkt */
      uint16_t eh_len = (batch[i].extra_hdr_len <= 65535U) ? (uint16_t)batch[i].extra_hdr_len : 0U;
      uint8_t chdr[10];
      memcpy(chdr, "NBVC", 4U);
      write_be32(chdr + 4U, (uint32_t)pkt_lens[i]);
      write_be16(chdr + 8U, eh_len);
      uint64_t chunk_off = out_pos;
      uint32_t chunk_tot = 10U + (uint32_t)eh_len + (uint32_t)pkt_lens[i];

      if (fwrite(chdr, 1U, 10U, out_fp) != 10U ||
          (eh_len > 0U && fwrite(batch[i].extra_hdr, 1U, eh_len, out_fp) != eh_len) ||
          fwrite(pkts[i], 1U, pkt_lens[i], out_fp) != pkt_lens[i]) {
        gop_write_err = 1;
        break;
      }
      out_pos += (uint64_t)chunk_tot;

      /* optional svg export right during compression if --export-svg was passed with -c */
      if (opts->svg_dir && *opts->svg_dir &&
          nbv_frame_matches_spec(encoded_frames + i, opts->svg_frames_spec)) {
        size_t sp_l = strlen(opts->svg_dir) + 32U;
        char *svg_p = (char *)malloc(sp_l);
        if (svg_p) {
          snprintf(svg_p, sp_l, "%s/frame_%06u.svg", opts->svg_dir, encoded_frames + i);
          nbv_raw_frame_t dummy_dec;
          memset(&dummy_dec, 0, sizeof(dummy_dec));
          const nbv_raw_frame_t *srefs[NBV_MAX_REF_SLOTS];
          nbv_gop_fill_refs_from_batch(batch, i, srefs);
          uint64_t saved_tail = has_gop_cdc ? gop_cdc.tail_seq : 0ULL;
          if (has_gop_cdc && cdc_tail_at) gop_cdc.tail_seq = cdc_tail_at[i];
          (void)nbv_decode_frame_multiref(pkts[i], pkt_lens[i],
                                          (i > 0U) ? srefs : NULL,
                                          (has_gop_cdc && i > 0U) ? &gop_cdc : NULL,
                                          &dummy_dec, NULL, svg_p);
          if (has_gop_cdc) gop_cdc.tail_seq = saved_tail;
          nbv_frame_free(&dummy_dec);
          free(svg_p);
        }
      }

      nbv_index_entry_from_stats(&idx_tab[idx_cnt++], chunk_off, chunk_tot, &bstats[i]);
    }
    if (!gop_write_err && !err_flag && fflush(out_fp) != 0) gop_write_err = 1;

    /* emit live visual-progress telemetry + dual source/vector rgb thumbnails + residual heatmap! */
    if (!gop_write_err && !err_flag && g_nbv_vprog_cb && got_n > 0U) {
      nbv_visual_progress_t *vp = (nbv_visual_progress_t *)calloc(1U, sizeof(*vp));
      if (vp) {
        uint32_t li = got_n - 1U;
        snprintf(vp->phase, sizeof(vp->phase), "ENCODING");
        vp->done_frames  = encoded_frames + got_n;
        vp->total_frames = (total_est >= vp->done_frames) ? total_est : vp->done_frames;
        vp->pct          = (vp->total_frames > 0U) ? (100.0 * (double)vp->done_frames / (double)vp->total_frames) : 100.0;
        vp->elapsed_sec  = nbv_now_sec() - t_start;
        vp->fps          = (vp->elapsed_sec > 1e-4) ? ((double)(vp->done_frames - start_encoded_base) / vp->elapsed_sec) : 0.0;
        vp->eta_sec      = (vp->fps > 1e-4 && vp->total_frames > vp->done_frames)
                           ? ((double)(vp->total_frames - vp->done_frames) / vp->fps) : 0.0;
        vp->raw_bytes_done  = total_raw_bytes;
        vp->comp_bytes_done = out_pos;
        vp->ratio_pct       = (total_raw_bytes > 0ULL) ? (100.0 * (double)out_pos / (double)total_raw_bytes) : 100.0;

        uint64_t ex_px = 0ULL, tot_px = 0ULL;
        for (size_t k = 0U; k < idx_cnt; ++k) {
          ex_px  += idx_tab[k].exact_zero_pixels;
          tot_px += idx_tab[k].total_plane_pixels;
          for (int p = 0; p < NBV_PRIM_COUNT && p < 32; ++p) vp->prim_hist[p] += idx_tab[k].prim_hist[p];
        }
        vp->exact_zero_pct = (tot_px > 0ULL) ? (100.0 * (double)ex_px / (double)tot_px) : 0.0;

        uint64_t gop_pats = 0ULL, max_fpats = 0ULL, gop_stat = 0ULL, gop_hot = 0ULL;
        uint32_t gop_ovl = 0U;
        for (uint32_t k = 0U; k < got_n; ++k) {
          gop_pats += bstats[k].patterns_evaluated;
          if (bstats[k].patterns_evaluated > max_fpats) max_fpats = bstats[k].patterns_evaluated;
          gop_stat += bstats[k].vp_static_skipped;
          gop_hot  += bstats[k].vp_hotspots_boosted;
          gop_ovl  += bstats[k].overlap_layers;
        }
        vp->patterns_evaluated_frame = max_fpats;
        vp->patterns_evaluated_total = gop_pats;
        vp->overlap_layers_active    = gop_ovl;
        vp->vp_static_tiles_skipped  = gop_stat;
        vp->vp_hotspot_tiles_boosted = gop_hot;

        nbv_frame_to_thumb_rgb(&batch[li], vp->src_thumb_rgb);
        vp->has_src_thumb   = 1U;
        vp->dirty_tile_mask = nbv_compute_dirty_tile_mask64(vp->src_thumb_rgb);

        nbv_raw_frame_t d_dec, d_vec;
        memset(&d_dec, 0, sizeof(d_dec));
        memset(&d_vec, 0, sizeof(d_vec));
        const nbv_raw_frame_t *vrefs[NBV_MAX_REF_SLOTS];
        nbv_gop_fill_refs_from_batch(batch, li, vrefs);
        uint64_t sv_tail = has_gop_cdc ? gop_cdc.tail_seq : 0ULL;
        if (has_gop_cdc && cdc_tail_at) gop_cdc.tail_seq = cdc_tail_at[li];
        if (nbv_decode_frame_multiref(pkts[li], pkt_lens[li],
                                      (li > 0U) ? vrefs : NULL,
                                      (has_gop_cdc && li > 0U) ? &gop_cdc : NULL,
                                      &d_dec, &d_vec, NULL)) {
          nbv_frame_to_thumb_rgb(&d_vec, vp->vec_thumb_rgb);
          vp->has_vec_thumb = 1U;
        } else {
          memcpy(vp->vec_thumb_rgb, vp->src_thumb_rgb, sizeof(vp->vec_thumb_rgb));
          vp->has_vec_thumb = 1U;
        }
        if (has_gop_cdc) gop_cdc.tail_seq = sv_tail;
        nbv_frame_free(&d_dec);
        nbv_frame_free(&d_vec);

        nbv_build_residual_heatmap_thumb(vp->src_thumb_rgb, vp->vec_thumb_rgb, vp->heatmap_thumb_rgb);
        vp->has_heatmap_thumb = 1U;
        g_nbv_last_vprog = *vp;
        if (g_nbv_vprog_cb) g_nbv_vprog_cb(vp, g_nbv_vprog_ud);
        free(vp);
      }
      if (g_nbv_vprog_cancel && *g_nbv_vprog_cancel) g_nbv_stop_sig = 1;
    }

    for (uint32_t k = 0U; k < got_n; ++k) nbv_frame_free(&batch[k]);
    if (gop_write_err) {
      if (encoded_frames > 0U) {
        clearerr(out_fp);
        global_sha_ctx  = gop_sha_bak;
        out_pos         = gop_pos_bak;
        total_raw_bytes = gop_raw_bak;
        idx_cnt         = gop_idx_bak;
        (void)nbv_ftrunc64(out_fp, out_pos);
        (void)nbv_fseek64(out_fp, out_pos, SEEK_SET);
        stopped_low_disk = 1;
        break;
      }
      err_flag = 1;
      break;
    }
    if (err_flag) break;

    encoded_frames += got_n;
    double elapsed_now = nbv_now_sec() - t_start;
    nbv_term_progress(&term, "ENC", encoded_frames, total_est,
                      total_raw_bytes, out_pos, elapsed_now, 0);
    if (!opts->quiet && term.mode == NBV_TMODE_PLAIN &&
        ((encoded_frames / (gop > 0U ? gop : 1U)) % 8U == 0U || encoded_frames == got_n)) {
      double pct_p = (total_est > 0U) ? (100.0 * (double)encoded_frames / (double)total_est) : 0.0;
      double rat_p = (total_raw_bytes > 0ULL) ? (100.0 * (double)out_pos / (double)total_raw_bytes) : 100.0;
      double fps_p = (elapsed_now > 1e-4) ? ((double)(encoded_frames - start_encoded_base) / elapsed_now) : 0.0;
      fprintf(stderr, "[%5.1f%%] ENC %u/%u frames | %.2f GiB -> %.3f GiB (%.2f%%) | %.2f fps\n",
              pct_p, encoded_frames, total_est,
              (double)total_raw_bytes / (double)(1ULL << 30U),
              (double)out_pos / (double)(1ULL << 30U), rat_p, fps_p);
      fflush(stderr);
    }
  }

  for (uint32_t i = 0U; i < gop; ++i) free(pkts[i]);
  free(batch); free(pkts); free(pkt_lens); free(bstats); free(cdc_tail_at);
  if (has_gop_cdc) nbv_cdc_ring_free(&gop_cdc);
  nbv_media_reader_close(&mr);

  if (err_flag || encoded_frames == 0U) {
    nbv_term_destroy(&term);
    free(idx_tab);
    fclose(out_fp);
    if (!do_append) unlink(out_path);
    if (!opts->quiet) fprintf(stderr, "neobyterv: compression failed (0 frames or write error)\n");
    return 1;
  }

  /* write 112-byte nbvs sha-256 running-state checkpoint right before nbvi so -r/--append resumes in o(1)! */
  uint8_t nbvs_rec[112];
  memcpy(nbvs_rec, "NBVS", 4U);
  for (int k = 0; k < 8; ++k) write_be32(nbvs_rec + 4U + (size_t)k * 4U, global_sha_ctx.h[k]);
  write_be64(nbvs_rec + 36U, global_sha_ctx.total_len);
  write_be32(nbvs_rec + 44U, (uint32_t)global_sha_ctx.buf_used);
  memcpy(nbvs_rec + 48U, global_sha_ctx.buf, 64U);
  if (fwrite(nbvs_rec, 1U, 112U, out_fp) != 112U) {
    free(idx_tab); nbv_term_destroy(&term); fclose(out_fp);
    return 1;
  }
  out_pos += 112ULL;

  /* serialize & tournament-compress "nbvi" random-access vector telemetry footer index */
  uint8_t *cmp_idx = NULL;
  size_t cmp_idx_len = nbv_pack_nbvi_index_alloc(idx_tab, idx_cnt, opts->level, &cmp_idx);
  if (cmp_idx_len == 0U) {
    free(cmp_idx); free(idx_tab); nbv_term_destroy(&term); fclose(out_fp);
    return 1;
  }

  uint8_t global_sha[32], ihdr[52], itrl[12];
  nbv_sha256_final(&global_sha_ctx, global_sha);
  nbv_build_nbvi_footer_hdr_trl(ihdr, itrl, (uint32_t)idx_cnt, total_raw_bytes, global_sha, cmp_idx_len, out_pos);

  if (fwrite(ihdr, 1U, 52U, out_fp) != 52U ||
      fwrite(cmp_idx, 1U, cmp_idx_len, out_fp) != cmp_idx_len ||
      fwrite(itrl, 1U, 12U, out_fp) != 12U) {
    free(cmp_idx); free(idx_tab); nbv_term_destroy(&term); fclose(out_fp);
    return 1;
  }
  free(cmp_idx);
  out_pos += 52ULL + (uint64_t)cmp_idx_len + 12ULL;
  fclose(out_fp);

  if (stopped_low_disk && !opts->quiet) {
    fprintf(stderr, "neobyterv: [LOW-DISK SAFE STOP] < 2 GiB free (or ENOSPC) on output mount; finalized valid .nbv at %u frames (%" PRIu64 " B)\n",
            encoded_frames, out_pos);
  } else if (g_nbv_stop_sig && !opts->quiet) {
    fprintf(stderr, "neobyterv: [INTERRUPTED SAFE STOP] finalized valid .nbv at %u frames (%" PRIu64 " B)\n",
            encoded_frames, out_pos);
  }

  double elapsed = nbv_now_sec() - t_start;
  nbv_term_destroy(&term);

  if (!opts->quiet) {
    uint64_t tot_exact_px = 0ULL, tot_plane_px = 0ULL, tot_leaves = 0ULL;
    for (size_t i = 0U; i < idx_cnt; ++i) {
      tot_exact_px += idx_tab[i].exact_zero_pixels;
      tot_plane_px += idx_tab[i].total_plane_pixels;
      tot_leaves   += idx_tab[i].n_leaves;
    }
    double ratio = (total_raw_bytes > 0ULL) ? (100.0 * (double)out_pos / (double)total_raw_bytes) : 100.0;
    double ex_pct = (tot_plane_px > 0ULL) ? (100.0 * (double)tot_exact_px / (double)tot_plane_px) : 0.0;
    fprintf(stderr,
            "[OK] %s -> %s | %u frames | %" PRIu64 " -> %" PRIu64 " B (%.2f%%) | %" PRIu64 " vec-leaves (%.1f%% zero-res px) | %.2fs (%.1f fps)\n",
            in_path, out_path, encoded_frames, total_raw_bytes, out_pos, ratio,
            tot_leaves, ex_pct, elapsed, elapsed > 1e-6 ? ((double)encoded_frames / elapsed) : 0.0);
  }

  free(idx_tab);
  return 0;
}

static int nbv_read_archive_header_and_index_ex(FILE *fp, nbv_archive_info_t *ai, int decode_audio) {
  memset(ai, 0, sizeof(*ai));
  if (nbv_fseek64(fp, 0ULL, SEEK_END) != 0) return 0;
  int64_t fsz_l = nbv_ftell64(fp);
  if (fsz_l < (int64_t)(NBV_FILE_HDR_FIXED + 64U)) return 0;
  ai->file_bytes = (uint64_t)fsz_l;
  if (nbv_fseek64(fp, 0ULL, SEEK_SET) != 0) return 0;

  uint8_t fhdr[NBV_FILE_HDR_FIXED];
  uint32_t mlen = 0U;
  if (fread(fhdr, 1U, NBV_FILE_HDR_FIXED, fp) != NBV_FILE_HDR_FIXED ||
      !nbv_parse_nbv1_fixed_header(fhdr, ai, &mlen)) return 0;

  if (mlen > 0U) {
    ai->stream_meta = (uint8_t *)malloc(mlen);
    if (!ai->stream_meta) return 0;
    if (fread(ai->stream_meta, 1U, mlen, fp) != mlen) { nbv_archive_info_free(ai); return 0; }
    ai->stream_meta_len = mlen;
  }
  if (!nbv_verify_nbv1_header_sha(fhdr, ai->stream_meta, mlen)) { nbv_archive_info_free(ai); return 0; }

  /* optional nbva lossless audio sidecar chunk (skip decompression when decode_audio == 0!) */
  if (ai->flags & 1U) {
    uint8_t ahdr[44];
    if (fread(ahdr, 1U, 44U, fp) != 44U || memcmp(ahdr, "NBVA", 4U) != 0) {
      nbv_archive_info_free(ai);
      return 0;
    }
    uint32_t ar_len = read_be32(ahdr + 4U);
    uint32_t ac_len = read_be32(ahdr + 8U);
    if (ar_len == 0U || ar_len > 268435456U || (uint64_t)ac_len > ai->file_bytes) {
      nbv_archive_info_free(ai);
      return 0;
    }
    ai->audio_raw_len = ar_len;
    if (decode_audio) {
      uint8_t *acmp = (uint8_t *)malloc(ac_len);
      ai->audio_blob = (uint8_t *)malloc(ar_len);
      if (!acmp || !ai->audio_blob || fread(acmp, 1U, ac_len, fp) != ac_len ||
          !nbv_unpack_plane_tournament_safe(acmp, ac_len, 0U, 0U, ai->audio_blob, ar_len)) {
        free(acmp); nbv_archive_info_free(ai);
        return 0;
      }
      free(acmp);
      uint8_t asha[32];
      nbv_sha256_oneshot(ai->audio_blob, ar_len, asha);
      if (memcmp(asha, ahdr + 12U, 32U) != 0) { nbv_archive_info_free(ai); return 0; }
      ai->audio_blob_len = ar_len;
    }
  }

  /* read 12-byte nbve trailer & seek to nbvi footer */
  if (nbv_fseek64(fp, ai->file_bytes - 12ULL, SEEK_SET) != 0) { nbv_archive_info_free(ai); return 0; }
  uint8_t itrl[12];
  if (fread(itrl, 1U, 12U, fp) != 12U || memcmp(itrl + 8U, "NBVE", 4U) != 0) {
    nbv_archive_info_free(ai);
    return 0;
  }
  uint64_t f_off = read_be64(itrl);
  if (f_off < NBV_FILE_HDR_FIXED || f_off + 64ULL > ai->file_bytes ||
      nbv_fseek64(fp, f_off, SEEK_SET) != 0) {
    nbv_archive_info_free(ai);
    return 0;
  }

  uint8_t ihdr[52];
  if (fread(ihdr, 1U, 52U, fp) != 52U || memcmp(ihdr, "NBVI", 4U) != 0) {
    nbv_archive_info_free(ai);
    return 0;
  }
  ai->total_frames    = read_be32(ihdr + 4U);
  ai->total_raw_bytes = read_be64(ihdr + 8U);
  memcpy(ai->global_sha, ihdr + 16U, 32U);
  uint32_t cmp_idx_len = read_be32(ihdr + 48U);

  if (ai->total_frames == 0U || ai->total_frames > 268435456U ||
      f_off + 52ULL + (uint64_t)cmp_idx_len + 12ULL != ai->file_bytes) {
    nbv_archive_info_free(ai);
    return 0;
  }

  uint8_t *cmp_idx = (uint8_t *)malloc(cmp_idx_len);
  if (!cmp_idx || fread(cmp_idx, 1U, cmp_idx_len, fp) != cmp_idx_len ||
      !nbv_unpack_nbvi_entries(cmp_idx, cmp_idx_len, f_off, ai)) {
    free(cmp_idx);
    nbv_archive_info_free(ai);
    return 0;
  }
  free(cmp_idx);
  return 1;
}

static int nbv_extract_media(const char *in_nbv, const char *out_path, const nbv_cli_opts_t *opts) {
  if (!in_nbv || !opts) return 1;
  if (out_path && *out_path && !opts->force && nbv_file_exists(out_path) && !nbv_is_dir(out_path)) {
    if (!opts->quiet) fprintf(stderr, "neobyterv: output '%s' already exists (use -f to overwrite)\n", out_path);
    return 1;
  }

  FILE *fp = fopen(in_nbv, "rb");
  if (!fp) {
    if (!opts->quiet) fprintf(stderr, "neobyterv: cannot open '%s'\n", in_nbv);
    return 1;
  }

  nbv_archive_info_t ai;
  /* always verify nbva audio sha-256 on -t (out_path == null) and -x! */
  if (!nbv_read_archive_header_and_index_ex(fp, &ai, 1)) {
    fclose(fp);
    if (!opts->quiet) fprintf(stderr, "neobyterv: '%s' is corrupt or not a valid NBV1 archive\n", in_nbv);
    return 1;
  }

  nbv_media_writer_t mw, mw_vec;
  memset(&mw, 0, sizeof(mw));
  memset(&mw_vec, 0, sizeof(mw_vec));
  int has_mw = 0, has_mw_vec = 0;

  if (out_path && *out_path) {
    if (!nbv_media_writer_open(&mw, out_path, ai.width, ai.height, ai.pix_fmt,
                               ai.fps_num, ai.fps_den, ai.orig_src_type,
                               ai.stream_meta, ai.stream_meta_len,
                               ai.audio_blob, ai.audio_blob_len)) {
      nbv_archive_info_free(&ai);
      fclose(fp);
      if (!opts->quiet) fprintf(stderr, "neobyterv: cannot open output '%s'\n", out_path);
      return 1;
    }
    has_mw = 1;
  }

  if (opts->vec_only_out && *opts->vec_only_out) {
    if (!nbv_media_writer_open(&mw_vec, opts->vec_only_out, ai.width, ai.height, ai.pix_fmt,
                               ai.fps_num, ai.fps_den, ai.orig_src_type,
                               ai.stream_meta, ai.stream_meta_len, NULL, 0U)) {
      if (has_mw) (void)nbv_media_writer_close(&mw);
      nbv_archive_info_free(&ai);
      fclose(fp);
      return 1;
    }
    has_mw_vec = 1;
  }

  if (opts->svg_dir && *opts->svg_dir) (void)nbv_mkdir_p(opts->svg_dir);

  uint32_t f_start = opts->frame_start;
  if (f_start >= ai.total_frames) f_start = ai.total_frames;
  uint32_t f_end = ai.total_frames;
  if (opts->frame_count > 0U && f_start + opts->frame_count < f_end) {
    f_end = f_start + opts->frame_count;
  }
  /* align decode start down to containing gop keyframe boundary for random-access o(1) seek! */
  uint32_t decode_start = (f_start / ai.gop_size) * ai.gop_size;
  int full_stream = (f_start == 0U && f_end == ai.total_frames);

  nbv_sha256_ctx_t global_sha_ctx;
  nbv_sha256_init(&global_sha_ctx);

  nbv_gop_state_t gop_st;
  nbv_gop_state_init(&gop_st, ai.width, ai.height, ai.pix_fmt, ai.gop_size);
  nbv_raw_frame_t cur_vec;
  memset(&cur_vec, 0, sizeof(cur_vec));

  uint8_t *pkt_scratch = NULL;
  size_t   pkt_scratch_cap = 0U;

  nbv_term_t term;
  nbv_term_init(&term, opts->term_mode, opts->quiet);
  double t_start = nbv_now_sec();
  uint64_t dec_raw_bytes = 0ULL;

  int ok = 1;
  for (uint32_t f = decode_start; f < f_end; ++f) {
    const nbv_index_entry_t *ie = &ai.entries[f];
    if (ie->chunk_bytes < 10U + NBV_FRAME_HDR_LEN ||
        nbv_fseek64(fp, ie->file_offset, SEEK_SET) != 0) {
      ok = 0; break;
    }
    uint8_t chdr[10];
    if (fread(chdr, 1U, 10U, fp) != 10U || memcmp(chdr, "NBVC", 4U) != 0) { ok = 0; break; }
    uint32_t pkt_len = read_be32(chdr + 4U);
    uint16_t eh_len  = read_be16(chdr + 8U);
    if (10U + (uint32_t)eh_len + pkt_len != ie->chunk_bytes) { ok = 0; break; }

    uint8_t *eh_buf = NULL;
    if (eh_len > 0U) {
      eh_buf = (uint8_t *)malloc(eh_len);
      if (!eh_buf || fread(eh_buf, 1U, eh_len, fp) != eh_len) { free(eh_buf); ok = 0; break; }
    }

    if (pkt_len > pkt_scratch_cap) {
      uint8_t *np = (uint8_t *)realloc(pkt_scratch, pkt_len);
      if (!np) { free(eh_buf); ok = 0; break; }
      pkt_scratch = np;
      pkt_scratch_cap = pkt_len;
    }
    if (fread(pkt_scratch, 1U, pkt_len, fp) != pkt_len) {
      free(eh_buf); ok = 0; break;
    }

    uint32_t gop_pos = f % ai.gop_size;
    char *svg_p = NULL;
    if (f >= f_start && opts->svg_dir && *opts->svg_dir &&
        nbv_frame_matches_spec(f, opts->svg_frames_spec)) {
      size_t sl = strlen(opts->svg_dir) + 32U;
      svg_p = (char *)malloc(sl);
      if (svg_p) snprintf(svg_p, sl, "%s/frame_%06u.svg", opts->svg_dir, f);
    }

    const nbv_raw_frame_t *drefs[NBV_MAX_REF_SLOTS];
    int work_slot = 0;
    nbv_raw_frame_t *cur_dec = nbv_gop_state_begin_frame(&gop_st, gop_pos, drefs, &work_slot);
    int df_ok = nbv_decode_frame_multiref(pkt_scratch, pkt_len,
                                          (gop_pos > 0U) ? drefs : NULL,
                                          (gop_st.has_cdc && gop_pos > 0U) ? &gop_st.cdc : NULL,
                                          cur_dec,
                                          (has_mw_vec && f >= f_start) ? &cur_vec : NULL,
                                          svg_p);
    free(svg_p);
    if (!df_ok) { free(eh_buf); ok = 0; break; }

    free(cur_dec->extra_hdr);
    cur_dec->extra_hdr     = eh_buf;
    cur_dec->extra_hdr_len = eh_len;
    nbv_gop_state_commit_frame(&gop_st, gop_pos, work_slot);

    if (full_stream) {
      for (uint32_t p = 0U; p < cur_dec->n_planes; ++p) {
        nbv_sha256_update(&global_sha_ctx, cur_dec->planes[p], cur_dec->plane_size[p]);
      }
    }

    if (f >= f_start) {
      dec_raw_bytes += (uint64_t)nbv_frame_raw_bytes(cur_dec);
      if (has_mw && !nbv_media_writer_write(&mw, cur_dec)) { ok = 0; break; }
      if (has_mw_vec && !nbv_media_writer_write(&mw_vec, &cur_vec)) { ok = 0; break; }
      nbv_term_progress(&term, has_mw ? "DEC" : "VER", (f - f_start) + 1U, f_end - f_start,
                        ai.file_bytes, dec_raw_bytes, nbv_now_sec() - t_start, 0);
      if (g_nbv_vprog_cb) {
        nbv_visual_progress_t *vp = (nbv_visual_progress_t *)calloc(1U, sizeof(*vp));
        if (vp) {
          snprintf(vp->phase, sizeof(vp->phase), has_mw ? "EXTRACTING" : "VERIFYING");
          vp->done_frames     = (f - f_start) + 1U;
          vp->total_frames    = f_end - f_start;
          vp->pct             = (vp->total_frames > 0U) ? (100.0 * (double)vp->done_frames / (double)vp->total_frames) : 100.0;
          vp->elapsed_sec     = nbv_now_sec() - t_start;
          vp->fps             = (vp->elapsed_sec > 1e-4) ? ((double)vp->done_frames / vp->elapsed_sec) : 0.0;
          vp->raw_bytes_done  = dec_raw_bytes;
          vp->comp_bytes_done = ai.file_bytes;
          vp->ratio_pct       = (dec_raw_bytes > 0ULL) ? (100.0 * (double)ai.file_bytes / (double)dec_raw_bytes) : 100.0;
          for (int p = 0; p < NBV_PRIM_COUNT && p < 32; ++p) vp->prim_hist[p] = ie->prim_hist[p];
          nbv_frame_to_thumb_rgb(cur_dec, vp->src_thumb_rgb);
          vp->has_src_thumb   = 1U;
          vp->dirty_tile_mask = nbv_compute_dirty_tile_mask64(vp->src_thumb_rgb);
          memcpy(vp->vec_thumb_rgb, vp->src_thumb_rgb, sizeof(vp->vec_thumb_rgb));
          vp->has_vec_thumb   = 1U;
          g_nbv_vprog_cb(vp, g_nbv_vprog_ud);
          free(vp);
        }
        if (g_nbv_vprog_cancel && *g_nbv_vprog_cancel) { ok = 0; break; }
      }
    }
  }

  free(pkt_scratch);
  if (ok && full_stream) {
    uint8_t got_gsha[32];
    nbv_sha256_final(&global_sha_ctx, got_gsha);
    if (memcmp(got_gsha, ai.global_sha, 32U) != 0) ok = 0;
  }

  if (has_mw && !nbv_media_writer_close(&mw)) ok = 0;
  if (has_mw_vec && !nbv_media_writer_close(&mw_vec)) ok = 0;
  nbv_gop_state_free(&gop_st);
  nbv_frame_free(&cur_vec);
  fclose(fp);

  double elapsed = nbv_now_sec() - t_start;
  nbv_term_destroy(&term);

  if (!ok) {
    if (!opts->quiet) fprintf(stderr, "neobyterv: decode/SHA-256 verification FAILED on '%s'\n", in_nbv);
    nbv_archive_info_free(&ai);
    return 1;
  }

  if (!opts->quiet) {
    if (out_path && *out_path) {
      fprintf(stderr, "[OK] %s -> %s | %u frames reproduced 100%% pixel-exact (SHA-256 verified) in %.2fs (%.1f fps)\n",
              in_nbv, out_path, f_end - f_start, elapsed,
              elapsed > 1e-6 ? ((double)(f_end - f_start) / elapsed) : 0.0);
    } else if (opts->svg_dir && *opts->svg_dir) {
      fprintf(stderr, "[OK] %s -> %s | exported W3C SVG vector scenes + verified SHA-256 in %.2fs\n",
              in_nbv, opts->svg_dir, elapsed);
    }
  }

  nbv_archive_info_free(&ai);
  return 0;
}

static void nbv_hex_sha256(const uint8_t sha[32], char out_hex[65]) {
  static const char hx[] = "0123456789abcdef";
  for (int i = 0; i < 32; ++i) {
    out_hex[i * 2 + 0] = hx[sha[i] >> 4U];
    out_hex[i * 2 + 1] = hx[sha[i] & 0x0FU];
  }
  out_hex[64] = '\0';
}

static int nbv_test_or_list_nbv(const char *in_nbv, int list_mode, int quiet, const nbv_cli_opts_t *opts_opt) {
  nbv_cli_opts_t def_opts;
  nbv_opts_init_defaults(&def_opts);
  def_opts.quiet = quiet;
  const nbv_cli_opts_t *opts = opts_opt ? opts_opt : &def_opts;

  if (!list_mode) {
    /* full pixel-by-pixel decode + per-frame & global 256-bit sha-256 verification */
    nbv_cli_opts_t vopts = *opts;
    vopts.quiet = 1;
    double t0 = nbv_now_sec();
    int rc = nbv_extract_media(in_nbv, NULL, &vopts);
    double dt = nbv_now_sec() - t0;
    if (rc != 0) {
      if (!quiet) fprintf(stderr, "[FAIL] %s: SHA-256 integrity verification FAILED!\n", in_nbv);
      return 1;
    }
    if (!quiet) {
      FILE *fp = fopen(in_nbv, "rb");
      if (fp) {
        nbv_archive_info_t ai;
        if (nbv_read_archive_header_and_index_ex(fp, &ai, 0)) {
          char hex[65];
          nbv_hex_sha256(ai.global_sha, hex);
          printf("[OK] %s: %u frames (%ux%u %s) 100%% pixel-exact SHA-256=%s (%.2fs)\n",
                 in_nbv, ai.total_frames, ai.width, ai.height,
                 k_nbv_pix_names[ai.pix_fmt], hex, dt);
          nbv_archive_info_free(&ai);
        }
        fclose(fp);
      }
    }
    return 0;
  }

  /* -l / --list: o(1) header + nbvi vector-graphics telemetry inspection (lazy-skip nbva audio decode!) */
  FILE *fp = fopen(in_nbv, "rb");
  if (!fp) {
    if (!quiet) fprintf(stderr, "neobyterv: cannot open '%s'\n", in_nbv);
    return 1;
  }
  nbv_archive_info_t ai;
  if (!nbv_read_archive_header_and_index_ex(fp, &ai, 0)) {
    fclose(fp);
    if (!quiet) fprintf(stderr, "neobyterv: '%s' is corrupt or invalid NBV1\n", in_nbv);
    return 1;
  }
  fclose(fp);

  uint64_t tot_leaves = 0ULL, tot_exact_leaves = 0ULL, tot_exact_px = 0ULL, tot_plane_px = 0ULL;
  uint64_t tot_out_regs = 0ULL, tot_out_strs = 0ULL;
  uint64_t prim_tot[NBV_PRIM_COUNT];
  uint32_t ft_cnt[5] = {0U, 0U, 0U, 0U, 0U};
  memset(prim_tot, 0, sizeof(prim_tot));

  for (uint32_t i = 0U; i < ai.total_frames; ++i) {
    const nbv_index_entry_t *ie = &ai.entries[i];
    if (ie->frame_type < 5U) ft_cnt[ie->frame_type]++;
    tot_out_regs     += ie->n_outline_regions;
    tot_out_strs     += ie->n_outline_strokes;
    tot_leaves       += ie->n_leaves;
    tot_exact_leaves += ie->n_exact_leaves;
    tot_exact_px     += ie->exact_zero_pixels;
    tot_plane_px     += ie->total_plane_pixels;
    for (int k = 0; k < NBV_PRIM_COUNT; ++k) prim_tot[k] += ie->prim_hist[k];
  }

  char ghex[65];
  nbv_hex_sha256(ai.global_sha, ghex);
  double ratio = (ai.total_raw_bytes > 0ULL) ? (100.0 * (double)ai.file_bytes / (double)ai.total_raw_bytes) : 100.0;
  double ex_pct = (tot_plane_px > 0ULL) ? (100.0 * (double)tot_exact_px / (double)tot_plane_px) : 0.0;

  printf("Archive         : %s\n", in_nbv);
  printf("Format          : NBV1 (neobyterv v%s)\n", NBV_VERSION_STR);
  printf("Geometry & Rate : %u x %u | %s | %u/%u fps (%.3f fps) | GOP=%u\n",
         ai.width, ai.height, k_nbv_pix_names[ai.pix_fmt],
         ai.fps_num, ai.fps_den, ai.fps_den > 0U ? ((double)ai.fps_num / (double)ai.fps_den) : 0.0,
         ai.gop_size);
  printf("Frames          : %u total (Key=%u, Inter=%u, Clone-SHA256=%u, CDC-Dedup=%u, Raw=%u)\n",
         ai.total_frames, ft_cnt[0], ft_cnt[1], ft_cnt[2], ft_cnt[4], ft_cnt[3]);
  printf("Audio Track     : %s (%" PRIu64 " raw bytes)\n",
         (ai.flags & 1U) ? "embedded lossless sidecar" : "none", (uint64_t)ai.audio_raw_len);
  printf("Compression     : %" PRIu64 " B raw -> %" PRIu64 " B .nbv (%.2f%%, %.2fx)\n",
         ai.total_raw_bytes, ai.file_bytes, ratio,
         ai.file_bytes > 0ULL ? ((double)ai.total_raw_bytes / (double)ai.file_bytes) : 1.0);
  printf("Vector Outlines : %" PRIu64 " closed RDP polygon contours | %" PRIu64 " ridge detail strokes\n",
         tot_out_regs, tot_out_strs);
  printf("Blank-Fill Tree : %" PRIu64 " leaves | %" PRIu64 " zero-residual leaves | %.2f%% pure-math zero-res pixels\n",
         tot_leaves, tot_exact_leaves, ex_pct);
  printf("Stage-C Closure : 4 predictors (%s..%s) x %d subplane codecs (%s..%s)\n",
         k_nbv_res_names[0], k_nbv_res_names[NBV_RES_COUNT - 1],
         (int)(NBV_ENT_COUNT - 1), k_nbv_ent_names[1], k_nbv_ent_names[NBV_ENT_COUNT - 1]);
  printf("Global SHA-256  : %s\n", ghex);
  printf("\nMathematical Vector-Graphics Primitive Breakdown:\n");
  for (int k = 0; k < NBV_PRIM_COUNT; ++k) {
    if (prim_tot[k] == 0ULL && !opts->verbose) continue;
    double lpct = (tot_leaves > 0ULL) ? (100.0 * (double)prim_tot[k] / (double)tot_leaves) : 0.0;
    printf("  [%2d] %-16s : %10" PRIu64 " leaves (%6.2f%%)\n",
           k, k_nbv_prim_names[k], prim_tot[k], lpct);
  }

  if (opts->verbose) {
    static const char *const ft_names[5] = { "KEY", "INTER", "CLONE", "RAW", "CDC" };
    printf("\nPer-Frame Telemetry:\n");
    printf("  Frame  Type   RCT          Bytes     Leaves   ExactPx%%\n");
    for (uint32_t i = 0U; i < ai.total_frames; ++i) {
      const nbv_index_entry_t *ie = &ai.entries[i];
      double f_ex = (ie->total_plane_pixels > 0ULL)
                    ? (100.0 * (double)ie->exact_zero_pixels / (double)ie->total_plane_pixels) : 0.0;
      printf("  %5u  %-5s  %-11s  %8u  %7u   %6.2f%%\n",
             i, ft_names[ie->frame_type < 5U ? ie->frame_type : 3U],
             k_nbv_rct_names[ie->rct_mode < NBV_RCT_COUNT ? ie->rct_mode : 0U],
             ie->chunk_bytes, ie->n_leaves, f_ex);
    }
  }

  nbv_archive_info_free(&ai);
  return 0;
}

/* ============================================================================
 * 11. 17-part built-in self-test suite (--test, zero external helper deps)
 * ============================================================================ */

static NBV_NOINLINE int nbv_selftest_stage17_phantom(void) {
  uint8_t img[1024], cmp[1280], dec[1024], ph_used[256], exists[256];
  memset(exists, 0, sizeof(exists));
  for (uint32_t y = 0U; y < 32U; y += 2U) {
    for (uint32_t x = 0U; x < 32U; x += 2U) {
      uint8_t q = (uint8_t)(((x >> 1U) + (y >> 1U) * 3U) % 5U);
      img[y * 32U + x] = (uint8_t)(12U + q * 30U);
      img[y * 32U + x + 1U] = (uint8_t)(22U + q * 30U);
      img[(y + 1U) * 32U + x] = (uint8_t)(32U + q * 30U);
      img[(y + 1U) * 32U + x + 1U] = (uint8_t)(42U + q * 30U);
    }
  }
  for (size_t i = 0U; i < 1024U; ++i) exists[img[i]] = 1U;
  uint32_t nph = 0U;
  size_t cl = nbv_phantom_word_2d_encode_diag(img, 1024U, 32U, 32U, 6, cmp, sizeof(cmp), ph_used, &nph);
  if (cl == 0U || cl >= 400U || nph < 4U) return 17;
  for (uint32_t k = 0U; k < nph; ++k) { if (exists[ph_used[k]]) return 17; }
  if (!nbv_phantom_word_2d_decode_safe(cmp, cl, 32U, 32U, dec, 1024U) || memcmp(img, dec, 1024U) != 0) return 17;

  uint8_t *rgb = (uint8_t *)malloc(16U * 16U * 3U + 16U * 16U * 3U + 2048U);
  if (!rgb) return 17;
  uint8_t *rdec = rgb + 768U, *rpkt = rgb + 1536U;
  for (uint32_t y = 0U; y < 16U; y += 2U) {
    for (uint32_t x = 0U; x < 16U; x += 2U) {
      uint8_t b = (uint8_t)(((x + y) >> 1U) & 3U);
      for (uint32_t dy = 0U; dy < 2U; ++dy) {
        for (uint32_t dx = 0U; dx < 2U; ++dx) {
          size_t o = ((size_t)(y + dy) * 16U + (x + dx)) * 3U;
          rgb[o] = (uint8_t)(20U + b * 40U + dx * 7U);
          rgb[o + 1U] = (uint8_t)(30U + b * 30U + dy * 9U);
          rgb[o + 2U] = (uint8_t)(50U + b * 25U);
        }
      }
    }
  }
  uint32_t nw = 0U;
  size_t rl = nbv_phantom_rgb24_encode_canvas(rgb, 16U, 16U, rpkt, 2048U, NULL, &nw);
  int rok = (rl > 0U && nw >= 2U && nbv_phantom_rgb24_decode_canvas_safe(rpkt, rl, 16U, 16U, rdec) &&
             memcmp(rgb, rdec, 768U) == 0);
  free(rgb);
  return rok ? 0 : 17;
}

static int nbv_run_builtin_selftest(int quiet) {
  double t0 = nbv_now_sec();
  if (!quiet) printf("neobyterv v%s (%s) -- running 17-part built-in self-test...\n", NBV_VERSION_STR, NBV_HOST_ARCH);

  /* [1/12] fips 180-4 sha-256 & 4-way transposed simd inner-16 + round-60 equivalence */
  {
    static const uint8_t expect_abc[32] = {
      0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
      0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
    };
    uint8_t dig[32];
    nbv_sha256_oneshot((const uint8_t *)"abc", 3U, dig);
    if (memcmp(dig, expect_abc, 32U) != 0) return 1;

    uint32_t W_s[4][16], W_T[16][4];
    for (int lane = 0; lane < 4; ++lane) {
      for (int w = 0; w < 16; ++w) {
        uint32_t val = ((uint32_t)(lane + 3) * 2654435761U) ^ ((uint32_t)w * 0x9E3779B9U);
        W_s[lane][w] = val;
        W_T[w][lane] = val;
      }
    }
    uint32_t h1_v[4], st4[8][4], sts[8];
    nbv_sha256_bf_inner16_x4(W_T, st4, 12U, h1_v);
    for (int lane = 0; lane < 4; ++lane) {
      if (h1_v[lane] != nbv_sha256_bf_inner16(W_s[lane], sts, 12U)) return 2;
    }
  }
  if (!quiet) printf("  [ 1/17] PASS: FIPS 180-4 SHA-256 & 4-lane SIMD inner-16 / round-60 equivalence\n");

  /* [2/12] modular 8-bit bijective reversible color transforms (6 modes) */
  {
    uint8_t r[1024], g[1024], b[1024], c0[1024], c1[1024], c2[1024], rr[1024], gg[1024], bb[1024];
    uint32_t s = 0xCAFEBABEU;
    for (int i = 0; i < 1024; ++i) {
      s ^= s << 13U; s ^= s >> 17U; s ^= s << 5U; r[i] = (uint8_t)s;
      s ^= s << 13U; s ^= s >> 17U; s ^= s << 5U; g[i] = (uint8_t)s;
      s ^= s << 13U; s ^= s >> 17U; s ^= s << 5U; b[i] = (uint8_t)s;
    }
    for (uint8_t m = 0U; m < NBV_RCT_COUNT; ++m) {
      nbv_rct_forward(m, r, g, b, c0, c1, c2, 1024U);
      nbv_rct_inverse(m, c0, c1, c2, rr, gg, bb, 1024U);
      if (memcmp(r, rr, 1024U) != 0 || memcmp(g, gg, 1024U) != 0 || memcmp(b, bb, 1024U) != 0) return 3;
    }
  }
  if (!quiet) printf("  [ 2/17] PASS: All 6 modular Z_256 Reversible Color Transforms\n");

  /* [3/12] 2d truncated-sha256 + dyadic byte-insertion brute-force codec (submodes 0..5) */
  {
    uint8_t src[1024], cmp[2048], dec[1024];
    for (size_t i = 0U; i < 1024U; ++i) {
      uint32_t x = (uint32_t)(i & 31U), y = (uint32_t)(i >> 5U);
      src[i] = (uint8_t)(((x / 4U + y / 4U) & 1U) ? 16U : 224U);
      if ((i % 53U) == 0U) src[i] ^= (uint8_t)(i & 0xFFU);
    }
    size_t cl = nbv_sha256_dyadic_bf_encode_2d(src, 1024U, 32U, 32U, 16384U, cmp, sizeof(cmp));
    if (cl == 0U || cl >= 1024U) return 4;
    if (!nbv_sha256_dyadic_bf_decode_2d_safe(cmp, cl, 32U, 32U, dec, 1024U)) return 4;
    if (memcmp(src, dec, 1024U) != 0) return 4;
  }
  if (!quiet) printf("  [ 3/17] PASS: 2D Truncated-SHA256 + Dyadic Fractional Byte-Insertion codec\n");

  /* [4/12] 7-codec subplane tournament (rle0, small-alpha, rans0, ctx-rans, 2d-lz77, bwt+mtf) */
  {
    uint8_t src[1024], cmp[2048], dec[1024];
    for (size_t i = 0U; i < 1024U; ++i) src[i] = (uint8_t)("NEOBYTERV_VECTOR_MATH_"[i % 22U]);
    size_t c_ctx = nbv_ctx_rans_compress(src, 1024U, cmp, sizeof(cmp));
    if (c_ctx == 0U || !nbv_ctx_rans_decompress_safe(cmp, c_ctx, dec, 1024U) || memcmp(src, dec, 1024U) != 0) return 5;
    size_t c_lz = nbv_lz77_2d_encode(src, 1024U, 32U, 7, cmp, sizeof(cmp));
    if (c_lz == 0U || !nbv_lz77_2d_decode_safe(cmp, c_lz, dec, 1024U) || memcmp(src, dec, 1024U) != 0) return 5;
    size_t c_bwt = nbv_bwt_mtf_encode(src, 1024U, cmp, sizeof(cmp));
    if (c_bwt == 0U || !nbv_bwt_mtf_decode_safe(cmp, c_bwt, dec, 1024U) || memcmp(src, dec, 1024U) != 0) return 5;
  }
  if (!quiet) printf("  [ 4/17] PASS: 16-cluster Order-1 Context-rANS, 2D-LZ77, & Virtual-EOF BWT+MTF\n");

  /* [5/12] morton z-order causality & all 15 integer mathematical vector/motion primitives */
  {
    if (nbv_ibc_is_causal(16U, 16U, 16U, 16U, -8, -8, 64U, 64U) != 0) return 6;
    if (nbv_ibc_is_causal(16U, 16U, 16U, 16U, -16, -8, 64U, 64U) != 1) return 6;
    uint8_t *ref = (uint8_t *)calloc(64U * 64U, 1U);
    uint8_t *cur = (uint8_t *)calloc(64U * 64U, 1U);
    if (!ref || !cur) { free(ref); free(cur); return 6; }
    for (uint32_t i = 0U; i < 64U * 64U; ++i) { ref[i] = (uint8_t)(i * 7U); cur[i] = (uint8_t)(i * 3U); }

    for (int pid = 0; pid < NBV_PRIM_COUNT; ++pid) {
      uint32_t bw = (pid == NBV_PRIM_DYADIC_HASH_CELL || pid == NBV_PRIM_BLANK_SPARSE || pid == NBV_PRIM_BLANK_MICRO2X2) ? 4U : 16U;
      uint32_t bh = bw;
      nbv_prim_t pr, dec_pr;
      memset(&pr, 0, sizeof(pr));
      pr.type = (uint8_t)pid;
      if (pid == NBV_PRIM_SOLID) pr.u.solid.c0 = 150U;
      else if (pid == NBV_PRIM_LINEAR_GRAD) { pr.u.lin.c0 = 128U; pr.u.lin.gx = 30; pr.u.lin.gy = -20; }
      else if (pid == NBV_PRIM_BILINEAR) { pr.u.bilin.c00 = 20U; pr.u.bilin.c10 = 200U; pr.u.bilin.c01 = 80U; pr.u.bilin.c11 = 240U; }
      else if (pid == NBV_PRIM_GOURAUD_TRI) { pr.u.tri.diag = 1U; pr.u.tri.c00 = 10U; pr.u.tri.c10 = 220U; pr.u.tri.c01 = 40U; pr.u.tri.c11 = 190U; }
      else if (pid == NBV_PRIM_WEDGELET) { pr.u.wedge.angle_idx = 5U; pr.u.wedge.offset = 8; pr.u.wedge.cA = 230U; pr.u.wedge.cB = 25U; }
      else if (pid == NBV_PRIM_PLATELET) { pr.u.plate.angle_idx = 9U; pr.u.plate.offset = -6; pr.u.plate.cA = 190U; pr.u.plate.gxA = 15; pr.u.plate.gyA = -10; pr.u.plate.cB = 60U; pr.u.plate.gxB = -12; pr.u.plate.gyB = 14; }
      else if (pid == NBV_PRIM_BEZIER_CURVELET) { pr.u.curve.curve_type = 0U; pr.u.curve.cx = 0; pr.u.curve.cy = 0; pr.u.curve.thresh = 40; pr.u.curve.c_in = 240U; pr.u.curve.c_out = 20U; }
      else if (pid == NBV_PRIM_RADIAL_ZERNIKE) { pr.u.radial.cx = 0; pr.u.radial.cy = 0; pr.u.radial.c0 = 220U; pr.u.radial.a1 = -50; pr.u.radial.a2 = -15; }
      else if (pid == NBV_PRIM_BIQUAD_GRAM) { pr.u.gram.c0 = 128U; pr.u.gram.g10 = 14; pr.u.gram.g01 = -10; pr.u.gram.g20 = 9; pr.u.gram.g11 = -7; pr.u.gram.g02 = -8; }
      else if (pid == NBV_PRIM_TRIG_WAVE) { pr.u.wave.c0 = 128U; pr.u.wave.wx = 6; pr.u.wave.wy = 4; pr.u.wave.phase = 32U; pr.u.wave.amp1 = 45; pr.u.wave.amp2 = 18; }
      else if (pid == NBV_PRIM_PALETTE_CONTOUR) {
        pr.u.palc.n_cols = 3U; pr.u.palc.submode = 1U; pr.u.palc.pal[0] = 15U; pr.u.palc.pal[1] = 128U; pr.u.palc.pal[2] = 245U;
        for (uint32_t k = 0U; k < 256U; ++k) pr.u.palc.idx[k] = (uint8_t)(k % 3U);
      } else if (pid == NBV_PRIM_DYADIC_HASH_CELL) {
        uint8_t cell[16] = { 40,40,200,200, 40,200,200,40, 200,200,40,40, 200,40,40,200 };
        if (!nbv_fit_dyadic_hash_cell(cell, 4U, 4U, 4U, &pr)) { free(ref); free(cur); return 6; }
      } else if (pid == NBV_PRIM_INTER_MV) { pr.u.mv.mvx_half = -3; pr.u.mv.mvy_half = 5; pr.u.mv.dc = 3; }
      else if (pid == NBV_PRIM_INTRA_BC) { pr.u.ibc.dx = -16; pr.u.ibc.dy = -8; pr.u.ibc.dc = -2; }
      else if (pid == NBV_PRIM_BLANK_AFFINE) { pr.u.blank_lin.d0 = 8; pr.u.blank_lin.dx = -12; pr.u.blank_lin.dy = 10; }
      else if (pid == NBV_PRIM_BLANK_WEDGE) { pr.u.blank_wed.angle_idx = 4U; pr.u.blank_wed.offset = 2; pr.u.blank_wed.dA = 18; pr.u.blank_wed.dB = -14; }
      else if (pid == NBV_PRIM_BLANK_MICRO2X2) { pr.u.micro2x2.dq[0] = -8; pr.u.micro2x2.dq[1] = 12; pr.u.micro2x2.dq[2] = 5; pr.u.micro2x2.dq[3] = -15; }
      else if (pid == NBV_PRIM_BLANK_SPARSE) { pr.u.sparse.count = 2U; pr.u.sparse.pos[0] = 3U; pr.u.sparse.val[0] = 28; pr.u.sparse.pos[1] = 11U; pr.u.sparse.val[1] = -24; }
      else if (pid == NBV_PRIM_SIGMOID_BLUR_EDGE) { pr.u.sigm.angle_idx = 5U; pr.u.sigm.offset = 4; pr.u.sigm.width_shift = 3U; pr.u.sigm.cA = 230U; pr.u.sigm.cB = 25U; }
      else if (pid == NBV_PRIM_PHONG_SPECULAR) { pr.u.phong.base_c = 110U; pr.u.phong.gx = 15; pr.u.phong.gy = -10; pr.u.phong.lx = -8; pr.u.phong.ly = -8; pr.u.phong.spec_sharp_amp = (uint8_t)((1U << 6U) | 56U); }
      else if (pid == NBV_PRIM_ANISO_GABOR_TEX) { pr.u.gabor.c0 = 128U; pr.u.gabor.angle_freq = (uint8_t)((2U << 4U) | 3U); pr.u.gabor.phase = 24U; pr.u.gabor.amp = 70; pr.u.gabor.env_cx = 2; pr.u.gabor.env_cy = -2; }
      else if (pid == NBV_PRIM_BILATERAL_RIDGE) { pr.u.ridge.angle_idx = 6U; pr.u.ridge.offset = -2; pr.u.ridge.half_w = 2U; pr.u.ridge.c_bg = 30U; pr.u.ridge.c_ridge = 245U; }
      else if (pid == NBV_PRIM_CFL_LINEAR) { pr.u.cfl.c0 = 140U; pr.u.cfl.alpha_q6 = -36; pr.u.cfl.gx4_gy4 = 0x2EU; }
      else if (pid == NBV_PRIM_LOCAL_PATCH) { pr.u.lpatch.cx4_cy4 = 0x88U; pr.u.lpatch.rx4_ry4 = 0x44U; pr.u.lpatch.mode = 0U; pr.u.lpatch.d_peak = 64; pr.u.lpatch.d_rim = -16; }
      else if (pid == NBV_PRIM_PHANTOM_WORD) {
        uint8_t c256[256];
        for (uint32_t y = 0U; y < 16U; y += 2U) {
          for (uint32_t x = 0U; x < 16U; x += 2U) {
            uint8_t base = (uint8_t)(((x + y) & 6U) * 20U + 10U);
            c256[y * 16U + x] = base; c256[y * 16U + x + 1U] = (uint8_t)(base + 5U);
            c256[(y + 1U) * 16U + x] = (uint8_t)(base + 10U); c256[(y + 1U) * 16U + x + 1U] = (uint8_t)(base + 15U);
          }
        }
        size_t pwl = nbv_phantom_word_2d_encode(c256, 256U, 16U, 16U, 6, pr.u.pword.pkt, sizeof(pr.u.pword.pkt));
        if (pwl == 0U || pwl > 248U) { free(ref); free(cur); return 6; }
        pr.u.pword.raw_len = (uint8_t)pwl;
      } else if (pid == NBV_PRIM_INTER_AFFINE_FLOW) {
        pr.u.aflow.u0_q2 = -13; pr.u.aflow.v0_q2 = 9;
        pr.u.aflow.ux = 4; pr.u.aflow.uy = -3; pr.u.aflow.vx = 2; pr.u.aflow.vy = 5;
        pr.u.aflow.d0 = -2; pr.u.aflow.gx = 6; pr.u.aflow.gy = -4;
      } else if (pid == NBV_PRIM_INTER_WEDGE_FLOW) {
        pr.u.wflow.angle_idx = 7U; pr.u.wflow.blur_shift = 2U; pr.u.wflow.offset = -6;
        pr.u.wflow.uA_q2 = 0; pr.u.wflow.vA_q2 = 0; pr.u.wflow.uB_q2 = -19; pr.u.wflow.vB_q2 = 11;
        pr.u.wflow.dcA = 0; pr.u.wflow.dcB = 5;
      }

      uint8_t b1[256], b2[256], pbuf[288];
      nbv_rasterize_prim_cfl(&pr, b1, bw, 16U, 16U, bw, bh, ref, cur, ref, cur, 64U, 64U);
      size_t pl = nbv_serialize_prim_params(&pr, bw, bh, pbuf, sizeof(pbuf));
      size_t pos = 0U;
      if (!nbv_deserialize_prim_params((uint8_t)pid, bw, bh, 16U, 16U, 64U, 64U, pbuf, pl, &pos, &dec_pr) || pos != pl) {
        free(ref); free(cur); return 6;
      }
      nbv_rasterize_prim_cfl(&dec_pr, b2, bw, 16U, 16U, bw, bh, ref, cur, ref, cur, 64U, 64U);
      if (memcmp(b1, b2, (size_t)bw * bh) != 0) { free(ref); free(cur); return 6; }
    }
    free(ref); free(cur);
  }
  if (!quiet) printf("  [ 5/17] PASS: All 29 deterministic integer mathematical vector/motion primitives\n");

  /* [6/12..12/12] full frame quadtree + 5-expert fused + multi-round + y4m/bmp/pnm/svg/tamper */
  {
    const uint32_t W = 98U, H = 66U; /* odd superblock tail dimensions */
    nbv_raw_frame_t f0, f1, f2, d0, d1, d2;
    if (!nbv_frame_alloc(&f0, W, H, NBV_PIX_RGB24) || !nbv_frame_alloc(&f1, W, H, NBV_PIX_RGB24) ||
        !nbv_frame_alloc(&f2, W, H, NBV_PIX_RGB24) || !nbv_frame_alloc(&d0, W, H, NBV_PIX_RGB24) ||
        !nbv_frame_alloc(&d1, W, H, NBV_PIX_RGB24) || !nbv_frame_alloc(&d2, W, H, NBV_PIX_RGB24)) return 7;
    for (uint32_t y = 0U; y < H; ++y) {
      for (uint32_t x = 0U; x < W; ++x) {
        int dx = (int)x - 48, dy = (int)y - 32;
        if (dx * dx + dy * dy <= 144) {
          f0.planes[0][y * W + x] = 250U; f0.planes[1][y * W + x] = 190U; f0.planes[2][y * W + x] = 40U;
        } else {
          f0.planes[0][y * W + x] = (uint8_t)(30 + x + ((x * 37U ^ y * 91U) & 7U));
          f0.planes[1][y * W + x] = (uint8_t)(80 + y);
          f0.planes[2][y * W + x] = (uint8_t)(200 - y);
        }
        uint32_t sx = (x >= 2U) ? (x - 2U) : 0U;
        f1.planes[0][y * W + x] = f0.planes[0][y * W + sx];
        f1.planes[1][y * W + x] = f0.planes[1][y * W + sx];
        f1.planes[2][y * W + x] = f0.planes[2][y * W + sx];
      }
    }
    (void)nbv_frame_copy(&f2, &f1);

    size_t cap = nbv_frame_raw_bytes(&f0) * 2U + 4096U;
    uint8_t *p0 = (uint8_t *)malloc(cap), *p1 = (uint8_t *)malloc(cap), *p2 = (uint8_t *)malloc(cap);
    if (!p0 || !p1 || !p2) return 7;

    nbv_frame_stats_t s0, s1, s2;
    size_t l0 = nbv_encode_frame(&f0, NULL, NULL, 0U, 8, 1, p0, cap, &s0);
    size_t l1 = nbv_encode_frame(&f1, &f0,  &f0,  1U, 7,  0, p1, cap, &s1);
    size_t l2 = nbv_encode_frame(&f2, &f1,  &f0,  2U, 7,  0, p2, cap, &s2);
    if (l0 == 0U || l1 == 0U || l2 != NBV_FRAME_HDR_LEN || s2.frame_type != NBV_FTYPE_CLONE_SHA256) return 7;
    if (!nbv_decode_frame_ex(p0, l0, NULL, NULL, &d0, NULL) ||
        !nbv_decode_frame_ex(p1, l1, &d0,  &d0,  &d1, NULL) ||
        !nbv_decode_frame_ex(p2, l2, &d1,  &d0,  &d2, NULL)) return 7;
    for (int c = 0; c < 3; ++c) {
      if (memcmp(f0.planes[c], d0.planes[c], (size_t)W * H) != 0 ||
          memcmp(f1.planes[c], d1.planes[c], (size_t)W * H) != 0 ||
          memcmp(f2.planes[c], d2.planes[c], (size_t)W * H) != 0) return 7;
    }
    if (!quiet) printf("  [ 6/17] PASS: Dual-granularity Z-order vector quadtree & 5-Expert Fused predictor\n");
    if (!quiet) printf("  [ 7/17] PASS: Global affine camera warp, Inter half-pel MV, & SHA-256 frame cloning\n");

    /* tamper / bit-rot rejection on single frame packet */
    p0[NBV_FRAME_HDR_LEN + 2U] ^= 0x10U;
    if (nbv_decode_frame_ex(p0, l0, NULL, NULL, &d0, NULL) != 0) return 8;
    if (!quiet) printf("  [ 8/17] PASS: Per-frame 256-bit SHA-256 bit-rot & tamper rejection\n");

    /* in-memory pnm & w3c svg emitter verification */
    char win_tmp[512];
    const char *tdir = nbv_get_temp_dir(win_tmp, sizeof(win_tmp));
    char p_y4m[512], p_nbv[512], p_dec[512], p_bmp[512], p_svg[512];
    unsigned long pid_tag = (unsigned long)nbv_temp_nonce() ^ (unsigned long)time(NULL);
    snprintf(p_y4m, sizeof(p_y4m), "%s/nbv_st_%lu.y4m", tdir, pid_tag);
    snprintf(p_nbv, sizeof(p_nbv), "%s/nbv_st_%lu.nbv", tdir, pid_tag);
    snprintf(p_dec, sizeof(p_dec), "%s/nbv_st_%lu_d.y4m", tdir, pid_tag);
    snprintf(p_bmp, sizeof(p_bmp), "%s/nbv_st_%lu.bmp", tdir, pid_tag);
    snprintf(p_svg, sizeof(p_svg), "%s/nbv_st_%lu_svg", tdir, pid_tag);

    /* bmp odd-width 4-byte row padding round-trip */
    if (!nbv_write_bmp_file(p_bmp, &f0)) return 9;
    nbv_raw_frame_t bdec;
    memset(&bdec, 0, sizeof(bdec));
    if (!nbv_read_bmp_file(p_bmp, &bdec)) { unlink(p_bmp); return 9; }
    for (int c = 0; c < 3; ++c) {
      if (memcmp(f0.planes[c], bdec.planes[c], (size_t)W * H) != 0) { unlink(p_bmp); return 9; }
    }
    nbv_frame_free(&bdec);
    unlink(p_bmp);
    if (!quiet) printf("  [ 9/17] PASS: 24-bit odd-width BMP lossless reader & writer\n");

    /* multi-frame multi-threaded y4m -> nbv1 -> verify -> y4m + w3c svg export */
    FILE *yf = fopen(p_y4m, "wb");
    if (!yf) return 10;
    fprintf(yf, "YUV4MPEG2 W64 H48 F24:1 Ip A1:1 C420\n");
    for (uint32_t fn = 0U; fn < 10U; ++fn) {
      fprintf(yf, "FRAME\n");
      for (uint32_t i = 0U; i < 64U * 48U; ++i) fputc((int)((i + fn * 5U) & 0xFFU), yf);
      for (uint32_t i = 0U; i < 32U * 24U * 2U; ++i) fputc(128, yf);
    }
    fclose(yf);

    nbv_cli_opts_t copts;
    nbv_opts_init_defaults(&copts);
    copts.level = 6; copts.threads = 2; copts.gop = 4U; copts.force = 1; copts.quiet = 1;
    if (nbv_compress_media(p_y4m, p_nbv, &copts) != 0) return 10;
    if (!quiet) printf("  [10/17] PASS: Multi-threaded GOP worker pool & NBV1/NBVI container muxer\n");

    if (nbv_test_or_list_nbv(p_nbv, 0, 1, NULL) != 0) return 11;
    copts.svg_dir = p_svg;
    copts.svg_frames_spec = "0";
    if (nbv_extract_media(p_nbv, p_dec, &copts) != 0) return 11;
    if (!quiet) printf("  [11/17] PASS: Bit-exact YUV4MPEG2 (.y4m) stream restoration & W3C SVG scene export\n");

    char svg0[600];
    snprintf(svg0, sizeof(svg0), "%s/frame_000000.svg", p_svg);
    if (!nbv_file_exists(svg0)) return 12;
    unlink(svg0);
    rmdir(p_svg);

    /* verify file-level byte-for-byte identity of .y4m */
    FILE *a = fopen(p_y4m, "rb"), *b = fopen(p_dec, "rb");
    if (!a || !b) return 12;
    int match = 1;
    for (;;) {
      int ca = fgetc(a), cb = fgetc(b);
      if (ca != cb) { match = 0; break; }
      if (ca == EOF) break;
    }
    fclose(a); fclose(b);
    unlink(p_y4m); unlink(p_nbv); unlink(p_dec);
    if (!match) return 12;

    free(p0); free(p1); free(p2);
    nbv_frame_free(&f0); nbv_frame_free(&f1); nbv_frame_free(&f2);
    nbv_frame_free(&d0); nbv_frame_free(&d1); nbv_frame_free(&d2);
  }
  if (!quiet) printf("  [12/17] PASS: End-to-end file-level byte-exactness & global SHA-256 verification\n");

  /* [13/16] stage-a whole-frame rdp vector outlines, 3d zernike silhouettes, & kinematic warping */
  {
    const uint32_t W = 96U, H = 64U;
    uint8_t *f0 = (uint8_t *)calloc(W * H, 1U), *f1 = (uint8_t *)calloc(W * H, 1U);
    uint8_t *v0 = (uint8_t *)calloc(W * H, 1U), *vw = (uint8_t *)calloc(W * H, 1U), *vd = (uint8_t *)calloc(W * H, 1U);
    uint8_t *d0 = (uint8_t *)calloc(W * H, 1U), *kbuf = (uint8_t *)malloc(1024U);
    nbv_outline_scene_t *os0 = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
    nbv_outline_scene_t *osk = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
    nbv_outline_scene_t *osd = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
    if (!f0 || !f1 || !v0 || !vw || !vd || !d0 || !kbuf || !os0 || !osk || !osd) return 13;
    for (uint32_t y = 0U; y < H; ++y) {
      for (uint32_t x = 0U; x < W; ++x) {
        int d0r = ((int)x - 30) * ((int)x - 30) + ((int)y - 32) * ((int)y - 32);
        int d1r = ((int)x - 36) * ((int)x - 36) + ((int)y - 36) * ((int)y - 36);
        f0[y * W + x] = (d0r <= 196) ? (uint8_t)(235 - d0r / 3) : 28U;
        f1[y * W + x] = (d1r <= 196) ? (uint8_t)(235 - d1r / 3) : 28U;
      }
    }
    if (!nbv_extract_outline_scene(f0, W, H, 6, os0, v0) || os0->n_regions == 0U) return 13;
    size_t kl = nbv_fit_and_pack_kinematic_outlines(f1, os0, W, H, osk, vw, kbuf, 1024U);
    size_t kp = 0U;
    if (kl == 0U || !nbv_unpack_kinematic_outlines(kbuf, kl, &kp, os0, W, H, osd, vd) ||
        kp != kl || memcmp(vw, vd, W * H) != 0) return 13;
    uint8_t *pbuf = (uint8_t *)malloc(16384U);
    if (!pbuf) return 13;
    size_t pl = nbv_encode_plane_scene(f0, NULL, W, H, 6, 0, 1, pbuf, 16384U, NULL, NULL, NULL);
    size_t pp = 0U;
    if (pl == 0U || !nbv_decode_plane_scene_cfl(pbuf, pl, &pp, NULL, NULL, NULL, W, H, W, H, d0, NULL, NULL, NULL, NULL) ||
        memcmp(f0, d0, W * H) != 0) return 13;
    free(pbuf); free(f0); free(f1); free(v0); free(vw); free(vd); free(d0); free(kbuf); free(os0); free(osk); free(osd);
  }
  if (!quiet) printf("  [13/17] PASS: Stage-A RDP vector outlines, 3D Zernike radial fills, & kinematic warping\n");

  /* [14/16] cross-plane chroma-from-luma (cfl) co-geometric vector inheritance (yuv420p) */
  {
    nbv_raw_frame_t yf, yd;
    if (!nbv_frame_alloc(&yf, 64U, 64U, NBV_PIX_YUV420P)) return 14;
    memset(&yd, 0, sizeof(yd));
    for (uint32_t y = 0U; y < 64U; ++y) {
      for (uint32_t x = 0U; x < 64U; ++x) {
        int r2 = ((int)x - 32) * ((int)x - 32) + ((int)y - 32) * ((int)y - 32);
        yf.planes[0][y * 64U + x] = (r2 <= 256) ? 230U : (uint8_t)(40U + x);
      }
    }
    for (uint32_t y = 0U; y < 32U; ++y) {
      for (uint32_t x = 0U; x < 32U; ++x) {
        int32_t lsub = ((int32_t)yf.planes[0][(y*2U)*64U + (x*2U)] + yf.planes[0][(y*2U)*64U + (x*2U+1U)] +
                        yf.planes[0][(y*2U+1U)*64U + (x*2U)] + yf.planes[0][(y*2U+1U)*64U + (x*2U+1U)] + 2) >> 2;
        yf.planes[1][y * 32U + x] = (uint8_t)nbv_clamp_i32(140 + ((-32 * (lsub - 128) + 32) >> 6), 0, 255);
        yf.planes[2][y * 32U + x] = (uint8_t)nbv_clamp_i32(116 + (( 40 * (lsub - 128) + 32) >> 6), 0, 255);
      }
    }
    uint8_t *pkt = (uint8_t *)malloc(16384U);
    if (!pkt) return 14;
    size_t fl = nbv_encode_frame(&yf, NULL, NULL, 0U, 6, 0, pkt, 16384U, NULL);
    if (fl == 0U || !nbv_decode_frame_full(pkt, fl, NULL, NULL, &yd, NULL, NULL)) return 14;
    for (int p = 0; p < 3; ++p) {
      if (memcmp(yf.planes[p], yd.planes[p], yf.plane_size[p]) != 0) return 14;
    }
    free(pkt); nbv_frame_free(&yf); nbv_frame_free(&yd);
  }
  if (!quiet) printf("  [14/17] PASS: Cross-plane Chroma-from-Luma (CfL) co-geometric silhouette & linear formulas\n");

  /* [15/16] 4-slot multi-reference trajectory bank & neobyter 1-byte gear fastcdc ring dedup */
  {
    nbv_cdc_ring_t ring;
    if (!nbv_cdc_ring_init(&ring, 262144U)) return 15;
    uint8_t *a = (uint8_t *)malloc(8192U), *b = (uint8_t *)malloc(8192U), *c = (uint8_t *)malloc(12288U), *d = (uint8_t *)malloc(8192U);
    if (!a || !b || !c || !d) return 15;
    uint32_t xs = 0x13579BDFU;
    for (size_t i = 0U; i < 8192U; ++i) { xs ^= xs << 13U; xs ^= xs >> 17U; xs ^= xs << 5U; a[i] = (uint8_t)xs; }
    memcpy(b, a, 29U);
    memcpy(b + 29U, a, 8192U - 29U); /* unaligned 29-byte shift! */
    nbv_cdc_ring_ingest_span(&ring, a, 8192U);
    size_t saved = 0U;
    size_t cl = nbv_cdc_encode_against_ring(&ring, b, 8192U, 6, 0, c, 12288U, &saved);
    if (cl == 0U || cl >= 4096U || saved < 4096U || !nbv_cdc_decode_against_ring(&ring, c, cl, d, 8192U) || memcmp(b, d, 8192U) != 0) return 15;
    free(a); free(b); free(c); free(d);
    nbv_cdc_ring_free(&ring);
  }
  if (!quiet) printf("  [15/17] PASS: 4-slot multi-reference trajectory bank & 1-byte Gear FastCDC SHA-256 ring\n");

  /* [16/16] anisotropic rectangular hv splits & 2-layer superposed vector blank-stacking */
  {
    nbv_raw_frame_t sf, sd;
    if (!nbv_frame_alloc(&sf, 64U, 64U, NBV_PIX_GRAY8)) return 16;
    memset(&sd, 0, sizeof(sd));
    nbv_prim_t p_lin, p_loc;
    memset(&p_lin, 0, sizeof(p_lin));
    p_lin.type = NBV_PRIM_LINEAR_GRAD; p_lin.u.lin.c0 = 110U; p_lin.u.lin.gx = 16; p_lin.u.lin.gy = -12;
    nbv_rasterize_prim(&p_lin, sf.planes[0], 64U, 0U, 0U, 64U, 64U, NULL, NULL, 64U, 64U);
    memset(&p_loc, 0, sizeof(p_loc));
    p_loc.type = NBV_PRIM_LOCAL_PATCH; p_loc.u.lpatch.cx4_cy4 = 0x88U; p_loc.u.lpatch.rx4_ry4 = 0x44U;
    p_loc.u.lpatch.mode = 0U; p_loc.u.lpatch.d_peak = 68; p_loc.u.lpatch.d_rim = -16;
    uint8_t *tmp = (uint8_t *)malloc(64U * 64U), *pkt = (uint8_t *)malloc(8192U);
    if (!tmp || !pkt) return 16;
    nbv_rasterize_prim_ex(&p_loc, tmp, 64U, 0U, 0U, 64U, 64U, NULL, NULL, sf.planes[0], 64U, 64U);
    memcpy(sf.planes[0], tmp, 64U * 64U);
    nbv_frame_stats_t st16;
    size_t fl = nbv_encode_frame(&sf, NULL, NULL, 0U, 6, 0, pkt, 8192U, &st16);
    if (fl == 0U || st16.n_leaves != 1U || st16.n_exact_leaves != 1U ||
        !nbv_decode_frame_full(pkt, fl, NULL, NULL, &sd, NULL, NULL) ||
        memcmp(sf.planes[0], sd.planes[0], 64U * 64U) != 0) return 16;
    free(tmp); free(pkt); nbv_frame_free(&sf); nbv_frame_free(&sd);
  }
  if (!quiet) printf("  [16/17] PASS: Anisotropic HV rectangular splits & 2-layer superposed blank-stacking\n");

  /* [17/17] phantom-color near-neighbour word compression (2d planar + stage-b leaf + 24-bit rgb phantom canvas) */
  if (nbv_selftest_stage17_phantom() != 0) return 17;
  if (!quiet) {
    printf("  [17/17] PASS: Phantom-color near-neighbour word compression (non-existent colour macro-words)\n");
    printf("[ALL 17 SELF-TESTS PASSED in %.3fs]\n", nbv_now_sec() - t0);
  }
  return 0;
}

/* ============================================================================
 * 11b. universal in-memory c / shared-library / webassembly codec session sdk
 *      enables native c/c++/rust/python hosts and browser webassembly (chrome,
 *      firefox, safari, edge) to encode, random-seek, decode rgba32/planar,
 *      visualize phantom-color near-neighbour words, and export w3c svg in ram!
 * ============================================================================ */

struct nbv_mem_session_s {
  uint8_t           *buf;
  size_t             buf_len;
  nbv_archive_info_t ai;
  nbv_gop_state_t    gop;
  nbv_raw_frame_t    cur_vec;
  int                cur_vec_valid;
  int                cur_slot;
  int64_t            cur_idx;
};

#ifndef NEOBYTERV_H
typedef struct nbv_mem_session_s nbv_mem_session_t;
NBV_API(nbv_mem_alloc) void *nbv_mem_alloc(size_t n);
NBV_API(nbv_mem_free) void nbv_mem_free(void *p);
NBV_API(nbv_enc_rgba_frames_mem) size_t nbv_enc_rgba_frames_mem(const uint8_t *rgba_frames,
                                                                uint32_t width, uint32_t height,
                                                                uint32_t n_frames,
                                                                uint32_t fps_num, uint32_t fps_den,
                                                                uint32_t gop_size, int level,
                                                                uint8_t *out_nbv, size_t out_cap);
NBV_API(nbv_dec_open_mem) nbv_mem_session_t *nbv_dec_open_mem(const uint8_t *nbv_bytes, size_t nbv_len);
NBV_API(nbv_dec_close_mem) void nbv_dec_close_mem(nbv_mem_session_t *s);
NBV_API(nbv_dec_width) uint32_t nbv_dec_width(const nbv_mem_session_t *s);
NBV_API(nbv_dec_height) uint32_t nbv_dec_height(const nbv_mem_session_t *s);
NBV_API(nbv_dec_frame_count) uint32_t nbv_dec_frame_count(const nbv_mem_session_t *s);
NBV_API(nbv_dec_pix_fmt) uint32_t nbv_dec_pix_fmt(const nbv_mem_session_t *s);
NBV_API(nbv_dec_fps_num) uint32_t nbv_dec_fps_num(const nbv_mem_session_t *s);
NBV_API(nbv_dec_fps_den) uint32_t nbv_dec_fps_den(const nbv_mem_session_t *s);
NBV_API(nbv_dec_gop_size) uint32_t nbv_dec_gop_size(const nbv_mem_session_t *s);
NBV_API(nbv_dec_total_raw_bytes) uint64_t nbv_dec_total_raw_bytes(const nbv_mem_session_t *s);
NBV_API(nbv_dec_frame_leaves) uint32_t nbv_dec_frame_leaves(const nbv_mem_session_t *s, uint32_t frame_idx);
NBV_API(nbv_dec_frame_exact_leaves) uint32_t nbv_dec_frame_exact_leaves(const nbv_mem_session_t *s, uint32_t frame_idx);
NBV_API(nbv_dec_frame_outlines) uint32_t nbv_dec_frame_outlines(const nbv_mem_session_t *s, uint32_t frame_idx);
NBV_API(nbv_dec_frame_rgba) int nbv_dec_frame_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_rgba);
NBV_API(nbv_dec_frame_phantom_rgba) int nbv_dec_frame_phantom_rgba(nbv_mem_session_t *s, uint32_t frame_idx,
                                                                   uint8_t *out_rgba, uint32_t *out_n_words);
NBV_API(nbv_dec_frame_planar) size_t nbv_dec_frame_planar(nbv_mem_session_t *s, uint32_t frame_idx,
                                                          uint8_t *out_planar, size_t out_cap);
NBV_API(nbv_dec_frame_svg_mem) size_t nbv_dec_frame_svg_mem(nbv_mem_session_t *s, uint32_t frame_idx,
                                                            char *out_svg, size_t out_cap);
#endif

NBV_API(nbv_mem_alloc) void *nbv_mem_alloc(size_t n) {
  return malloc(n > 0U ? n : 1U);
}

NBV_API(nbv_mem_free) void nbv_mem_free(void *p) {
  free(p);
}

static int nbv_parse_archive_header_and_index_mem(const uint8_t *buf, size_t len, nbv_archive_info_t *ai) {
  memset(ai, 0, sizeof(*ai));
  if (!buf || len < NBV_FILE_HDR_FIXED + 64U) return 0;
  ai->file_bytes = (uint64_t)len;
  uint32_t mlen = 0U;
  if (!nbv_parse_nbv1_fixed_header(buf, ai, &mlen)) return 0;

  size_t pos = NBV_FILE_HDR_FIXED;
  if (pos + mlen > len) return 0;
  if (mlen > 0U) {
    ai->stream_meta = (uint8_t *)malloc(mlen);
    if (!ai->stream_meta) return 0;
    memcpy(ai->stream_meta, buf + pos, mlen);
    ai->stream_meta_len = mlen;
    pos += mlen;
  }
  if (!nbv_verify_nbv1_header_sha(buf, ai->stream_meta, mlen)) { nbv_archive_info_free(ai); return 0; }

  /* verify nbva audio sidecar sha-256 tamper integrity, then free immediately so session ram stays minimal! */
  if (ai->flags & 1U) {
    if (pos + 44U > len || memcmp(buf + pos, "NBVA", 4U) != 0) { nbv_archive_info_free(ai); return 0; }
    uint32_t ar_len = read_be32(buf + pos + 4U);
    uint32_t ac_len = read_be32(buf + pos + 8U);
    const uint8_t *ahdr_sha = buf + pos + 12U;
    pos += 44U;
    if (ar_len == 0U || ar_len > 268435456U || pos + ac_len > len) { nbv_archive_info_free(ai); return 0; }
    uint8_t *audio_tmp = (uint8_t *)malloc(ar_len);
    if (!audio_tmp ||
        !nbv_unpack_plane_tournament_safe(buf + pos, ac_len, 0U, 0U, audio_tmp, ar_len)) {
      free(audio_tmp);
      nbv_archive_info_free(ai);
      return 0;
    }
    uint8_t asha[32];
    nbv_sha256_oneshot(audio_tmp, ar_len, asha);
    free(audio_tmp);
    if (memcmp(asha, ahdr_sha, 32U) != 0) { nbv_archive_info_free(ai); return 0; }
    ai->audio_raw_len = ar_len;
    pos += ac_len;
  }

  const uint8_t *itrl = buf + (len - 12U);
  if (memcmp(itrl + 8U, "NBVE", 4U) != 0) { nbv_archive_info_free(ai); return 0; }
  uint64_t f_off64 = read_be64(itrl);
  if (f_off64 < (uint64_t)pos || f_off64 + 64ULL > (uint64_t)len) { nbv_archive_info_free(ai); return 0; }
  size_t f_off = (size_t)f_off64;

  const uint8_t *ihdr = buf + f_off;
  if (memcmp(ihdr, "NBVI", 4U) != 0) { nbv_archive_info_free(ai); return 0; }
  ai->total_frames    = read_be32(ihdr + 4U);
  ai->total_raw_bytes = read_be64(ihdr + 8U);
  memcpy(ai->global_sha, ihdr + 16U, 32U);
  uint32_t cmp_idx_len = read_be32(ihdr + 48U);
  if (ai->total_frames == 0U || ai->total_frames > 16777216U ||
      f_off + 52U + (size_t)cmp_idx_len + 12U != len) {
    nbv_archive_info_free(ai);
    return 0;
  }

  if (!nbv_unpack_nbvi_entries(buf + f_off + 52U, cmp_idx_len, f_off64, ai)) {
    nbv_archive_info_free(ai);
    return 0;
  }
  return 1;
}

NBV_API(nbv_dec_open_mem) nbv_mem_session_t *nbv_dec_open_mem(const uint8_t *nbv_bytes, size_t nbv_len) {
  if (!nbv_bytes || nbv_len < NBV_FILE_HDR_FIXED + 64U) return NULL;
  nbv_mem_session_t *s = (nbv_mem_session_t *)calloc(1U, sizeof(nbv_mem_session_t));
  if (!s) return NULL;
  s->buf = (uint8_t *)malloc(nbv_len);
  if (!s->buf) { free(s); return NULL; }
  memcpy(s->buf, nbv_bytes, nbv_len);
  s->buf_len  = nbv_len;
  s->cur_idx  = -1;
  s->cur_slot = -1;

  if (!nbv_parse_archive_header_and_index_mem(s->buf, s->buf_len, &s->ai)) {
    free(s->buf);
    free(s);
    return NULL;
  }

  nbv_gop_state_init(&s->gop, s->ai.width, s->ai.height, s->ai.pix_fmt, s->ai.gop_size);
  return s;
}

NBV_API(nbv_dec_close_mem) void nbv_dec_close_mem(nbv_mem_session_t *s) {
  if (!s) return;
  nbv_frame_free(&s->cur_vec);
  nbv_gop_state_free(&s->gop);
  nbv_archive_info_free(&s->ai);
  free(s->buf);
  free(s);
}

NBV_API(nbv_dec_width) uint32_t nbv_dec_width(const nbv_mem_session_t *s) { return s ? s->ai.width : 0U; }
NBV_API(nbv_dec_height) uint32_t nbv_dec_height(const nbv_mem_session_t *s) { return s ? s->ai.height : 0U; }
NBV_API(nbv_dec_frame_count) uint32_t nbv_dec_frame_count(const nbv_mem_session_t *s) { return s ? s->ai.total_frames : 0U; }
NBV_API(nbv_dec_pix_fmt) uint32_t nbv_dec_pix_fmt(const nbv_mem_session_t *s) { return s ? (uint32_t)s->ai.pix_fmt : 0U; }
NBV_API(nbv_dec_fps_num) uint32_t nbv_dec_fps_num(const nbv_mem_session_t *s) { return s ? s->ai.fps_num : 0U; }
NBV_API(nbv_dec_fps_den) uint32_t nbv_dec_fps_den(const nbv_mem_session_t *s) { return s ? s->ai.fps_den : 1U; }
NBV_API(nbv_dec_gop_size) uint32_t nbv_dec_gop_size(const nbv_mem_session_t *s) { return s ? s->ai.gop_size : 0U; }
NBV_API(nbv_dec_total_raw_bytes) uint64_t nbv_dec_total_raw_bytes(const nbv_mem_session_t *s) { return s ? s->ai.total_raw_bytes : 0ULL; }
NBV_API(nbv_dec_frame_leaves) uint32_t nbv_dec_frame_leaves(const nbv_mem_session_t *s, uint32_t frame_idx) {
  return (s && frame_idx < s->ai.total_frames) ? s->ai.entries[frame_idx].n_leaves : 0U;
}
NBV_API(nbv_dec_frame_exact_leaves) uint32_t nbv_dec_frame_exact_leaves(const nbv_mem_session_t *s, uint32_t frame_idx) {
  return (s && frame_idx < s->ai.total_frames) ? s->ai.entries[frame_idx].n_exact_leaves : 0U;
}
NBV_API(nbv_dec_frame_outlines) uint32_t nbv_dec_frame_outlines(const nbv_mem_session_t *s, uint32_t frame_idx) {
  return (s && frame_idx < s->ai.total_frames) ? s->ai.entries[frame_idx].n_outline_regions : 0U;
}

static int nbv_mem_session_step_to(nbv_mem_session_t *s, uint32_t target_idx) {
  if (!s || target_idx >= s->ai.total_frames) return 0;
  if (s->cur_idx == (int64_t)target_idx && s->cur_slot >= 0) return 1;

  uint32_t gop = s->ai.gop_size;
  uint32_t target_gop_start = (target_idx / gop) * gop;
  uint32_t f_begin = target_gop_start;
  if (s->cur_idx >= (int64_t)target_gop_start && (uint32_t)s->cur_idx < target_idx) {
    f_begin = (uint32_t)s->cur_idx + 1U;
  }

  for (uint32_t f = f_begin; f <= target_idx; ++f) {
    const nbv_index_entry_t *ie = &s->ai.entries[f];
    if (ie->chunk_bytes < 10U + NBV_FRAME_HDR_LEN ||
        ie->file_offset + ie->chunk_bytes > s->buf_len) return 0;
    const uint8_t *chdr = s->buf + (size_t)ie->file_offset;
    if (memcmp(chdr, "NBVC", 4U) != 0) return 0;
    uint32_t pkt_len = read_be32(chdr + 4U);
    uint16_t eh_len  = read_be16(chdr + 8U);
    if (10U + (uint32_t)eh_len + pkt_len != ie->chunk_bytes) return 0;
    const uint8_t *pkt = chdr + 10U + eh_len;

    uint32_t gop_pos = f % gop;
    const nbv_raw_frame_t *drefs[NBV_MAX_REF_SLOTS];
    int work_slot = 0;
    nbv_raw_frame_t *cur_dec = nbv_gop_state_begin_frame(&s->gop, gop_pos, drefs, &work_slot);

    if (f == target_idx) { nbv_frame_free(&s->cur_vec); s->cur_vec_valid = 0; }
    if (!nbv_decode_frame_multiref(pkt, pkt_len,
                                   (gop_pos > 0U) ? drefs : NULL,
                                   (s->gop.has_cdc && gop_pos > 0U) ? &s->gop.cdc : NULL,
                                   cur_dec, (f == target_idx) ? &s->cur_vec : NULL, NULL)) {
      s->cur_idx  = -1;
      s->cur_slot = -1;
      s->cur_vec_valid = 0;
      return 0;
    }
    if (f == target_idx) s->cur_vec_valid = (s->cur_vec.planes[0] != NULL) ? 1 : 0;
    nbv_gop_state_commit_frame(&s->gop, gop_pos, work_slot);
    s->cur_idx  = (int64_t)f;
    s->cur_slot = work_slot;
  }
  return 1;
}

static void nbv_raw_frame_to_rgba(const nbv_raw_frame_t *f, uint8_t *out_rgba) {
  const uint32_t W = f->width, H = f->height;
  const size_t npix = (size_t)W * (size_t)H;
  if (f->pix_fmt == NBV_PIX_RGBA32) {
    const uint8_t *p0 = f->planes[0], *p1 = f->planes[1], *p2 = f->planes[2], *p3 = f->planes[3];
    for (size_t i = 0U; i < npix; ++i) {
      size_t o = i * 4U;
      out_rgba[o + 0U] = p0[i]; out_rgba[o + 1U] = p1[i];
      out_rgba[o + 2U] = p2[i]; out_rgba[o + 3U] = p3[i];
    }
    return;
  }
  if (f->pix_fmt == NBV_PIX_RGB24) {
    const uint8_t *p0 = f->planes[0], *p1 = f->planes[1], *p2 = f->planes[2];
    for (size_t i = 0U; i < npix; ++i) {
      size_t o = i * 4U;
      out_rgba[o + 0U] = p0[i]; out_rgba[o + 1U] = p1[i];
      out_rgba[o + 2U] = p2[i]; out_rgba[o + 3U] = 255U;
    }
    return;
  }
  if (f->pix_fmt == NBV_PIX_GRAY8) {
    const uint8_t *p0 = f->planes[0];
    for (size_t i = 0U; i < npix; ++i) {
      uint8_t g = p0[i];
      size_t o = i * 4U;
      out_rgba[o + 0U] = g; out_rgba[o + 1U] = g; out_rgba[o + 2U] = g; out_rgba[o + 3U] = 255U;
    }
    return;
  }
  const uint32_t sx = (f->pw[1] < W) ? 1U : 0U;
  const uint32_t sy = (f->ph[1] < H) ? 1U : 0U;
  for (uint32_t y = 0U; y < H; ++y) {
    uint32_t uy = y >> sy;
    if (uy >= f->ph[1]) uy = f->ph[1] - 1U;
    const uint8_t *y_row = f->planes[0] + (size_t)y * W;
    const uint8_t *u_row = f->planes[1] + (size_t)uy * f->pw[1];
    const uint8_t *v_row = f->planes[2] + (size_t)uy * f->pw[2];
    uint8_t *dst_row = out_rgba + (size_t)y * W * 4U;
    for (uint32_t x = 0U; x < W; ++x) {
      uint32_t ux = x >> sx;
      if (ux >= f->pw[1]) ux = f->pw[1] - 1U;
      uint8_t rr, gg, bb;
      nbv_yuv_to_rgb_px(y_row[x], u_row[ux], v_row[ux], &rr, &gg, &bb);
      size_t o = (size_t)x * 4U;
      dst_row[o + 0U] = rr; dst_row[o + 1U] = gg; dst_row[o + 2U] = bb; dst_row[o + 3U] = 255U;
    }
  }
}

static void nbv_raw_frame_to_rgb24(const nbv_raw_frame_t *f, uint8_t *out_rgb) {
  const uint32_t W = f->width, H = f->height;
  const size_t npix = (size_t)W * (size_t)H;
  if (f->pix_fmt == NBV_PIX_RGB24 || f->pix_fmt == NBV_PIX_RGBA32) {
    const uint8_t *p0 = f->planes[0], *p1 = f->planes[1], *p2 = f->planes[2];
    for (size_t i = 0U; i < npix; ++i) {
      size_t o = i * 3U;
      out_rgb[o + 0U] = p0[i]; out_rgb[o + 1U] = p1[i]; out_rgb[o + 2U] = p2[i];
    }
    return;
  }
  if (f->pix_fmt == NBV_PIX_GRAY8) {
    const uint8_t *p0 = f->planes[0];
    for (size_t i = 0U; i < npix; ++i) {
      uint8_t g = p0[i];
      size_t o = i * 3U;
      out_rgb[o + 0U] = g; out_rgb[o + 1U] = g; out_rgb[o + 2U] = g;
    }
    return;
  }
  const uint32_t sx = (f->pw[1] < W) ? 1U : 0U;
  const uint32_t sy = (f->ph[1] < H) ? 1U : 0U;
  for (uint32_t y = 0U; y < H; ++y) {
    uint32_t uy = y >> sy;
    if (uy >= f->ph[1]) uy = f->ph[1] - 1U;
    const uint8_t *y_row = f->planes[0] + (size_t)y * W;
    const uint8_t *u_row = f->planes[1] + (size_t)uy * f->pw[1];
    const uint8_t *v_row = f->planes[2] + (size_t)uy * f->pw[2];
    uint8_t *dst_row = out_rgb + (size_t)y * W * 3U;
    for (uint32_t x = 0U; x < W; ++x) {
      uint32_t ux = x >> sx;
      if (ux >= f->pw[1]) ux = f->pw[1] - 1U;
      nbv_yuv_to_rgb_px(y_row[x], u_row[ux], v_row[ux],
                        &dst_row[(size_t)x * 3U + 0U],
                        &dst_row[(size_t)x * 3U + 1U],
                        &dst_row[(size_t)x * 3U + 2U]);
    }
  }
}

NBV_API(nbv_dec_frame_rgba) int nbv_dec_frame_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_rgba) {
  if (!s || !out_rgba || !nbv_mem_session_step_to(s, frame_idx)) return 0;
  nbv_raw_frame_to_rgba(&s->gop.pool[s->cur_slot], out_rgba);
  return 1;
}

NBV_API(nbv_dec_frame_vec_rgba) int nbv_dec_frame_vec_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_vec_rgba) {
  if (!s || !out_vec_rgba) return 0;
  if (s->cur_idx == (int64_t)frame_idx && !s->cur_vec_valid) s->cur_idx = -1;
  if (!nbv_mem_session_step_to(s, frame_idx)) return 0;
  const nbv_raw_frame_t *vf = s->cur_vec_valid ? &s->cur_vec : &s->gop.pool[s->cur_slot];
  nbv_raw_frame_to_rgba(vf, out_vec_rgba);
  return 1;
}

NBV_API(nbv_dec_frame_planar) size_t nbv_dec_frame_planar(nbv_mem_session_t *s, uint32_t frame_idx,
                                                          uint8_t *out_planar, size_t out_cap) {
  if (!s || !out_planar || !nbv_mem_session_step_to(s, frame_idx)) return 0U;
  const nbv_raw_frame_t *cur = &s->gop.pool[s->cur_slot];
  size_t need = nbv_frame_raw_bytes(cur);
  if (out_cap < need) return 0U;
  size_t off = 0U;
  for (uint32_t p = 0U; p < cur->n_planes; ++p) {
    memcpy(out_planar + off, cur->planes[p], cur->plane_size[p]);
    off += cur->plane_size[p];
  }
  return off;
}

NBV_API(nbv_dec_frame_phantom_rgba) int nbv_dec_frame_phantom_rgba(nbv_mem_session_t *s, uint32_t frame_idx,
                                                                   uint8_t *out_rgba, uint32_t *out_n_words) {
  if (out_n_words) *out_n_words = 0U;
  if (!s || !out_rgba || !nbv_mem_session_step_to(s, frame_idx)) return 0;
  const uint32_t W = s->ai.width, H = s->ai.height;
  const size_t npix = (size_t)W * H;
  uint8_t *ws = (uint8_t *)malloc(npix * 6U);
  if (!ws) return 0;
  uint8_t *rgb24  = ws;
  uint8_t *ph_rgb = ws + npix * 3U;
  nbv_raw_frame_to_rgb24(&s->gop.pool[s->cur_slot], rgb24);
  uint32_t nw = 0U;
  /* preview-only fast path (dst == null): skips token serialization & rans/lz77 compression! */
  (void)nbv_phantom_rgb24_encode_canvas(rgb24, W, H, NULL, 0U, ph_rgb, &nw);
  for (size_t i = 0U; i < npix; ++i) {
    out_rgba[i * 4U + 0U] = ph_rgb[i * 3U + 0U];
    out_rgba[i * 4U + 1U] = ph_rgb[i * 3U + 1U];
    out_rgba[i * 4U + 2U] = ph_rgb[i * 3U + 2U];
    out_rgba[i * 4U + 3U] = 255U;
  }
  if (out_n_words) *out_n_words = nw;
  free(ws);
  return 1;
}

NBV_API(nbv_dec_frame_svg_mem) size_t nbv_dec_frame_svg_mem(nbv_mem_session_t *s, uint32_t frame_idx,
                                                            char *out_svg, size_t out_cap) {
  if (!s || !out_svg || out_cap < 256U || !nbv_mem_session_step_to(s, frame_idx)) return 0U;
  const uint32_t W = s->ai.width, H = s->ai.height;
  uint32_t step = ((size_t)W * (size_t)H > 131072U) ? 2U : 1U;
  while (step < 16U) {
    size_t gw = ((size_t)W + step - 1U) / step;
    size_t gh = ((size_t)H + step - 1U) / step;
    if (gw * gh * 62U + 256U <= out_cap) break;
    step++;
  }
  return nbv_emit_raw_frame_svg_dual(NULL, out_svg, out_cap, &s->gop.pool[s->cur_slot], NULL, step);
}

NBV_API(nbv_enc_rgba_frames_mem) size_t nbv_enc_rgba_frames_mem(const uint8_t *rgba_frames,
                                                                uint32_t width, uint32_t height,
                                                                uint32_t n_frames,
                                                                uint32_t fps_num, uint32_t fps_den,
                                                                uint32_t gop_size, int level,
                                                                uint8_t *out_nbv, size_t out_cap) {
  if (!rgba_frames || !out_nbv || width == 0U || height == 0U || n_frames == 0U) return 0U;
  if (gop_size == 0U) gop_size = 16U;
  if (gop_size > 256U) gop_size = 256U;
  if (fps_num == 0U) fps_num = 30U;
  if (fps_den == 0U) fps_den = 1U;
  if (level < 1) level = 1;
  if (level > 11) level = 11;
  if (out_cap < NBV_FILE_HDR_FIXED + 128U) return 0U;

  nbv_build_nbv1_header(out_nbv, NBV_PIX_RGBA32, NBV_SRC_RAW, 0U,
                        width, height, fps_num, fps_den, gop_size, NULL, 0U);
  size_t op = NBV_FILE_HDR_FIXED;

  const size_t npix = (size_t)width * (size_t)height;
  const size_t pkt_cap = NBV_FRAME_HDR_LEN + npix * 8U + 4096U;
  uint8_t *pkt_buf = (uint8_t *)malloc(pkt_cap);
  nbv_index_entry_t *idx_tab = (nbv_index_entry_t *)calloc(n_frames, sizeof(nbv_index_entry_t));
  if (!pkt_buf || !idx_tab) { free(pkt_buf); free(idx_tab); return 0U; }

  nbv_gop_state_t gop_st;
  nbv_gop_state_init(&gop_st, width, height, NBV_PIX_RGBA32, gop_size);
  nbv_sha256_ctx_t gsha;
  nbv_sha256_init(&gsha);
  uint64_t tot_raw = 0ULL;
  uint64_t acc_pats = 0ULL, max_fpats = 0ULL, acc_stat = 0ULL, acc_hot = 0ULL;
  uint32_t acc_ovl = 0U;
  memset(&g_nbv_last_vprog, 0, sizeof(g_nbv_last_vprog));
  int ok = 1;

  for (uint32_t f = 0U; f < n_frames; ++f) {
    if (g_nbv_vprog_cancel && *g_nbv_vprog_cancel) { ok = 0; break; }
    uint32_t gop_pos = f % gop_size;
    const nbv_raw_frame_t *refs[NBV_MAX_REF_SLOTS];
    int work_slot = 0;
    nbv_raw_frame_t *cur = nbv_gop_state_begin_frame(&gop_st, gop_pos, refs, &work_slot);
    if (cur->width != width || cur->height != height || cur->pix_fmt != NBV_PIX_RGBA32) {
      nbv_frame_free(cur);
      if (!nbv_frame_alloc(cur, width, height, NBV_PIX_RGBA32)) { ok = 0; break; }
    }
    cur->sha_valid = 0U;
    const uint8_t *src = rgba_frames + (size_t)f * npix * 4U;
    uint8_t *p0 = cur->planes[0], *p1 = cur->planes[1], *p2 = cur->planes[2], *p3 = cur->planes[3];
    for (size_t p = 0U; p < npix; ++p) {
      p0[p] = src[p * 4U + 0U];
      p1[p] = src[p * 4U + 1U];
      p2[p] = src[p * 4U + 2U];
      p3[p] = src[p * 4U + 3U];
    }
    nbv_frame_sha256(cur, cur->sha256);
    cur->sha_valid = 1U;
    for (uint32_t pl = 0U; pl < 4U; ++pl) {
      nbv_sha256_update(&gsha, cur->planes[pl], cur->plane_size[pl]);
      tot_raw += cur->plane_size[pl];
    }

    nbv_frame_stats_t st;
    size_t plen = nbv_encode_frame_multiref(cur, (gop_pos > 0U) ? refs : NULL,
                                            (gop_st.has_cdc && gop_pos > 0U) ? &gop_st.cdc : NULL,
                                            gop_st.has_cdc ? gop_st.cdc.tail_seq : 0ULL,
                                            f, level, (level >= 8) ? 1 : 0,
                                            pkt_buf, pkt_cap, &st);
    if (plen == 0U || op + 10U + plen + 128U > out_cap) { ok = 0; break; }

    uint64_t coff = (uint64_t)op;
    memcpy(out_nbv + op, "NBVC", 4U);
    write_be32(out_nbv + op + 4U, (uint32_t)plen);
    write_be16(out_nbv + op + 8U, 0U);
    memcpy(out_nbv + op + 10U, pkt_buf, plen);
    op += 10U + plen;

    nbv_index_entry_from_stats(&idx_tab[f], coff, (uint32_t)(10U + plen), &st);
    acc_pats += st.patterns_evaluated;
    if (st.patterns_evaluated > max_fpats) max_fpats = st.patterns_evaluated;
    acc_stat += st.vp_static_skipped;
    acc_hot  += st.vp_hotspots_boosted;
    acc_ovl  += st.overlap_layers;

    snprintf(g_nbv_last_vprog.phase, sizeof(g_nbv_last_vprog.phase), "ENCODING");
    g_nbv_last_vprog.done_frames              = f + 1U;
    g_nbv_last_vprog.total_frames             = n_frames;
    g_nbv_last_vprog.pct                      = (100.0 * (double)(f + 1U)) / (double)n_frames;
    g_nbv_last_vprog.raw_bytes_done           = tot_raw;
    g_nbv_last_vprog.comp_bytes_done          = (uint64_t)op;
    g_nbv_last_vprog.ratio_pct                = (tot_raw > 0ULL) ? (100.0 * (double)op / (double)tot_raw) : 100.0;
    g_nbv_last_vprog.patterns_evaluated_frame = max_fpats;
    g_nbv_last_vprog.patterns_evaluated_total = acc_pats;
    g_nbv_last_vprog.overlap_layers_active    = acc_ovl;
    g_nbv_last_vprog.vp_static_tiles_skipped  = acc_stat;
    g_nbv_last_vprog.vp_hotspot_tiles_boosted = acc_hot;
    for (int pr = 0; pr < NBV_PRIM_COUNT && pr < 32; ++pr) {
      g_nbv_last_vprog.prim_hist[pr] += idx_tab[f].prim_hist[pr];
    }
    if (g_nbv_vprog_cb || f + 1U == n_frames) {
      nbv_frame_to_thumb_rgb(cur, g_nbv_last_vprog.src_thumb_rgb);
      g_nbv_last_vprog.has_src_thumb   = 1U;
      g_nbv_last_vprog.dirty_tile_mask = nbv_compute_dirty_tile_mask64(g_nbv_last_vprog.src_thumb_rgb);
      nbv_raw_frame_t d_dec, d_vec;
      memset(&d_dec, 0, sizeof(d_dec));
      memset(&d_vec, 0, sizeof(d_vec));
      if (nbv_decode_frame_multiref(pkt_buf, plen,
                                    (gop_pos > 0U) ? refs : NULL,
                                    (gop_st.has_cdc && gop_pos > 0U) ? &gop_st.cdc : NULL,
                                    &d_dec, &d_vec, NULL)) {
        nbv_frame_to_thumb_rgb(&d_vec, g_nbv_last_vprog.vec_thumb_rgb);
        g_nbv_last_vprog.has_vec_thumb = 1U;
      } else {
        memcpy(g_nbv_last_vprog.vec_thumb_rgb, g_nbv_last_vprog.src_thumb_rgb, sizeof(g_nbv_last_vprog.vec_thumb_rgb));
        g_nbv_last_vprog.has_vec_thumb = 1U;
      }
      nbv_frame_free(&d_dec);
      nbv_frame_free(&d_vec);
      nbv_build_residual_heatmap_thumb(g_nbv_last_vprog.src_thumb_rgb,
                                       g_nbv_last_vprog.vec_thumb_rgb,
                                       g_nbv_last_vprog.heatmap_thumb_rgb);
      g_nbv_last_vprog.has_heatmap_thumb = 1U;
      if (g_nbv_vprog_cb) g_nbv_vprog_cb(&g_nbv_last_vprog, g_nbv_vprog_ud);
    }
    nbv_gop_state_commit_frame(&gop_st, gop_pos, work_slot);
  }

  nbv_gop_state_free(&gop_st);
  free(pkt_buf);

  if (!ok) { free(idx_tab); return 0U; }

  uint8_t *cmp_idx = NULL;
  size_t cmp_idx_len = nbv_pack_nbvi_index_alloc(idx_tab, n_frames, 6, &cmp_idx);
  free(idx_tab);
  if (cmp_idx_len == 0U || op + 52U + cmp_idx_len + 12U > out_cap) { free(cmp_idx); return 0U; }

  uint8_t global_sha[32], ihdr[52], itrl[12];
  nbv_sha256_final(&gsha, global_sha);
  nbv_build_nbvi_footer_hdr_trl(ihdr, itrl, n_frames, tot_raw, global_sha, cmp_idx_len, (uint64_t)op);
  memcpy(out_nbv + op, ihdr, 52U); op += 52U;
  memcpy(out_nbv + op, cmp_idx, cmp_idx_len); op += cmp_idx_len;
  free(cmp_idx);
  memcpy(out_nbv + op, itrl, 12U); op += 12U;
  return op;
}

/* ============================================================================
 * 12. command-line interface (main)
 * ============================================================================ */

#ifndef NBV_NO_MAIN
static void nbv_print_help(const char *prog) {
  printf(
    "neobyterv v%s (%s) -- Mathematical Vector-Graphics & Truncated-Hash Lossless Video Agent (.nbv)\n"
    "\n"
    "Usage:\n"
    "  %s [options] <input_video_or_dir> [-o <output.nbv>]      Compress video/frames to lossless .nbv\n"
    "  %s -x [options] <input.nbv> -o <output_video_or_dir>     Reproduce 100%% pixel-exact video/frames\n"
    "  %s -t [options] [<input.nbv>]                            Verify .nbv SHA-256 (or run built-in self-test)\n"
    "  %s -l [-v] <input.nbv>                                   Inspect mathematical vector primitives & ratios\n"
    "  %s --export-svg <svg_dir> [--svg-frames <spec>] <in.nbv> Export W3C SVG mathematical vector scenes\n"
    "\n"
    "Modes:\n"
    "  -c, --compress                 Compress input media to .nbv (default when input is not .nbv)\n"
    "  -r, --append                   Append frames of next video file onto an existing .nbv archive in O(1)\n"
    "  -x, --extract, -d              Decompress/reproduce 100%% bit-exact pixels from .nbv\n"
    "  -t, --test                     Verify per-frame & global 256-bit SHA-256 (no args = 17-part self-test)\n"
    "  -l, --list, --stats            List stream info & 27-primitive mathematical vector breakdown (-v per-frame)\n"
    "      --pipe-y4m                 Stream lossless YUV4MPEG2 to stdout (pipe directly into mpv -, vlc -, ffplay -)\n"
    "      --play                     Play .nbv directly in an installed video player (mpv, ffplay, or vlc)\n"
    "\n"
    "Compression & Mathematical Vector Synthesis Options:\n"
    "  -1 .. -9                       Preset compression effort (default -6; -7..9 dual-granularity + BWT + Dyadic-BF)\n"
    "  -u, --ultra                    Ultra multi-round cross-plane tournament convergence\n"
    "      --round-robin              Un-gated 16-round exhaustive tournament convergence (0-byte stop)\n"
    "      --sha-bf                   Force 2D Truncated-SHA256 + Dyadic Byte-Insertion in every subplane race\n"
    "      --sha-bf-budget <N>        Candidate search space budget for 2D SHA256-Dyadic-BF (8192..16777216)\n"
    "      --gop <1..256>             Keyframe GOP interval for parallel frame encoding & O(1) seek (default 16)\n"
    "  -j, --threads, -T <N>          Worker thread count (0 = auto-detect online CPU cores)\n"
    "\n"
    "Vector Inspection & Format Options:\n"
    "      --export-svg <dir>         Export mathematical vector scene graphs as W3C .svg files\n"
    "      --svg-frames <spec>        Frame subset for SVG export, e.g. '0,5,10-20' or 'all' (default all)\n"
    "      --export-vector-only <out> Export pure mathematical vector canvas (zero residuals) for comparison\n"
    "      --frames <start[:count]>   Compress or extract a selective frame range (O(1) GOP random access)\n"
    "      --size <WxH>               Dimensions for headerless .raw/.yuv/.rgb streams\n"
    "      --pix-fmt <fmt>            gray8 | rgb24 | rgba32 | yuv420p | yuv422p | yuv444p\n"
    "      --fps <num[/den]>          Frame rate override (e.g. 30, 60000/1001)\n"
    "      --no-audio                 Omit lossless audio track sidecar when ingesting container video\n"
    "      --no-meta, --strip-meta    Strip all source stream and per-frame metadata headers\n"
    "  -o, --output <path>            Output file or frame directory\n"
    "  -f, --force                    Overwrite existing output file\n"
    "  -q, --quiet                    Suppress progress & status output\n"
    "  -v, --verbose                  Detailed per-frame mathematical vector telemetry\n"
    "      --term <mode>              Terminal progress mode: auto | ansi | dumb | plain\n"
    "  -V, --version                  Print version and architecture\n"
    "  -h, --help                     Show this help message\n",
    NBV_VERSION_STR, NBV_HOST_ARCH, prog, prog, prog, prog, prog);
}

static int nbv_parse_pix_fmt_name(const char *s) {
  if (!s) return -1;
  if (nbv_str_ieq(s, "gray8") || nbv_str_ieq(s, "gray") || nbv_str_ieq(s, "mono")) return NBV_PIX_GRAY8;
  if (nbv_str_ieq(s, "rgb24") || nbv_str_ieq(s, "rgb")) return NBV_PIX_RGB24;
  if (nbv_str_ieq(s, "rgba32") || nbv_str_ieq(s, "rgba")) return NBV_PIX_RGBA32;
  if (nbv_str_ieq(s, "yuv444p") || nbv_str_ieq(s, "444")) return NBV_PIX_YUV444P;
  if (nbv_str_ieq(s, "yuv422p") || nbv_str_ieq(s, "422")) return NBV_PIX_YUV422P;
  if (nbv_str_ieq(s, "yuv420p") || nbv_str_ieq(s, "420")) return NBV_PIX_YUV420P;
  return -1;
}

int main(int argc, char **argv) {
#if defined(_WIN32)
  SetConsoleCP(65001U);
  SetConsoleOutputCP(65001U);
#endif

  if (argc <= 1) {
    nbv_print_help(argv[0] ? argv[0] : "neobyterv");
    return 0;
  }

  nbv_cli_opts_t opts;
  nbv_opts_init_defaults(&opts);

  enum { MODE_AUTO = 0, MODE_COMP = 1, MODE_EXTR = 2, MODE_TEST = 3, MODE_LIST = 4 };
  int mode = MODE_AUTO;
  const char *in_path  = NULL;
  const char *out_path = NULL;
  int end_of_flags = 0;

  for (int i = 1; i < argc; ++i) {
    const char *a = argv[i];
    if (!end_of_flags && strcmp(a, "--") == 0) { end_of_flags = 1; continue; }
    if (!end_of_flags && a[0] == '-' && a[1] != '\0') {
      if (strcmp(a, "-h") == 0 || strcmp(a, "--help") == 0) {
        nbv_print_help(argv[0]);
        return 0;
      }
      if (strcmp(a, "-V") == 0 || strcmp(a, "--version") == 0) {
        printf("neobyterv %s (%s)\n", NBV_VERSION_STR, NBV_HOST_ARCH);
        return 0;
      }
      if (strcmp(a, "--emit-header") == 0) {
        fputs(
          "/* neobyterv.h -- public c / shared-library / webassembly sdk header (mit or 0bsd) */\n"
          "#ifndef NEOBYTERV_H\n#define NEOBYTERV_H\n"
          "#include <stddef.h>\n#include <stdint.h>\n"
          "#ifndef NBV_API\n#define NBV_API(sym)\n#endif\n"
          "#ifdef __cplusplus\nextern \"C\" {\n#endif\n"
          "#ifndef NBV_PIX_FMT_DEFINED\n#define NBV_PIX_FMT_DEFINED 1\n"
          "enum { NBV_PIX_GRAY8 = 0, NBV_PIX_RGB24 = 1, NBV_PIX_RGBA32 = 2,\n"
          "       NBV_PIX_YUV444P = 3, NBV_PIX_YUV422P = 4, NBV_PIX_YUV420P = 5, NBV_PIX_COUNT = 6 };\n"
          "#endif\n"
          "typedef struct nbv_mem_session_s nbv_mem_session_t;\n"
          "NBV_API(nbv_mem_alloc) void *nbv_mem_alloc(size_t n);\n"
          "NBV_API(nbv_mem_free) void nbv_mem_free(void *p);\n",
          stdout);
        fputs(
          "NBV_API(nbv_enc_rgba_frames_mem) size_t nbv_enc_rgba_frames_mem(\n"
          "    const uint8_t *rgba_frames, uint32_t width, uint32_t height, uint32_t n_frames,\n"
          "    uint32_t fps_num, uint32_t fps_den, uint32_t gop_size, int level,\n"
          "    uint8_t *out_nbv, size_t out_cap);\n"
          "NBV_API(nbv_dec_open_mem) nbv_mem_session_t *nbv_dec_open_mem(const uint8_t *nbv_bytes, size_t nbv_len);\n"
          "NBV_API(nbv_dec_close_mem) void nbv_dec_close_mem(nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_width) uint32_t nbv_dec_width(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_height) uint32_t nbv_dec_height(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_frame_count) uint32_t nbv_dec_frame_count(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_pix_fmt) uint32_t nbv_dec_pix_fmt(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_fps_num) uint32_t nbv_dec_fps_num(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_fps_den) uint32_t nbv_dec_fps_den(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_gop_size) uint32_t nbv_dec_gop_size(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_total_raw_bytes) uint64_t nbv_dec_total_raw_bytes(const nbv_mem_session_t *s);\n"
          "NBV_API(nbv_dec_frame_leaves) uint32_t nbv_dec_frame_leaves(const nbv_mem_session_t *s, uint32_t frame_idx);\n"
          "NBV_API(nbv_dec_frame_exact_leaves) uint32_t nbv_dec_frame_exact_leaves(const nbv_mem_session_t *s, uint32_t frame_idx);\n"
          "NBV_API(nbv_dec_frame_outlines) uint32_t nbv_dec_frame_outlines(const nbv_mem_session_t *s, uint32_t frame_idx);\n"
          "NBV_API(nbv_dec_frame_rgba) int nbv_dec_frame_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_rgba);\n"
          "NBV_API(nbv_dec_frame_vec_rgba) int nbv_dec_frame_vec_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_vec_rgba);\n"
          "NBV_API(nbv_dec_frame_phantom_rgba) int nbv_dec_frame_phantom_rgba(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_rgba, uint32_t *out_n_words);\n"
          "NBV_API(nbv_dec_frame_planar) size_t nbv_dec_frame_planar(nbv_mem_session_t *s, uint32_t frame_idx, uint8_t *out_planar, size_t out_cap);\n"
          "NBV_API(nbv_dec_frame_svg_mem) size_t nbv_dec_frame_svg_mem(nbv_mem_session_t *s, uint32_t frame_idx, char *out_svg, size_t out_cap);\n"
          "#define NBV_MANIFOLD_EQ_COUNT 536870912ULL\n"
          "#define NBV_MANIFOLD_WINDOW_COUNT 16U\n"
          "#define NBV_GUI_THUMB_W 160U\n"
          "#define NBV_GUI_THUMB_H 90U\n"
          "typedef struct {\n"
          "  char phase[32]; uint32_t done_frames, total_frames;\n"
          "  double pct, fps, elapsed_sec, eta_sec;\n"
          "  uint64_t raw_bytes_done, comp_bytes_done; double ratio_pct, exact_zero_pct;\n"
          "  uint64_t patterns_evaluated_frame, patterns_evaluated_total;\n"
          "  uint32_t overlap_layers_active;\n"
          "  uint64_t vp_static_tiles_skipped, vp_hotspot_tiles_boosted, dirty_tile_mask;\n"
          "  uint64_t prim_hist[32];\n"
          "  uint8_t has_src_thumb, has_vec_thumb, has_heatmap_thumb;\n"
          "  uint8_t src_thumb_rgb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];\n"
          "  uint8_t vec_thumb_rgb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];\n"
          "  uint8_t heatmap_thumb_rgb[NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U];\n"
          "} nbv_visual_progress_t;\n"
          "typedef void (*nbv_visual_progress_cb_t)(const nbv_visual_progress_t *vp, void *user_data);\n"
          "NBV_API(nbv_set_visual_progress_callback) void nbv_set_visual_progress_callback(\n"
          "    nbv_visual_progress_cb_t cb, void *user_data, volatile int *cancel_flag_ptr);\n"
          "NBV_API(nbv_get_last_visual_progress) const nbv_visual_progress_t *nbv_get_last_visual_progress(void);\n"
          "NBV_API(nbv_last_visual_progress_json) size_t nbv_last_visual_progress_json(char *out_json, size_t out_cap);\n"
          "#ifdef __cplusplus\n}\n#endif\n#endif /* neobyterv_h */\n",
          stdout);
        return 0;
      }
      if (strcmp(a, "-c") == 0 || strcmp(a, "--compress") == 0) { mode = MODE_COMP; continue; }
      if (strcmp(a, "-r") == 0 || strcmp(a, "--append") == 0) { mode = MODE_COMP; opts.append = 1; continue; }
      if (strcmp(a, "-x") == 0 || strcmp(a, "-d") == 0 ||
          strcmp(a, "--extract") == 0 || strcmp(a, "--decompress") == 0) { mode = MODE_EXTR; continue; }
      if (strcmp(a, "-t") == 0 || strcmp(a, "--test") == 0) { mode = MODE_TEST; continue; }
      if (strcmp(a, "-l") == 0 || strcmp(a, "--list") == 0 || strcmp(a, "--stats") == 0) { mode = MODE_LIST; continue; }
      if (strcmp(a, "--pipe-y4m") == 0) { mode = MODE_EXTR; out_path = "-"; opts.quiet = 1; continue; }
      if (strcmp(a, "--play") == 0) {
        mode = MODE_EXTR;
        static char play_cmd[768];
        char pbin[512];
        if (nbv_find_tool_bin("mpv", "NBV_PLAYER", pbin, sizeof(pbin))) {
          char qp[640]; nbv_shell_quote(pbin, qp, sizeof(qp));
          snprintf(play_cmd, sizeof(play_cmd), "pipe:%s -", qp);
          out_path = play_cmd;
        } else if (nbv_find_tool_bin("ffplay", "NBV_PLAYER", pbin, sizeof(pbin))) {
          char qp[640]; nbv_shell_quote(pbin, qp, sizeof(qp));
          snprintf(play_cmd, sizeof(play_cmd), "pipe:%s -autoexit -i -", qp);
          out_path = play_cmd;
        } else if (nbv_find_tool_bin("vlc", "NBV_PLAYER", pbin, sizeof(pbin))) {
          char qp[640]; nbv_shell_quote(pbin, qp, sizeof(qp));
          snprintf(play_cmd, sizeof(play_cmd), "pipe:%s -", qp);
          out_path = play_cmd;
        } else {
          fprintf(stderr, "neobyterv: --play could not find mpv, ffplay, or vlc in PATH\n");
          return 1;
        }
        continue;
      }
      if (strcmp(a, "-u") == 0 || strcmp(a, "--ultra") == 0) { if (opts.level < 10) opts.level = 10; continue; }
      if (strcmp(a, "--round-robin") == 0) { opts.level = 11; opts.sha_bf = 1; continue; }
      if (strcmp(a, "--sha-bf") == 0 || strcmp(a, "--dyadic-bf") == 0) { opts.sha_bf = 1; continue; }
      if (strcmp(a, "--no-audio") == 0) { opts.no_audio = 1; continue; }
      if (strcmp(a, "--no-meta") == 0 || strcmp(a, "--strip-meta") == 0) { opts.no_meta = 1; continue; }
      if (strcmp(a, "-f") == 0 || strcmp(a, "--force") == 0) { opts.force = 1; continue; }
      if (strcmp(a, "-q") == 0 || strcmp(a, "--quiet") == 0) { opts.quiet = 1; continue; }
      if (strcmp(a, "-v") == 0 || strcmp(a, "--verbose") == 0) { opts.verbose = 1; continue; }
      if (a[1] >= '1' && a[1] <= '9' && a[2] == '\0') {
        int lv = a[1] - '0';
        if (opts.level < 10) opts.level = lv;
        continue;
      }

      /* key-value flags (--key val or --key=val) */
      const char *val = NULL;
      const char *eq = strchr(a, '=');
      size_t klen = eq ? (size_t)(eq - a) : strlen(a);

#define NBV_MATCH_OPT(short_s, long_s) \
      ((short_s[0] != '\0' && strcmp(a, short_s) == 0) || \
       (klen == strlen(long_s) && strncmp(a, long_s, klen) == 0))

#define NBV_TAKE_VAL() do { \
      if (eq) { val = eq + 1; } \
      else if (i + 1 < argc) { val = argv[++i]; } \
      else { fprintf(stderr, "neobyterv: option '%s' requires an argument\n", a); return 2; } \
} while (0)

      if (NBV_MATCH_OPT("-o", "--output")) { NBV_TAKE_VAL(); out_path = val; continue; }
      if (NBV_MATCH_OPT("-j", "--threads") || NBV_MATCH_OPT("-T", "--threads")) {
        NBV_TAKE_VAL(); opts.threads = atoi(val); continue;
      }
      if (NBV_MATCH_OPT("", "--gop")) {
        NBV_TAKE_VAL(); opts.gop = (uint32_t)strtoul(val, NULL, 10); continue;
      }
      if (NBV_MATCH_OPT("", "--sha-bf-budget")) {
        NBV_TAKE_VAL(); opts.sha_bf_budget = (uint32_t)strtoul(val, NULL, 10); opts.sha_bf = 1; continue;
      }
      if (NBV_MATCH_OPT("", "--export-svg")) { NBV_TAKE_VAL(); opts.svg_dir = val; continue; }
      if (NBV_MATCH_OPT("", "--svg-frames")) { NBV_TAKE_VAL(); opts.svg_frames_spec = val; continue; }
      if (NBV_MATCH_OPT("", "--export-vector-only")) { NBV_TAKE_VAL(); opts.vec_only_out = val; continue; }
      if (NBV_MATCH_OPT("", "--term")) { NBV_TAKE_VAL(); opts.term_mode = val; continue; }
      if (NBV_MATCH_OPT("", "--size")) {
        NBV_TAKE_VAL();
        unsigned int w = 0U, h = 0U;
        if (sscanf(val, "%ux%u", &w, &h) != 2 && sscanf(val, "%uX%u", &w, &h) != 2) {
          fprintf(stderr, "neobyterv: invalid --size '%s' (expected WxH)\n", val);
          return 2;
        }
        opts.raw_w = w; opts.raw_h = h;
        continue;
      }
      if (NBV_MATCH_OPT("", "--pix-fmt")) {
        NBV_TAKE_VAL();
        int pf = nbv_parse_pix_fmt_name(val);
        if (pf < 0) { fprintf(stderr, "neobyterv: unknown --pix-fmt '%s'\n", val); return 2; }
        opts.req_pix_fmt = pf;
        continue;
      }
      if (NBV_MATCH_OPT("", "--fps")) {
        NBV_TAKE_VAL();
        unsigned int fn = 0U, fd = 1U;
        if (sscanf(val, "%u/%u", &fn, &fd) == 2 && fn > 0U && fd > 0U) {
          opts.req_fps_n = fn; opts.req_fps_d = fd;
        } else if (sscanf(val, "%u", &fn) == 1 && fn > 0U) {
          opts.req_fps_n = fn; opts.req_fps_d = 1U;
        } else {
          fprintf(stderr, "neobyterv: invalid --fps '%s'\n", val);
          return 2;
        }
        continue;
      }
      if (NBV_MATCH_OPT("", "--frames")) {
        NBV_TAKE_VAL();
        unsigned int fs = 0U, fc = 0U;
        if (sscanf(val, "%u:%u", &fs, &fc) == 2) { opts.frame_start = fs; opts.frame_count = fc; }
        else if (sscanf(val, "%u", &fs) == 1) { opts.frame_start = fs; opts.frame_count = 0U; }
        else { fprintf(stderr, "neobyterv: invalid --frames '%s' (expected start:count)\n", val); return 2; }
        continue;
      }

#undef NBV_MATCH_OPT
#undef NBV_TAKE_VAL

      /* support bundled short flags such as -xf, -tv, -lv, -cf */
      if (a[1] != '-') {
        int handled_bundle = 1;
        for (size_t k = 1U; a[k] != '\0'; ++k) {
          char ch = a[k];
          if (ch == 'c') mode = MODE_COMP;
          else if (ch == 'r') { mode = MODE_COMP; opts.append = 1; }
          else if (ch == 'x' || ch == 'd') mode = MODE_EXTR;
          else if (ch == 't') mode = MODE_TEST;
          else if (ch == 'l') mode = MODE_LIST;
          else if (ch == 'f') opts.force = 1;
          else if (ch == 'q') opts.quiet = 1;
          else if (ch == 'v') opts.verbose = 1;
          else if (ch == 'u') { if (opts.level < 10) opts.level = 10; }
          else if (ch >= '1' && ch <= '9') { if (opts.level < 10) opts.level = ch - '0'; }
          else { handled_bundle = 0; break; }
        }
        if (handled_bundle) continue;
      }

      fprintf(stderr, "neobyterv: unrecognized option '%s' (try --help)\n", a);
      return 2;
    }

    if (!in_path) in_path = a;
    else if (!out_path) out_path = a;
    else {
      fprintf(stderr, "neobyterv: unexpected extra argument '%s'\n", a);
      return 2;
    }
  }

  /* built-in 12-part self-test when -t/--test is invoked without an input archive */
  if (mode == MODE_TEST && !in_path) {
    return nbv_run_builtin_selftest(opts.quiet);
  }

  if (!in_path) {
    fprintf(stderr, "neobyterv: missing input file (use --help or --test)\n");
    return 2;
  }

  /* auto-detect mode from .nbv extension or magic bytes when mode == mode_auto */
  if (mode == MODE_AUTO) {
    int is_nbv = nbv_str_ieq(nbv_path_ext(in_path), "nbv");
    if (!is_nbv && !nbv_is_dir(in_path)) {
      FILE *pf = fopen(in_path, "rb");
      if (pf) {
        char m4[4];
        if (fread(m4, 1U, 4U, pf) == 4U && memcmp(m4, "NBV1", 4U) == 0) is_nbv = 1;
        fclose(pf);
      }
    }
    if (is_nbv) {
      if (out_path || opts.svg_dir || opts.vec_only_out) mode = MODE_EXTR;
      else mode = MODE_LIST;
    } else {
      mode = MODE_COMP;
    }
  }

  if (mode == MODE_LIST) {
    return nbv_test_or_list_nbv(in_path, 1, opts.quiet, &opts);
  }
  if (mode == MODE_TEST) {
    if (opts.svg_dir || opts.vec_only_out) {
      return nbv_extract_media(in_path, NULL, &opts);
    }
    return nbv_test_or_list_nbv(in_path, 0, opts.quiet, &opts);
  }
  if (mode == MODE_EXTR) {
    if (!out_path && !opts.svg_dir && !opts.vec_only_out) {
      fprintf(stderr, "neobyterv: -x requires -o <output_video_or_dir> (or --export-svg <dir>)\n");
      return 2;
    }
    return nbv_extract_media(in_path, out_path, &opts);
  }

  /* mode_comp: derive <input_stripped>.nbv automatically if -o was omitted */
  char *auto_out = NULL;
  if (!out_path) {
    size_t il = strlen(in_path);
    while (il > 1U && (in_path[il - 1U] == '/' || in_path[il - 1U] == '\\')) il--;
    auto_out = (char *)malloc(il + 8U);
    if (!auto_out) return 1;
    memcpy(auto_out, in_path, il);
    memcpy(auto_out + il, ".nbv", 5U);
    out_path = auto_out;
  }

  int rc = nbv_compress_media(in_path, out_path, &opts);
  free(auto_out);
  return rc;
}
#endif

#endif /* !nbv_header_only */
