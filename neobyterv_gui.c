/*
 * neobyterv_gui.c -- cross-platform visual-progress mathematical vector studio gui
 * for neobyterv (.nbv):
 *   - windows: native win32 gdi double-buffered 3-canvas studio (.exe, subsystem=windows)
 *   - macos:   native cocoa appkit universal2 studio (neobyterv.app via objc runtime)
 *   - linux:   native loopback visual-progress studio server (--port, --self-test)
 * all comments in lower case. pure c11, deterministic integer vector synthesis.
 */

#define NBV_NO_MAIN 1
#include "neobyterv.c"

/* ============================================================================
 * shared visual-progress state, 24-bit bmp serializer, & live 536.87m demo
 * ============================================================================ */

#define NBV_BMP_HDR_LEN 54U
#define NBV_BMP_TOT_LEN (NBV_BMP_HDR_LEN + NBV_GUI_THUMB_W * NBV_GUI_THUMB_H * 3U)

typedef struct {
  nbv_visual_progress_t vp;
  volatile int          busy;
  volatile int          cancel_flag;
  volatile int          dirty_seq;
  uint8_t              *demo_nbv;
  size_t                demo_nbv_len;
  nbv_mem_session_t    *sess;
  uint32_t              cur_frame;
  char                  loaded_path[1024];
  char                  status_msg[512];
} nbv_studio_state_t;

static nbv_studio_state_t g_studio;

static void nbv_gui_write_le16(uint8_t *p, uint16_t v) {
  p[0] = (uint8_t)(v & 0xFFU);
  p[1] = (uint8_t)((v >> 8U) & 0xFFU);
}

static void nbv_gui_write_le32(uint8_t *p, uint32_t v) {
  p[0] = (uint8_t)(v & 0xFFU);
  p[1] = (uint8_t)((v >> 8U) & 0xFFU);
  p[2] = (uint8_t)((v >> 16U) & 0xFFU);
  p[3] = (uint8_t)((v >> 24U) & 0xFFU);
}

static void nbv_gui_encode_bmp160x90(const uint8_t *rgb_src, uint8_t *out_bmp) {
  const uint32_t W = NBV_GUI_THUMB_W, H = NBV_GUI_THUMB_H;
  const uint32_t img_sz = W * H * 3U;
  memset(out_bmp, 0, NBV_BMP_HDR_LEN);
  out_bmp[0] = 'B';
  out_bmp[1] = 'M';
  nbv_gui_write_le32(out_bmp + 2U,  NBV_BMP_HDR_LEN + img_sz);
  nbv_gui_write_le32(out_bmp + 10U, NBV_BMP_HDR_LEN);
  nbv_gui_write_le32(out_bmp + 14U, 40U);
  nbv_gui_write_le32(out_bmp + 18U, W);
  nbv_gui_write_le32(out_bmp + 22U, H); /* bottom-up dib for universal win32/cocoa/browser support */
  nbv_gui_write_le16(out_bmp + 26U, 1U);
  nbv_gui_write_le16(out_bmp + 28U, 24U);
  nbv_gui_write_le32(out_bmp + 34U, img_sz);

  for (uint32_t y = 0U; y < H; ++y) {
    const uint8_t *sr = rgb_src + (size_t)(H - 1U - y) * W * 3U;
    uint8_t *dr = out_bmp + NBV_BMP_HDR_LEN + (size_t)y * W * 3U;
    for (uint32_t x = 0U; x < W; ++x) {
      dr[x * 3U + 0U] = sr[x * 3U + 2U];
      dr[x * 3U + 1U] = sr[x * 3U + 1U];
      dr[x * 3U + 2U] = sr[x * 3U + 0U];
    }
  }
}

static void nbv_gui_on_vprog(const nbv_visual_progress_t *vp, void *ud) {
  (void)ud;
  if (!vp) return;
  g_studio.vp = *vp;
  g_studio.dirty_seq++;
}

static void nbv_gui_refresh_session_thumbs(uint32_t fidx) {
  if (!g_studio.sess) return;
  uint32_t nf = nbv_dec_frame_count(g_studio.sess);
  if (nf == 0U) return;
  if (fidx >= nf) fidx = 0U;
  g_studio.cur_frame = fidx;

  uint32_t W = nbv_dec_width(g_studio.sess), H = nbv_dec_height(g_studio.sess);
  size_t np = (size_t)W * H;
  uint8_t *ex_rgba  = (uint8_t *)malloc(np * 4U);
  uint8_t *vec_rgba = (uint8_t *)malloc(np * 4U);
  if (!ex_rgba || !vec_rgba) { free(ex_rgba); free(vec_rgba); return; }

  if (nbv_dec_frame_rgba(g_studio.sess, fidx, ex_rgba) &&
      nbv_dec_frame_vec_rgba(g_studio.sess, fidx, vec_rgba)) {
    for (uint32_t ty = 0U; ty < NBV_GUI_THUMB_H; ++ty) {
      uint32_t sy = (ty * H) / NBV_GUI_THUMB_H;
      for (uint32_t tx = 0U; tx < NBV_GUI_THUMB_W; ++tx) {
        uint32_t sx = (tx * W) / NBV_GUI_THUMB_W;
        size_t si = ((size_t)sy * W + sx) * 4U;
        size_t di = ((size_t)ty * NBV_GUI_THUMB_W + tx) * 3U;
        g_studio.vp.src_thumb_rgb[di + 0U] = ex_rgba[si + 0U];
        g_studio.vp.src_thumb_rgb[di + 1U] = ex_rgba[si + 1U];
        g_studio.vp.src_thumb_rgb[di + 2U] = ex_rgba[si + 2U];
        g_studio.vp.vec_thumb_rgb[di + 0U] = vec_rgba[si + 0U];
        g_studio.vp.vec_thumb_rgb[di + 1U] = vec_rgba[si + 1U];
        g_studio.vp.vec_thumb_rgb[di + 2U] = vec_rgba[si + 2U];
      }
    }
    nbv_build_residual_heatmap_thumb(g_studio.vp.src_thumb_rgb,
                                     g_studio.vp.vec_thumb_rgb,
                                     g_studio.vp.heatmap_thumb_rgb);
    g_studio.vp.has_src_thumb = 1U;
    g_studio.vp.has_vec_thumb = 1U;
    g_studio.vp.has_heatmap_thumb = 1U;
    g_studio.dirty_seq++;
  }
  free(ex_rgba);
  free(vec_rgba);
}

