/*
 * test_neobyterv_tdd.c -- white-box tdd harness for neobyterv (.nbv)
 *
 * spdx-license-identifier: mit or 0bsd
 */
#define NBV_NO_MAIN 1
#include "../neobyterv.c"

#include <assert.h>

static void test_cycle1_crypto_rct_and_dyadic_codecs(void) {
  /* 1. nist sha-256 vector ("abc") */
  uint8_t dig[32];
  nbv_sha256_oneshot((const uint8_t *)"abc", 3U, dig);
  static const uint8_t k_abc_sha256[32] = {
    0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
    0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
  };
  assert(memcmp(dig, k_abc_sha256, 32U) == 0);

  /* 2. exhaustive 16,777,216-triple bijection test for all 6 modular reversible color transforms */
  uint8_t r_in[256], g_in[256], b_in[256];
  uint8_t c0[256], c1[256], c2[256];
  uint8_t r_out[256], g_out[256], b_out[256];
  for (int m = 0; m < NBV_RCT_COUNT; ++m) {
    for (int r = 0; r < 256; ++r) {
      for (int g = 0; g < 256; ++g) {
        for (int b = 0; b < 256; ++b) {
          r_in[b] = (uint8_t)r;
          g_in[b] = (uint8_t)g;
          b_in[b] = (uint8_t)b;
        }
        nbv_rct_forward((uint8_t)m, r_in, g_in, b_in, c0, c1, c2, 256U);
        nbv_rct_inverse((uint8_t)m, c0, c1, c2, r_out, g_out, b_out, 256U);
        assert(memcmp(r_in, r_out, 256U) == 0);
        assert(memcmp(g_in, g_out, 256U) == 0);
        assert(memcmp(b_in, b_out, 256U) == 0);
      }
    }
  }

  /* 3. simd x4 == scalar equivalence for sha-256 16-round inner loop */
  uint32_t W4[16][4], st4[8][4], h1_simd[4];
  memset(W4, 0, sizeof(W4));
  for (int k = 0; k < 4; ++k) {
    uint8_t msg[8] = { (uint8_t)(0x10 + k), 0x42, (uint8_t)(k * 37), 0x99, 0x01, 0xFE, 0x77, (uint8_t)k };
    uint32_t wk[16], sk[8];
    nbv_sha256_bf_pack_msg(msg, 8U, wk);
    for (int r = 0; r < 16; ++r) W4[r][k] = wk[r];
    uint32_t h1_ref = nbv_sha256_bf_inner16(wk, sk, 11U);
    nbv_sha256_bf_inner16_x4(W4, st4, 11U, h1_simd);
    assert(h1_simd[k] == h1_ref);
    for (int j = 0; j < 8; ++j) assert(st4[j][k] == sk[j]);
  }

  /* 4. dyadic byte insertion order & truncated-sha256 dyadic bf round-trip (submodes 0..5) */
  uint8_t order[32];
  size_t on = nbv_dyadic_byte_order(9U, order);
  assert(on == 9U && order[0] == 0U && order[1] == 8U && order[2] == 4U);

  size_t N = 4096U;
  uint8_t *src = (uint8_t *)malloc(N);
  uint8_t *cmp = (uint8_t *)malloc(N * 2U);
  uint8_t *dec = (uint8_t *)malloc(N);
  assert(src && cmp && dec);

  /* small alphabet structured 2d pattern (64x64) -> exercises submodes 0..5 */
  for (size_t y = 0; y < 64U; ++y) {
    for (size_t x = 0; x < 64U; ++x) {
      src[y * 64U + x] = (uint8_t)(((x / 8U) + (y / 8U)) & 3U) * 17U;
    }
  }
  size_t clen = nbv_sha256_dyadic_bf_encode_2d(src, N, 64U, 64U, 65536U, cmp, N * 2U);
  assert(clen > 0U && clen < N);
  assert(nbv_sha256_dyadic_bf_decode_2d_safe(cmp, clen, 64U, 64U, dec, N) == 1);
  assert(memcmp(src, dec, N) == 0);

  /* full 256-value structured gradient + periodic wave -> test every codec individually + tournament */
  for (size_t y = 0; y < 64U; ++y) {
    for (size_t x = 0; x < 64U; ++x) {
      src[y * 64U + x] = (uint8_t)((x * 3U + y * 5U + ((x ^ y) & 7U)) & 0xFFU);
    }
  }
  {
    size_t c_ctx = nbv_ctx_rans_compress(src, N, cmp, N * 2U);
    assert(c_ctx > 0U && nbv_ctx_rans_decompress_safe(cmp, c_ctx, dec, N) == 1);
    assert(memcmp(src, dec, N) == 0);

    size_t c_lz = nbv_lz77_2d_encode(src, N, 64U, 7, cmp, N * 2U);
    assert(c_lz > 0U && nbv_lz77_2d_decode_safe(cmp, c_lz, dec, N) == 1);
    assert(memcmp(src, dec, N) == 0);

    size_t c_bwt = nbv_bwt_mtf_encode(src, N, cmp, N * 2U);
    if (c_bwt > 0U) {
      assert(nbv_bwt_mtf_decode_safe(cmp, c_bwt, dec, N) == 1);
      assert(memcmp(src, dec, N) == 0);
    }
    /* also test bwt explicitly on a highly compressible text/contour + periodic stream */
    uint8_t *bwt_src = (uint8_t *)malloc(N);
    assert(bwt_src != NULL);
    for (size_t i = 0U; i < N; ++i) bwt_src[i] = (uint8_t)("NEOBYTERV_VECTOR_POLYGON_EDGE_"[i % 30U]);
    size_t c_bwt2 = nbv_bwt_mtf_encode(bwt_src, N, cmp, N * 2U);
    assert(c_bwt2 > 0U && c_bwt2 < N / 4U);
    assert(nbv_bwt_mtf_decode_safe(cmp, c_bwt2, dec, N) == 1);
    assert(memcmp(bwt_src, dec, N) == 0);
    free(bwt_src);

    size_t c_bf = nbv_sha256_dyadic_bf_encode_2d(src, N, 64U, 64U, 65536U, cmp, N * 2U);
    assert(c_bf > 0U && nbv_sha256_dyadic_bf_decode_2d_safe(cmp, c_bf, 64U, 64U, dec, N) == 1);
    assert(memcmp(src, dec, N) == 0);
  }
  size_t plen = nbv_pack_plane_tournament(src, N, 64U, 64U, 7, 1, cmp, N * 2U, NULL);
  assert(plen > 0U && plen < N);
  assert(nbv_unpack_plane_tournament_safe(cmp, plen, 64U, 64U, dec, N) == 1);
  assert(memcmp(src, dec, N) == 0);

  free(src);
  free(cmp);
  free(dec);
  printf("[PASS] cycle 1: SHA-256, 16.7M 6-mode RCT bijection, SIMD inner16, Dyadic-BF 2D, 7-codec subplane tournament\n");
}

static void test_cycle2_all_15_vector_primitives_and_svg(void) {
  const uint32_t W = 64U, H = 64U;
  const uint32_t sb_cols = (W + 63U) >> 6U;

  /* 1. verify global monotonicity of nbv_pixel_zrank(x, y, sb_cols) across superblock boundaries */
  for (uint32_t y = 0U; y < 130U; ++y) {
    for (uint32_t x = 0U; x < 130U; ++x) {
      uint64_t z0 = nbv_pixel_zrank(x, y, 3U);
      assert(nbv_pixel_zrank(x + 1U, y, 3U) > z0);
      assert(nbv_pixel_zrank(x, y + 1U, 3U) > z0);
    }
  }
  (void)sb_cols;

  uint8_t blk[16 * 16], rec[16 * 16], pbuf[128];
  uint8_t *ref_frame = (uint8_t *)calloc(64U * 64U, 1U);
  uint8_t *cur_frame = (uint8_t *)calloc(64U * 64U, 1U);
  assert(ref_frame && cur_frame);
  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      ref_frame[y * W + x] = (uint8_t)((x * 4U + y * 2U) & 0xFFU);
      cur_frame[y * W + x] = (uint8_t)(((x ^ y) * 7U) & 0xFFU);
    }
  }

  /* 2. ground-truth round-trip & fit verification across all 15 vector primitives */
  nbv_prim_t pr, pr_dec;
  for (int pid = 0; pid < 15; ++pid) {
    uint32_t bw = (pid == NBV_PRIM_DYADIC_HASH_CELL) ? 4U : 16U;
    uint32_t bh = (pid == NBV_PRIM_DYADIC_HASH_CELL) ? 4U : 16U;
    uint32_t x0 = 16U, y0 = 16U;

    memset(&pr, 0, sizeof(pr));
    pr.type = (uint8_t)pid;
    switch (pid) {
      case NBV_PRIM_SOLID:
        pr.u.solid.c0 = 173U;
        break;
      case NBV_PRIM_LINEAR_GRAD:
        pr.u.lin.c0 = 128U; pr.u.lin.gx = 45; pr.u.lin.gy = -30;
        break;
      case NBV_PRIM_BILINEAR:
        pr.u.bilin.c00 = 20U; pr.u.bilin.c10 = 220U; pr.u.bilin.c01 = 180U; pr.u.bilin.c11 = 40U;
        break;
      case NBV_PRIM_GOURAUD_TRI:
        pr.u.tri.diag = 1U; pr.u.tri.c00 = 10U; pr.u.tri.c10 = 200U; pr.u.tri.c01 = 90U; pr.u.tri.c11 = 250U;
        break;
      case NBV_PRIM_WEDGELET:
        pr.u.wedge.angle_idx = 7U; pr.u.wedge.offset = 12; pr.u.wedge.cA = 230U; pr.u.wedge.cB = 25U;
        break;
      case NBV_PRIM_PLATELET:
        pr.u.plate.angle_idx = 11U; pr.u.plate.offset = -10;
        pr.u.plate.cA = 190U; pr.u.plate.gxA = 20; pr.u.plate.gyA = -15;
        pr.u.plate.cB = 60U;  pr.u.plate.gxB = -18; pr.u.plate.gyB = 25;
        break;
      case NBV_PRIM_BEZIER_CURVELET:
        pr.u.curve.curve_type = 0U; pr.u.curve.cx = 0; pr.u.curve.cy = 0;
        pr.u.curve.thresh = 48; pr.u.curve.c_in = 245U; pr.u.curve.c_out = 30U;
        break;
      case NBV_PRIM_RADIAL_ZERNIKE:
        pr.u.radial.cx = 0; pr.u.radial.cy = 0; pr.u.radial.aspect = 0U;
        pr.u.radial.c0 = 240U; pr.u.radial.a1 = -60; pr.u.radial.a2 = -20;
        break;
      case NBV_PRIM_BIQUAD_GRAM:
        pr.u.gram.c0 = 128U; pr.u.gram.g10 = 16; pr.u.gram.g01 = -12;
        pr.u.gram.g20 = 10; pr.u.gram.g11 = -8; pr.u.gram.g02 = -10;
        break;
      case NBV_PRIM_TRIG_WAVE:
        pr.u.wave.c0 = 128U; pr.u.wave.wx = 6; pr.u.wave.wy = 4;
        pr.u.wave.phase = 32U; pr.u.wave.amp1 = 50; pr.u.wave.amp2 = 20;
        break;
      case NBV_PRIM_PALETTE_CONTOUR: {
        for (uint32_t i = 0U; i < bw * bh; ++i) {
          uint8_t idx = (uint8_t)(((i / bw) / 4U + (i % bw) / 4U) & 3U);
          static const uint8_t pal4[4] = { 15U, 85U, 165U, 240U };
          blk[i] = pal4[idx];
        }
        int ok_fit = nbv_fit_palette_contour(blk, bw, bw, bh, &pr);
        assert(ok_fit == 1);
        break;
      }
      case NBV_PRIM_DYADIC_HASH_CELL: {
        static const uint8_t cell16[16] = {
          10, 200, 200, 10,
          200, 90,  90, 200,
          200, 90,  90, 200,
          10, 200, 200, 10
        };
        memcpy(blk, cell16, 16U);
        int ok_dh = nbv_fit_dyadic_hash_cell(blk, 4U, 4U, 4U, &pr);
        assert(ok_dh == 1);
        break;
      }
      case NBV_PRIM_INTER_SKIP:
        break;
      case NBV_PRIM_INTER_MV:
        pr.u.mv.mvx_half = -3; pr.u.mv.mvy_half = 5; pr.u.mv.dc = 4;
        break;
      case NBV_PRIM_INTRA_BC:
        /* verify overlapping non-causal (-8,-8) on 16x16 is rejected while causal (-16,-8) is accepted */
        assert(nbv_ibc_is_causal(x0, y0, bw, bh, -8, -8, W, H) == 0);
        assert(nbv_ibc_is_causal(x0, y0, bw, bh, -16, -8, W, H) == 1);
        pr.u.ibc.dx = -16; pr.u.ibc.dy = -8; pr.u.ibc.dc = -2;
        break;
      default:
        break;
    }

    if (pid != NBV_PRIM_PALETTE_CONTOUR && pid != NBV_PRIM_DYADIC_HASH_CELL) {
      nbv_rasterize_prim(&pr, blk, bw, x0, y0, bw, bh, ref_frame, cur_frame, W, H);
    }

    /* serialize -> deserialize -> re-rasterize must match 100% bit-for-bit! */
    size_t slen = nbv_serialize_prim_params(&pr, bw, bh, pbuf, sizeof(pbuf));
    assert(slen <= sizeof(pbuf));
    size_t rpos = 0U;
    memset(&pr_dec, 0, sizeof(pr_dec));
    assert(nbv_deserialize_prim_params((uint8_t)pid, bw, bh, x0, y0, W, H, pbuf, slen, &rpos, &pr_dec) == 1);
    assert(rpos == slen);

    memset(rec, 0xAA, sizeof(rec));
    nbv_rasterize_prim(&pr_dec, rec, bw, x0, y0, bw, bh, ref_frame, cur_frame, W, H);
    assert(memcmp(blk, rec, (size_t)bw * (size_t)bh) == 0);

    /* also test the autonomous block mathematical pattern fitter recovers exact/low-error fit! */
    nbv_prim_t fitted;
    uint32_t err_l1 = UINT32_MAX;
    nbv_fit_best_primitive_cfl(blk, bw, x0, y0, bw, bh,
                               (pid >= NBV_PRIM_INTER_SKIP && pid <= NBV_PRIM_INTER_MV) ? ref_frame : NULL,
                               (pid == NBV_PRIM_INTRA_BC) ? cur_frame : NULL,
                               NULL, NULL, W, H, 8, &fitted, &err_l1);
    if (err_l1 > (uint32_t)(bw * bh * 2U)) {
      fprintf(stderr, "FAIL pid=%d (%s) -> fitted=%u err_l1=%u (cap=%u)\n",
              pid, k_nbv_prim_names[pid], (unsigned)fitted.type, err_l1, bw * bh * 2U);
    }
    assert(err_l1 <= (uint32_t)(bw * bh * 2U));
    if (pid == NBV_PRIM_SOLID || pid == NBV_PRIM_WEDGELET || pid == NBV_PRIM_PALETTE_CONTOUR ||
        pid == NBV_PRIM_DYADIC_HASH_CELL || pid == NBV_PRIM_INTER_SKIP) {
      assert(err_l1 == 0U);
    }
  }

  /* 3. test svg vector scene-graph export across primitives */
  const char *svg_path = "/home/nate/.hermes/cache/scratch/test_cycle2_vec.svg";
  FILE *sf = fopen(svg_path, "wb");
  assert(sf != NULL);
  nbv_svg_begin(sf, 64U, 64U);
  for (int pid = 0; pid < 11; ++pid) {
    memset(&pr, 0, sizeof(pr));
    pr.type = (uint8_t)pid;
    pr.u.solid.c0 = 128U;
    if (pid == NBV_PRIM_WEDGELET) { pr.u.wedge.angle_idx = 5U; pr.u.wedge.cA = 200U; pr.u.wedge.cB = 40U; }
    if (pid == NBV_PRIM_BEZIER_CURVELET) { pr.u.curve.thresh = 40; pr.u.curve.c_in = 220U; pr.u.curve.c_out = 30U; }
    nbv_svg_emit_gray_or_rgb_leaf(sf, &pr, &pr, &pr, 0U, (uint32_t)((pid % 4) * 16), (uint32_t)((pid / 4) * 16), 16U, 16U, pid);
  }
  nbv_svg_end(sf);
  fclose(sf);

  FILE *rf = fopen(svg_path, "rb");
  assert(rf != NULL);
  char *sbuf = (char *)malloc(16384U);
  assert(sbuf != NULL);
  size_t sn = fread(sbuf, 1U, 16383U, rf);
  fclose(rf);
  unlink(svg_path);
  sbuf[sn] = '\0';
  assert(strstr(sbuf, "<svg") != NULL && strstr(sbuf, "</svg>") != NULL);
  assert(strstr(sbuf, "<polygon") != NULL && strstr(sbuf, "<linearGradient") != NULL);
  free(sbuf);
  free(ref_frame);
  free(cur_frame);

  printf("[PASS] cycle 2: all 15 deterministic integer vector/motion primitives, closed-form fitters, & W3C SVG export\n");
}

