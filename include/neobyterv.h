/*
 * neobyterv.h — Public C / Shared-Library / WebAssembly Codec Session SDK Header
 * SPDX-License-Identifier: MIT OR 0BSD
 */
#ifndef NEOBYTERV_H
#define NEOBYTERV_H

#include <stddef.h>
#include <stdint.h>

#ifndef NBV_API
#define NBV_API(sym)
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

NBV_API(nbv_dec_frame_phantom_rgba)
int nbv_dec_frame_phantom_rgba(nbv_mem_session_t *s, uint32_t frame_idx,
                               uint8_t *out_rgba, uint32_t *out_n_words);

NBV_API(nbv_dec_frame_planar)
size_t nbv_dec_frame_planar(nbv_mem_session_t *s, uint32_t frame_idx,
                            uint8_t *out_planar, size_t out_cap);

NBV_API(nbv_dec_frame_svg_mem)
size_t nbv_dec_frame_svg_mem(nbv_mem_session_t *s, uint32_t frame_idx,
                             char *out_svg, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* NEOBYTERV_H */