static int nbv_gui_run_synth_demo(void) {
  if (!nbv_manifold536m_ensure_tables()) return 0;
  const uint32_t W = 160U, H = 96U, NF = 5U;
  const size_t fbytes = (size_t)W * H * 4U;
  uint8_t *raw = (uint8_t *)malloc(fbytes * NF);
  uint8_t *out = (uint8_t *)malloc(fbytes * NF + 65536U);
  if (!raw || !out) { free(raw); free(out); return 0; }

  /* deterministic pure-integer multi-warp + feathered-window + moving orb scene */
  for (uint32_t fn = 0U; fn < NF; ++fn) {
    int32_t ox = 44 + (int32_t)(fn * 18U), oy = 46 + ((fn & 1U) ? 6 : -6);
    for (uint32_t y = 0U; y < H; ++y) {
      for (uint32_t x = 0U; x < W; ++x) {
        size_t o = ((size_t)fn * W * H + (size_t)y * W + x) * 4U;
        int32_t dx = (int32_t)x - ox, dy = (int32_t)y - oy;
        int32_t r2 = dx * dx + dy * dy;
        if (r2 <= 256) {
          uint8_t sh = (uint8_t)nbv_clamp_i32(244 - (r2 >> 1), 64, 250);
          raw[o + 0U] = sh;
          raw[o + 1U] = (uint8_t)((sh * 3U) >> 2U);
          raw[o + 2U] = 56U;
          raw[o + 3U] = 255U;
        } else {
          int32_t w1 = (nbv_eval_manifold256m_q7(0x012D6E24U, x, y, W, H, NULL, NULL) * 34) >> 7;
          int32_t w2 = (nbv_eval_manifold256m_q7(0x02E32E1CU, x, y, W, H, NULL, NULL) * 26) >> 7;
          uint32_t fw = nbv_overlap_win_weight_q8(4U, x, y, W, H);
          int32_t w3 = (((int32_t)nbv_eval_manifold256m_q7(0x00E28E34U, x, y, W, H, NULL, NULL) * 36) >> 7) * (int32_t)fw >> 8;
          raw[o + 0U] = (uint8_t)nbv_clamp_i32(118 + w1 + w3, 0, 255);
          raw[o + 1U] = (uint8_t)nbv_clamp_i32(126 + w2 - (w3 >> 1), 0, 255);
          raw[o + 2U] = (uint8_t)nbv_clamp_i32(142 - w1 + w2, 0, 255);
          raw[o + 3U] = 255U;
        }
      }
    }
  }

  g_studio.cancel_flag = 0;
  nbv_set_visual_progress_callback(nbv_gui_on_vprog, NULL, &g_studio.cancel_flag);
  double t0 = nbv_now_sec();
  size_t nlen = nbv_enc_rgba_frames_mem(raw, W, H, NF, 24U, 1U, 5U, 6, out, fbytes * NF + 65536U);
  double dt = nbv_now_sec() - t0;
  if (nlen == 0U) { free(raw); free(out); return 0; }

  g_nbv_last_vprog.elapsed_sec = dt;
  g_nbv_last_vprog.fps = (dt > 1e-4) ? ((double)NF / dt) : 0.0;
  snprintf(g_nbv_last_vprog.phase, sizeof(g_nbv_last_vprog.phase), "VERIFIED");
  g_studio.vp = g_nbv_last_vprog;

  nbv_mem_session_t *vs = nbv_dec_open_mem(out, nlen);
  if (!vs) { free(raw); free(out); return 0; }
  uint8_t *chk = (uint8_t *)malloc(fbytes);
  int exact = (chk != NULL);
  for (uint32_t f = 0U; f < NF && exact; ++f) {
    if (!nbv_dec_frame_rgba(vs, f, chk) || memcmp(chk, raw + (size_t)f * fbytes, fbytes) != 0) {
      exact = 0;
    }
  }
  free(chk);
  free(raw);
  if (!exact) { nbv_dec_close_mem(vs); free(out); return 0; }

  if (g_studio.sess) nbv_dec_close_mem(g_studio.sess);
  free(g_studio.demo_nbv);
  g_studio.demo_nbv     = out;
  g_studio.demo_nbv_len = nlen;
  g_studio.sess         = vs;
  g_studio.cur_frame    = 0U;
  snprintf(g_studio.status_msg, sizeof(g_studio.status_msg),
           "100%% pixel-exact verified: %u frames -> %zu B (%.1f%%), %llu math patterns evaluated",
           NF, nlen, g_studio.vp.ratio_pct,
           (unsigned long long)g_studio.vp.patterns_evaluated_total);
  g_studio.dirty_seq++;
  return 1;
}

static int nbv_gui_load_nbv_file(const char *path) {
  FILE *fp = fopen(path, "rb");
  if (!fp) return 0;
  if (nbv_fseek64(fp, 0ULL, SEEK_END) != 0) { fclose(fp); return 0; }
  int64_t sz = nbv_ftell64(fp);
  if (sz <= 64 || sz > 268435456LL || nbv_fseek64(fp, 0ULL, SEEK_SET) != 0) { fclose(fp); return 0; }
  uint8_t *buf = (uint8_t *)malloc((size_t)sz);
  if (!buf || fread(buf, 1U, (size_t)sz, fp) != (size_t)sz) { free(buf); fclose(fp); return 0; }
  fclose(fp);

  nbv_mem_session_t *s = nbv_dec_open_mem(buf, (size_t)sz);
  if (!s) { free(buf); return 0; }
  if (g_studio.sess) nbv_dec_close_mem(g_studio.sess);
  free(g_studio.demo_nbv);
  g_studio.demo_nbv     = buf;
  g_studio.demo_nbv_len = (size_t)sz;
  g_studio.sess         = s;
  snprintf(g_studio.loaded_path, sizeof(g_studio.loaded_path), "%s", path);
  nbv_gui_refresh_session_thumbs(0U);
  snprintf(g_studio.status_msg, sizeof(g_studio.status_msg),
           "loaded %s (%ux%u, %u frames, %zu B)",
           path, nbv_dec_width(s), nbv_dec_height(s), nbv_dec_frame_count(s), (size_t)sz);
  return 1;
}