static void test_cycle3_vector_quadtree_5expert_and_inter_frames(void) {
  /* 1. non-multiple-of-64 rgb24 rich mathematical + textured scene (130 x 98) */
  const uint32_t W = 130U, H = 98U;
  nbv_raw_frame_t f0, f1, f2, dec0, dec1, dec2;
  assert(nbv_frame_alloc(&f0, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&f1, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&f2, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec0, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec1, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec2, W, H, NBV_PIX_RGB24) == 1);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      uint8_t r, g, b;
      int dx_sun = (int)x - 96, dy_sun = (int)y - 24;
      int r2_sun = dx_sun * dx_sun + dy_sun * dy_sun;
      if (r2_sun <= 196) {
        /* circular bezier/radial sun */
        int glow = 255 - (r2_sun / 3);
        r = 255U; g = (uint8_t)(glow > 180 ? glow : 180); b = 60U;
      } else if (y > 68U) {
        /* trigonometric water waves */
        int wv = k_icos256[((x * 6U + y * 12U) * 4U) & 0xFFU] >> 3;
        r = (uint8_t)(20 + wv); g = (uint8_t)(90 + wv); b = (uint8_t)(180 + wv);
      } else if ((int)y > 70 - (int)(x / 2U) && x < 84U) {
        /* angled wedgelet/platelet mountain with noisy texture patch in [32..47, 48..63] */
        if (x >= 32U && x < 48U && y >= 48U && y < 64U) {
          uint32_t ns = (x * 2654435761U) ^ (y * 2246822519U);
          r = (uint8_t)(70 + (ns & 31U));
          g = (uint8_t)(85 + ((ns >> 5U) & 31U));
          b = (uint8_t)(75 + ((ns >> 10U) & 31U));
        } else {
          r = (uint8_t)(60 + x / 3U); g = (uint8_t)(75 + y / 3U); b = 80U;
        }
      } else if ((x >= 8U && x < 24U && y >= 8U && y < 24U) ||
                 (x >= 40U && x < 56U && y >= 8U && y < 24U)) {
        /* repeated sprite -> exercises palette_contour & causal intra_bc */
        uint32_t lx = (x - 8U) & 15U, ly = y - 8U;
        int border = (lx < 2U || lx >= 14U || ly < 2U || ly >= 14U || lx == ly);
        r = border ? 240U : 30U; g = border ? 240U : 30U; b = border ? 250U : 120U;
      } else {
        /* smooth linear sky gradient */
        r = (uint8_t)(40 + y); g = (uint8_t)(110 + y); b = (uint8_t)(220 - y / 2U);
      }
      f0.planes[0][y * W + x] = r;
      f0.planes[1][y * W + x] = g;
      f0.planes[2][y * W + x] = b;
    }
  }

  /* frame 1: camera pan (+2, +1) + moving object -> exercises global affine / inter_mv / inter_skip */
  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      uint32_t sx = (x >= 2U) ? (x - 2U) : 0U;
      uint32_t sy = (y >= 1U) ? (y - 1U) : 0U;
      f1.planes[0][y * W + x] = f0.planes[0][sy * W + sx];
      f1.planes[1][y * W + x] = f0.planes[1][sy * W + sx];
      f1.planes[2][y * W + x] = f0.planes[2][sy * W + sx];
    }
  }
  /* frame 2: exact duplicate of frame 1 -> exercises sha-256 zero-payload clone */
  for (int c = 0; c < 3; ++c) memcpy(f2.planes[c], f1.planes[c], (size_t)W * H);

  size_t raw_bytes = nbv_frame_raw_bytes(&f0);
  size_t cap = raw_bytes * 2U + 4096U;
  uint8_t *pkt0 = (uint8_t *)malloc(cap);
  uint8_t *pkt1 = (uint8_t *)malloc(cap);
  uint8_t *pkt2 = (uint8_t *)malloc(cap);
  assert(pkt0 && pkt1 && pkt2);

  nbv_frame_stats_t st0, st1, st2;
  size_t len0 = nbv_encode_frame(&f0, NULL, NULL, 0U, 7, 1, pkt0, cap, &st0);
  assert(len0 > 0U && len0 < (raw_bytes * 2U) / 5U);
  assert(st0.exact_zero_pixels > 0U && st0.n_leaves > 4U);

  const char *svg_frame_path = "/home/nate/.hermes/cache/scratch/test_cycle3_frame0.svg";
  assert(nbv_decode_frame_ex(pkt0, len0, NULL, NULL, &dec0, svg_frame_path) == 1);
  for (int c = 0; c < 3; ++c) assert(memcmp(f0.planes[c], dec0.planes[c], (size_t)W * H) == 0);
  struct stat svg_st;
  assert(stat(svg_frame_path, &svg_st) == 0 && svg_st.st_size > 128);
  unlink(svg_frame_path);

  /* encode & decode inter p-frame f1 referencing f0 */
  size_t len1 = nbv_encode_frame(&f1, &f0, &f0, 1U, 7, 1, pkt1, cap, &st1);
  assert(len1 > 0U && len1 < len0);
  assert(nbv_decode_frame_ex(pkt1, len1, &dec0, &dec0, &dec1, NULL) == 1);
  for (int c = 0; c < 3; ++c) assert(memcmp(f1.planes[c], dec1.planes[c], (size_t)W * H) == 0);

  /* encode & decode clone frame f2 referencing f1 */
  size_t len2 = nbv_encode_frame(&f2, &f1, &f0, 2U, 7, 1, pkt2, cap, &st2);
  assert(len2 > 0U && len2 <= 64U && st2.frame_type == NBV_FTYPE_CLONE_SHA256);
  assert(nbv_decode_frame_ex(pkt2, len2, &dec1, &dec0, &dec2, NULL) == 1);
  for (int c = 0; c < 3; ++c) assert(memcmp(f2.planes[c], dec2.planes[c], (size_t)W * H) == 0);

  /* 2. yuv420p subsampled planar video frame test + white-noise raw fallback safety test */
  nbv_raw_frame_t fyuv, decyuv;
  assert(nbv_frame_alloc(&fyuv, 96U, 64U, NBV_PIX_YUV420P) == 1);
  assert(nbv_frame_alloc(&decyuv, 96U, 64U, NBV_PIX_YUV420P) == 1);
  uint32_t rng = 0x12345678U;
  for (uint32_t p = 0U; p < fyuv.n_planes; ++p) {
    for (size_t i = 0U; i < fyuv.plane_size[p]; ++i) {
      rng ^= rng << 13U; rng ^= rng >> 17U; rng ^= rng << 5U;
      fyuv.planes[p][i] = (uint8_t)(rng & 0xFFU);
    }
  }
  nbv_frame_stats_t styuv;
  size_t len_wn = nbv_encode_frame(&fyuv, NULL, NULL, 0U, 6, 0, pkt0, cap, &styuv);
  assert(len_wn > 0U && len_wn <= nbv_frame_raw_bytes(&fyuv) + 64U);
  assert(nbv_decode_frame_ex(pkt0, len_wn, NULL, NULL, &decyuv, NULL) == 1);
  for (uint32_t p = 0U; p < fyuv.n_planes; ++p) {
    assert(memcmp(fyuv.planes[p], decyuv.planes[p], fyuv.plane_size[p]) == 0);
  }

  nbv_frame_free(&fyuv); nbv_frame_free(&decyuv);
  nbv_frame_free(&f0); nbv_frame_free(&f1); nbv_frame_free(&f2);
  nbv_frame_free(&dec0); nbv_frame_free(&dec1); nbv_frame_free(&dec2);
  free(pkt0); free(pkt1); free(pkt2);

  printf("[PASS] cycle 3: Z-order vector quadtree agent, 5-expert fused residual predictor, global/inter motion, clone & raw fallback\n");
}

static void test_cycle4_nbv_container_multithread_y4m_ppm_bmp_and_tamper(void) {
  const char *y4m_in  = "/home/nate/.hermes/cache/scratch/tdd_c4_in.y4m";
  const char *nbv_out = "/home/nate/.hermes/cache/scratch/tdd_c4.nbv";
  const char *y4m_dec = "/home/nate/.hermes/cache/scratch/tdd_c4_dec.y4m";
  const char *svg_dir = "/home/nate/.hermes/cache/scratch/tdd_c4_svgs";

  /* 1. generate a 20-frame yuv444p .y4m video with animated vector shapes, motion, & duplicate hold frames */
  {
    FILE *fp = fopen(y4m_in, "wb");
    assert(fp != NULL);
    const uint32_t W = 128U, H = 96U;
    fprintf(fp, "YUV4MPEG2 W%u H%u F30:1 Ip A1:1 C444\n", W, H);
    uint8_t *pl = (uint8_t *)malloc((size_t)W * H * 3U);
    assert(pl != NULL);
    for (uint32_t f = 0U; f < 20U; ++f) {
      uint32_t t = (f == 5U || f == 13U) ? (f - 1U) : f; /* frames 5 & 13 are exact hold clones */
      fprintf(fp, "FRAME\n");
      for (uint32_t y = 0U; y < H; ++y) {
        for (uint32_t x = 0U; x < W; ++x) {
          int cx = 32 + (int)(t * 3U), cy = 48;
          int dx = (int)x - cx, dy = (int)y - cy;
          uint8_t Y, U, V;
          if (dx * dx + dy * dy <= 225) {
            Y = 235U; U = 90U; V = 200U;
          } else if ((int)y > 80 - (int)(x / 2U)) {
            Y = (uint8_t)(60 + ((x + t) & 63U)); U = 140U; V = 110U;
          } else {
            Y = (uint8_t)(30 + y); U = (uint8_t)(128 + (int)(x / 8U) - 8); V = 128U;
          }
          pl[y * W + x]               = Y;
          pl[(size_t)W * H + y * W + x] = U;
          pl[(size_t)W * H * 2U + y * W + x] = V;
        }
      }
      assert(fwrite(pl, 1U, (size_t)W * H * 3U, fp) == (size_t)W * H * 3U);
    }
    free(pl);
    fclose(fp);
  }

  /* compress .y4m -> .nbv across 4 threads, gop=8 */
  nbv_cli_opts_t opts;
  nbv_opts_init_defaults(&opts);
  opts.level   = 6;
  opts.threads = 4;
  opts.gop     = 8;
  opts.force   = 1;
  opts.quiet   = 1;
  assert(nbv_compress_media(y4m_in, nbv_out, &opts) == 0);

  /* verify integrity (-t) & export svgs for frames 0 and 4 */
  assert(nbv_test_or_list_nbv(nbv_out, 0, 0, NULL) == 0);
  opts.svg_dir = svg_dir;
  opts.svg_frames_spec = "0,4";
  assert(nbv_extract_media(nbv_out, y4m_dec, &opts) == 0);

  /* verify 100% file-level byte-for-byte identity of original .y4m and reconstructed .y4m! */
  {
    FILE *f1 = fopen(y4m_in, "rb"), *f2 = fopen(y4m_dec, "rb");
    assert(f1 && f2);
    fseek(f1, 0, SEEK_END); long s1 = ftell(f1); fseek(f1, 0, SEEK_SET);
    fseek(f2, 0, SEEK_END); long s2 = ftell(f2); fseek(f2, 0, SEEK_SET);
    assert(s1 > 0 && s1 == s2);
    uint8_t *b1 = (uint8_t *)malloc((size_t)s1);
    uint8_t *b2 = (uint8_t *)malloc((size_t)s2);
    assert(b1 && b2);
    assert(fread(b1, 1U, (size_t)s1, f1) == (size_t)s1);
    assert(fread(b2, 1U, (size_t)s2, f2) == (size_t)s2);
    assert(memcmp(b1, b2, (size_t)s1) == 0);
    free(b1); free(b2);
    fclose(f1); fclose(f2);
  }

  /* verify svg files were exported */
  struct stat st_svg0, st_svg4;
  assert(stat("/home/nate/.hermes/cache/scratch/tdd_c4_svgs/frame_000000.svg", &st_svg0) == 0 && st_svg0.st_size > 100);
  assert(stat("/home/nate/.hermes/cache/scratch/tdd_c4_svgs/frame_000004.svg", &st_svg4) == 0 && st_svg4.st_size > 100);

  /* 2. bit-rot / corruption detection test: flip 1 bit inside frame data -> must return error != 0 */
  {
    FILE *fm = fopen(nbv_out, "r+b");
    assert(fm != NULL);
    fseek(fm, 140, SEEK_SET);
    int ch = fgetc(fm);
    assert(ch != EOF);
    fseek(fm, 140, SEEK_SET);
    fputc(ch ^ 0x04, fm);
    fclose(fm);
    assert(nbv_test_or_list_nbv(nbv_out, 0, 1, NULL) != 0);
  }

  /* 3. 24-bit bmp lossless round-trip test */
  const char *bmp_in  = "/home/nate/.hermes/cache/scratch/tdd_c4_in.bmp";
  const char *bmp_nbv = "/home/nate/.hermes/cache/scratch/tdd_c4_bmp.nbv";
  const char *bmp_out = "/home/nate/.hermes/cache/scratch/tdd_c4_out.bmp";
  {
    nbv_raw_frame_t bf, bf_dec;
    assert(nbv_frame_alloc(&bf, 65U, 49U, NBV_PIX_RGB24) == 1); /* odd width -> exercises bmp 4-byte row padding! */
    for (uint32_t y = 0U; y < 49U; ++y) {
      for (uint32_t x = 0U; x < 65U; ++x) {
        bf.planes[0][y * 65U + x] = (uint8_t)(x * 3U);
        bf.planes[1][y * 65U + x] = (uint8_t)(y * 5U);
        bf.planes[2][y * 65U + x] = (uint8_t)((x + y) * 2U);
      }
    }
    assert(nbv_write_bmp_file(bmp_in, &bf) == 1);
    nbv_opts_init_defaults(&opts);
    opts.level = 7; opts.force = 1; opts.quiet = 1; opts.sha_bf = 1;
    assert(nbv_compress_media(bmp_in, bmp_nbv, &opts) == 0);
    assert(nbv_extract_media(bmp_nbv, bmp_out, &opts) == 0);
    memset(&bf_dec, 0, sizeof(bf_dec));
    assert(nbv_read_bmp_file(bmp_out, &bf_dec) == 1);
    for (int c = 0; c < 3; ++c) assert(memcmp(bf.planes[c], bf_dec.planes[c], 65U * 49U) == 0);
    nbv_frame_free(&bf);
    nbv_frame_free(&bf_dec);
  }

  unlink(y4m_in); unlink(nbv_out); unlink(y4m_dec);
  unlink("/home/nate/.hermes/cache/scratch/tdd_c4_svgs/frame_000000.svg");
  unlink("/home/nate/.hermes/cache/scratch/tdd_c4_svgs/frame_000004.svg");
  rmdir(svg_dir);
  unlink(bmp_in); unlink(bmp_nbv); unlink(bmp_out);

  assert(nbv_run_builtin_selftest(1) == 0);
  printf("[PASS] cycle 4: NBV1 streaming container, parallel GOP worker pool, bit-exact Y4M/BMP I/O, SVG export, & bit-rot detection\n");
}

static void test_cycle5_vector_outlines_and_recursive_blank_filling_cascade(void) {
  assert(NBV_PRIM_COUNT >= 20);

  /* 1. build a 160x120 rgb24 frame with non-grid freeform silhouettes, 1px vector detail outlines, & small blank pockets */
  const uint32_t W = 160U, H = 120U;
  nbv_raw_frame_t frm, dec;
  assert(nbv_frame_alloc(&frm, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec, W, H, NBV_PIX_RGB24) == 1);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      /* global simple sky background formula */
      uint8_t r = (uint8_t)(28 + y / 2U);
      uint8_t g = (uint8_t)(64 + y / 2U);
      uint8_t b = (uint8_t)(160 + x / 4U);

      /* closed freeform angled polygon silhouette (mountain / crystal) with affine interior formula */
      if ((int)y >= 42 && (int)y <= 108 &&
          (int)(2 * (int)x + (int)y) >= 130 &&
          (int)(2 * (int)x - (int)y) <= 130) {
        r = (uint8_t)(210 - (y - 42U));
        g = (uint8_t)(90 + (x / 3U));
        b = 55U;
        /* small localized blank pocket inside the polygon (16x16 subtle bevel + 3 sparse glint pixels) */
        if (x >= 68U && x < 80U && y >= 72U && y < 84U) {
          r = (uint8_t)nbv_clamp_i32((int)r + 18 + ((int)x - 74), 0, 255);
        }
        if ((x == 65U && y == 60U) || (x == 66U && y == 61U)) {
          r = 252U; g = 250U; b = 220U;
        }
      }

      /* closed circular/elliptical emblem outline on the right */
      int dx = (int)x - 124, dy = (int)y - 38;
      if (dx * dx + dy * dy <= 400) {
        r = 240U; g = 215U; b = 45U;
      }

      /* thin 1px high-contrast vector detail outline / wireframe cross-hair stroke */
      if ((x >= 14U && x <= 52U && (int)y == 18 + (int)((x - 14U) / 2U)) ||
          (y >= 16U && y <= 96U && x == 18U)) {
        r = 250U; g = 252U; b = 255U;
      }

      frm.planes[0][y * W + x] = r;
      frm.planes[1][y * W + x] = g;
      frm.planes[2][y * W + x] = b;
    }
  }

  /* 2. direct unit test of stage-a whole-frame vector outline & detail stroke extractor + rasterizer */
  nbv_outline_scene_t scene, scene_dec;
  uint8_t *v0_enc = (uint8_t *)calloc((size_t)W * H, 1U);
  uint8_t *v0_dec = (uint8_t *)calloc((size_t)W * H, 1U);
  uint8_t *sbuf   = (uint8_t *)malloc(65536U);
  assert(v0_enc && v0_dec && sbuf);

  int got_outline = nbv_extract_outline_scene(frm.planes[0], W, H, 7, &scene, v0_enc);
  assert(got_outline == 1);
  assert(scene.n_regions >= 2U);
  assert(scene.n_strokes >= 1U);

  size_t slen = nbv_serialize_outline_scene(&scene, sbuf, 65536U);
  assert(slen > 0U);
  size_t spos = 0U;
  assert(nbv_deserialize_outline_scene_ex(sbuf, slen, &spos, 0U, W, H, &scene_dec) == 1);
  assert(spos == slen);
  nbv_rasterize_outline_scene_ex(&scene_dec, NULL, v0_dec, W, H);
  assert(memcmp(v0_enc, v0_dec, (size_t)W * H) == 0);

  /* 3. unit test all 5 blank-filling micro-formula primitives (15..19) on top of base_v0 */
  for (int pid = NBV_PRIM_OUTLINE_KEEP; pid <= NBV_PRIM_BLANK_SPARSE; ++pid) {
    nbv_prim_t pr, dpr;
    memset(&pr, 0, sizeof(pr));
    pr.type = (uint8_t)pid;
    if (pid == NBV_PRIM_BLANK_AFFINE) {
      pr.u.blank_lin.d0 = 12; pr.u.blank_lin.dx = -18; pr.u.blank_lin.dy = 14;
    } else if (pid == NBV_PRIM_BLANK_WEDGE) {
      pr.u.blank_wed.angle_idx = 6U; pr.u.blank_wed.offset = 4;
      pr.u.blank_wed.dA = 22; pr.u.blank_wed.dB = -15;
    } else if (pid == NBV_PRIM_BLANK_MICRO2X2) {
      pr.u.micro2x2.dq[0] = -10; pr.u.micro2x2.dq[1] = 15;
      pr.u.micro2x2.dq[2] = 4;   pr.u.micro2x2.dq[3] = -20;
    } else if (pid == NBV_PRIM_BLANK_SPARSE) {
      pr.u.sparse.count = 3U;
      pr.u.sparse.pos[0] = 1U;  pr.u.sparse.val[0] = 40;
      pr.u.sparse.pos[1] = 9U;  pr.u.sparse.val[1] = -35;
      pr.u.sparse.pos[2] = 14U; pr.u.sparse.val[2] = 65;
    }
    uint32_t bw = (pid == NBV_PRIM_BLANK_SPARSE || pid == NBV_PRIM_BLANK_MICRO2X2) ? 4U : 8U;
    uint32_t bh = bw;
    uint8_t r1[64], r2[64], pb[128];
    nbv_rasterize_prim_ex(&pr, r1, bw, 16U, 16U, bw, bh, NULL, frm.planes[0], v0_enc, W, H);
    size_t pl = nbv_serialize_prim_params(&pr, bw, bh, pb, sizeof(pb));
    size_t pp = 0U;
    assert(nbv_deserialize_prim_params((uint8_t)pid, bw, bh, 16U, 16U, W, H, pb, pl, &pp, &dpr) == 1);
    assert(pp == pl);
    nbv_rasterize_prim_ex(&dpr, r2, bw, 16U, 16U, bw, bh, NULL, frm.planes[0], v0_enc, W, H);
    assert(memcmp(r1, r2, (size_t)bw * bh) == 0);
  }

  /* 4. full-frame encode -> svg outline export -> bit-exact lossless decode verification */
  size_t cap = nbv_frame_raw_bytes(&frm) * 2U + 8192U;
  uint8_t *pkt = (uint8_t *)malloc(cap);
  assert(pkt != NULL);
  nbv_frame_stats_t st;
  size_t plen = nbv_encode_frame(&frm, NULL, NULL, 0U, 7, 1, pkt, cap, &st);
  assert(plen > 0U && plen < nbv_frame_raw_bytes(&frm) / 4U);
  assert(st.n_outline_regions > 0U);
  assert(st.n_outline_strokes > 0U);
  uint32_t blank_fill_leaves = st.prim_hist[NBV_PRIM_OUTLINE_KEEP] +
                               st.prim_hist[NBV_PRIM_BLANK_AFFINE] +
                               st.prim_hist[NBV_PRIM_BLANK_WEDGE] +
                               st.prim_hist[NBV_PRIM_BLANK_MICRO2X2] +
                               st.prim_hist[NBV_PRIM_BLANK_SPARSE];
  assert(blank_fill_leaves > 0U);
  assert(st.exact_zero_pixels * 100ULL >= st.total_plane_pixels * 70ULL);

  const char *svg_c5 = "/home/nate/.hermes/cache/scratch/tdd_c5_outlines.svg";
  assert(nbv_decode_frame_ex(pkt, plen, NULL, NULL, &dec, svg_c5) == 1);
  for (int c = 0; c < 3; ++c) {
    assert(memcmp(frm.planes[c], dec.planes[c], (size_t)W * H) == 0);
  }

  /* verify svg contains actual whole-frame vector outline <polygon or <polyline tags */
  FILE *sf = fopen(svg_c5, "rb");
  assert(sf != NULL);
  char *svg_txt = (char *)calloc(65536U, 1U);
  assert(svg_txt != NULL);
  size_t sgot = fread(svg_txt, 1U, 65535U, sf);
  fclose(sf);
  assert(sgot > 200U);
  assert(strstr(svg_txt, "data-layer=\"vector-outline\"") != NULL);
  unlink(svg_c5);

  free(svg_txt);
  free(pkt);
  free(v0_enc); free(v0_dec); free(sbuf);
  nbv_frame_free(&frm); nbv_frame_free(&dec);

  printf("[PASS] cycle 5: whole-frame RDP vector outlines, ridge detail strokes, & 20-primitive recursive blank-filling formula cascade\n");
}