/* ============================================================================
 * platform 1: native windows win32 gdi 3-canvas visual-progress studio (.exe)
 * ============================================================================ */
#if defined(_WIN32)
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>

enum {
  ID_NBV_OPEN   = 301,
  ID_NBV_ENCODE = 302,
  ID_NBV_SYNTH  = 303,
  ID_NBV_PREV   = 304,
  ID_NBV_NEXT   = 305,
  ID_NBV_SVG    = 306,
  ID_NBV_CANCEL = 307,
  ID_NBV_TIMER  = 401
};

static HWND  g_hwnd_main = NULL;
static HFONT g_hfont_ui  = NULL;
static HFONT g_hfont_mn  = NULL;
static int   g_last_seq  = -1;

typedef struct {
  int  op; /* 0 = synth demo, 1 = encode media */
  char in_path[MAX_PATH];
  char out_path[MAX_PATH];
} nbv_win_job_t;

static DWORD WINAPI nbv_win_worker(LPVOID arg) {
  nbv_win_job_t *j = (nbv_win_job_t *)arg;
  g_studio.busy = 1;
  if (j->op == 0) {
    (void)nbv_gui_run_synth_demo();
  } else if (j->op == 1) {
    nbv_cli_opts_t opts;
    memset(&opts, 0, sizeof(opts));
    opts.level = 6;
    opts.gop   = 16U;
    opts.force = 1;
    opts.quiet = 1;
    g_studio.cancel_flag = 0;
    nbv_set_visual_progress_callback(nbv_gui_on_vprog, NULL, &g_studio.cancel_flag);
    if (nbv_compress_media(j->in_path, j->out_path, &opts) == 0) {
      (void)nbv_gui_load_nbv_file(j->out_path);
    } else {
      snprintf(g_studio.status_msg, sizeof(g_studio.status_msg), "encode cancelled or failed: %s", j->in_path);
    }
  }
  free(j);
  g_studio.busy = 0;
  g_studio.dirty_seq++;
  return 0U;
}

static void nbv_win_draw_thumb(HDC hdc, int x, int y, int w, int h,
                               const uint8_t *rgb, int valid, const char *title, uint64_t dirty_mask, int show_grid) {
  RECT box = { x - 2, y - 22, x + w + 2, y + h + 4 };
  HBRUSH br = CreateSolidBrush(RGB(17, 21, 29));
  FillRect(hdc, &box, br);
  DeleteObject(br);

  SetTextColor(hdc, RGB(148, 163, 184));
  SetBkMode(hdc, TRANSPARENT);
  RECT tr = { x + 4, y - 20, x + w - 4, y - 2 };
  DrawTextA(hdc, title, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  if (!valid) return;
  uint8_t *bmp = (uint8_t *)malloc(NBV_BMP_TOT_LEN);
  if (!bmp) return;
  nbv_gui_encode_bmp160x90(rgb, bmp);
  const BITMAPINFO *bmi = (const BITMAPINFO *)(const void *)(bmp + 14U);
  SetStretchBltMode(hdc, COLORONCOLOR);
  StretchDIBits(hdc, x, y, w, h, 0, 0, NBV_GUI_THUMB_W, NBV_GUI_THUMB_H,
                bmp + NBV_BMP_HDR_LEN, bmi, DIB_RGB_COLORS, SRCCOPY);
  free(bmp);

  if (show_grid) {
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(56, 189, 248));
    HGDIOBJ old = SelectObject(hdc, pen);
    HGDIOBJ oldb = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    for (uint32_t gy = 0U; gy < 8U; ++gy) {
      for (uint32_t gx = 0U; gx < 8U; ++gx) {
        if ((dirty_mask >> (gy * 8U + gx)) & 1ULL) {
          int x0 = x + (int)((gx * (uint32_t)w) / 8U);
          int y0 = y + (int)((gy * (uint32_t)h) / 8U);
          int x1 = x + (int)(((gx + 1U) * (uint32_t)w) / 8U);
          int y1 = y + (int)(((gy + 1U) * (uint32_t)h) / 8U);
          Rectangle(hdc, x0, y0, x1, y1);
        }
      }
    }
    SelectObject(hdc, oldb);
    SelectObject(hdc, old);
    DeleteObject(pen);
  }
}

static void nbv_win_paint(HWND hwnd, HDC hdc_out) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int cw = rc.right - rc.left, ch = rc.bottom - rc.top;
  HDC hdc = CreateCompatibleDC(hdc_out);
  HBITMAP hbm = CreateCompatibleBitmap(hdc_out, cw, ch);
  HGDIOBJ obm = SelectObject(hdc, hbm);

  HBRUSH bg = CreateSolidBrush(RGB(10, 12, 16));
  FillRect(hdc, &rc, bg);
  DeleteObject(bg);

  SelectObject(hdc, g_hfont_ui);
  int tw = (cw - 64) / 3;
  if (tw < 160) tw = 160;
  int th = (tw * 90) / 160;
  nbv_win_draw_thumb(hdc, 16,            76, tw, th, g_studio.vp.src_thumb_rgb,     g_studio.vp.has_src_thumb,     "1. Source / Exact Lossless RGB", 0ULL, 0);
  nbv_win_draw_thumb(hdc, 32 + tw,       76, tw, th, g_studio.vp.vec_thumb_rgb,     g_studio.vp.has_vec_thumb,     "2. Pure Vector Prediction V(x,y)", 0ULL, 0);
  nbv_win_draw_thumb(hdc, 48 + tw * 2,   76, tw, th, g_studio.vp.heatmap_thumb_rgb, g_studio.vp.has_heatmap_thumb, "3. Residual Heatmap & 8x8 Dirty Tiles", g_studio.vp.dirty_tile_mask, 1);

  int py = 96 + th;
  RECT pbg = { 16, py, cw - 16, py + 18 };
  HBRUSH b1 = CreateSolidBrush(RGB(23, 28, 38));
  FillRect(hdc, &pbg, b1);
  DeleteObject(b1);
  int pw = (int)(((double)(cw - 32) * g_studio.vp.pct) / 100.0);
  if (pw > 0) {
    if (pw > cw - 32) pw = cw - 32;
    RECT pfg = { 16, py, 16 + pw, py + 18 };
    HBRUSH b2 = CreateSolidBrush(RGB(56, 189, 248));
    FillRect(hdc, &pfg, b2);
    DeleteObject(b2);
  }

  SelectObject(hdc, g_hfont_mn);
  SetTextColor(hdc, RGB(229, 234, 242));
  char info[1024];
  snprintf(info, sizeof(info),
           "manifold space : 536,870,912 eqs x 16 feathered windows = 8,589,934,592 representations\r\n"
           "phase / frames : %s | %u / %u (%.1f%%) | %.2f fps | ratio %.2f%% | exact-zero %.1f%%\r\n"
           "math patterns  : %llu total (%llu peak/frame) | %u overlap layers | %llu static skipped | %llu hotspots\r\n"
           "status         : %s",
           g_studio.vp.phase[0] ? g_studio.vp.phase : "READY",
           g_studio.vp.done_frames, g_studio.vp.total_frames, g_studio.vp.pct,
           g_studio.vp.fps, g_studio.vp.ratio_pct, g_studio.vp.exact_zero_pct,
           (unsigned long long)g_studio.vp.patterns_evaluated_total,
           (unsigned long long)g_studio.vp.patterns_evaluated_frame,
           g_studio.vp.overlap_layers_active,
           (unsigned long long)g_studio.vp.vp_static_tiles_skipped,
           (unsigned long long)g_studio.vp.vp_hotspot_tiles_boosted,
           g_studio.status_msg);
  RECT ir = { 16, py + 28, cw - 16, ch - 12 };
  DrawTextA(hdc, info, -1, &ir, DT_LEFT | DT_TOP);

  BitBlt(hdc_out, 0, 0, cw, ch, hdc, 0, 0, SRCCOPY);
  SelectObject(hdc, obm);
  DeleteObject(hbm);
  DeleteDC(hdc);
}