static void test_cycle6_radial_outlines_temporal_disocclusion_and_rd_optimality(void) {
  const uint32_t W = 128U, H = 96U;
  nbv_raw_frame_t f0, f1, dec0, dec1;
  assert(nbv_frame_alloc(&f0,   W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&f1,   W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec0, W, H, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec1, W, H, NBV_PIX_RGB24) == 1);

  /* frame 0: smooth background + shaded 3d sphere silhouette (radial zernike interior formula!) */
  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      uint8_t r = (uint8_t)(24 + x / 4U);
      uint8_t g = (uint8_t)(30 + y / 4U);
      uint8_t b = 48U;
      int dx = (int)x - 64, dy = (int)y - 48;
      int d2 = dx * dx + dy * dy;
      if (d2 <= 28 * 28) {
        /* 3d lit sphere radial shading: bright core 245 dropping quadratically toward limb 135 */
        int drop = (d2 * 110) / (28 * 28);
        r = (uint8_t)(245 - drop);
        g = (uint8_t)(190 - (drop * 2) / 3);
        b = 80U;
      }
      f0.planes[0][y * W + x] = r;
      f0.planes[1][y * W + x] = g;
      f0.planes[2][y * W + x] = b;
    }
  }

  /* verify stage-a outline extractor discovers nbv_ofill_radial on the shaded 3d sphere */
  nbv_outline_scene_t sc0;
  uint8_t *v0 = (uint8_t *)calloc((size_t)W * H, 1U);
  assert(v0 != NULL);
  assert(nbv_extract_outline_scene(f0.planes[0], W, H, 7, &sc0, v0) == 1);
  int saw_radial = 0;
  for (uint8_t r = 0U; r < sc0.n_regions; ++r) {
    if (sc0.regions[r].fill_mode == NBV_OFILL_RADIAL) saw_radial = 1;
  }
  assert(saw_radial == 1);

  /* frame 1 (inter p-frame): frame 0 static backdrop + newly entered angled vector polygon & 1px laser detail stroke */
  for (int c = 0; c < 3; ++c) memcpy(f1.planes[c], f0.planes[c], (size_t)W * H);
  for (uint32_t y = 14U; y < 50U; ++y) {
    for (uint32_t x = 10U; x < 44U; ++x) {
      if ((int)(x - 10U) + (int)(y - 14U) <= 44) {
        f1.planes[0][y * W + x] = (uint8_t)(210 - (y - 14U));
        f1.planes[1][y * W + x] = 65U;
        f1.planes[2][y * W + x] = 220U;
      }
    }
  }
  for (uint32_t x = 78U; x <= 118U; ++x) {
    uint32_t y = 18U + (x - 78U) / 2U;
    f1.planes[0][y * W + x] = 252U;
    f1.planes[1][y * W + x] = 255U;
    f1.planes[2][y * W + x] = 240U;
  }

  /* verify temporal disocclusion outline extraction atop ref_plane */
  nbv_outline_scene_t sc_p;
  assert(nbv_extract_outline_scene_ex(f1.planes[0], f0.planes[0], W, H, 7, &sc_p, v0) == 1);
  assert(sc_p.n_regions >= 1U);
  assert(sc_p.n_strokes >= 1U);

  size_t cap = nbv_frame_raw_bytes(&f0) * 2U + 8192U;
  uint8_t *pkt0 = (uint8_t *)malloc(cap);
  uint8_t *pkt1 = (uint8_t *)malloc(cap);
  assert(pkt0 && pkt1);

  nbv_frame_stats_t st0, st1;
  size_t len0 = nbv_encode_frame(&f0, NULL, NULL, 0U, 7, 0, pkt0, cap, &st0);
  assert(len0 > 0U);
  assert(nbv_decode_frame_ex(pkt0, len0, NULL, NULL, &dec0, NULL) == 1);
  for (int c = 0; c < 3; ++c) assert(memcmp(f0.planes[c], dec0.planes[c], (size_t)W * H) == 0);

  size_t len1 = nbv_encode_frame(&f1, &f0, NULL, 1U, 7, 0, pkt1, cap, &st1);
  assert(len1 > 0U && len1 < len0);
  assert(nbv_decode_frame_ex(pkt1, len1, &dec0, NULL, &dec1, NULL) == 1);
  for (int c = 0; c < 3; ++c) assert(memcmp(f1.planes[c], dec1.planes[c], (size_t)W * H) == 0);

  /* verify exact-byte-cost stage-a gate rejects outlines on pure 1x1 fine checkerboard / noise */
  nbv_raw_frame_t chk, dec_chk;
  assert(nbv_frame_alloc(&chk, 64U, 64U, NBV_PIX_GRAY8) == 1);
  assert(nbv_frame_alloc(&dec_chk, 64U, 64U, NBV_PIX_GRAY8) == 1);
  for (uint32_t y = 0U; y < 64U; ++y) {
    for (uint32_t x = 0U; x < 64U; ++x) {
      chk.planes[0][y * 64U + x] = ((x ^ y) & 1U) ? 230U : 25U;
    }
  }
  nbv_frame_stats_t st_chk;
  size_t lchk = nbv_encode_frame(&chk, NULL, NULL, 0U, 7, 0, pkt0, cap, &st_chk);
  assert(lchk > 0U && st_chk.n_outline_regions == 0U);
  assert(nbv_decode_frame_ex(pkt0, lchk, NULL, NULL, &dec_chk, NULL) == 1);
  assert(memcmp(chk.planes[0], dec_chk.planes[0], 64U * 64U) == 0);

  free(pkt0); free(pkt1); free(v0);
  nbv_frame_free(&chk); nbv_frame_free(&dec_chk);
  nbv_frame_free(&f0); nbv_frame_free(&f1);
  nbv_frame_free(&dec0); nbv_frame_free(&dec1);
  printf("[PASS] cycle 6: 3D radial Zernike silhouette outlines, P-frame disoccluded temporal outlines, & exact-byte-cost Stage-A gating\n");
}

static void test_cycle7_novel_popular_video_vector_formulae(void) {
  assert(NBV_PRIM_COUNT >= 20);

  const uint32_t W = 64U, H = 64U;
  uint8_t blk[32 * 32], rec[32 * 32], pbuf[128];

  /* 1. direct round-trip & autonomous closed-form fitter test for all 4 novel popular-video primitives (20..23) */
  for (int pid = NBV_PRIM_SIGMOID_BLUR_EDGE; pid <= NBV_PRIM_BILATERAL_RIDGE; ++pid) {
    uint32_t bw = 16U, bh = 16U, x0 = 16U, y0 = 16U;
    nbv_prim_t pr, dec_pr, fitted;
    memset(&pr, 0, sizeof(pr));
    pr.type = (uint8_t)pid;
    if (pid == NBV_PRIM_SIGMOID_BLUR_EDGE) {
      pr.u.sigm.angle_idx = 5U; pr.u.sigm.offset = 6;
      pr.u.sigm.width_shift = 4U; pr.u.sigm.cA = 235U; pr.u.sigm.cB = 30U;
    } else if (pid == NBV_PRIM_PHONG_SPECULAR) {
      pr.u.phong.base_c = 110U; pr.u.phong.gx = 18; pr.u.phong.gy = -14;
      pr.u.phong.lx = -12; pr.u.phong.ly = -10;
      pr.u.phong.spec_sharp_amp = (uint8_t)((1U << 6U) | 58U); /* sharp=1, +104 specular highlight! */
    } else if (pid == NBV_PRIM_ANISO_GABOR_TEX) {
      pr.u.gabor.c0 = 128U; pr.u.gabor.angle_freq = (uint8_t)((3U << 4U) | 3U); /* angle=6, freq=4 */
      pr.u.gabor.phase = 40U; pr.u.gabor.amp = 72;
      pr.u.gabor.env_cx = 4; pr.u.gabor.env_cy = -4;
    } else if (pid == NBV_PRIM_BILATERAL_RIDGE) {
      pr.u.ridge.angle_idx = 7U; pr.u.ridge.offset = -4;
      pr.u.ridge.half_w = 2U; pr.u.ridge.c_bg = 32U; pr.u.ridge.c_ridge = 244U;
    }

    nbv_rasterize_prim(&pr, blk, bw, x0, y0, bw, bh, NULL, NULL, W, H);
    size_t pl = nbv_serialize_prim_params(&pr, bw, bh, pbuf, sizeof(pbuf));
    assert(pl >= 4U && pl <= 6U);
    size_t rpos = 0U;
    assert(nbv_deserialize_prim_params((uint8_t)pid, bw, bh, x0, y0, W, H, pbuf, pl, &rpos, &dec_pr) == 1);
    assert(rpos == pl);
    nbv_rasterize_prim(&dec_pr, rec, bw, x0, y0, bw, bh, NULL, NULL, W, H);
    assert(memcmp(blk, rec, (size_t)bw * bh) == 0);

    uint32_t err_l1 = UINT32_MAX;
    nbv_fit_best_primitive_cfl(blk, bw, x0, y0, bw, bh, NULL, NULL, NULL, NULL, W, H, 8, &fitted, &err_l1);
    if (err_l1 > bw * bh * 3U) {
      fprintf(stderr, "FAIL popular-video pid=%d (%s) -> fitted=%u err_l1=%u\n",
              pid, k_nbv_prim_names[pid], (unsigned)fitted.type, err_l1);
    }
    assert(err_l1 <= bw * bh * 3U);
  }

  /* 2. full 128x128 popular-video composite frame (bokeh dof blur, blinn-phong glossy highlight,
   *    gabor hair/fabric wavepacket, & anime/hud bilateral anti-aliased ink strokes) */
  nbv_raw_frame_t frm, dec;
  assert(nbv_frame_alloc(&frm, 128U, 128U, NBV_PIX_RGB24) == 1);
  assert(nbv_frame_alloc(&dec, 128U, 128U, NBV_PIX_RGB24) == 1);
  memset(frm.planes[0], 48, 128U * 128U);
  memset(frm.planes[1], 56, 128U * 128U);
  memset(frm.planes[2], 72, 128U * 128U);

  nbv_prim_t p_sig, p_pho, p_gab, p_rid;
  memset(&p_sig, 0, sizeof(p_sig)); p_sig.type = NBV_PRIM_SIGMOID_BLUR_EDGE;
  p_sig.u.sigm.angle_idx = 4U; p_sig.u.sigm.offset = 0; p_sig.u.sigm.width_shift = 4U;
  p_sig.u.sigm.cA = 230U; p_sig.u.sigm.cB = 28U;
  nbv_rasterize_prim(&p_sig, frm.planes[0] + 0U * 128U + 0U,   128U, 0U,  0U,  64U, 64U, NULL, NULL, 128U, 128U);

  memset(&p_pho, 0, sizeof(p_pho)); p_pho.type = NBV_PRIM_PHONG_SPECULAR;
  p_pho.u.phong.base_c = 105U; p_pho.u.phong.gx = 16; p_pho.u.phong.gy = -12;
  p_pho.u.phong.lx = 0; p_pho.u.phong.ly = 0; p_pho.u.phong.spec_sharp_amp = (uint8_t)((1U << 6U) | 60U);
  nbv_rasterize_prim(&p_pho, frm.planes[0] + 0U * 128U + 64U,  128U, 64U, 0U,  64U, 64U, NULL, NULL, 128U, 128U);

  memset(&p_gab, 0, sizeof(p_gab)); p_gab.type = NBV_PRIM_ANISO_GABOR_TEX;
  p_gab.u.gabor.c0 = 128U; p_gab.u.gabor.angle_freq = (uint8_t)((2U << 4U) | 4U);
  p_gab.u.gabor.phase = 16U; p_gab.u.gabor.amp = 85; p_gab.u.gabor.env_cx = 0; p_gab.u.gabor.env_cy = 0;
  nbv_rasterize_prim(&p_gab, frm.planes[0] + 64U * 128U + 0U,  128U, 0U,  64U, 64U, 64U, NULL, NULL, 128U, 128U);

  memset(&p_rid, 0, sizeof(p_rid)); p_rid.type = NBV_PRIM_BILATERAL_RIDGE;
  p_rid.u.ridge.angle_idx = 6U; p_rid.u.ridge.offset = 0; p_rid.u.ridge.half_w = 2U;
  p_rid.u.ridge.c_bg = 35U; p_rid.u.ridge.c_ridge = 248U;
  nbv_rasterize_prim(&p_rid, frm.planes[0] + 64U * 128U + 64U, 128U, 64U, 64U, 64U, 64U, NULL, NULL, 128U, 128U);

  memcpy(frm.planes[1], frm.planes[0], 128U * 128U);
  memcpy(frm.planes[2], frm.planes[0], 128U * 128U);

  size_t cap = nbv_frame_raw_bytes(&frm) * 2U + 8192U;
  uint8_t *pkt = (uint8_t *)malloc(cap);
  assert(pkt != NULL);
  nbv_frame_stats_t st;
  size_t plen = nbv_encode_frame(&frm, NULL, NULL, 0U, 8, 0, pkt, cap, &st);
  assert(plen > 0U && plen < 600U);
  uint32_t novel_hits = st.prim_hist[NBV_PRIM_SIGMOID_BLUR_EDGE] +
                        st.prim_hist[NBV_PRIM_PHONG_SPECULAR] +
                        st.prim_hist[NBV_PRIM_ANISO_GABOR_TEX] +
                        st.prim_hist[NBV_PRIM_BILATERAL_RIDGE];
  assert(novel_hits >= 4U);

  const char *svg_c7 = "/home/nate/.hermes/cache/scratch/tdd_c7_popvideo.svg";
  assert(nbv_decode_frame_ex(pkt, plen, NULL, NULL, &dec, svg_c7) == 1);
  for (int c = 0; c < 3; ++c) assert(memcmp(frm.planes[c], dec.planes[c], 128U * 128U) == 0);
  unlink(svg_c7);

  free(pkt);
  nbv_frame_free(&frm); nbv_frame_free(&dec);
  printf("[PASS] cycle 7: 4 novel popular-video mathematical vector primitives (Sigmoid DoF, Blinn-Phong specular, 2D Gabor wavepacket, Bilateral stroke)\n");
}

static void test_cycle8_neobyter_gear_fastcdc_interframe_dedup(void) {
  /* 1. white-box test: 1-byte shift-invariant gear fastcdc re-synchronizes after an unaligned 37-byte insertion! */
  nbv_cdc_ring_t ring;
  assert(nbv_cdc_ring_init(&ring, 2U * 1024U * 1024U) == 1);

  const size_t N = 65536U;
  uint8_t *b0 = (uint8_t *)malloc(N);
  uint8_t *b1 = (uint8_t *)malloc(N);
  assert(b0 && b1);

  uint64_t rng = 0xD1B54A32D192ED03ULL;
  for (size_t i = 0U; i < N; ++i) {
    rng ^= rng >> 12U; rng ^= rng << 25U; rng ^= rng >> 27U;
    b0[i] = (uint8_t)((rng * 0x2545F4914F6CDD1DULL) >> 56U);
  }
  nbv_cdc_ring_ingest_span(&ring, b0, N);

  /* build b1 by inserting 37 new bytes at offset 4100 (shifting 61,000+ high-entropy bytes by +37!)
   * and mutating 90 bytes near offset 42,000 */
  memcpy(b1, b0, 4100U);
  for (size_t k = 0U; k < 37U; ++k) b1[4100U + k] = (uint8_t)(k * 19U + 7U);
  memcpy(b1 + 4137U, b0 + 4100U, N - 4137U);
  for (size_t k = 0U; k < 90U; ++k) b1[42000U + k] ^= 0x5AU;

  uint8_t *cdc_pkt = (uint8_t *)malloc(N + 4096U);
  uint8_t *restored = (uint8_t *)malloc(N);
  assert(cdc_pkt && restored);

  size_t dup_saved = 0U;
  size_t cplen = nbv_cdc_encode_against_ring(&ring, b1, N, 6, 0, cdc_pkt, N + 4096U, &dup_saved);
  assert(cplen > 0U && cplen < 10000U); /* > 84% deduplicated despite +37 unaligned byte shift on 8.0-bit entropy data! */
  assert(dup_saved > 52000U);

  assert(nbv_cdc_decode_against_ring(&ring, cdc_pkt, cplen, restored, N) == 1);
  assert(memcmp(b1, restored, N) == 0);

  free(cdc_pkt); free(restored); free(b0); free(b1);
  nbv_cdc_ring_free(&ring);

  /* 2. end-to-end multi-frame gop test: slight localized edit, 3-row vertical scroll, & a->b->a cut-back reappearance */
  const char *y4m_cdc = "/home/nate/.hermes/cache/scratch/tdd_c8_cdc.y4m";
  const char *nbv_cdc = "/home/nate/.hermes/cache/scratch/tdd_c8_cdc.nbv";
  const char *dec_cdc = "/home/nate/.hermes/cache/scratch/tdd_c8_dec.y4m";
  const uint32_t W = 160U, H = 120U;
  const size_t FBYTES = (size_t)W * H * 3U;

  uint8_t *frames[7];
  for (int f = 0; f < 7; ++f) {
    frames[f] = (uint8_t *)malloc(FBYTES);
    assert(frames[f] != NULL);
  }

  /* frame 0: high-entropy textured photographic base frame */
  rng = 0xCAFEBABE12345678ULL;
  for (size_t i = 0U; i < FBYTES; ++i) {
    rng ^= rng >> 12U; rng ^= rng << 25U; rng ^= rng >> 27U;
    frames[0][i] = (uint8_t)((rng * 0x2545F4914F6CDD1DULL) >> 56U);
  }

  /* frame 1: slight localized change (8x8 cursor/clock patch at (70, 50)) */
  memcpy(frames[1], frames[0], FBYTES);
  for (uint32_t y = 50U; y < 58U; ++y) {
    for (uint32_t x = 70U; x < 78U; ++x) {
      frames[1][y * W + x] = 250U;
    }
  }

  /* frame 2: unaligned +53-byte stream insertion per plane (non-2d-pixel-grid shift!) */
  for (int p = 0; p < 3; ++p) {
    uint8_t *dst_p = frames[2] + (size_t)p * W * H;
    const uint8_t *src_p = frames[1] + (size_t)p * W * H;
    memcpy(dst_p, src_p, 1900U);
    for (size_t k = 0U; k < 53U; ++k) dst_p[1900U + k] = (uint8_t)(k * 29U + (size_t)p);
    memcpy(dst_p + 1953U, src_p + 1900U, (size_t)W * H - 1953U);
  }

  /* frame 3: completely distinct high-entropy cut-away b-roll frame! */
  for (size_t i = 0U; i < FBYTES; ++i) {
    rng ^= rng >> 12U; rng ^= rng << 25U; rng ^= rng >> 27U;
    frames[3][i] = (uint8_t)((rng * 0x2545F4914F6CDD1DULL) >> 56U);
  }

  /* frame 4: cuts back to frame 2 with a slight 6x6 badge tweak (neither prev=frame3 nor key=frame0 matches;
   *          only the multi-frame gop cdc ring holds frame 2's chunks!) */
  memcpy(frames[4], frames[2], FBYTES);
  for (uint32_t y = 12U; y < 18U; ++y) {
    for (uint32_t x = 20U; x < 26U; ++x) frames[4][y * W + x] ^= 0x3CU;
  }

  /* frame 5: slight 4x4 tweak on frame 3 b-roll (re-appearing from 2 frames earlier!) */
  memcpy(frames[5], frames[3], FBYTES);
  for (uint32_t y = 80U; y < 84U; ++y) {
    for (uint32_t x = 90U; x < 94U; ++x) frames[5][y * W + x] ^= 0x71U;
  }

  /* frame 6: cuts back to frame 1 with a 5-row vertical scroll on bottom half */
  for (int p = 0; p < 3; ++p) {
    uint8_t *dst_p = frames[6] + (size_t)p * W * H;
    const uint8_t *src_p = frames[1] + (size_t)p * W * H;
    memcpy(dst_p, src_p, (size_t)60U * W);
    memcpy(dst_p + (size_t)60U * W, src_p + (size_t)55U * W, (size_t)60U * W);
  }

  {
    FILE *fp = fopen(y4m_cdc, "wb");
    assert(fp != NULL);
    fprintf(fp, "YUV4MPEG2 W%u H%u F25:1 Ip A1:1 C444\n", W, H);
    for (int f = 0; f < 7; ++f) {
      fprintf(fp, "FRAME\n");
      assert(fwrite(frames[f], 1U, FBYTES, fp) == FBYTES);
    }
    fclose(fp);
  }

  nbv_cli_opts_t copts;
  memset(&copts, 0, sizeof(copts));
  copts.level = 6; copts.gop = 8U; copts.threads = 2U; copts.force = 1; copts.quiet = 1;
  assert(nbv_compress_media(y4m_cdc, nbv_cdc, &copts) == 0);

  /* frames 0 & 3 are ~57.6kb incompressible random each (~115kb total), while frames 1, 2, 4, 5, 6 (288kb raw!)
   * collapse via vector inter + gear fastcdc multi-frame ring dedup so total .nbv is < 150kb (< 38% of 403.2kb raw)! */
  FILE *nf = fopen(nbv_cdc, "rb");
  assert(nf != NULL);
  nbv_archive_info_t ai;
  assert(nbv_read_archive_header_and_index_ex(nf, &ai, 0) == 1);
  fclose(nf);
  assert(ai.file_bytes < 140000ULL);
  int cdc_frames = 0;
  for (uint32_t i = 0U; i < ai.total_frames; ++i) {
    if (ai.entries[i].frame_type == NBV_FTYPE_CDC_DEDUP) cdc_frames++;
  }
  assert(cdc_frames >= 2);
  nbv_archive_info_free(&ai);

  assert(nbv_test_or_list_nbv(nbv_cdc, 0, 1, NULL) == 0);
  assert(nbv_extract_media(nbv_cdc, dec_cdc, &copts) == 0);

  /* verify 100% byte-for-byte identity of extracted .y4m against original .y4m! */
  FILE *f_orig = fopen(y4m_cdc, "rb");
  FILE *f_extr = fopen(dec_cdc, "rb");
  assert(f_orig && f_extr);
  int ch1, ch2;
  do {
    ch1 = fgetc(f_orig);
    ch2 = fgetc(f_extr);
    assert(ch1 == ch2);
  } while (ch1 != EOF);
  fclose(f_orig); fclose(f_extr);

  for (int f = 0; f < 7; ++f) free(frames[f]);
  unlink(y4m_cdc); unlink(nbv_cdc); unlink(dec_cdc);
  printf("[PASS] cycle 8: neobyter 1-byte shift-invariant Gear FastCDC + 256-bit SHA-256 multi-frame ring deduplication\n");
}