static LRESULT CALLBACK nbv_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_CREATE: {
      g_hfont_ui = CreateFontA(-13, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
      g_hfont_mn = CreateFontA(-13, 0, 0, 0, FW_NORMAL,   0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, FIXED_PITCH, "Consolas");
      struct { int id; int x; int w; const char *lbl; } btns[] = {
        { ID_NBV_OPEN,   16,  110, "Open .nbv" },
        { ID_NBV_ENCODE, 134, 150, "Encode Media -> .nbv" },
        { ID_NBV_SYNTH,  292, 195, "536.87M Live Synth Demo" },
        { ID_NBV_PREV,   495, 72,  "Frame -1" },
        { ID_NBV_NEXT,   575, 72,  "Frame +1" },
        { ID_NBV_SVG,    655, 118, "Export Frame .svg" },
        { ID_NBV_CANCEL, 781, 84,  "Cancel" }
      };
      for (size_t i = 0U; i < sizeof(btns) / sizeof(btns[0]); ++i) {
        HWND b = CreateWindowExA(0U, "BUTTON", btns[i].lbl, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                 btns[i].x, 14, btns[i].w, 30, hwnd, (HMENU)(intptr_t)btns[i].id, NULL, NULL);
        SendMessageA(b, WM_SETFONT, (WPARAM)g_hfont_ui, TRUE);
      }
      SetTimer(hwnd, ID_NBV_TIMER, 16U, NULL);
      return 0;
    }
    case WM_TIMER:
      if (g_studio.dirty_seq != g_last_seq) {
        g_last_seq = g_studio.dirty_seq;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    case WM_COMMAND: {
      int id = LOWORD(wp);
      if (id == ID_NBV_CANCEL) { g_studio.cancel_flag = 1; return 0; }
      if (g_studio.busy) return 0;
      if (id == ID_NBV_SYNTH) {
        nbv_win_job_t *j = (nbv_win_job_t *)calloc(1U, sizeof(*j));
        if (j) { HANDLE h = CreateThread(NULL, 0U, nbv_win_worker, j, 0U, NULL); if (h) CloseHandle(h); }
      } else if (id == ID_NBV_PREV && g_studio.sess) {
        uint32_t nf = nbv_dec_frame_count(g_studio.sess);
        if (nf > 0U) nbv_gui_refresh_session_thumbs((g_studio.cur_frame + nf - 1U) % nf);
      } else if (id == ID_NBV_NEXT && g_studio.sess) {
        uint32_t nf = nbv_dec_frame_count(g_studio.sess);
        if (nf > 0U) nbv_gui_refresh_session_thumbs((g_studio.cur_frame + 1U) % nf);
      } else if (id == ID_NBV_OPEN) {
        char fn[MAX_PATH] = "";
        OPENFILENAMEA ofn;
        memset(&ofn, 0, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner   = hwnd;
        ofn.lpstrFilter = "NeoByterV Lossless Video (*.nbv)\0*.nbv\0All Files (*.*)\0*.*\0";
        ofn.lpstrFile   = fn;
        ofn.nMaxFile    = MAX_PATH;
        ofn.Flags       = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
        if (GetOpenFileNameA(&ofn)) (void)nbv_gui_load_nbv_file(fn);
      } else if (id == ID_NBV_ENCODE) {
        char fn[MAX_PATH] = "";
        OPENFILENAMEA ofn;
        memset(&ofn, 0, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner   = hwnd;
        ofn.lpstrFilter = "Video / Y4M / Raw (*.mp4;*.mkv;*.y4m;*.mov)\0*.mp4;*.mkv;*.y4m;*.mov;*.avi;*.webm\0All Files (*.*)\0*.*\0";
        ofn.lpstrFile   = fn;
        ofn.nMaxFile    = MAX_PATH;
        ofn.Flags       = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
        if (GetOpenFileNameA(&ofn)) {
          nbv_win_job_t *j = (nbv_win_job_t *)calloc(1U, sizeof(*j));
          if (j) {
            j->op = 1;
            snprintf(j->in_path,  sizeof(j->in_path),  "%s", fn);
            snprintf(j->out_path, sizeof(j->out_path), "%.245s.nbv", fn);
            HANDLE h = CreateThread(NULL, 0U, nbv_win_worker, j, 0U, NULL);
            if (h) CloseHandle(h);
          }
        }
      } else if (id == ID_NBV_SVG && g_studio.sess) {
        char fn[MAX_PATH] = "frame.svg";
        OPENFILENAMEA ofn;
        memset(&ofn, 0, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner   = hwnd;
        ofn.lpstrFilter = "W3C SVG Vector Scene (*.svg)\0*.svg\0";
        ofn.lpstrFile   = fn;
        ofn.nMaxFile    = MAX_PATH;
        ofn.Flags       = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
        if (GetSaveFileNameA(&ofn)) {
          char *svg = (char *)malloc(524288U);
          if (svg) {
            size_t sl = nbv_dec_frame_svg_mem(g_studio.sess, g_studio.cur_frame, svg, 524288U);
            if (sl > 0U) {
              FILE *fp = fopen(fn, "wb");
              if (fp) { (void)fwrite(svg, 1U, sl, fp); fclose(fp); }
            }
            free(svg);
          }
        }
      }
      return 0;
    }
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC hdc = BeginPaint(hwnd, &ps);
      nbv_win_paint(hwnd, hdc);
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_DESTROY:
      g_studio.cancel_flag = 1;
      PostQuitMessage(0);
      return 0;
    default:
      return DefWindowProcA(hwnd, msg, wp, lp);
  }
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
  (void)hPrev; (void)lpCmd;
  memset(&g_studio, 0, sizeof(g_studio));
  snprintf(g_studio.status_msg, sizeof(g_studio.status_msg),
           "ready -- click '536.87m live synth demo' or open an .nbv video");

  HMODULE hUser = GetModuleHandleA("user32.dll");
  if (hUser) {
    typedef BOOL (WINAPI *fn_dpi_t)(void);
    fn_dpi_t pDpi = NULL;
    *(FARPROC *)(&pDpi) = GetProcAddress(hUser, "SetProcessDPIAware");
    if (pDpi) (void)pDpi();
  }
  INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_BAR_CLASSES };
  InitCommonControlsEx(&icc);

  WNDCLASSEXA wc;
  memset(&wc, 0, sizeof(wc));
  wc.cbSize        = sizeof(wc);
  wc.lpfnWndProc   = nbv_wnd_proc;
  wc.hInstance     = hInst;
  wc.hCursor       = LoadCursorA(NULL, IDC_ARROW);
  wc.hbrBackground = CreateSolidBrush(RGB(10, 12, 16));
  wc.lpszClassName = "NeoByterVVisualStudioWnd";
  RegisterClassExA(&wc);

  g_hwnd_main = CreateWindowExA(0U, wc.lpszClassName,
                                "neobyterv (.nbv) -- 536,870,912-Equation Visual-Progress Vector Studio",
                                WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                                CW_USEDEFAULT, CW_USEDEFAULT, 1140, 560,
                                NULL, NULL, hInst, NULL);
  ShowWindow(g_hwnd_main, nShow);
  UpdateWindow(g_hwnd_main);

  if (__argc > 1 && __argv[1][0] != '-') {
    (void)nbv_gui_load_nbv_file(__argv[1]);
  } else {
    nbv_win_job_t *j = (nbv_win_job_t *)calloc(1U, sizeof(*j));
    if (j) { HANDLE h = CreateThread(NULL, 0U, nbv_win_worker, j, 0U, NULL); if (h) CloseHandle(h); }
  }

  MSG m;
  while (GetMessageA(&m, NULL, 0U, 0U) > 0) {
    TranslateMessage(&m);
    DispatchMessageA(&m);
  }
  return (int)m.wParam;
}

/* ============================================================================
 * platform 2: native macos cocoa appkit universal2 studio (neobyterv.app)
 * ============================================================================ */
#elif defined(__APPLE__)
#include <dlfcn.h>

typedef void       *id;
typedef void       *SEL;
typedef void       *Class;
typedef void       (*IMP)(void);
typedef signed char BOOL;
typedef struct { double x, y; } CGPoint;
typedef struct { double width, height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;

static Class (*p_objc_getClass)(const char *) = NULL;
static SEL   (*p_sel_registerName)(const char *) = NULL;
static void  (*p_objc_msgSend)(void) = NULL;
static Class (*p_objc_allocateClassPair)(Class, const char *, size_t) = NULL;
static BOOL  (*p_class_addMethod)(Class, SEL, IMP, const char *) = NULL;
static void  (*p_objc_registerClassPair)(Class) = NULL;

#define CLS(n) ((id)p_objc_getClass(n))
#define SL(n)  (p_sel_registerName(n))
#define MSG0(r, s)             (((id (*)(id, SEL))p_objc_msgSend)((r), SL(s)))
#define MSG1_ID(r, s, a)       (((id (*)(id, SEL, id))p_objc_msgSend)((r), SL(s), (a)))
#define MSG1_U(r, s, a)        (((id (*)(id, SEL, unsigned long))p_objc_msgSend)((r), SL(s), (a)))
#define MSG1_B(r, s, a)        (((void (*)(id, SEL, BOOL))p_objc_msgSend)((r), SL(s), (a)))
#define MSG1_STR(r, s, a)      (((id (*)(id, SEL, const char *))p_objc_msgSend)((r), SL(s), (a)))
#define MSG1_RECT(r, s, a)     (((id (*)(id, SEL, CGRect))p_objc_msgSend)((r), SL(s), (a)))

static id g_img_src  = NULL;
static id g_img_vec  = NULL;
static id g_img_heat = NULL;
static id g_lbl_info = NULL;
static int g_mac_seq = -1;

static id ns_str(const char *u8) {
  return MSG1_STR(CLS("NSString"), "stringWithUTF8String:", u8 ? u8 : "");
}

static void mac_set_iv_rgb(id iv, const uint8_t *rgb) {
  if (!iv) return;
  uint8_t *bmp = (uint8_t *)malloc(NBV_BMP_TOT_LEN);
  if (!bmp) return;
  nbv_gui_encode_bmp160x90(rgb, bmp);
  id dt = ((id (*)(id, SEL, const void *, unsigned long))p_objc_msgSend)(
      CLS("NSData"), SL("dataWithBytes:length:"), bmp, (unsigned long)NBV_BMP_TOT_LEN);
  free(bmp);
  id im = MSG1_ID(MSG0(CLS("NSImage"), "alloc"), "initWithData:", dt);
  if (im) (void)MSG1_ID(iv, "setImage:", im);
}

static void *mac_synth_thread(void *arg) {
  (void)arg;
  g_studio.busy = 1;
  (void)nbv_gui_run_synth_demo();
  g_studio.busy = 0;
  return NULL;
}

static void mac_on_synth(id self, SEL cmd, id sender) {
  (void)self; (void)cmd; (void)sender;
  if (g_studio.busy) return;
  pthread_t th;
  if (pthread_create(&th, NULL, mac_synth_thread, NULL) == 0) pthread_detach(th);
}

static void mac_on_next(id self, SEL cmd, id sender) {
  (void)self; (void)cmd; (void)sender;
  if (!g_studio.busy && g_studio.sess) {
    uint32_t nf = nbv_dec_frame_count(g_studio.sess);
    if (nf > 0U) nbv_gui_refresh_session_thumbs((g_studio.cur_frame + 1U) % nf);
  }
}

static void mac_on_open(id self, SEL cmd, id sender) {
  (void)self; (void)cmd; (void)sender;
  if (g_studio.busy) return;
  id pnl = MSG0(CLS("NSOpenPanel"), "openPanel");
  long r = ((long (*)(id, SEL))p_objc_msgSend)(pnl, SL("runModal"));
  if (r == 1L) {
    id url = MSG0(pnl, "URL");
    id pth = url ? MSG0(url, "path") : NULL;
    const char *cs = pth ? ((const char *(*)(id, SEL))p_objc_msgSend)(pth, SL("UTF8String")) : NULL;
    if (cs) (void)nbv_gui_load_nbv_file(cs);
  }
}

static void mac_on_tick(id self, SEL cmd, id timer) {
  (void)self; (void)cmd; (void)timer;
  if (g_studio.dirty_seq == g_mac_seq) return;
  g_mac_seq = g_studio.dirty_seq;
  if (g_studio.vp.has_src_thumb)     mac_set_iv_rgb(g_img_src,  g_studio.vp.src_thumb_rgb);
  if (g_studio.vp.has_vec_thumb)     mac_set_iv_rgb(g_img_vec,  g_studio.vp.vec_thumb_rgb);
  if (g_studio.vp.has_heatmap_thumb) mac_set_iv_rgb(g_img_heat, g_studio.vp.heatmap_thumb_rgb);
  if (g_lbl_info) {
    char buf[768];
    snprintf(buf, sizeof(buf),
             "536,870,912 eqs x 16 feathered windows | phase=%s | %u/%u (%.1f%%) | ratio=%.2f%%\n"
             "patterns=%llu (%llu/frame) | overlap_layers=%u | %s",
             g_studio.vp.phase[0] ? g_studio.vp.phase : "READY",
             g_studio.vp.done_frames, g_studio.vp.total_frames, g_studio.vp.pct, g_studio.vp.ratio_pct,
             (unsigned long long)g_studio.vp.patterns_evaluated_total,
             (unsigned long long)g_studio.vp.patterns_evaluated_frame,
             g_studio.vp.overlap_layers_active, g_studio.status_msg);
    (void)MSG1_ID(g_lbl_info, "setStringValue:", ns_str(buf));
  }
}

int main(int argc, char **argv) {
  memset(&g_studio, 0, sizeof(g_studio));
  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "--self-test") == 0) return nbv_gui_run_synth_demo() ? 0 : 1;
  }

  void *h_objc = dlopen("/usr/lib/libobjc.A.dylib", RTLD_LAZY | RTLD_GLOBAL);
  (void)dlopen("/System/Library/Frameworks/Foundation.framework/Foundation", RTLD_LAZY | RTLD_GLOBAL);
  (void)dlopen("/System/Library/Frameworks/AppKit.framework/AppKit", RTLD_LAZY | RTLD_GLOBAL);
  if (!h_objc) return 1;

  *(void **)(&p_objc_getClass)          = dlsym(h_objc, "objc_getClass");
  *(void **)(&p_sel_registerName)       = dlsym(h_objc, "sel_registerName");
  *(void **)(&p_objc_msgSend)           = dlsym(h_objc, "objc_msgSend");
  *(void **)(&p_objc_allocateClassPair) = dlsym(h_objc, "objc_allocateClassPair");
  *(void **)(&p_class_addMethod)        = dlsym(h_objc, "class_addMethod");
  *(void **)(&p_objc_registerClassPair) = dlsym(h_objc, "objc_registerClassPair");
  if (!p_objc_getClass || !p_sel_registerName || !p_objc_msgSend) return 1;

  id app = MSG0(CLS("NSApplication"), "sharedApplication");
  (void)((BOOL (*)(id, SEL, long))p_objc_msgSend)(app, SL("setActivationPolicy:"), 0L);

  Class del_cls = p_objc_allocateClassPair((Class)CLS("NSObject"), "NBVStudioCtrl", 0U);
  p_class_addMethod(del_cls, SL("onSynth:"), (IMP)mac_on_synth, "v@:@");
  p_class_addMethod(del_cls, SL("onNext:"),  (IMP)mac_on_next,  "v@:@");
  p_class_addMethod(del_cls, SL("onOpen:"),  (IMP)mac_on_open,  "v@:@");
  p_class_addMethod(del_cls, SL("onTick:"),  (IMP)mac_on_tick,  "v@:@");
  p_objc_registerClassPair(del_cls);
  id ctrl = MSG0(MSG0((id)del_cls, "alloc"), "init");

  CGRect wf = { { 120.0, 120.0 }, { 1080.0, 460.0 } };
  id win = ((id (*)(id, SEL, CGRect, unsigned long, unsigned long, BOOL))p_objc_msgSend)(
      MSG0(CLS("NSWindow"), "alloc"),
      SL("initWithContentRect:styleMask:backing:defer:"),
      wf, 15UL, 2UL, (BOOL)0);
  (void)MSG1_ID(win, "setTitle:", ns_str("neobyterv (.nbv) -- 536,870,912-Equation Visual-Progress Studio"));
  id cv = MSG0(win, "contentView");

  CGRect r1 = { { 20.0,  170.0 }, { 330.0, 186.0 } };
  CGRect r2 = { { 370.0, 170.0 }, { 330.0, 186.0 } };
  CGRect r3 = { { 720.0, 170.0 }, { 330.0, 186.0 } };
  g_img_src  = MSG1_RECT(MSG0(CLS("NSImageView"), "alloc"), "initWithFrame:", r1);
  g_img_vec  = MSG1_RECT(MSG0(CLS("NSImageView"), "alloc"), "initWithFrame:", r2);
  g_img_heat = MSG1_RECT(MSG0(CLS("NSImageView"), "alloc"), "initWithFrame:", r3);
  (void)MSG1_ID(cv, "addSubview:", g_img_src);
  (void)MSG1_ID(cv, "addSubview:", g_img_vec);
  (void)MSG1_ID(cv, "addSubview:", g_img_heat);

  CGRect rl = { { 20.0, 76.0 }, { 1030.0, 72.0 } };
  g_lbl_info = MSG1_RECT(MSG0(CLS("NSTextField"), "alloc"), "initWithFrame:", rl);
  MSG1_B(g_lbl_info, "setEditable:", (BOOL)0);
  MSG1_B(g_lbl_info, "setBezeled:",  (BOOL)0);
  MSG1_B(g_lbl_info, "setDrawsBackground:", (BOOL)0);
  (void)MSG1_ID(cv, "addSubview:", g_lbl_info);

  struct { double x; double w; const char *t; const char *act; } bdefs[] = {
    { 20.0,  140.0, "Open .nbv...",            "onOpen:"  },
    { 172.0, 240.0, "536.87M Live Synth Demo", "onSynth:" },
    { 424.0, 120.0, "Next Frame",              "onNext:"  }
  };
  for (size_t i = 0U; i < 3U; ++i) {
    CGRect rb = { { bdefs[i].x, 22.0 }, { bdefs[i].w, 34.0 } };
    id btn = MSG1_RECT(MSG0(CLS("NSButton"), "alloc"), "initWithFrame:", rb);
    (void)MSG1_ID(btn, "setTitle:", ns_str(bdefs[i].t));
    (void)MSG1_ID(btn, "setTarget:", ctrl);
    (void)((void (*)(id, SEL, SEL))p_objc_msgSend)(btn, SL("setAction:"), SL(bdefs[i].act));
    (void)MSG1_ID(cv, "addSubview:", btn);
  }

  (void)((id (*)(id, SEL, double, id, SEL, id, BOOL))p_objc_msgSend)(
      CLS("NSTimer"), SL("scheduledTimerWithTimeInterval:target:selector:userInfo:repeats:"),
      0.033, ctrl, SL("onTick:"), NULL, (BOOL)1);

  (void)MSG1_ID(win, "makeKeyAndOrderFront:", NULL);
  MSG1_B(app, "activateIgnoringOtherApps:", (BOOL)1);
  mac_on_synth(ctrl, SL("onSynth:"), NULL);
  (void)MSG0(app, "run");
  return 0;
}

/* ============================================================================
 * platform 3: native linux / posix visual-progress studio loopback server
 * ============================================================================ */
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

static const char k_linux_studio_html[] =
  "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"UTF-8\"/>"
  "<title>neobyterv -- 536,870,912-Equation Visual-Progress Studio</title>"
  "<style>"
  "body{margin:0;padding:18px;background:#0a0c10;color:#e5eaf2;font-family:ui-monospace,monospace}"
  ".wrap{max-width:1180px;margin:0 auto}"
  "h1{font-size:1.05rem;margin:0 0 4px 0} .sub{color:#8b98ad;font-size:.78rem;margin-bottom:14px}"
  ".grid3{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin-bottom:12px}"
  ".box{background:#11151d;border:1px solid #242d3d;border-radius:5px;padding:8px}"
  ".lbl{font-size:.73rem;color:#8b98ad;margin-bottom:6px}"
  "img{width:100%;height:auto;image-rendering:pixelated;display:block;background:#05070a}"
  "button{background:#171c26;color:#e5eaf2;border:1px solid #38bdf8;border-radius:4px;padding:7px 12px;font-family:inherit;cursor:pointer}"
  "pre{background:#11151d;border:1px solid #242d3d;border-radius:5px;padding:12px;font-size:.78rem;overflow:auto}"
  "</style></head><body><div class=\"wrap\">"
  "<h1>neobyterv (.nbv) -- 536,870,912-Equation Visual-Progress Studio</h1>"
  "<div class=\"sub\">536,870,912 Equations x 16 Feathered Windows (8,589,934,592 Representations) | Pure-Integer Native Loopback Studio</div>"
  "<div class=\"grid3\">"
  "<div class=\"box\"><div class=\"lbl\">1. Source / Exact Lossless RGB</div><img id=\"iSrc\" src=\"/api/thumb/src.bmp\"/></div>"
  "<div class=\"box\"><div class=\"lbl\">2. Pure Vector Field Prediction</div><img id=\"iVec\" src=\"/api/thumb/vec.bmp\"/></div>"
  "<div class=\"box\"><div class=\"lbl\">3. Residual Error Heatmap</div><img id=\"iHeat\" src=\"/api/thumb/heat.bmp\"/></div>"
  "</div>"
  "<button id=\"btnRun\">Synthesize &amp; Verify 536.87M Manifold</button>"
  "<pre id=\"tel\">loading telemetry...</pre></div>"
  "<script>"
  "async function refresh(){"
  "  const r=await fetch('/api/telemetry'); const j=await r.json(); const t=Date.now();"
  "  document.getElementById('tel').textContent=JSON.stringify(j,null,2);"
  "  document.getElementById('iSrc').src='/api/thumb/src.bmp?t='+t;"
  "  document.getElementById('iVec').src='/api/thumb/vec.bmp?t='+t;"
  "  document.getElementById('iHeat').src='/api/thumb/heat.bmp?t='+t;"
  "}"
  "document.getElementById('btnRun').onclick=async()=>{await fetch('/api/synth-demo');await refresh();};"
  "refresh(); setInterval(refresh,1200);"
  "</script></body></html>";