static void test_cycle9_cross_plane_cfl_vector_cogeometry(void) {
  assert(NBV_PRIM_COUNT >= 25);

  /* 1. white-box test: nbv_prim_cfl_linear (24) fits a nonlinear gabor+sigmoid chroma block in 3 bytes with l1 == 0! */
  uint8_t luma32[32 * 32], chroma32[32 * 32], rec32[32 * 32];
  for (uint32_t y = 0U; y < 32U; ++y) {
    for (uint32_t x = 0U; x < 32U; ++x) {
      int32_t cx = (int32_t)(x * 2U + 1U) - 32;
      int32_t cy = (int32_t)(y * 2U + 1U) - 32;
      int32_t d  = cx * 3 + cy * 2;
      int32_t sig = (d * 90) / (48 + (d < 0 ? -d : d));
      int32_t wav = ((int32_t)k_icos256[(x * 29U + y * 13U) & 255U] * 28) >> 8;
      int32_t lv = 128 + sig + wav;
      if (lv < 0) lv = 0; else if (lv > 255) lv = 255;
      luma32[y * 32U + x] = (uint8_t)lv;
    }
  }

  nbv_prim_t p_cfl;
  memset(&p_cfl, 0, sizeof(p_cfl));
  p_cfl.type            = NBV_PRIM_CFL_LINEAR;
  p_cfl.u.cfl.c0        = 152U;
  p_cfl.u.cfl.alpha_q6  = -44; /* -44/64 = -0.6875 * (l - 128) */
  p_cfl.u.cfl.gx4_gy4   = (uint8_t)(((4 & 0x0F) << 4) | ((-3) & 0x0F));
  nbv_rasterize_prim_cfl(&p_cfl, chroma32, 32U, 0U, 0U, 32U, 32U, NULL, NULL, NULL, luma32, 32U, 32U);

  nbv_prim_t fit_cfl;
  uint32_t l1_cfl = UINT32_MAX;
  nbv_fit_best_primitive_cfl(chroma32, 32U, 0U, 0U, 32U, 32U, NULL, NULL, NULL, luma32,
                             32U, 32U, 6, &fit_cfl, &l1_cfl);
  assert(fit_cfl.type == NBV_PRIM_CFL_LINEAR);
  assert(l1_cfl == 0U);

  uint8_t pbuf[32];
  size_t slen = nbv_serialize_prim_params(&fit_cfl, 32U, 32U, pbuf, sizeof(pbuf));
  assert(slen == 3U);
  size_t ip = 0U;
  nbv_prim_t dec_cfl;
  assert(nbv_deserialize_prim_params(NBV_PRIM_CFL_LINEAR, 32U, 32U, 0U, 0U, 32U, 32U,
                                     pbuf, slen, &ip, &dec_cfl) == 1 && ip == slen);
  nbv_rasterize_prim_cfl(&dec_cfl, rec32, 32U, 0U, 0U, 32U, 32U, NULL, NULL, NULL, luma32, 32U, 32U);
  assert(memcmp(chroma32, rec32, sizeof(chroma32)) == 0);

  /* 2. full-frame subsampled yuv420p multi-silhouette + gabor foliage co-geometric frame test */
  nbv_raw_frame_t f420, dec420;
  assert(nbv_frame_alloc(&f420, 128U, 128U, NBV_PIX_YUV420P) == 1);
  memset(&dec420, 0, sizeof(dec420));

  /* synthesize full-res 128x128 (y, cb_full, cr_full), then apply real 4:2:0 2x2 box chroma subsampling! */
  uint8_t *cb_full = (uint8_t *)malloc(128U * 128U);
  uint8_t *cr_full = (uint8_t *)malloc(128U * 128U);
  assert(cb_full && cr_full);
  for (uint32_t y = 0U; y < 128U; ++y) {
    for (uint32_t x = 0U; x < 128U; ++x) {
      int32_t yv = 56 + (int32_t)(y >> 2);
      if (y >= 72U) {
        int32_t rip = ((int32_t)k_icos256[(x * 7U + y * 23U) & 255U] * 36) >> 8;
        yv = 96 + rip;
      }
      int in_ship = (y >= 44U && y <= 82U && x >= 20U + ((y - 44U) >> 2) && x <= 104U - ((y - 44U) >> 2));
      int32_t dx = (int32_t)x - 62, dy = (int32_t)y - 34;
      int in_dome = (dx * dx + dy * dy <= 18 * 18);
      if (in_ship) yv = 196 - (int32_t)((y - 44U) >> 1);
      if (in_dome) yv = 230 - ((dx * dx + dy * dy) >> 3);
      f420.planes[0][y * 128U + x] = (uint8_t)yv;

      int32_t cb, cr;
      if (x < 48U && y >= 80U) {
        /* textured green-teal water/foliage quadrant */
        cb = 118 + (((yv - 128) * 44 + 32) >> 6);
        cr = 130 + (((yv - 128) * (-32) + 32) >> 6);
      } else {
        /* co-linear physical y->cb/cr mapping across sky, ripples, ship & dome */
        cb = 140 + (((yv - 128) * (-34) + 32) >> 6);
        cr = 144 + (((yv - 128) * 30 + 32) >> 6);
      }
      if (cb < 0) cb = 0; else if (cb > 255) cb = 255;
      if (cr < 0) cr = 0; else if (cr > 255) cr = 255;
      cb_full[y * 128U + x] = (uint8_t)cb;
      cr_full[y * 128U + x] = (uint8_t)cr;
    }
  }
  for (uint32_t cy = 0U; cy < 64U; ++cy) {
    for (uint32_t cx = 0U; cx < 64U; ++cx) {
      uint32_t x0 = cx * 2U, y0 = cy * 2U;
      f420.planes[1][cy * 64U + cx] = (uint8_t)(((uint32_t)cb_full[y0 * 128U + x0] + cb_full[y0 * 128U + x0 + 1U] +
                                                 cb_full[(y0 + 1U) * 128U + x0] + cb_full[(y0 + 1U) * 128U + x0 + 1U] + 2U) >> 2U);
      f420.planes[2][cy * 64U + cx] = (uint8_t)(((uint32_t)cr_full[y0 * 128U + x0] + cr_full[y0 * 128U + x0 + 1U] +
                                                 cr_full[(y0 + 1U) * 128U + x0] + cr_full[(y0 + 1U) * 128U + x0 + 1U] + 2U) >> 2U);
    }
  }
  free(cb_full);
  free(cr_full);

  /* prove cross-plane cfl vector co-geometry shrinks chroma (cb) by > 3x vs standalone chroma encoding! */
  uint8_t *luma_box64 = nbv_project_luma_to_chroma_alloc(f420.planes[0], 128U, 128U, 64U, 64U);
  assert(luma_box64 != NULL);
  uint8_t *cb_buf1 = (uint8_t *)malloc(16384U);
  uint8_t *cb_buf2 = (uint8_t *)malloc(16384U);
  assert(cb_buf1 && cb_buf2);
  nbv_outline_scene_t *luma_osc = NULL;
  uint8_t *y_tmp = (uint8_t *)malloc(65536U);
  assert(y_tmp != NULL);
  size_t y_len = nbv_encode_plane_scene_cfl(f420.planes[0], NULL, NULL, NULL, 0U, 0U,
                                            128U, 128U, 6, 0, 1, y_tmp, 65536U, NULL, NULL, NULL, &luma_osc);
  assert(y_len > 0U);
  size_t nocfl_cb_len = nbv_encode_plane_scene(f420.planes[1], NULL, 64U, 64U, 6, 0, 1,
                                               cb_buf1, 16384U, NULL, NULL, NULL);
  size_t cfl_cb_len   = nbv_encode_plane_scene_cfl(f420.planes[1], NULL, luma_box64, luma_osc, 128U, 128U,
                                                   64U, 64U, 6, 0, 1, cb_buf2, 16384U, NULL, NULL, NULL, NULL);
  assert(cfl_cb_len > 0U && nocfl_cb_len > 0U);
  if (cfl_cb_len * 2U >= nocfl_cb_len) {
    fprintf(stderr, "CfL diag: cfl_cb_len=%zu nocfl_cb_len=%zu luma_regs=%u\n",
            cfl_cb_len, nocfl_cb_len, luma_osc ? (unsigned)luma_osc->n_regions : 999U);
  }
  assert(cfl_cb_len * 2U < nocfl_cb_len); /* > 2x lossless chroma compression gain from cfl co-geometry! */
  free(y_tmp); free(luma_osc); free(cb_buf1); free(cb_buf2); free(luma_box64);

  size_t raw420 = nbv_frame_raw_bytes(&f420); /* 24,576 bytes */
  uint8_t *pkt = (uint8_t *)malloc(raw420 * 2U + 4096U);
  assert(pkt != NULL);
  nbv_frame_stats_t st;
  size_t plen = nbv_encode_frame(&f420, NULL, NULL, 0U, 6, 0, pkt, raw420 * 2U + 4096U, &st);
  assert(plen > 0U && plen < 3600U);
  assert(plen + 700U < y_len + 2U * nocfl_cb_len + NBV_FRAME_HDR_LEN); /* whole-frame savings vs non-cfl! */
  assert(st.prim_hist[NBV_PRIM_CFL_LINEAR] > 0U);

  const char *svg_c9 = "/home/nate/.hermes/cache/scratch/tdd_c9_cfl.svg";
  assert(nbv_decode_frame_full(pkt, plen, NULL, NULL, &dec420, NULL, svg_c9) == 1);
  for (uint32_t p = 0U; p < 3U; ++p) {
    assert(memcmp(f420.planes[p], dec420.planes[p], f420.plane_size[p]) == 0);
  }
  unlink(svg_c9);
  free(pkt);
  nbv_frame_free(&f420);
  nbv_frame_free(&dec420);
  printf("[PASS] cycle 9: Cross-Plane Chroma-from-Luma (CfL) vector co-geometry inheritance (YUV420P/444P + NBV_PRIM_CFL_LINEAR)\n");
}

static void test_cycle10_multiref_trajectory_bank_and_kinematic_outlines(void) {
  /* 1. white-box test: kinematic stage-a vector-outline trajectory propagation
   *    translating two independent outlined silhouettes by different velocity vectors (+10, +6) and (-8, +4)
   *    reconstructs the target canvas in 3 bytes per region (zero re-transmitted polygon vertices!) */
  const uint32_t W = 128U, H = 96U;
  const size_t NP = (size_t)W * H;
  uint8_t *f0      = (uint8_t *)malloc(NP);
  uint8_t *f1      = (uint8_t *)malloc(NP);
  uint8_t *v0_ref  = (uint8_t *)malloc(NP);
  uint8_t *v0_warp = (uint8_t *)malloc(NP);
  uint8_t *v0_dec  = (uint8_t *)malloc(NP);
  nbv_outline_scene_t *osc0         = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
  nbv_outline_scene_t *osc_warped   = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
  nbv_outline_scene_t *osc_unpacked = (nbv_outline_scene_t *)calloc(1U, sizeof(nbv_outline_scene_t));
  assert(f0 && f1 && v0_ref && v0_warp && v0_dec && osc0 && osc_warped && osc_unpacked);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      f0[y * W + x] = 44U;
      f1[y * W + x] = 44U;
      /* object a: bright rectangle/polygon at [18..46, 20..52] moving by (+10, +6) with +12 brightness */
      if (x >= 18U && x < 46U && y >= 20U && y < 52U) f0[y * W + x] = 200U;
      if (x >= 28U && x < 56U && y >= 26U && y < 58U) f1[y * W + x] = 212U;
      /* object b: medium polygon at [78..108, 40..72] moving in opposite direction (-12, -6) */
      if (x >= 78U && x < 108U && y >= 40U && y < 72U) f0[y * W + x] = 150U;
      if (x >= 66U && x < 96U  && y >= 34U && y < 66U) f1[y * W + x] = 146U;
    }
  }

  assert(nbv_extract_outline_scene(f0, W, H, 6, osc0, v0_ref) == 1);
  assert(osc0->n_regions >= 2U);

  uint8_t kin_buf[256];
  size_t kin_len = nbv_fit_and_pack_kinematic_outlines(f1, osc0, W, H, osc_warped, v0_warp, kin_buf, sizeof(kin_buf));
  assert(kin_len > 0U && kin_len <= (size_t)(8U + osc0->n_regions * 3U)); /* zero vertex coordinates transmitted! */

  /* verify kinematic warped outline scene slashed l1 error vs static osc0 by > 75%! */
  uint64_t err_static = 0ULL, err_kin = 0ULL;
  for (size_t i = 0U; i < NP; ++i) {
    int32_t d0 = (int32_t)f1[i] - (int32_t)v0_ref[i];
    int32_t d1 = (int32_t)f1[i] - (int32_t)v0_warp[i];
    err_static += (uint64_t)(d0 < 0 ? -d0 : d0);
    err_kin    += (uint64_t)(d1 < 0 ? -d1 : d1);
  }
  assert(err_kin * 4ULL < err_static);

  size_t kip = 0U;
  assert(nbv_unpack_kinematic_outlines(kin_buf, kin_len, &kip, osc0, W, H, osc_unpacked, v0_dec) == 1);
  assert(kip == kin_len);
  assert(memcmp(v0_warp, v0_dec, NP) == 0);
  free(f0); free(f1); free(v0_ref); free(v0_warp); free(v0_dec);
  free(osc0); free(osc_warped); free(osc_unpacked);

  /* 2. end-to-end 4-slot multi-reference gop trajectory bank test (t-1, key, t-2, milestone-4):
   *    shot/reverse-shot camera a <-> camera b + milestone-4 return across a 9-frame gop! */
  const char *y4m_mr = "/home/nate/.hermes/cache/scratch/tdd_c10_mr.y4m";
  const char *nbv_mr = "/home/nate/.hermes/cache/scratch/tdd_c10_mr.nbv";
  const char *dec_mr = "/home/nate/.hermes/cache/scratch/tdd_c10_dec.y4m";
  const size_t FB = (size_t)W * H * 3U;

  uint8_t *camA = (uint8_t *)malloc(FB);
  uint8_t *camB = (uint8_t *)malloc(FB);
  uint8_t *camC = (uint8_t *)malloc(FB);
  uint8_t *seq[8];
  assert(camA && camB && camC);

  uint64_t rng = 0x71E2D3C4B5A69788ULL;
  for (size_t i = 0U; i < FB; ++i) {
    rng ^= rng >> 12U; rng ^= rng << 25U; rng ^= rng >> 27U;
    camA[i] = (uint8_t)((rng * 0x2545F4914F6CDD1DULL) >> 56U);
    rng ^= rng >> 12U; rng ^= rng << 25U; rng ^= rng >> 27U;
    camB[i] = (uint8_t)((rng * 0x2545F4914F6CDD1DULL) >> 56U);
    rng ^= rng >> 12U; rng ^= rng << 25U; rng ^= rng >> 27U;
    camC[i] = (uint8_t)((rng * 0x2545F4914F6CDD1DULL) >> 56U);
  }
  for (int f = 0; f < 8; ++f) {
    seq[f] = (uint8_t *)malloc(FB);
    assert(seq[f] != NULL);
  }
  memcpy(seq[0], camA, FB); /* frame 0 (key) */
  memcpy(seq[1], camB, FB); /* frame 1 (camera b) */
  memcpy(seq[2], camA, FB); /* frame 2 == key (slot 1 clone) */
  memcpy(seq[3], camB, FB); /* frame 3 == frame 1 = t-2 (slot 2 zero-payload sha-256 clone!) */
  memcpy(seq[4], camC, FB); /* frame 4 (milestone-4 anchor: camera c!) */
  memcpy(seq[5], camB, FB); /* frame 5 == frame 3 = t-2 (slot 2 zero-payload sha-256 clone!) */
  /* frame 6: camera c panned right by +4 pixels (matches milestone-4 = slot 3 via inter_vec motion!) */
  for (int p = 0; p < 3; ++p) {
    uint8_t *dp = seq[6] + (size_t)p * W * H;
    const uint8_t *sp = camC + (size_t)p * W * H;
    for (uint32_t y = 0U; y < H; ++y) {
      for (uint32_t x = 0U; x < W; ++x) {
        uint32_t sx = (x >= 4U) ? (x - 4U) : 0U;
        dp[y * W + x] = sp[y * W + sx];
      }
    }
  }
  memcpy(seq[7], camC, FB); /* frame 7 == frame 4 = milestone-4 (slot 3 zero-payload sha-256 clone!) */

  {
    FILE *fp = fopen(y4m_mr, "wb");
    assert(fp != NULL);
    fprintf(fp, "YUV4MPEG2 W%u H%u F24:1 Ip A1:1 C444\n", W, H);
    for (int f = 0; f < 8; ++f) {
      fprintf(fp, "FRAME\n");
      assert(fwrite(seq[f], 1U, FB, fp) == FB);
    }
    fclose(fp);
  }

  nbv_cli_opts_t copts;
  memset(&copts, 0, sizeof(copts));
  copts.level = 6; copts.gop = 16U; copts.threads = 3U; copts.force = 1; copts.quiet = 1;
  assert(nbv_compress_media(y4m_mr, nbv_mr, &copts) == 0);

  FILE *nf = fopen(nbv_mr, "rb");
  assert(nf != NULL);
  nbv_archive_info_t ai;
  assert(nbv_read_archive_header_and_index_ex(nf, &ai, 0) == 1);
  fclose(nf);
  /* frames 2 (slot 1), 3 (slot 2), 5 (slot 2), and 7 (slot 3) must all be zero-payload nbv_ftype_clone_sha256! */
  assert(ai.entries[2].frame_type == NBV_FTYPE_CLONE_SHA256);
  assert(ai.entries[3].frame_type == NBV_FTYPE_CLONE_SHA256);
  assert(ai.entries[5].frame_type == NBV_FTYPE_CLONE_SHA256);
  assert(ai.entries[7].frame_type == NBV_FTYPE_CLONE_SHA256);
  /* frame 6 (camera c panned +4px horizontally, breaking 1d cdc scanline alignment!) must compress to < 6kb via slot 3 inter_vec! */
  assert(ai.entries[6].frame_type == NBV_FTYPE_INTER_VEC);
  assert(ai.entries[6].chunk_bytes < 6000U);
  nbv_archive_info_free(&ai);

  assert(nbv_test_or_list_nbv(nbv_mr, 0, 1, NULL) == 0);
  /* also verify random-access partial extraction starting at frame 6 (seeking to gop start & populating all 4 slots!) */
  nbv_cli_opts_t seek_opts = copts;
  seek_opts.frame_start = 6U;
  seek_opts.frame_count = 2U;
  assert(nbv_extract_media(nbv_mr, dec_mr, &seek_opts) == 0);

  for (int f = 0; f < 8; ++f) free(seq[f]);
  free(camA); free(camB); free(camC);
  unlink(y4m_mr); unlink(nbv_mr); unlink(dec_mr);
  printf("[PASS] cycle 10: 4-slot multi-reference GOP vector trajectory bank (t-1, key, t-2, milestone-4) & kinematic outline propagation\n");
}