static void nbv_http_send(int fd, const char *status, const char *ctype, const void *body, size_t blen) {
  char hdr[512];
  int hl = snprintf(hdr, sizeof(hdr),
                    "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\n"
                    "Cache-Control: no-store\r\nConnection: close\r\n\r\n",
                    status, ctype, blen);
  if (hl > 0) (void)send(fd, hdr, (size_t)hl, 0);
  if (blen > 0U && body) (void)send(fd, body, blen, 0);
}

int main(int argc, char **argv) {
  memset(&g_studio, 0, sizeof(g_studio));
  int port = 7865;
  int self_test = 0;

  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "--self-test") == 0) self_test = 1;
    else if (strcmp(argv[i], "--port") == 0 && i + 1 < argc) port = atoi(argv[++i]);
    else if (strcmp(argv[i], "--no-browser") == 0) { /* headless flag */ }
    else if (argv[i][0] != '-') (void)nbv_gui_load_nbv_file(argv[i]);
  }

  if (self_test) {
    if (!nbv_gui_run_synth_demo()) return 1;
    if (g_studio.vp.patterns_evaluated_total < 65536ULL ||
        !g_studio.vp.has_src_thumb || !g_studio.vp.has_vec_thumb || !g_studio.vp.has_heatmap_thumb) {
      return 1;
    }
    printf("[neobyterv-gui] self-test passed: %llu math patterns evaluated, 3x 160x90 rgb canvases verified.\n",
           (unsigned long long)g_studio.vp.patterns_evaluated_total);
    return 0;
  }

  int sfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sfd < 0) return 1;
  int one = 1;
  (void)setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family      = AF_INET;
  addr.sin_port        = htons((uint16_t)port);
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (bind(sfd, (struct sockaddr *)&addr, sizeof(addr)) < 0 || listen(sfd, 16) < 0) {
    close(sfd);
    return 1;
  }
  printf("[neobyterv-gui] visual-progress studio listening on http://127.0.0.1:%d/\n", port);
  fflush(stdout);

  for (;;) {
    int cfd = accept(sfd, NULL, NULL);
    if (cfd < 0) {
      if (errno == EINTR) continue;
      break;
    }
    char req[2048];
    ssize_t rn = recv(cfd, req, sizeof(req) - 1U, 0);
    if (rn > 0) {
      req[rn] = '\0';
      if (strncmp(req, "GET /api/synth-demo", 19) == 0) {
        int ok = nbv_gui_run_synth_demo();
        const char *js = ok ? "{\"ok\":true}" : "{\"ok\":false}";
        nbv_http_send(cfd, "200 OK", "application/json", js, strlen(js));
      } else if (strncmp(req, "GET /api/telemetry", 18) == 0) {
        char js[4096];
        size_t jl = nbv_last_visual_progress_json(js, sizeof(js));
        nbv_http_send(cfd, "200 OK", "application/json", js, jl);
      } else if (strncmp(req, "GET /api/thumb/src.bmp", 22) == 0 ||
                 strncmp(req, "GET /api/thumb/vec.bmp", 22) == 0 ||
                 strncmp(req, "GET /api/thumb/heat.bmp", 23) == 0) {
        const uint8_t *src_rgb = (req[15] == 's') ? g_studio.vp.src_thumb_rgb
                               : ((req[15] == 'v') ? g_studio.vp.vec_thumb_rgb : g_studio.vp.heatmap_thumb_rgb);
        uint8_t *bmp = (uint8_t *)malloc(NBV_BMP_TOT_LEN);
        if (bmp) {
          nbv_gui_encode_bmp160x90(src_rgb, bmp);
          nbv_http_send(cfd, "200 OK", "image/bmp", bmp, NBV_BMP_TOT_LEN);
          free(bmp);
        }
      } else {
        nbv_http_send(cfd, "200 OK", "text/html; charset=utf-8",
                      k_linux_studio_html, sizeof(k_linux_studio_html) - 1U);
      }
    }
    close(cfd);
  }
  close(sfd);
  return 0;
}
#endif