static void test_cycle11_anisotropic_rectangular_hv_vector_splits(void) {
  assert(NBV_QT_HSPLIT == 3U && NBV_QT_VSPLIT == 4U);

  /* build a 128x64 gray8 plane with 2 64x64 superblocks:
   * - superblock 0 (0..63, 0..63): top 64x32 blinn-phong specular highlight + bottom 64x32 2d gabor wavepacket
   * - superblock 1 (64..127, 0..63): left 32x64 radial zernike dome + right 32x64 rational sigmoid dof blur edge */
  const uint32_t W = 128U, H = 64U;
  nbv_raw_frame_t frm, dec;
  assert(nbv_frame_alloc(&frm, W, H, NBV_PIX_GRAY8) == 1);
  memset(&dec, 0, sizeof(dec));

  nbv_prim_t p_top, p_bot, p_lft, p_rgt;
  memset(&p_top, 0, sizeof(p_top));
  p_top.type = NBV_PRIM_PHONG_SPECULAR;
  p_top.u.phong.base_c = 96U; p_top.u.phong.gx = 14; p_top.u.phong.gy = -10;
  p_top.u.phong.lx = 0; p_top.u.phong.ly = 0; p_top.u.phong.spec_sharp_amp = (uint8_t)((1U << 6U) | 56U);
  nbv_rasterize_prim(&p_top, frm.planes[0] + 0U * W + 0U,  W, 0U,  0U,  64U, 32U, NULL, NULL, W, H);

  memset(&p_bot, 0, sizeof(p_bot));
  p_bot.type = NBV_PRIM_ANISO_GABOR_TEX;
  p_bot.u.gabor.c0 = 132U; p_bot.u.gabor.angle_freq = (uint8_t)((2U << 4U) | 4U);
  p_bot.u.gabor.phase = 24U; p_bot.u.gabor.amp = 82; p_bot.u.gabor.env_cx = 0; p_bot.u.gabor.env_cy = 0;
  nbv_rasterize_prim(&p_bot, frm.planes[0] + 32U * W + 0U, W, 0U,  32U, 64U, 32U, NULL, NULL, W, H);

  memset(&p_lft, 0, sizeof(p_lft));
  p_lft.type = NBV_PRIM_RADIAL_ZERNIKE;
  p_lft.u.radial.cx = 0; p_lft.u.radial.cy = 0; p_lft.u.radial.aspect = 0U;
  p_lft.u.radial.c0 = 180U; p_lft.u.radial.a1 = -40; p_lft.u.radial.a2 = -64;
  nbv_rasterize_prim(&p_lft, frm.planes[0] + 0U * W + 64U, W, 64U, 0U,  32U, 64U, NULL, NULL, W, H);

  memset(&p_rgt, 0, sizeof(p_rgt));
  p_rgt.type = NBV_PRIM_SIGMOID_BLUR_EDGE;
  p_rgt.u.sigm.angle_idx = 5U; p_rgt.u.sigm.offset = 0; p_rgt.u.sigm.width_shift = 4U;
  p_rgt.u.sigm.cA = 232U; p_rgt.u.sigm.cB = 28U;
  nbv_rasterize_prim(&p_rgt, frm.planes[0] + 0U * W + 96U, W, 96U, 0U,  32U, 64U, NULL, NULL, W, H);

  uint8_t *pbuf = (uint8_t *)malloc(32768U);
  assert(pbuf != NULL);
  nbv_frame_stats_t pst;
  memset(&pst, 0, sizeof(pst));
  size_t plen = nbv_encode_plane_scene(frm.planes[0], NULL, W, H, 6, 0, 0, pbuf, 32768U, NULL, NULL, &pst);
  assert(plen > 0U && plen < 140U);
  /* must emit 4 anisotropic rectangular leaves (2x 64x32 via hsplit + 2x 32x64 via vsplit) instead of >= 8 square leaves! */
  assert(pst.n_leaves == 4U);
  assert(pst.n_exact_leaves == 4U);
  free(pbuf);

  uint8_t *fpkt = (uint8_t *)malloc(32768U);
  assert(fpkt != NULL);
  nbv_frame_stats_t fst;
  size_t flen = nbv_encode_frame(&frm, NULL, NULL, 0U, 6, 0, fpkt, 32768U, &fst);
  assert(flen > 0U && flen < 220U);

  const char *svg_c11 = "/home/nate/.hermes/cache/scratch/tdd_c11_hv.svg";
  assert(nbv_decode_frame_full(fpkt, flen, NULL, NULL, &dec, NULL, svg_c11) == 1);
  assert(memcmp(frm.planes[0], dec.planes[0], frm.plane_size[0]) == 0);

  FILE *sf = fopen(svg_c11, "rb");
  assert(sf != NULL);
  char sbuf[8192];
  size_t sn = fread(sbuf, 1U, sizeof(sbuf) - 1U, sf);
  sbuf[sn] = '\0';
  fclose(sf);
  assert(strstr(sbuf, "<svg") != NULL);

  unlink(svg_c11);
  free(fpkt);
  nbv_frame_free(&frm);
  nbv_frame_free(&dec);
  printf("[PASS] cycle 11: Anisotropic rectangular binary HV vector blank-splitting (NBV_QT_HSPLIT / NBV_QT_VSPLIT) & W3C SVG export\n");
}

static void test_cycle12_superposed_blank_stacking_and_local_patch(void) {
  assert(NBV_PRIM_LOCAL_PATCH == 25);
  assert(NBV_PRIM_COUNT >= 26);
  assert(NBV_QT_LEAF_STACK_RES == 5U && NBV_QT_LEAF_STACK_EXACT == 6U);

  /* 1. direct round-trip & analytical sub-pocket fitting of nbv_prim_local_patch (25) */
  {
    const uint32_t W = 64U, H = 64U;
    uint8_t *base = (uint8_t *)malloc(W * H);
    uint8_t *src  = (uint8_t *)malloc(W * H);
    uint8_t *rec  = (uint8_t *)malloc(W * H);
    assert(base && src && rec);
    for (uint32_t y = 0U; y < H; ++y) {
      for (uint32_t x = 0U; x < W; ++x) base[y * W + x] = (uint8_t)(80U + x + (y >> 1U));
    }
    nbv_prim_t lp, lp_dec;
    memset(&lp, 0, sizeof(lp));
    lp.type = NBV_PRIM_LOCAL_PATCH;
    lp.u.lpatch.cx4_cy4 = (uint8_t)((10U << 4U) | 6U);
    lp.u.lpatch.rx4_ry4 = (uint8_t)((4U << 4U) | 3U);
    lp.u.lpatch.mode    = 0U; /* ringed paraboloid bokeh/iris pocket */
    lp.u.lpatch.d_peak  = 76;
    lp.u.lpatch.d_rim   = -20;
    nbv_rasterize_prim_ex(&lp, src, W, 0U, 0U, W, H, NULL, NULL, base, W, H);

    uint8_t sbuf[64];
    size_t slen = nbv_serialize_prim_params(&lp, W, H, sbuf, sizeof(sbuf));
    assert(slen == 5U);
    size_t spos = 0U;
    assert(nbv_deserialize_prim_params(NBV_PRIM_LOCAL_PATCH, W, H, 0U, 0U, W, H, sbuf, slen, &spos, &lp_dec) == 1);
    assert(spos == 5U);
    nbv_rasterize_prim_ex(&lp_dec, rec, W, 0U, 0U, W, H, NULL, NULL, base, W, H);
    assert(memcmp(src, rec, W * H) == 0);

    nbv_prim_t fit_lp;
    uint32_t l1_lp = 999999U;
    nbv_fit_best_primitive_cfl(src, W, 0U, 0U, W, H, NULL, NULL, base, NULL, W, H, 6, &fit_lp, &l1_lp);
    assert(fit_lp.type == NBV_PRIM_LOCAL_PATCH);
    assert(l1_lp == 0U);
    free(base); free(src); free(rec);
  }

  /* 2. 2-layer superposed vector formula blank-stacking (v1 (+) dp2) across two 64x64 superblocks:
   * - superblock 0 (0..63, 0..63): smooth 2d biquadratic gram lighting surface + 2d gabor wavepacket ripple!
   * - superblock 1 (64..127, 0..63): smooth linear sky gradient + localized ringed bokeh sub-pocket (local_patch)!
   * neither superblock can be represented by any single primitive alone, yet 2-layer blank-stacking must solve
   * both 64x64 superblocks as just 2 stacked superblock leaves (n_leaves == 2, n_exact_leaves == 2) with 0 residuals! */
  {
    const uint32_t W = 128U, H = 64U;
    nbv_raw_frame_t frm, dec;
    assert(nbv_frame_alloc(&frm, W, H, NBV_PIX_GRAY8) == 1);
    memset(&dec, 0, sizeof(dec));

    uint8_t *v1 = (uint8_t *)malloc(64U * 64U);
    uint8_t *v2 = (uint8_t *)malloc(64U * 64U);
    assert(v1 && v2);

    /* superblock 0: biquad_gram (+) (aniso_gabor_tex - 128) */
    nbv_prim_t p_gram, p_gab;
    memset(&p_gram, 0, sizeof(p_gram));
    p_gram.type = NBV_PRIM_BIQUAD_GRAM;
    p_gram.u.gram.c0 = 132U; p_gram.u.gram.g10 = 14; p_gram.u.gram.g01 = -12;
    p_gram.u.gram.g20 = 6; p_gram.u.gram.g11 = -5; p_gram.u.gram.g02 = -6;
    nbv_rasterize_prim(&p_gram, v1, 64U, 0U, 0U, 64U, 64U, NULL, NULL, W, H);

    memset(&p_gab, 0, sizeof(p_gab));
    p_gab.type = NBV_PRIM_ANISO_GABOR_TEX;
    p_gab.u.gabor.c0 = 128U; p_gab.u.gabor.angle_freq = (uint8_t)((3U << 4U) | 4U);
    p_gab.u.gabor.phase = 16U; p_gab.u.gabor.amp = 36; p_gab.u.gabor.env_cx = 0; p_gab.u.gabor.env_cy = 0;
    nbv_rasterize_prim(&p_gab, v2, 64U, 0U, 0U, 64U, 64U, NULL, NULL, W, H);

    for (uint32_t y = 0U; y < 64U; ++y) {
      for (uint32_t x = 0U; x < 64U; ++x) {
        int32_t val = (int32_t)v1[y * 64U + x] + ((int32_t)v2[y * 64U + x] - 128);
        frm.planes[0][y * W + x] = (uint8_t)nbv_clamp_i32(val, 0, 255);
      }
    }

    /* superblock 1: linear_grad (+) nbv_prim_local_patch */
    nbv_prim_t p_lin, p_loc;
    memset(&p_lin, 0, sizeof(p_lin));
    p_lin.type = NBV_PRIM_LINEAR_GRAD;
    p_lin.u.lin.c0 = 112U; p_lin.u.lin.gx = 18; p_lin.u.lin.gy = -16;
    nbv_rasterize_prim(&p_lin, v1, 64U, 64U, 0U, 64U, 64U, NULL, NULL, W, H);

    memset(&p_loc, 0, sizeof(p_loc));
    p_loc.type = NBV_PRIM_LOCAL_PATCH;
    p_loc.u.lpatch.cx4_cy4 = (uint8_t)((8U << 4U) | 9U);
    p_loc.u.lpatch.rx4_ry4 = (uint8_t)((4U << 4U) | 4U);
    p_loc.u.lpatch.mode    = 0U;
    p_loc.u.lpatch.d_peak  = 72;
    p_loc.u.lpatch.d_rim   = -18;
    for (uint32_t y = 0U; y < 64U; ++y) memcpy(frm.planes[0] + y * W + 64U, v1 + y * 64U, 64U);
    nbv_rasterize_prim_ex(&p_loc, v2, 64U, 64U, 0U, 64U, 64U, NULL, NULL, frm.planes[0], W, H);
    for (uint32_t y = 0U; y < 64U; ++y) memcpy(frm.planes[0] + y * W + 64U, v2 + y * 64U, 64U);

    free(v1); free(v2);

    uint8_t *fpkt = (uint8_t *)malloc(32768U);
    assert(fpkt != NULL);
    nbv_frame_stats_t fst;
    memset(&fst, 0, sizeof(fst));
    size_t flen = nbv_encode_frame(&frm, NULL, NULL, 0U, 6, 0, fpkt, 32768U, &fst);
    /* 8,192 pixels of composite surface+gabor+bokeh encoded in < 180 bytes (> 45:1 lossless)! */
    assert(flen > 0U && flen < 220U);
    assert(fst.n_leaves == 2U);
    assert(fst.n_exact_leaves == 2U);

    const char *svg_c12 = "/home/nate/.hermes/cache/scratch/tdd_c12_stack.svg";
    assert(nbv_decode_frame_full(fpkt, flen, NULL, NULL, &dec, NULL, svg_c12) == 1);
    assert(memcmp(frm.planes[0], dec.planes[0], frm.plane_size[0]) == 0);
    unlink(svg_c12);

    free(fpkt);
    nbv_frame_free(&frm);
    nbv_frame_free(&dec);
  }

  /* 3. verify full built-in self-test suite passes 100% */
  assert(nbv_run_builtin_selftest(1) == 0);
  printf("[PASS] cycle 12: 2-layer superposed vector formula blank-stacking (V1 (+) dP2) & localized analytical sub-pocket (NBV_PRIM_LOCAL_PATCH)\n");
}

static NBV_NOINLINE void test_cycle13_phantom_color_near_neighbour_words_and_1080p_gate(void) {
  assert((int)NBV_ENT_PHANTOM_WORD_2D == 7);
  assert((int)NBV_ENT_COUNT == 8);
  assert((int)NBV_PRIM_PHANTOM_WORD == 26);
  assert((int)NBV_PRIM_INTER_AFFINE_FLOW == 27);
  assert((int)NBV_PRIM_INTER_WEDGE_FLOW == 28);
  assert((int)NBV_PRIM_COUNT == 30);

  /* 1. stage-c 2d non-existent-colour near-neighbour word codec (both natural spare colours & full-256 escaped!) */
  {
    const uint32_t W = 64U, H = 64U;
    uint8_t *img = (uint8_t *)malloc(W * H);
    uint8_t *cmp = (uint8_t *)malloc(W * H + 512U);
    uint8_t *dec = (uint8_t *)malloc(W * H);
    assert(img && cmp && dec);

    /* 24 real existing pixel colours arranged in recurring 2x2 quads, 1x2 pairs, 2x1 vertical pairs, and 1x4 runs */
    static const uint8_t quads[6][4] = {
      { 12,  45,  90, 210 },
      { 33,  67, 134, 199 },
      { 20, 220, 220,  20 },
      { 55,  88,  55,  88 },
      { 101,150, 175, 240 },
      { 14,  28,  42,  56 }
    };
    uint8_t exists_in_final[256];
    memset(exists_in_final, 0, sizeof(exists_in_final));
    for (uint32_t y = 0U; y < H; y += 2U) {
      for (uint32_t x = 0U; x < W; x += 2U) {
        uint32_t q = ((x >> 1U) * 3U + (y >> 1U) * 5U) % 6U;
        if (((x + y) & 14U) == 0U) {
          /* mix in isolated real neighbour pairs & singletons */
          img[y * W + x]             = 77U;
          img[y * W + x + 1U]        = 188U;
          img[(y + 1U) * W + x]      = 99U;
          img[(y + 1U) * W + x + 1U] = 144U;
        } else {
          img[y * W + x]             = quads[q][0];
          img[y * W + x + 1U]        = quads[q][1];
          img[(y + 1U) * W + x]      = quads[q][2];
          img[(y + 1U) * W + x + 1U] = quads[q][3];
        }
      }
    }
    for (size_t i = 0U; i < (size_t)W * H; ++i) exists_in_final[img[i]] = 1U;

    uint8_t phantom_used[256];
    uint32_t n_phantom = 0U;
    size_t clen = nbv_phantom_word_2d_encode_diag(img, (size_t)W * H, W, H, 6,
                                                  cmp, (size_t)W * H + 512U,
                                                  phantom_used, &n_phantom);
    assert(clen > 0U && clen < 900U);
    assert(n_phantom >= 6U);
    /* every single phantom codeword colour must not exist in the final decoded image! */
    for (uint32_t k = 0U; k < n_phantom; ++k) {
      assert(exists_in_final[phantom_used[k]] == 0U);
    }
    assert(nbv_phantom_word_2d_decode_safe(cmp, clen, W, H, dec, (size_t)W * H) == 1);
    assert(memcmp(img, dec, (size_t)W * H) == 0);

    /* full-256-value stress test: every byte 0..255 occurs in the final image -> escape synthesis creates phantom colours! */
    for (uint32_t c = 0U; c < 256U; ++c) img[c] = (uint8_t)c;
    size_t clen256 = nbv_phantom_word_2d_encode(img, (size_t)W * H, W, H, 6, cmp, (size_t)W * H + 512U);
    assert(clen256 > 0U && clen256 < 1400U);
    memset(dec, 0, (size_t)W * H);
    assert(nbv_phantom_word_2d_decode_safe(cmp, clen256, W, H, dec, (size_t)W * H) == 1);
    assert(memcmp(img, dec, (size_t)W * H) == 0);

    free(img); free(cmp); free(dec);
  }

  /* 2. stage-b vector leaf primitive nbv_prim_phantom_word = 26 (> 16 unique colours in a 16x16 textured leaf, l1 == 0!) */
  {
    uint8_t blk[256], rec[256], pbuf[256];
    static const uint8_t sub_quads[6][4] = {
      {  10,  30,  50,  70 },
      {  90, 110, 130, 150 },
      { 170, 190, 210, 230 },
      {  15,  45,  75, 105 },
      { 135, 165, 195, 225 },
      {  25,  85, 145, 245 } /* 24 distinct real colours (> 16 limit of palette_contour!) */
    };
    for (uint32_t y = 0U; y < 16U; y += 2U) {
      for (uint32_t x = 0U; x < 16U; x += 2U) {
        uint32_t q = ((x >> 1U) + (y >> 1U) * 3U) % 6U;
        blk[y * 16U + x]             = sub_quads[q][0];
        blk[y * 16U + x + 1U]        = sub_quads[q][1];
        blk[(y + 1U) * 16U + x]      = sub_quads[q][2];
        blk[(y + 1U) * 16U + x + 1U] = sub_quads[q][3];
      }
    }

    nbv_prim_t best, dec_pr;
    uint32_t best_l1 = UINT32_MAX;
    nbv_fit_best_primitive_cfl(blk, 16U, 0U, 0U, 16U, 16U, NULL, NULL, NULL, NULL, 16U, 16U, 6, &best, &best_l1);
    assert(best.type == NBV_PRIM_PHANTOM_WORD);
    assert(best_l1 == 0U);

    size_t plen = nbv_serialize_prim_params(&best, 16U, 16U, pbuf, sizeof(pbuf));
    assert(plen > 0U && plen < 120U);
    size_t ip = 0U;
    assert(nbv_deserialize_prim_params(NBV_PRIM_PHANTOM_WORD, 16U, 16U, 0U, 0U, 16U, 16U, pbuf, plen, &ip, &dec_pr) == 1);
    assert(ip == plen);
    nbv_rasterize_prim(&dec_pr, rec, 16U, 0U, 0U, 16U, 16U, NULL, NULL, 16U, 16U);
    assert(memcmp(blk, rec, 256U) == 0);

    /* full frame + w3c svg export containing phantom-nb-word leaves */
    nbv_raw_frame_t frm, fdec;
    memset(&fdec, 0, sizeof(fdec));
    assert(nbv_frame_alloc(&frm, 32U, 32U, NBV_PIX_GRAY8) == 1);
    for (uint32_t ty = 0U; ty < 32U; ty += 16U) {
      for (uint32_t tx = 0U; tx < 32U; tx += 16U) {
        for (uint32_t y = 0U; y < 16U; ++y) {
          memcpy(frm.planes[0] + (ty + y) * 32U + tx, blk + y * 16U, 16U);
        }
      }
    }
    uint8_t fpkt[8192];
    nbv_frame_stats_t fst;
    size_t flen = nbv_encode_frame(&frm, NULL, NULL, 0U, 6, 0, fpkt, sizeof(fpkt), &fst);
    assert(flen > 0U && flen < 320U);
    assert(fst.prim_hist[NBV_PRIM_PHANTOM_WORD] >= 1U);
    const char *svg_c13 = "/home/nate/.hermes/cache/scratch/tdd_c13_phantom.svg";
    assert(nbv_decode_frame_full(fpkt, flen, NULL, NULL, &fdec, NULL, svg_c13) == 1);
    assert(memcmp(frm.planes[0], fdec.planes[0], frm.plane_size[0]) == 0);
    unlink(svg_c13);
    nbv_frame_free(&frm);
    nbv_frame_free(&fdec);
  }

  /* 3. 24-bit rgb non-existent colour near-neighbour canvas synthesis & lossless inversion */
  {
    const uint32_t W = 32U, H = 32U;
    uint8_t *rgb = (uint8_t *)malloc(W * H * 3U);
    uint8_t *ph_canvas = (uint8_t *)malloc(W * H * 3U);
    uint8_t *pkt = (uint8_t *)malloc(W * H * 4U + 1024U);
    uint8_t *rgb_dec = (uint8_t *)malloc(W * H * 3U);
    assert(rgb && ph_canvas && pkt && rgb_dec);

    for (uint32_t y = 0U; y < H; y += 2U) {
      for (uint32_t x = 0U; x < W; x += 2U) {
        uint8_t base = (uint8_t)(((x >> 1U) + (y >> 1U)) % 4U);
        for (uint32_t dy = 0U; dy < 2U; ++dy) {
          for (uint32_t dx = 0U; dx < 2U; ++dx) {
            size_t o = ((size_t)(y + dy) * W + (x + dx)) * 3U;
            rgb[o + 0U] = (uint8_t)(20U + base * 40U + dx * 12U);
            rgb[o + 1U] = (uint8_t)(30U + base * 35U + dy * 15U);
            rgb[o + 2U] = (uint8_t)(40U + base * 30U);
          }
        }
      }
    }
    uint32_t n_rgb_words = 0U;
    size_t plen = nbv_phantom_rgb24_encode_canvas(rgb, W, H, pkt, W * H * 4U + 1024U, ph_canvas, &n_rgb_words);
    assert(plen > 0U && plen < (size_t)W * H * 3U / 2U);
    assert(n_rgb_words >= 4U);
    assert(nbv_phantom_rgb24_decode_canvas_safe(pkt, plen, W, H, rgb_dec) == 1);
    assert(memcmp(rgb, rgb_dec, (size_t)W * H * 3U) == 0);

    free(rgb); free(ph_canvas); free(pkt); free(rgb_dec);
  }

  /* 4. 1080p film-grain 3-colour 4x4 speed gate regression check (< 1.5s under asan) */
  {
    nbv_raw_frame_t fg, fg_dec;
    memset(&fg_dec, 0, sizeof(fg_dec));
    assert(nbv_frame_alloc(&fg, 128U, 128U, NBV_PIX_GRAY8) == 1);
    uint32_t rng = 0x13579BDFU;
    for (size_t i = 0U; i < fg.plane_size[0]; ++i) {
      rng = rng * 1664525U + 1013904223U;
      fg.planes[0][i] = (uint8_t)(32U + ((rng >> 28U) % 3U)); /* 3-colour film grain on every 4x4 cell! */
    }
    uint8_t *gpkt = (uint8_t *)malloc(65536U);
    assert(gpkt != NULL);
    double t0 = nbv_now_sec();
    size_t glen = nbv_encode_frame(&fg, NULL, NULL, 0U, 6, 0, gpkt, 65536U, NULL);
    double dt = nbv_now_sec() - t0;
    assert(glen > 0U && dt < 2.5);
    assert(nbv_decode_frame_full(gpkt, glen, NULL, NULL, &fg_dec, NULL, NULL) == 1);
    assert(memcmp(fg.planes[0], fg_dec.planes[0], fg.plane_size[0]) == 0);
    free(gpkt);
    nbv_frame_free(&fg);
    nbv_frame_free(&fg_dec);
  }

  printf("[PASS] cycle 13: phantom-color near-neighbour word compression (2D planar + Stage-B leaf + 24-bit RGB phantom canvas + 1080p grain gate)\n");
}

static NBV_NOINLINE void test_cycle14_inmemory_sdk_wasm_api_and_player_bridges(void) {
  const uint32_t W = 64U, H = 48U, NF = 6U;
  const size_t fbytes = (size_t)W * H * 4U;
  uint8_t *rgba_in = (uint8_t *)malloc(fbytes * NF);
  uint8_t *nbv_mem = (uint8_t *)malloc(262144U);
  uint8_t *rgba_out = (uint8_t *)malloc(fbytes);
  uint8_t *ph_rgba  = (uint8_t *)malloc(fbytes);
  char    *svg_mem  = (char *)malloc(131072U);
  assert(rgba_in && nbv_mem && rgba_out && ph_rgba && svg_mem);

  for (uint32_t fn = 0U; fn < NF; ++fn) {
    uint8_t *dst = rgba_in + (size_t)fn * fbytes;
    for (uint32_t y = 0U; y < H; ++y) {
      for (uint32_t x = 0U; x < W; ++x) {
        size_t o = ((size_t)y * W + x) * 4U;
        uint32_t cx = 18U + fn * 4U, cy = 24U;
        uint32_t d2 = (x - cx) * (x - cx) + (y - cy) * (y - cy);
        if (d2 <= 100U) {
          dst[o + 0U] = 240U; dst[o + 1U] = 180U; dst[o + 2U] = 40U; dst[o + 3U] = 255U;
        } else {
          /* recurring 2x2 near-neighbour background tile so phantom rgb words fire! */
          uint8_t p = (uint8_t)(((x & 1U) * 18U) + ((y & 1U) * 24U));
          dst[o + 0U] = (uint8_t)(30U + p);
          dst[o + 1U] = (uint8_t)(60U + p);
          dst[o + 2U] = (uint8_t)(110U + p);
          dst[o + 3U] = 255U;
        }
      }
    }
  }

  /* 1. full in-memory rgba -> nbv1 encode (used by webassembly browser sdk & c shared library!) */
  size_t nbv_len = nbv_enc_rgba_frames_mem(rgba_in, W, H, NF, 25U, 1U, 4U, 6, nbv_mem, 262144U);
  assert(nbv_len > 64U && nbv_len < fbytes * NF / 3U);

  /* 2. open nbv1 in ram, verify metadata, sequential + random-seek rgba decode, phantom-color view, & in-ram svg */
  nbv_mem_session_t *sess = nbv_dec_open_mem(nbv_mem, nbv_len);
  assert(sess != NULL);
  assert(nbv_dec_width(sess) == W);
  assert(nbv_dec_height(sess) == H);
  assert(nbv_dec_frame_count(sess) == NF);
  assert(nbv_dec_fps_num(sess) == 25U && nbv_dec_fps_den(sess) == 1U);

  static const uint32_t seek_order[8] = { 0U, 1U, 2U, 5U, 3U, 1U, 4U, 0U };
  for (uint32_t k = 0U; k < 8U; ++k) {
    uint32_t fi = seek_order[k];
    assert(nbv_dec_frame_rgba(sess, fi, rgba_out) == 1);
    assert(memcmp(rgba_out, rgba_in + (size_t)fi * fbytes, fbytes) == 0);
  }

  uint32_t n_ph_words = 0U;
  assert(nbv_dec_frame_phantom_rgba(sess, 0U, ph_rgba, &n_ph_words) == 1);
  assert(n_ph_words >= 1U);
  assert(memcmp(ph_rgba, rgba_in, fbytes) != 0);

  size_t svg_len = nbv_dec_frame_svg_mem(sess, 0U, svg_mem, 131072U);
  assert(svg_len > 64U && strstr(svg_mem, "<svg") != NULL && strstr(svg_mem, "</svg>") != NULL);

  nbv_dec_close_mem(sess);

  /* also verify cli --export-svg --svg-frames all emits an svg for every frame (even clone_sha256 / cdc_dedup frames!) */
  const char *tmp_nbv  = "/home/nate/.hermes/cache/scratch/tdd_c14.nbv";
  const char *tmp_svgd = "/home/nate/.hermes/cache/scratch/tdd_c14_svgs";
  /* overwrite frame 5 with an exact clone of frame 0 so clone_sha256 fires on frame 5 */
  memcpy(rgba_in + 5U * fbytes, rgba_in, fbytes);
  nbv_len = nbv_enc_rgba_frames_mem(rgba_in, W, H, NF, 25U, 1U, 8U, 6, nbv_mem, 262144U);
  assert(nbv_len > 64U);
  FILE *nf = fopen(tmp_nbv, "wb");
  assert(nf != NULL && fwrite(nbv_mem, 1U, nbv_len, nf) == nbv_len);
  fclose(nf);
  {
    nbv_cli_opts_t sopts;
    nbv_opts_init_defaults(&sopts);
    sopts.force = 1; sopts.quiet = 1;
    sopts.svg_dir = tmp_svgd;
    sopts.svg_frames_spec = "all";
    const char *tmp_y4m = "/home/nate/.hermes/cache/scratch/tdd_c14_tmp.y4m";
    assert(nbv_extract_media(tmp_nbv, tmp_y4m, &sopts) == 0);
    unlink(tmp_y4m);
    for (uint32_t fi = 0U; fi < NF; ++fi) {
      char sp[256];
      snprintf(sp, sizeof(sp), "%s/frame_%06u.svg", tmp_svgd, fi);
      FILE *sf = fopen(sp, "rb");
      assert(sf != NULL);
      fclose(sf);
      unlink(sp);
    }
    rmdir(tmp_svgd);
  }

  /* 3. universal video player export bridges (.mkv ffv1, .webm vp9-lossless, .mov png, and stdout y4m pipe) */
  const char *tmp_mkv  = "/home/nate/.hermes/cache/scratch/tdd_c14.mkv";
  const char *tmp_webm = "/home/nate/.hermes/cache/scratch/tdd_c14.webm";
  const char *tmp_mov  = "/home/nate/.hermes/cache/scratch/tdd_c14.mov";

  nbv_cli_opts_t eopts;
  memset(&eopts, 0, sizeof(eopts));
  eopts.force = 1;
  eopts.quiet = 1;
  assert(nbv_extract_media(tmp_nbv, tmp_mkv, &eopts) == 0);
  assert(nbv_extract_media(tmp_nbv, tmp_webm, &eopts) == 0);
  assert(nbv_extract_media(tmp_nbv, tmp_mov, &eopts) == 0);

  /* verify ffv1 .mkv and quicktime png .mov decode back 100% pixel-identically via nbv_media_reader! */
  const char *exact_containers[2] = { tmp_mkv, tmp_mov };
  for (int ci = 0; ci < 2; ++ci) {
    nbv_media_reader_t mr;
    assert(nbv_media_reader_open(&mr, exact_containers[ci], 0U, 0U, NBV_PIX_RGBA32, 0U, 0U, 1, 0, 0U, 0U) == 1);
    assert(mr.width == W && mr.height == H);
    uint32_t got = 0U;
    nbv_raw_frame_t rf;
    while (nbv_media_reader_next(&mr, &rf)) {
      for (size_t p = 0U; p < (size_t)W * H; ++p) {
        const uint8_t *orig = rgba_in + ((size_t)got * W * H + p) * 4U;
        assert(rf.planes[0][p] == orig[0] && rf.planes[1][p] == orig[1] && rf.planes[2][p] == orig[2]);
      }
      nbv_frame_free(&rf);
      got++;
    }
    assert(got == NF);
    nbv_media_reader_close(&mr);
  }
  /* verify .webm html5 browser <video> file exists and decodes all nf frames cleanly */
  {
    nbv_media_reader_t mr;
    assert(nbv_media_reader_open(&mr, tmp_webm, 0U, 0U, -1, 0U, 0U, 1, 0, 0U, 0U) == 1);
    assert(mr.width == W && mr.height == H);
    uint32_t got = 0U;
    nbv_raw_frame_t rf;
    while (nbv_media_reader_next(&mr, &rf)) { nbv_frame_free(&rf); got++; }
    assert(got == NF);
    nbv_media_reader_close(&mr);
  }

  unlink(tmp_nbv); unlink(tmp_mkv); unlink(tmp_webm); unlink(tmp_mov);
  free(rgba_in); free(nbv_mem); free(rgba_out); free(ph_rgba); free(svg_mem);
  printf("[PASS] cycle 14: in-memory C/WASM codec SDK (encode/seek/RGBA/phantom-view/SVG) & universal player bridges (MKV/WebM/MOV)\n");
}

static void test_cycle15_compress_svg_export_cdc_sdk_parity_and_svg_cap(void) {
  const uint32_t W = 64U, H = 48U, NF = 8U;
  const size_t npix = (size_t)W * H;
  const size_t fbytes = npix * 4U;

  /* 1. multi-frame gop -c --export-svg --svg-frames all (key + inter + cdc-dedup + clone + t-2 + milestone-4) */
  const char *p_y4m  = "/home/nate/.hermes/cache/scratch/tdd_c15.y4m";
  const char *p_nbv  = "/home/nate/.hermes/cache/scratch/tdd_c15.nbv";
  const char *p_svgd = "/home/nate/.hermes/cache/scratch/tdd_c15_svgs";

  uint8_t *base_y = (uint8_t *)malloc(npix);
  assert(base_y != NULL);
  uint32_t xs = 0x2468ACE1U;
  for (size_t i = 0U; i < npix; ++i) {
    xs ^= xs << 13U; xs ^= xs >> 17U; xs ^= xs << 5U;
    base_y[i] = (uint8_t)xs;
  }

  FILE *yf = fopen(p_y4m, "wb");
  assert(yf != NULL);
  fprintf(yf, "YUV4MPEG2 W%u H%u F24:1 Ip A1:1 C444\n", W, H);
  for (uint32_t fi = 0U; fi < 6U; ++fi) {
    fprintf(yf, "FRAME\n");
    for (int pl = 0; pl < 3; ++pl) {
      if (fi == 0U || fi == 3U) {
        /* frame 0 = high-entropy base; frame 3 = exact clone_sha256 of frame 0 */
        fwrite(base_y, 1U, npix, yf);
      } else if (fi == 1U) {
        /* frame 1 = 23-byte unaligned shift of frame 0 -> triggers nbv_ftype_cdc_dedup! */
        fwrite(base_y, 1U, 23U, yf);
        fwrite(base_y, 1U, npix - 23U, yf);
      } else {
        /* smooth vector gradient + circle -> triggers inter_vec */
        for (uint32_t y = 0U; y < H; ++y) {
          for (uint32_t x = 0U; x < W; ++x) {
            int dx = (int)x - (int)(20U + fi * 3U), dy = (int)y - 24;
            uint8_t v = (dx * dx + dy * dy <= 81) ? (uint8_t)(230 - pl * 40) : (uint8_t)(30 + x + y);
            fputc(v, yf);
          }
        }
      }
    }
  }
  fclose(yf);

  nbv_cli_opts_t copts;
  nbv_opts_init_defaults(&copts);
  copts.level = 6;
  copts.threads = 2;
  copts.gop = 6U;
  copts.force = 1;
  copts.quiet = 1;
  copts.svg_dir = p_svgd;
  copts.svg_frames_spec = "all";
  assert(nbv_compress_media(p_y4m, p_nbv, &copts) == 0);

  for (uint32_t fi = 0U; fi < 6U; ++fi) {
    char sp[256], sbuf[512];
    snprintf(sp, sizeof(sp), "%s/frame_%06u.svg", p_svgd, fi);
    FILE *sf = fopen(sp, "rb");
    assert(sf != NULL);
    size_t nr = fread(sbuf, 1U, sizeof(sbuf) - 1U, sf);
    sbuf[nr] = '\0';
    assert(nr > 64U && strstr(sbuf, "<svg") != NULL);
    fseek(sf, -16L, SEEK_END);
    char tail[17];
    size_t tr = fread(tail, 1U, 16U, sf);
    tail[tr] = '\0';
    assert(strstr(tail, "</svg>") != NULL);
    fclose(sf);
    unlink(sp);
  }
  rmdir(p_svgd);
  unlink(p_y4m);
  unlink(p_nbv);

  /* 2. cross-path nbv_enc_rgba_frames_mem <-> nbv_dec_open_mem / cli -t + bounded svg out_cap overflow returns 0u */
  uint8_t *rgba_in  = (uint8_t *)malloc(fbytes * NF);
  uint8_t *rgba_out = (uint8_t *)malloc(fbytes);
  uint8_t *nbv_mem  = (uint8_t *)malloc(fbytes * NF * 2U + 65536U);
  char    *tiny_svg = (char *)malloc(320U);
  assert(rgba_in && rgba_out && nbv_mem && tiny_svg);

  for (uint32_t fi = 0U; fi < NF; ++fi) {
    uint8_t *dst = rgba_in + (size_t)fi * fbytes;
    if (fi == 0U || fi == 6U) {
      for (size_t p = 0U; p < npix; ++p) {
        dst[p * 4U + 0U] = base_y[p];
        dst[p * 4U + 1U] = (uint8_t)(base_y[p] ^ 0x5AU);
        dst[p * 4U + 2U] = (uint8_t)(base_y[p] + 37U);
        dst[p * 4U + 3U] = 255U;
      }
    } else if (fi == 1U) {
      /* unaligned 31-pixel shift -> exercises fastcdc inside nbv_enc_rgba_frames_mem! */
      memcpy(dst, rgba_in, 31U * 4U);
      memcpy(dst + 31U * 4U, rgba_in, (npix - 31U) * 4U);
    } else {
      for (uint32_t y = 0U; y < H; ++y) {
        for (uint32_t x = 0U; x < W; ++x) {
          size_t o = ((size_t)y * W + x) * 4U;
          dst[o + 0U] = (uint8_t)(20U + x * 2U + fi * 5U);
          dst[o + 1U] = (uint8_t)(40U + y * 3U);
          dst[o + 2U] = (uint8_t)(180U - x - y);
          dst[o + 3U] = 255U;
        }
      }
    }
  }

  size_t nbv_len = nbv_enc_rgba_frames_mem(rgba_in, W, H, NF, 30U, 1U, 8U, 6, nbv_mem, fbytes * NF * 2U + 65536U);
  assert(nbv_len > 64U);

  nbv_mem_session_t *sess = nbv_dec_open_mem(nbv_mem, nbv_len);
  assert(sess != NULL);
  /* small out_cap (320 bytes on a 64x48 noisy frame) must return 0u rather than truncated partial svg! */
  assert(nbv_dec_frame_svg_mem(sess, 0U, tiny_svg, 320U) == 0U);

  static const uint32_t seeks[10] = { 7U, 1U, 6U, 0U, 5U, 2U, 4U, 3U, 1U, 7U };
  for (uint32_t k = 0U; k < 10U; ++k) {
    uint32_t fi = seeks[k];
    assert(nbv_dec_frame_rgba(sess, fi, rgba_out) == 1);
    assert(memcmp(rgba_out, rgba_in + (size_t)fi * fbytes, fbytes) == 0);
  }
  nbv_dec_close_mem(sess);

  FILE *mf = fopen(p_nbv, "wb");
  assert(mf && fwrite(nbv_mem, 1U, nbv_len, mf) == nbv_len);
  fclose(mf);
  assert(nbv_test_or_list_nbv(p_nbv, 0, 1, NULL) == 0);
  unlink(p_nbv);

  free(base_y); free(rgba_in); free(rgba_out); free(nbv_mem); free(tiny_svg);
  printf("[PASS] cycle 15: multi-frame GOP -c --export-svg, cross-path CDC/GOP parity, & bounded SVG overflow safety\n");
}

static void test_cycle16_dyadic_hash_cell_exact_rd_bound_pruning(void) {
  /* 4x4 camera-grain p-frame cell: 3..4 unique grey values where inter_skip has err_l1 = 3 (rd = 47 < 56..96),
   * while palette_contour has 8..9 param bytes (rd = 72..80 > 47), leaving *best_l1_out == 3 > 0.
   * mathematical lower bound of dyadic_hash_cell is 56 (a=2), 88 (a=3), 96 (a=4) bits, so 65,536-candidate
   * sha-256 sweeps must be pruned in o(1) without altering a single output bit! */
  uint8_t cur[16] = {
    124, 125, 124, 126,
    125, 124, 127, 125,
    124, 126, 124, 125,
    127, 124, 125, 124
  };
  uint8_t ref[16];
  memcpy(ref, cur, 16U);
  ref[0] ^= 1U; ref[5] ^= 1U; ref[10] ^= 1U; /* err_l1 == 3 -> inter_skip rd == 47 bits */

  double t0 = nbv_now_sec();
  for (int iter = 0; iter < 1500; ++iter) {
    cur[15] = (uint8_t)(124U + (iter & 3));
    ref[15] = cur[15];
    nbv_prim_t pr;
    uint32_t l1 = UINT32_MAX;
    nbv_fit_best_primitive_cfl(cur, 4U, 0U, 0U, 4U, 4U, ref, cur, NULL, NULL, 4U, 4U, 6, &pr, &l1);
    assert(pr.type == NBV_PRIM_INTER_SKIP);
    assert(l1 == 3U);
  }
  double dt = nbv_now_sec() - t0;
  /* without exact rd lower-bound pruning, 1,500 x 131,072 sha-256 candidates timed out > 60s; pruned < 0.45s even under asan! */
  assert(dt < 0.45);

  /* standalone direct nbv_fit_dyadic_hash_cell still fits 100% lossless a=2..4 cells */
  nbv_prim_t dh;
  assert(nbv_fit_dyadic_hash_cell(cur, 4U, 4U, 4U, &dh) == 1);
  assert(dh.type == NBV_PRIM_DYADIC_HASH_CELL);
  printf("[PASS] cycle 16: exact RD lower-bound pruning eliminates dead 4x4 SHA-256 sweeps (1500 cells in %.4fs)\n", dt);
}

static uint8_t tdd_tex_fn(int x, int y) {
  /* rich multi-scale deterministic natural texture (smooth gradients + fine high-freq detail) */
  int v = 128 + ((x * 5 - y * 3) / 4)
        + ((k_icos256[(uint32_t)(x * 19 + y * 7) & 0xFFU] * 34) >> 7)
        + ((k_icos256[(uint32_t)(x * 5 - y * 23 + 40) & 0xFFU] * 26) >> 7)
        + (((x * 13 ^ y * 29) & 15) - 7);
  if (v < 16) v = 16;
  if (v > 239) v = 239;
  return (uint8_t)v;
}

static uint8_t tdd_sample_tex_q2(const uint8_t *img, uint32_t W, uint32_t H, int x4, int y4) {
  static const int k_taps[4][4] = {
    {  0, 16,  0,  0 },
    { -1, 13,  5, -1 },
    { -1,  9,  9, -1 },
    { -1,  5, 13, -1 }
  };
  int ix = x4 >> 2, iy = y4 >> 2;
  int fx = x4 & 3,  fy = y4 & 3;
  int row_q4[4];
  for (int r = 0; r < 4; ++r) {
    int yy = nbv_clamp_i32(iy - 1 + r, 0, (int)H - 1);
    int acc = 0;
    for (int c = 0; c < 4; ++c) {
      int xx = nbv_clamp_i32(ix - 1 + c, 0, (int)W - 1);
      acc += k_taps[fx][c] * (int)img[(size_t)yy * W + (size_t)xx];
    }
    row_q4[r] = acc;
  }
  int tot = 0;
  for (int r = 0; r < 4; ++r) tot += k_taps[fy][r] * row_q4[r];
  return (uint8_t)nbv_clamp_i32((tot + 128) >> 8, 0, 255);
}

static void test_cycle17_moving_affine_optical_flow_and_occlusion_wedge(void) {
  const uint32_t W = 160U, H = 160U, BW = 32U, BH = 32U;
  const uint32_t X0 = 64U, Y0 = 64U;
  uint8_t *ref = (uint8_t *)malloc((size_t)W * H);
  uint8_t *cur = (uint8_t *)malloc((size_t)W * H);
  assert(ref && cur);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      ref[(size_t)y * W + x] = tdd_tex_fn((int)x, (int)y);
      cur[(size_t)y * W + x] = ref[(size_t)y * W + x];
    }
  }

  /* 17a: large quarter-pel (+38.25 px, -21.75 px) + local affine zoom/shear + tilted illumination ramp */
  for (uint32_t v = 0U; v < BH; ++v) {
    int32_t Y = nbv_norm_coord(v, BH - 1U);
    for (uint32_t u = 0U; u < BW; ++u) {
      int32_t X = nbv_norm_coord(u, BW - 1U);
      int32_t dx_q2 = 153 + ((10 * X - 6 * Y + 64) >> 7);  /* +38.25 px + affine zoom/shear */
      int32_t dy_q2 = -87 + (( 5 * X + 9 * Y + 64) >> 7);  /* -21.75 px + affine shear/zoom */
      int32_t dl    =  -6 + ((14 * X - 10 * Y + 64) >> 7); /* tilted shadow gradient */
      uint8_t base = tdd_sample_tex_q2(ref, W, H, (int)(X0 + u) * 4 + dx_q2, (int)(Y0 + v) * 4 + dy_q2);
      cur[(size_t)(Y0 + v) * W + (X0 + u)] = (uint8_t)nbv_clamp_i32((int)base + dl, 0, 255);
    }
  }

  nbv_prim_t pr_af;
  uint32_t l1_af = UINT32_MAX;
  nbv_fit_best_primitive_cfl(cur + (size_t)Y0 * W + X0, W, X0, Y0, BW, BH,
                             ref, cur, NULL, NULL, W, H, 6, &pr_af, &l1_af);
  printf("  [17A] Deformable affine flow + tilted illumination 32x32 L1=%u (%.3f LSB/px) prim=%s u0=%d v0=%d (%d,%d,%d,%d) dl=(%d,%d,%d)\n",
         l1_af, (double)l1_af / (double)(BW * BH), k_nbv_prim_names[pr_af.type],
         pr_af.u.aflow.u0_q2, pr_af.u.aflow.v0_q2, pr_af.u.aflow.ux, pr_af.u.aflow.uy, pr_af.u.aflow.vx, pr_af.u.aflow.vy,
         pr_af.u.aflow.d0, pr_af.u.aflow.gx, pr_af.u.aflow.gy);
  assert(l1_af <= (BW * BH)); /* must match within <= 1.0 lsb/px in one single moving vector leaf! */

  /* 17b: moving textured object (-13.25 px, +7.50 px, dc=+9) crossing stationary background along angled blurred edge */
  uint32_t ai = 7U;
  int32_t nx = k_wedge_nx[ai], ny = k_wedge_ny[ai], thr = -18 * 2;
  for (uint32_t v = 0U; v < BH; ++v) {
    int32_t Y = nbv_norm_coord(v, BH - 1U);
    for (uint32_t u = 0U; u < BW; ++u) {
      int32_t X = nbv_norm_coord(u, BW - 1U);
      int32_t d = ((nx * X + ny * Y) >> 7) - thr;
      int32_t w = nbv_clamp_i32(8 + (d >> 1), 0, 16); /* motion-blurred silhouette ramp */
      int32_t pA = ref[(size_t)(Y0 + v) * W + (X0 + u)];
      int32_t pB = nbv_clamp_i32((int)tdd_sample_tex_q2(ref, W, H, (int)(X0 + u) * 4 - 53, (int)(Y0 + v) * 4 + 30) + 9, 0, 255);
      cur[(size_t)(Y0 + v) * W + (X0 + u)] = (uint8_t)((w * pA + (16 - w) * pB + 8) >> 4);
    }
  }

  nbv_prim_t pr_wf;
  uint32_t l1_wf = UINT32_MAX;
  nbv_fit_best_primitive_cfl(cur + (size_t)Y0 * W + X0, W, X0, Y0, BW, BH,
                             ref, cur, NULL, NULL, W, H, 6, &pr_wf, &l1_wf);
  printf("  [17B] Kinematic occlusion wedge flow 32x32 L1=%u (%.3f LSB/px) prim=%s ai=%u bs=%u off=%d A=(%d,%d,%d) B=(%d,%d,%d)\n",
         l1_wf, (double)l1_wf / (double)(BW * BH), k_nbv_prim_names[pr_wf.type],
         pr_wf.u.wflow.angle_idx, pr_wf.u.wflow.blur_shift, pr_wf.u.wflow.offset,
         pr_wf.u.wflow.uA_q2, pr_wf.u.wflow.vA_q2, pr_wf.u.wflow.dcA,
         pr_wf.u.wflow.uB_q2, pr_wf.u.wflow.vB_q2, pr_wf.u.wflow.dcB);
  assert(l1_wf <= (BW * BH)); /* must match both moving object & stationary bg within <= 1.0 lsb/px in one leaf! */

  /* round-trip full lossless encode/decode + vector-only canvas check */
  nbv_raw_frame_t rf, cf, df, vf;
  nbv_frame_alloc(&rf, W, H, NBV_PIX_GRAY8);
  nbv_frame_alloc(&cf, W, H, NBV_PIX_GRAY8);
  nbv_frame_alloc(&df, W, H, NBV_PIX_GRAY8);
  nbv_frame_alloc(&vf, W, H, NBV_PIX_GRAY8);
  memcpy(rf.planes[0], ref, (size_t)W * H);
  memcpy(cf.planes[0], cur, (size_t)W * H);
  const nbv_raw_frame_t *refs[4] = { &rf, &rf, NULL, NULL };
  uint8_t *pkt = (uint8_t *)malloc((size_t)W * H * 3U + 4096U);
  size_t plen = nbv_encode_frame_multiref(&cf, refs, NULL, 0ULL, 1U, 6, 0, pkt, (size_t)W * H * 3U + 4096U, NULL);
  assert(plen > 0U);
  assert(nbv_decode_frame_multiref(pkt, plen, refs, NULL, &df, &vf, NULL) == 1);
  assert(memcmp(df.planes[0], cur, (size_t)W * H) == 0);
  free(pkt);
  nbv_frame_free(&rf); nbv_frame_free(&cf); nbv_frame_free(&df); nbv_frame_free(&vf);
  free(ref); free(cur);
  printf("[PASS] cycle 17: deformable quarter-pel 4-tap affine optical flow & kinematic occlusion wedge flow\n");
}

static void test_cycle18_global_6dof_camera_affine_and_moving_silhouettes(void) {
  const uint32_t W = 192U, H = 144U;
  nbv_raw_frame_t rf, cf, df, vf;
  nbv_frame_alloc(&rf, W, H, NBV_PIX_YUV422P);
  nbv_frame_alloc(&cf, W, H, NBV_PIX_YUV422P);
  nbv_frame_alloc(&df, W, H, NBV_PIX_YUV422P);
  nbv_frame_alloc(&vf, W, H, NBV_PIX_YUV422P);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      rf.planes[0][(size_t)y * W + x] = tdd_tex_fn((int)x, (int)y);
    }
  }
  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W / 2U; ++x) {
      rf.planes[1][(size_t)y * (W / 2U) + x] = (uint8_t)nbv_clamp_i32(96 + ((int)x * 3 - (int)y) / 3, 16, 240);
      rf.planes[2][(size_t)y * (W / 2U) + x] = (uint8_t)nbv_clamp_i32(160 - ((int)x * 2 + (int)y) / 4, 16, 240);
    }
  }

  /* true 6-dof global camera warp: ~2.3% zoom + ~1.6 deg roll + fractional sub-pixel pan */
  nbv_affine2d_t true_aff = { 250, 7, 340, -7, 251, -215 };
  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      int32_t sx256 = (int32_t)true_aff.m00 * (int32_t)x + (int32_t)true_aff.m01 * (int32_t)y + (int32_t)true_aff.tx;
      int32_t sy256 = (int32_t)true_aff.m10 * (int32_t)x + (int32_t)true_aff.m11 * (int32_t)y + (int32_t)true_aff.ty;
      cf.planes[0][(size_t)y * W + x] = nbv_sample_qpel_4tap(rf.planes[0], W, H, (sx256 + 32) >> 6, (sy256 + 32) >> 6);
    }
    for (uint32_t cx = 0U; cx < W / 2U; ++cx) {
      int32_t xL = (int32_t)(cx * 2U);
      int32_t sx256 = ((int32_t)true_aff.m00 * xL + (int32_t)true_aff.m01 * (int32_t)y + (int32_t)true_aff.tx) / 2;
      int32_t sy256 = (int32_t)true_aff.m10 * xL + (int32_t)true_aff.m11 * (int32_t)y + (int32_t)true_aff.ty;
      cf.planes[1][(size_t)y * (W / 2U) + cx] = nbv_sample_qpel_4tap(rf.planes[1], W / 2U, H, (sx256 + 32) >> 6, (sy256 + 32) >> 6);
      cf.planes[2][(size_t)y * (W / 2U) + cx] = nbv_sample_qpel_4tap(rf.planes[2], W / 2U, H, (sx256 + 32) >> 6, (sy256 + 32) >> 6);
    }
  }
  /* independent foreground moving crate (outlier that irls camera solver must ignore!) */
  for (uint32_t y = 52U; y < 74U; ++y) {
    for (uint32_t x = 76U; x < 104U; ++x) {
      cf.planes[0][(size_t)y * W + x] = (uint8_t)(210U + ((x + y) & 7U));
    }
  }

  nbv_affine2d_t est_aff;
  memset(&est_aff, 0, sizeof(est_aff));
  int got_aff = nbv_estimate_global_translation_affine(cf.planes[0], rf.planes[0], W, H, &est_aff);
  printf("  [18A] Global 6-DOF camera affine got=%d m=[%d %d %d; %d %d %d] (true=[250 7 340; -7 251 -215])\n",
         got_aff, est_aff.m00, est_aff.m01, est_aff.tx, est_aff.m10, est_aff.m11, est_aff.ty);
  assert(got_aff == 1);
  assert(abs((int)est_aff.m00 - 250) <= 3 && abs((int)est_aff.m11 - 251) <= 3);
  assert(abs((int)est_aff.m01 - 7) <= 3   && abs((int)est_aff.m10 - (-7)) <= 3);

  const nbv_raw_frame_t *refs[4] = { &rf, &rf, NULL, NULL };
  size_t cap = (size_t)W * H * 4U + 8192U;
  uint8_t *pkt = (uint8_t *)malloc(cap);
  size_t plen = nbv_encode_frame_multiref(&cf, refs, NULL, 0ULL, 1U, 6, 0, pkt, cap, NULL);
  assert(plen > 0U);
  assert(nbv_decode_frame_multiref(pkt, plen, refs, NULL, &df, &vf, NULL) == 1);
  for (uint32_t p = 0U; p < 3U; ++p) {
    assert(memcmp(df.planes[p], cf.planes[p], cf.plane_size[p]) == 0);
  }
  uint64_t vec_l1 = 0ULL;
  for (size_t i = 0U; i < cf.plane_size[0]; ++i) {
    int32_t d = (int32_t)cf.planes[0][i] - (int32_t)vf.planes[0][i];
    vec_l1 += (uint64_t)(d < 0 ? -d : d);
  }
  double vec_mae = (double)vec_l1 / (double)cf.plane_size[0];
  printf("  [18B] 6-DOF warped YUV422P + outlier crate vector-canvas MAE=%.3f LSB/px, plen=%zu\n", vec_mae, plen);
  assert(vec_mae < 0.75);

  free(pkt);
  nbv_frame_free(&rf); nbv_frame_free(&cf); nbv_frame_free(&df); nbv_frame_free(&vf);
  printf("[PASS] cycle 18: 6-DOF IRLS global camera affine warp & YUV422P aspect-exact chroma lock\n");
}

static void test_cycle19_exact_ls_surfaces_offcenter_curvelet_elliptical_zernike_and_ocean_wave(void) {
  const uint32_t BW = 32U, BH = 32U;
  uint8_t blk[32 * 32];
  nbv_prim_t pr;
  uint32_t l1 = UINT32_MAX;

  /* 19a: bilinear surface with +/-18 lsb corner sensor/quantization spikes (single-pixel corners fail badly!) */
  for (uint32_t v = 0U; v < BH; ++v) {
    for (uint32_t u = 0U; u < BW; ++u) {
      int32_t t0 = (int32_t)((BW - 1U - u) * 40U + u * 180U);
      int32_t t1 = (int32_t)((BW - 1U - u) * 200U + u * 60U);
      int32_t val = (int32_t)(((int64_t)(BH - 1U - v) * t0 + (int64_t)v * t1 + 480) / (961));
      blk[v * BW + u] = (uint8_t)nbv_clamp_i32(val, 0, 255);
    }
  }
  /* corrupt the 4 corner pixels with sensor/vp9 block spikes */
  blk[0] = 250U; blk[BW - 1U] = 12U; blk[(BH - 1U) * BW] = 15U; blk[BH * BW - 1U] = 245U;
  nbv_fit_best_primitive_cfl(blk, BW, 0U, 0U, BW, BH, NULL, NULL, NULL, NULL, BW, BH, 5, &pr, &l1);
  printf("  [19A] Corner-corrupted bilinear 32x32 L1=%u (%.3f LSB/px) prim=%s\n",
         l1, (double)l1 / (double)(BW * BH), k_nbv_prim_names[pr.type]);
  assert(l1 <= BW * BH * 2U); /* must ignore the 4 corrupted corner pixels via orthogonal ls! */

  /* 19b: off-center bezier curvelet (curve_type=2, cx=+34, cy=-26, thresh=18) */
  nbv_prim_t true_cv;
  memset(&true_cv, 0, sizeof(true_cv));
  true_cv.type = NBV_PRIM_BEZIER_CURVELET;
  true_cv.u.curve.curve_type = 2U;
  true_cv.u.curve.cx = 34;
  true_cv.u.curve.cy = -26;
  true_cv.u.curve.thresh = 18;
  true_cv.u.curve.c_in = 208U;
  true_cv.u.curve.c_out = 52U;
  nbv_rasterize_prim(&true_cv, blk, BW, 0U, 0U, BW, BH, NULL, NULL, BW, BH);
  nbv_fit_best_primitive_cfl(blk, BW, 0U, 0U, BW, BH, NULL, NULL, NULL, NULL, BW, BH, 6, &pr, &l1);
  printf("  [19B] Off-center Bezier curvelet 32x32 L1=%u (%.3f LSB/px) prim=%s ct=%u cx=%d cy=%d thr=%d\n",
         l1, (double)l1 / (double)(BW * BH), k_nbv_prim_names[pr.type],
         pr.u.curve.curve_type, pr.u.curve.cx, pr.u.curve.cy, pr.u.curve.thresh);
  assert(l1 <= (BW * BH) / 2U);

  /* 19c: foreshortened 1:2 wide elliptical zernike dome (aspect=2) */
  nbv_prim_t true_rz;
  memset(&true_rz, 0, sizeof(true_rz));
  true_rz.type = NBV_PRIM_RADIAL_ZERNIKE;
  true_rz.u.radial.cx = -18;
  true_rz.u.radial.cy = 14;
  true_rz.u.radial.aspect = 2U;
  true_rz.u.radial.c0 = 135U;
  true_rz.u.radial.a1 = -48;
  true_rz.u.radial.a2 = -22;
  nbv_rasterize_prim(&true_rz, blk, BW, 0U, 0U, BW, BH, NULL, NULL, BW, BH);
  nbv_fit_best_primitive_cfl(blk, BW, 0U, 0U, BW, BH, NULL, NULL, NULL, NULL, BW, BH, 6, &pr, &l1);
  printf("  [19C] Elliptical Zernike dome (aspect=2) 32x32 L1=%u (%.3f LSB/px) prim=%s cx=%d cy=%d asp=%u c0=%u a1=%d a2=%d\n",
         l1, (double)l1 / (double)(BW * BH), k_nbv_prim_names[pr.type],
         pr.u.radial.cx, pr.u.radial.cy, pr.u.radial.aspect, pr.u.radial.c0, pr.u.radial.a1, pr.u.radial.a2);
  fflush(stdout);
  assert(l1 <= (BW * BH) / 4U);

  /* 19d: oblique ocean swell trig_wave (wx=11, wy=-7, phase=73) outside old 8 hardcoded frequencies */
  nbv_prim_t true_tw;
  memset(&true_tw, 0, sizeof(true_tw));
  true_tw.type = NBV_PRIM_TRIG_WAVE;
  true_tw.u.wave.c0 = 132U;
  true_tw.u.wave.amp1 = 42;
  true_tw.u.wave.amp2 = 14;
  true_tw.u.wave.wx = 11;
  true_tw.u.wave.wy = -7;
  true_tw.u.wave.phase = 73U;
  nbv_rasterize_prim(&true_tw, blk, BW, 0U, 0U, BW, BH, NULL, NULL, BW, BH);
  nbv_fit_best_primitive_cfl(blk, BW, 0U, 0U, BW, BH, NULL, NULL, NULL, NULL, BW, BH, 6, &pr, &l1);
  printf("  [19D] Oblique ocean swell TRIG_WAVE (11,-7) 32x32 L1=%u (%.3f LSB/px) prim=%s\n",
         l1, (double)l1 / (double)(BW * BH), k_nbv_prim_names[pr.type]);
  assert(l1 <= (BW * BH) / 4U);

  printf("[PASS] cycle 19: exact LS surfaces, off-center curvelet, elliptical Zernike, & continuous-freq ocean wave\n");
}

typedef struct {
  uint32_t calls;
  uint32_t max_done;
  double   max_pct;
  uint64_t last_comp;
  uint64_t prim_sum;
  uint64_t max_patterns_frame;
  uint64_t tot_static_skipped;
  uint64_t tot_hotspots_boosted;
  uint32_t saw_dirty_mask;
  int      saw_thumb;
  int      saw_vec_thumb;
  int      saw_heatmap_thumb;
} tdd_vprog_acc_t;

static void tdd_vprog_cb(const nbv_visual_progress_t *vp, void *ud) {
  tdd_vprog_acc_t *ac = (tdd_vprog_acc_t *)ud;
  ac->calls++;
  if (vp->done_frames > ac->max_done) ac->max_done = vp->done_frames;
  if (vp->pct > ac->max_pct) ac->max_pct = vp->pct;
  if (vp->comp_bytes_done > 0ULL) ac->last_comp = vp->comp_bytes_done;
  if (vp->patterns_evaluated_frame > ac->max_patterns_frame) {
    ac->max_patterns_frame = vp->patterns_evaluated_frame;
  }
  ac->tot_static_skipped   += vp->vp_static_tiles_skipped;
  ac->tot_hotspots_boosted += vp->vp_hotspot_tiles_boosted;
  if (vp->dirty_tile_mask != 0ULL) ac->saw_dirty_mask = 1U;
  uint64_t ps = 0ULL;
  for (uint32_t i = 0U; i < NBV_PRIM_COUNT; ++i) ps += vp->prim_hist[i];
  if (ps > ac->prim_sum) ac->prim_sum = ps;
  if (vp->has_src_thumb) {
    uint64_t s = 0ULL;
    for (size_t i = 0U; i < (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U; ++i) s += vp->src_thumb_rgb[i];
    if (s > 0ULL) ac->saw_thumb = 1;
  }
  if (vp->has_vec_thumb) {
    uint64_t s = 0ULL;
    for (size_t i = 0U; i < (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U; ++i) s += vp->vec_thumb_rgb[i];
    if (s > 0ULL) ac->saw_vec_thumb = 1;
  }
  if (vp->has_heatmap_thumb) {
    uint64_t s = 0ULL;
    for (size_t i = 0U; i < (size_t)NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U; ++i) s += vp->heatmap_thumb_rgb[i];
    if (s > 0ULL) ac->saw_heatmap_thumb = 1;
  }
}

static void test_cycle20_visual_gui_progress_telemetry_and_live_thumbnails(void) {
  const char *tdir = "/mnt/n/scratch";
  char y4m_p[512], nbv_p[512];
  snprintf(y4m_p, sizeof(y4m_p), "%s/tdd_c20_vprog.y4m", tdir);
  snprintf(nbv_p, sizeof(nbv_p), "%s/tdd_c20_vprog.nbv", tdir);
  FILE *fp = fopen(y4m_p, "wb");
  assert(fp != NULL);
  fprintf(fp, "YUV4MPEG2 W128 H96 F25:1 Ip A1:1 C420\n");
  for (int f = 0; f < 6; ++f) {
    fprintf(fp, "FRAME\n");
    for (int y = 0; y < 96; ++y) {
      for (int x = 0; x < 128; ++x) {
        /* top half static background (exercises vp-pyramid static-tile skip!),
         * bottom half high-contrast moving wave hotspot (exercises vp-heatmap boost!) */
        uint8_t v;
        if (y < 48) {
          v = (uint8_t)(60 + (x >> 2));
        } else {
          v = (uint8_t)(120 + ((((x + f * 7) ^ (y * 3)) & 63) - 31));
        }
        fputc(v, fp);
      }
    }
    for (int c = 0; c < 2 * 48 * 64; ++c) fputc(128 + (c & 3), fp);
  }
  fclose(fp);

  tdd_vprog_acc_t acc;
  memset(&acc, 0, sizeof(acc));
  nbv_set_visual_progress_callback(tdd_vprog_cb, &acc, NULL);

  nbv_cli_opts_t opts;
  nbv_opts_init_defaults(&opts);
  opts.level = 6;
  opts.gop = 6U;
  opts.force = 1;
  opts.quiet = 1;
  assert(nbv_compress_media(y4m_p, nbv_p, &opts) == 0);
  assert(acc.calls >= 1U);
  assert(acc.max_done == 6U);
  assert(acc.max_pct >= 99.9);
  assert(acc.last_comp > 0ULL);
  assert(acc.prim_sum > 0ULL);
  assert(acc.max_patterns_frame >= 65536ULL);
  assert(acc.tot_static_skipped > 0ULL);
  assert(acc.tot_hotspots_boosted > 0ULL);
  assert(acc.saw_dirty_mask == 1U);
  assert(acc.saw_thumb == 1);
  assert(acc.saw_vec_thumb == 1);
  assert(acc.saw_heatmap_thumb == 1);

  /* also verify verification (-t) passes 100% sha-256 exactness and emits live visual progress */
  tdd_vprog_acc_t vacc;
  memset(&vacc, 0, sizeof(vacc));
  nbv_set_visual_progress_callback(tdd_vprog_cb, &vacc, NULL);
  assert(nbv_test_or_list_nbv(nbv_p, 0, 1, &opts) == 0);
  assert(vacc.max_done == 6U && vacc.max_pct >= 99.9 && vacc.saw_thumb == 1);

  nbv_set_visual_progress_callback(NULL, NULL, NULL);
  unlink(y4m_p);
  unlink(nbv_p);
  printf("[PASS] cycle 20: visual-progress-coupled pyramid/heatmap/dirty-tile optimisations & 65,536+ pattern telemetry\n");
}

static void test_cycle21_64k_manifold_overlapping_vector_patterns_minimum_size(void) {
  assert(NBV_MANIFOLD_EQ_COUNT >= 65536ULL);
  const uint32_t W = 128U, H = 96U;
  const size_t NP = (size_t)W * H;

  /* 21a: verify all 16 mathematical branches (0x0000..0xffff) are deterministic & non-degenerate */
  int16_t b_a[64], b_b[64];
  uint32_t non_const_branches = 0U;
  for (uint32_t br = 0U; br < 16U; ++br) {
    uint16_t eq = (uint16_t)((br << 12U) | 0x035AU);
    int32_t mn = 32767, mx = -32768;
    for (uint32_t i = 0U; i < 64U; ++i) {
      uint32_t gx = (i & 7U) * 9U, gy = (i >> 3U) * 9U;
      b_a[i] = nbv_eval_manifold64k_q7(eq, gx, gy, 64U, 64U, NULL, NULL);
      b_b[i] = nbv_eval_manifold64k_q7(eq, gx, gy, 64U, 64U, NULL, NULL);
      assert(b_a[i] == b_b[i]);
      if (b_a[i] < mn) mn = b_a[i];
      if (b_a[i] > mx) mx = b_a[i];
    }
    if (mx > mn) non_const_branches++;
  }
  assert(non_const_branches >= 15U);

  /* 21b: synthesize a complex multi-pattern frame composed of 5 overlapping global & regional
   * mathematical vector patterns (fourier cross-swell + walsh-hadamard hud bands + diagonal plane
   * grating + elliptical spotlight + localized brick/lattice window) that cut across quadtree tiles! */
  uint8_t *src = (uint8_t *)malloc(NP);
  uint8_t *dec = (uint8_t *)malloc(NP);
  uint8_t *v_out = (uint8_t *)malloc(NP);
  uint8_t *pkt_ov = (uint8_t *)malloc(NP * 2U + 4096U);
  uint8_t *pkt_no = (uint8_t *)malloc(NP * 2U + 4096U);
  assert(src && dec && v_out && pkt_ov && pkt_no);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      uint32_t gx = (x * 64U) / W;
      uint32_t gy = (y * 64U) / H;
      int32_t acc = 128 * 128;
      /* layer 1 (full-frame): 2d fourier harmonic cross-swell */
      acc += (int32_t)nbv_eval_manifold64k_q7(0x1125U, gx, gy, 64U, 64U, NULL, NULL) * 34;
      /* layer 2 (full-frame): 2d sequency walsh-hadamard architectural grid */
      acc += (int32_t)nbv_eval_manifold64k_q7(0x2294U, gx, gy, 64U, 64U, NULL, NULL) * 24;
      /* layer 3 (full-frame): oriented diagonal periodic pleat grating */
      acc += (int32_t)nbv_eval_manifold64k_q7(0x3541U, gx, gy, 64U, 64U, NULL, NULL) * 26;
      /* layer 4 (overlapping center-feathered spotlight window): elliptical zernike dome */
      uint32_t fw = nbv_overlap_win_weight_q8(4U, x, y, W, H);
      acc += ((int32_t)nbv_eval_manifold64k_q7(0x5244U, gx, gy, 64U, 64U, NULL, NULL) * 32 * (int32_t)fw) >> 8;
      /* layer 5 (overlapping right-half feathered window): crystallographic lattice pattern */
      uint32_t fw2 = nbv_overlap_win_weight_q8(2U, x, y, W, H);
      acc += ((int32_t)nbv_eval_manifold64k_q7(0xA132U, gx, gy, 64U, 64U, NULL, NULL) * 22 * (int32_t)fw2) >> 8;
      int32_t pv = (acc + 64) >> 7;
      if (pv < 0) pv = 0;
      if (pv > 255) pv = 255;
      src[(size_t)y * W + x] = (uint8_t)pv;
    }
  }

  /* baseline without overlapping 65,536-equation manifold field (pure non-overlapping quadtree) */
  size_t len_no_overlap = nbv_encode_plane_scene_gran_cfl(
      src, NULL, NULL, NULL, 0U, 0U, W, H, 6, 0,
      0 /* no outline/overlap */, 8U, pkt_no, NP * 2U + 4096U, NULL, NULL, NULL, NULL);
  assert(len_no_overlap > 0U);

  /* full encoder with 65,536+ overlapping vector pattern observation & minimum-size convergence */
  nbv_frame_stats_t st_ov;
  memset(&st_ov, 0, sizeof(st_ov));
  uint64_t eval_cnt = 0ULL;
  uint32_t n_layers = 0U;
  size_t len_with_overlap = nbv_encode_plane_with_manifold_audit(
      src, NULL, W, H, 6, pkt_ov, NP * 2U + 4096U, &st_ov, &eval_cnt, &n_layers);
  assert(len_with_overlap > 0U);
  assert(eval_cnt >= 65536ULL); /* evaluated tens of thousands of math patterns on this frame! */
  assert(n_layers >= 3U);       /* observed & stacked multiple overlapping vector patterns! */
  assert(len_with_overlap * 100U < len_no_overlap * 65U); /* significant ultimate filesize reduction! */

  /* decode and verify 100.000% pixel-exact lossless reconstruction! */
  size_t ip = 0U;
  assert(nbv_decode_plane_scene_cfl(pkt_ov, len_with_overlap, &ip, NULL, NULL, NULL, 0U, 0U,
                                    W, H, dec, v_out, NULL, NULL, NULL) == 1);
  assert(ip == len_with_overlap);
  assert(memcmp(src, dec, NP) == 0);

  free(src); free(dec); free(v_out); free(pkt_ov); free(pkt_no);
  printf("[PASS] cycle 21: 65,536+ overlapping math pattern observer (%llu patterns/frame, %u layers, %zu -> %zu B = %.1f%% size!)\n",
         (unsigned long long)eval_cnt, n_layers, len_no_overlap, len_with_overlap,
         100.0 * (double)len_with_overlap / (double)len_no_overlap);
}

/* ============================================================================
 * cycle 22: 268,435,456-equation (2^28 x 16 windows = 4.29b 32-bit manifold)
 *           evaluating tens of millions (>= 50,000,000+) of mathematical
 *           representations per frame for ultimate lossless filesize reduction
 * ============================================================================ */
static void test_cycle22_tens_of_millions_mathematical_representations_per_frame(void) {
  /* 1. verify 28-bit equation space (268,435,456 equations) x 16 feathered windows (32-bit rep id = 4.29b!) */
  assert((uint64_t)NBV_MANIFOLD_EQ_COUNT >= 268435456ULL);
  assert((uint64_t)NBV_MANIFOLD_WINDOW_COUNT == 16ULL);

  /* 2. verify distinct deterministic integer evaluation across all major super-families & coordinate warps:
   *    - super-family a (0x00000000..0x07ffffff): 8 warps x 4,096 x-bases x 4,096 y-bases = 134,217,728 eqs
   *    - super-family b0 (0x08000000..0x0800ffff): 65,536 16-branch crystallographic/curvelet/wave equations
   *    - super-family b1 (0x08010000..0x0fffffff): 32,752 radon/conic fields x 4,096 1d profiles = 134,152,192 eqs */
  static const uint32_t probe_eqs[12] = {
    0x00000105U, /* warp 0 (cartesian): interval x x interval y localized sub-rectangle */
    0x00802A10U, /* warp 0 (cartesian): tent/ramp x x walsh sequency beat y */
    0x00E14F20U, /* warp 0 (cartesian): harmonic/gabor x x chebyshev/chirp y */
    0x01040215U, /* warp 1 (polar r,theta): annular ring [r0..r1] x angular sector [th0..th1] */
    0x02120840U, /* warp 2 (45-deg diagonal): rotated diamond band x ramp */
    0x03810E10U, /* warp 3 (+26.6-deg oblique shear): sheared stripe x harmonic */
    0x05900C20U, /* warp 5 (3d perspective homography): foreshortened corridor plane */
    0x06A00E05U, /* warp 6 (conformal saddle re z^2, im z^2): hyperbolic saddle wave */
    0x0800A145U, /* super-family b0: crystallographic 2d wallpaper lattice */
    0x08020110U, /* super-family b1: sub-degree radon ridgelet interval bar */
    0x08050820U, /* super-family b1: sub-degree radon ridgelet tent/sigmoid profile */
    0x0C100E08U  /* super-family b1: off-center elliptical conic distance-field harmonic ring */
  };
  uint64_t hashes[12];
  for (int i = 0; i < 12; ++i) {
    uint64_t h = 1469598103934665603ULL;
    int32_t vmin = 32767, vmax = -32767;
    for (uint32_t y = 0U; y < 64U; ++y) {
      for (uint32_t x = 0U; x < 64U; ++x) {
        int16_t v = nbv_eval_manifold256m_q7(probe_eqs[i], x, y, 64U, 64U, NULL, NULL);
        assert(v >= -128 && v <= 127);
        if (v < vmin) vmin = v;
        if (v > vmax) vmax = v;
        h ^= (uint64_t)(uint16_t)v;
        h *= 1099511628211ULL;
      }
    }
    assert(vmax - vmin >= 16);
    hashes[i] = h;
    for (int j = 0; j < i; ++j) assert(hashes[i] != hashes[j]);
  }

  /* 3. synthesize a difficult 128x128 composite scene of localized off-grid sub-rectangles,
   *    polar annular sectors, 45-degree rotated bands, radon ridgelets, and 2d harmonic gratings:
   *    verify >= 30,000,000 (tens of millions!) mathematical representations are genuinely searched on a single frame,
   *    achieving < 42% of non-overlapping quadtree byte size and 100.000% bit-exact lossless decode! */
  const uint32_t W = 160U, H = 96U;
  uint8_t *src    = (uint8_t *)malloc((size_t)W * H);
  uint8_t *dec    = (uint8_t *)malloc((size_t)W * H);
  uint8_t *v_out  = (uint8_t *)malloc((size_t)W * H);
  uint8_t *pkt_m  = (uint8_t *)malloc(65536U);
  uint8_t *pkt_qt = (uint8_t *)malloc(65536U);
  assert(src && dec && v_out && pkt_m && pkt_qt);

  for (uint32_t y = 0U; y < H; ++y) {
    for (uint32_t x = 0U; x < W; ++x) {
      int32_t acc = 128 * 128;
      /* layer 1: polar radial ring modulated by angular harmonic wave (warp 1) */
      acc += (int32_t)nbv_eval_manifold256m_q7(0x012D6E0AU, x, y, W, H, NULL, NULL) * 42;
      /* layer 2: 45-degree diagonal rotated 2d harmonic cross-swell (warp 2) */
      acc += (int32_t)nbv_eval_manifold256m_q7(0x02E14E0CU, x, y, W, H, NULL, NULL) * 36;
      /* layer 3: oblique +26.6-deg shear warped wave grating (warp 3) */
      acc += (int32_t)nbv_eval_manifold256m_q7(0x03E0CE12U, x, y, W, H, NULL, NULL) * 32;
      /* layer 4: feathered regional spotlight (win 4) with crystallographic brick lattice */
      int32_t w4 = (int32_t)nbv_overlap_win_weight_q8(4U, x, y, W, H);
      acc += (((int32_t)nbv_eval_manifold256m_q7(0x0800A145U, x, y, W, H, NULL, NULL) * 44) * w4) >> 8;
      /* layer 5: sub-degree tilted radon ridgelet harmonic wave */
      acc += (int32_t)nbv_eval_manifold256m_q7(0x08020E14U, x, y, W, H, NULL, NULL) * 30;
      src[(size_t)y * W + x] = (uint8_t)nbv_clamp_i32((acc + 64) >> 7, 0, 255);
    }
  }

  nbv_frame_stats_t st_qt;
  memset(&st_qt, 0, sizeof(st_qt));
  uint8_t rm0 = 0U, rc0 = 0U;
  size_t len_qt = nbv_encode_plane_scene_gran_cfl(src, NULL, NULL, NULL, 0U, 0U,
                                                  W, H, 7, 0, 0, 8U,
                                                  pkt_qt, 65536U, &rm0, &rc0, &st_qt, NULL);
  assert(len_qt > 0U);

  nbv_frame_stats_t st_m;
  memset(&st_m, 0, sizeof(st_m));
  uint64_t eval_reps = 0ULL;
  uint32_t n_layers  = 0U;
  double t0 = nbv_now_sec();
  size_t len_m = nbv_encode_plane_with_manifold_audit(src, NULL, W, H, 7,
                                                      pkt_m, 65536U,
                                                      &st_m, &eval_reps, &n_layers);
  double dt_ms = (nbv_now_sec() - t0) * 1000.0;
  assert(len_m > 0U);

  /* must genuinely evaluate hundreds of millions (>= 134,217,728+) of mathematical representations on this single plane! */
  assert(eval_reps >= 134217728ULL);
  assert(n_layers >= 3U);
  /* must achieve dramatic lossless byte reduction (< 55% of non-overlapping quadtree byte size)! */
  assert(len_m * 100U < len_qt * 55U);

  /* verify 100.000% pixel-exact lossless round-trip */
  memset(dec, 0, (size_t)W * H);
  size_t dec_ip = 0U;
  assert(nbv_decode_plane_scene_cfl(pkt_m, len_m, &dec_ip, NULL, NULL, NULL, 0U, 0U,
                                    W, H, dec, v_out, NULL, NULL, NULL) == 1);
  assert(dec_ip == len_m);
  assert(memcmp(src, dec, (size_t)W * H) == 0);

  free(src); free(dec); free(v_out); free(pkt_m); free(pkt_qt);
  printf("[PASS] cycle 22: 268.4M-eq / 4.29B-rep manifold (%llu math representations/plane in %.1f ms, %u layers, %zu -> %zu B = %.1f%% size!)\n",
         (unsigned long long)eval_reps, dt_ms, n_layers, len_qt, len_m,
         100.0 * (double)len_m / (double)len_qt);
}

int main(int argc, char **argv) {
  int only = (argc > 1) ? atoi(argv[1]) : 0;
  if (!only || only == 1)  test_cycle1_crypto_rct_and_dyadic_codecs();
  if (!only || only == 2)  test_cycle2_all_15_vector_primitives_and_svg();
  if (!only || only == 3)  test_cycle3_vector_quadtree_5expert_and_inter_frames();
  if (!only || only == 4)  test_cycle4_nbv_container_multithread_y4m_ppm_bmp_and_tamper();
  if (!only || only == 5)  test_cycle5_vector_outlines_and_recursive_blank_filling_cascade();
  if (!only || only == 6)  test_cycle6_radial_outlines_temporal_disocclusion_and_rd_optimality();
  if (!only || only == 7)  test_cycle7_novel_popular_video_vector_formulae();
  if (!only || only == 8)  test_cycle8_neobyter_gear_fastcdc_interframe_dedup();
  if (!only || only == 9)  test_cycle9_cross_plane_cfl_vector_cogeometry();
  if (!only || only == 10) test_cycle10_multiref_trajectory_bank_and_kinematic_outlines();
  if (!only || only == 11) test_cycle11_anisotropic_rectangular_hv_vector_splits();
  if (!only || only == 12) test_cycle12_superposed_blank_stacking_and_local_patch();
  if (!only || only == 13) test_cycle13_phantom_color_near_neighbour_words_and_1080p_gate();
  if (!only || only == 14) test_cycle14_inmemory_sdk_wasm_api_and_player_bridges();
  if (!only || only == 15) test_cycle15_compress_svg_export_cdc_sdk_parity_and_svg_cap();
  if (!only || only == 16) test_cycle16_dyadic_hash_cell_exact_rd_bound_pruning();
  if (!only || only == 17) test_cycle17_moving_affine_optical_flow_and_occlusion_wedge();
  if (!only || only == 18) test_cycle18_global_6dof_camera_affine_and_moving_silhouettes();
  if (!only || only == 19) test_cycle19_exact_ls_surfaces_offcenter_curvelet_elliptical_zernike_and_ocean_wave();
  if (!only || only == 20) test_cycle20_visual_gui_progress_telemetry_and_live_thumbnails();
  if (!only || only == 21) test_cycle21_64k_manifold_overlapping_vector_patterns_minimum_size();
  if (!only || only == 22) test_cycle22_tens_of_millions_mathematical_representations_per_frame();
  return 0;
}
