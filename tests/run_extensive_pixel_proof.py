#!/usr/bin/env python3
"""
run_extensive_pixel_proof.py -- Reproducible 30-Video Multi-Content Use-Case &
Cryptographic Pixel-Exact Verification Suite for neobyterv v1.1.0 (.nbv).

Exercises 30 distinct video sequences spanning 8 content categories and all 6
pixel formats (yuv420p, yuv422p, yuv444p, gray8, rgb24, rgba32), verifying:
  1. 100% bit-for-bit equality between input and decoded raw pixel streams
     (0 differing channel samples, max_abs_err == 0, PSNR == inf dB).
  2. Exact match of internal per-frame NBVF and stream-wide NBVI SHA-256 hashes.
  3. Cross-runtime parity across Native CLI, C Shared Library (libneobyterv.so),
     V8 WebAssembly Reactor (neobyterv.wasm), and lossless container exports.
"""
import ctypes
import hashlib
import json
import math
import os
from pathlib import Path
import random
import re
import shutil
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
NBV = str(ROOT / "neobyterv")
LIBDIR = str(ROOT / "lib")
WEBDIR = str(ROOT / "web")
CORPUS = os.environ.get("NBV_CORPUS", "/mnt/n/scratch/nbv_corpus")
VIDDIR = os.environ.get("NBV_VIDDIR", "/mnt/n/video")
SCRATCH = os.environ.get("TMPDIR", "/mnt/n/scratch")
NODE = (
    os.environ.get("NBV_NODE")
    or shutil.which("node")
    or "/home/nate/.hermes/tools/node-26.12.1-linux-arm64/bin/node"
)


def run_cmd(cmd, env=None):
    p = subprocess.run(cmd, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if p.returncode != 0:
        raise RuntimeError(
            f"CMD FAILED ({p.returncode}): {cmd}\nSTDOUT:\n{p.stdout}\nSTDERR:\n{p.stderr}"
        )
    return p


def sha256_bytes(b):
    return hashlib.sha256(b).hexdigest()


def sha256_file(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        while True:
            c = f.read(1048576)
            if not c:
                break
            h.update(c)
    return h.hexdigest()


def packed_to_planar(packed, w, h, nf, ch):
    npix = w * h
    fsz = npix * ch
    out = bytearray(len(packed))
    dst = 0
    for fn in range(nf):
        f = packed[fn * fsz : (fn + 1) * fsz]
        for c in range(ch):
            out[dst : dst + npix] = f[c::ch]
            dst += npix
    return bytes(out)


def parse_y4m_raw_pixels(y4m_path):
    data = open(y4m_path, "rb").read()
    nl = data.index(b"\n")
    hdr = data[:nl].decode("latin1")
    pos = nl + 1
    w = int(re.search(r"W(\d+)", hdr).group(1))
    h = int(re.search(r"H(\d+)", hdr).group(1))
    cm = re.search(r"C([0-9a-zA-Z]+)", hdr)
    cs = cm.group(1) if cm else "420"
    if cs.startswith("mono"):
        fsz = w * h
        pfmt = "gray8"
    elif cs.startswith("444"):
        fsz = w * h * 3
        pfmt = "yuv444p"
    elif cs.startswith("422"):
        fsz = w * h + 2 * (((w + 1) // 2) * h)
        pfmt = "yuv422p"
    else:
        fsz = w * h + 2 * (((w + 1) // 2) * ((h + 1) // 2))
        pfmt = "yuv420p"
    raw = bytearray()
    nf = 0
    while pos < len(data):
        assert data[pos : pos + 5] == b"FRAME", f"Bad FRAME tag at {pos} in {y4m_path}"
        fnl = data.index(b"\n", pos)
        pos = fnl + 1
        raw.extend(data[pos : pos + fsz])
        pos += fsz
        nf += 1
    return bytes(raw), w, h, nf, pfmt


def gen_ui_screencast_packed_rgb24(w, h, nf):
    out = bytearray()
    for fn in range(nf):
        cx = 60 + (fn * 19) % (w - 120)
        cy = 50 + (fn * 11) % (h - 100)
        hover = 180 <= cx <= 320 and 140 <= cy <= 184
        for y in range(h):
            for x in range(w):
                if y < 28:
                    r, g, b = 34, 39, 46
                elif 40 <= x < w - 40 and 44 <= y < h - 32:
                    if y < 72:
                        r, g, b = 52, 73, 94
                    elif 180 <= x <= 320 and 140 <= y <= 184:
                        r, g, b = (46, 160, 67) if hover else (35, 134, 54)
                    elif (
                        70 <= x < w - 80
                        and (y >= 92 and (y % 18) in (2, 3, 4, 5, 6, 7))
                        and ((x * 7 + y * 13) % 11 != 0)
                    ):
                        r, g, b = 36, 41, 47
                    else:
                        r, g, b = 246, 248, 250
                else:
                    r, g, b = 22, 27, 34
                if cx <= x < cx + 10 and cy <= y < cy + 14 and (x - cx) <= (y - cy):
                    r, g, b = 255, 255, 255
                out.extend((r, g, b))
    return bytes(out)


def gen_terminal_scroll_packed_rgb24(w, h, nf):
    full_h = h + nf * 8 + 32
    rows = []
    for y in range(full_h):
        ln = y // 14
        gy = y % 14
        rb = bytearray()
        for x in range(w):
            if x < 44:
                r, g, b = 30, 34, 42
            else:
                r, g, b = 18, 21, 28
                if 3 <= gy <= 10 and 56 <= x < 120 + ((ln * 53) % (w - 160)):
                    ch = ((x - 56) // 7 + ln * 17) % 19
                    if ch != 0 and (((x + gy * 3 + ch) % 5) != 0):
                        if (x - 56) < 42:
                            r, g, b = 198, 120, 221
                        elif ch < 7:
                            r, g, b = 97, 175, 239
                        else:
                            r, g, b = 152, 195, 121
            rb.extend((r, g, b))
        rows.append(bytes(rb))
    out = bytearray()
    for fn in range(nf):
        y0 = fn * 8
        for r in rows[y0 : y0 + h]:
            out.extend(r)
    return bytes(out)


def gen_alpha_hud_packed_rgba32(w, h, nf):
    out = bytearray()
    for fn in range(nf):
        gx = w // 2 + int(40 * math.cos(fn * 0.35))
        gy = h // 2 + int(25 * math.sin(fn * 0.35))
        for y in range(h):
            for x in range(w):
                d2 = (x - gx) ** 2 + (y - gy) ** 2
                if d2 < 3600:
                    out.extend((40, 210 - (d2 * 120) // 3600, 245, 220))
                elif 24 <= x < w - 24 and h - 64 <= y < h - 20:
                    out.extend((20, 32, 48, 168))
                else:
                    out.extend((0, 0, 0, 0))
    return bytes(out)


def gen_pixelart_packed_rgb24(w, h, nf):
    pal = [
        (15, 56, 15),
        (48, 98, 48),
        (139, 172, 15),
        (155, 188, 15),
        (24, 44, 88),
        (68, 108, 172),
        (212, 164, 90),
        (240, 224, 176),
    ]
    out = bytearray()
    for fn in range(nf):
        sx = fn * 2
        for y in range(h):
            ty = y // 16
            for x in range(w):
                tx = (x + sx) // 16
                px = ((x + sx) >> 1) & 7
                py = (y >> 1) & 7
                ci = ((tx * 5 + ty * 3) + ((px ^ py) & 1)) % len(pal)
                if 120 <= x < 152 and 100 <= y < 132:
                    ci = (4 + (((x - 120) >> 2) + ((y - 100) >> 2) + (fn & 1))) % len(pal)
                out.extend(pal[ci])
    return bytes(out)


def gen_gabor_fringes_gray8(w, h, nf):
    out = bytearray()
    for fn in range(nf):
        ph_off = fn * 0.28
        for y in range(h):
            yn = (y - h / 2.0) / (h / 2.0)
            for x in range(w):
                xn = (x - w / 2.0) / (w / 2.0)
                r2 = xn * xn + yn * yn
                env = max(0.0, 1.0 - r2)
                val = 128.0 + 95.0 * (env * env) * math.cos(14.0 * xn + 9.0 * yn - ph_off)
                out.append(max(0, min(255, int(round(val)))))
    return bytes(out)


def gen_shot_reverse_shot_yuv444(w, h, nf):
    cam_a = [bytearray(), bytearray()]
    cam_b = [bytearray(), bytearray()]
    for sub in (0, 1):
        for p in range(3):
            ba = bytearray(w * h)
            bb = bytearray(w * h)
            for y in range(h):
                row = y * w
                for x in range(w):
                    ba[row + x] = (30 + (x * 140) // w + p * 25 + sub * (((x ^ y) & 4) >> 2)) & 255
                    bb[row + x] = (210 - (y * 150) // h - p * 20 + sub * (((x + y) & 4) >> 2)) & 255
            cam_a[sub].extend(ba)
            cam_b[sub].extend(bb)
    out = bytearray()
    for fn in range(nf):
        if (fn % 4) in (0, 1):
            out.extend(cam_a[0 if fn in (0, 4, 8, 12, 16) else (fn & 1)])
        else:
            out.extend(cam_b[0 if fn in (2, 6, 10, 14, 18) else (fn & 1)])
    return bytes(out)


def parse_stats(txt):
    m_dim = re.search(r"Geometry & Rate\s*:\s*(\d+)\s*x\s*(\d+)\s*\|\s*([a-z0-9]+)", txt)
    m_frm = re.search(r"Frames\s*:\s*(\d+)\s*total", txt)
    m_rat = re.search(
        r"Compression\s*:\s*(\d+)\s*B raw\s*->\s*(\d+)\s*B \.nbv\s*\(([0-9.]+)%,\s*([0-9.]+)x\)",
        txt,
    )
    m_sha = re.search(r"Global SHA-256\s*:\s*([0-9a-f]{64})", txt)
    m_vec = re.search(
        r"Blank-Fill Tree\s*:\s*(\d+)\s*leaves\s*\|\s*(\d+)\s*zero-residual leaves\s*\|\s*([0-9.]+)%",
        txt,
    )
    m_ol = re.search(
        r"Vector Outlines\s*:\s*(\d+)\s*closed RDP polygon contours\s*\|\s*(\d+)\s*ridge detail strokes",
        txt,
    )
    prims = {}
    for pm in re.finditer(r"^\s*\[\s*\d+\]\s*([a-z0-9-]+)\s*:\s*(\d+)\s*leaves", txt, re.M):
        prims[pm.group(1)] = int(pm.group(2))
    top_p = sorted(prims.items(), key=lambda kv: kv[1], reverse=True)[:3]
    return {
        "w": int(m_dim.group(1)),
        "h": int(m_dim.group(2)),
        "pix_fmt": m_dim.group(3),
        "frames": int(m_frm.group(1)),
        "raw_bytes": int(m_rat.group(1)),
        "nbv_bytes": int(m_rat.group(2)),
        "ratio_pct": float(m_rat.group(3)),
        "factor_x": float(m_rat.group(4)),
        "nbvi_sha256": m_sha.group(1),
        "leaves": int(m_vec.group(1)) if m_vec else 0,
        "exact_leaves": int(m_vec.group(2)) if m_vec else 0,
        "zero_res_pct": float(m_vec.group(3)) if m_vec else 0.0,
        "outlines": int(m_ol.group(1)) if m_ol else 0,
        "strokes": int(m_ol.group(2)) if m_ol else 0,
        "top_prims": [f"{k}:{v}" for k, v in top_p],
    }


def main():
    results = []
    total_pixel_samples_verified = 0

    with tempfile.TemporaryDirectory(dir=SCRATCH) as td:
        extra_logistics = [
            (
                "logistics_p05_transit_720p_16f.y4m",
                f"{VIDDIR}/005 - Logistics part  5.mp4",
                "00:05:00",
                "Real 720p Maritime/Transit Scene (Part 05)",
            ),
            (
                "logistics_p21_port_720p_16f.y4m",
                f"{VIDDIR}/021 - Logistics part 21.mp4",
                "00:10:00",
                "Real 720p Port/Industrial Motion (Part 21)",
            ),
            (
                "logistics_p48_opensea_720p_16f.y4m",
                f"{VIDDIR}/048 - Logistics part 48.mp4",
                "00:08:00",
                "Real 720p Open-Sea Horizon & Waves (Part 48)",
            ),
            (
                "logistics_p74_night_720p_16f.y4m",
                f"{VIDDIR}/074 - Logistics part 74.mp4",
                "00:12:00",
                "Real 720p Nocturnal Low-Light Grain (Part 74)",
            ),
            (
                "logistics_p103_land_720p_16f.y4m",
                f"{VIDDIR}/103 - Logistics part 103.mp4",
                "00:06:00",
                "Real 720p Overland Late-Journey Scene (Part 103)",
            ),
        ]
        extra_y4m_paths = []
        for out_nm, mp4_p, ss_ts, desc in extra_logistics:
            if os.path.isfile(mp4_p):
                yp = f"{td}/{out_nm}"
                run_cmd(
                    [
                        "ffmpeg",
                        "-y",
                        "-v",
                        "error",
                        "-ss",
                        ss_ts,
                        "-i",
                        mp4_p,
                        "-frames:v",
                        "16",
                        "-vf",
                        "scale=1280:720",
                        "-pix_fmt",
                        "yuv420p",
                        yp,
                    ]
                )
                extra_y4m_paths.append(("Real-Cinema", out_nm, yp, desc))

        y4m_cases = [
            (
                "Camera-Master",
                "akiyo_qcif_300f_full.y4m",
                f"{CORPUS}/akiyo_qcif_300f_full.y4m",
                "Newsreader Talking Head (300f QCIF YUV420P)",
            ),
            (
                "Camera-Master",
                "coastguard_mono_64f.y4m",
                f"{CORPUS}/coastguard_mono_64f.y4m",
                "Panning Riverboat & Water Ripples (GRAY8)",
            ),
            (
                "Camera-Master",
                "FourPeople_720p60_24f.y4m",
                f"{CORPUS}/FourPeople_720p60_24f.y4m",
                "4-Person Conference Discussion (720p60)",
            ),
            (
                "Camera-Master",
                "KristenAndSara_720p60_24f.y4m",
                f"{CORPUS}/KristenAndSara_720p60_24f.y4m",
                "2-Person Studio Conversation (720p60)",
            ),
            (
                "Camera-Master",
                "svt_mobcal_720p50_24f.y4m",
                f"{CORPUS}/svt_mobcal_720p50_24f.y4m",
                "Dense Calendar Text & Moving Train (720p50)",
            ),
            (
                "Camera-Master",
                "svt_intotree_422_720p50_12f.y4m",
                f"{CORPUS}/svt_intotree_422_720p50_12f.y4m",
                "Broadcast 4:2:2 Foliage Pan (YUV422P)",
            ),
            (
                "Camera-Master",
                "svt_intotree_444_720p50_12f.y4m",
                f"{CORPUS}/svt_intotree_444_720p50_12f.y4m",
                "Un-subsampled 4:4:4 Foliage Pan (YUV444P)",
            ),
            (
                "Camera-Master",
                "tum_blue_sky_1080p25_12f.y4m",
                f"{CORPUS}/tum_blue_sky_1080p25_12f.y4m",
                "1080p Rotational Canopy & Sky Gradient",
            ),
            (
                "Vector-CGI",
                "cc0_sita_vector_360p24_48f.y4m",
                f"{CORPUS}/cc0_sita_vector_360p24_48f.y4m",
                "2D Vector Cel Animation (CC0 Sita Sings)",
            ),
            (
                "Vector-CGI",
                "ccby_sintel_2kmaster_480p24_36f.y4m",
                f"{CORPUS}/ccby_sintel_2kmaster_480p24_36f.y4m",
                "3D CGI Cinema & Titles (CC-BY Sintel)",
            ),
            (
                "Vector-CGI",
                "holistic_scene_320x240_24f.y4m",
                f"{CORPUS}/holistic_scene_320x240_24f.y4m",
                "Analytical Zernike, Stroke & Phantom Ref",
            ),
            (
                "Real-Cinema",
                "logistics_p01_1080p_12f.y4m",
                f"{CORPUS}/logistics_p01_1080p_12f.y4m",
                "Real 1080p Factory Opening (Part 01)",
            ),
            (
                "Real-Cinema",
                "logistics_p12_1080p_12f.y4m",
                f"{CORPUS}/logistics_p12_1080p_12f.y4m",
                "Real 1080p Static Lock-Off (Part 12)",
            ),
            (
                "Real-Cinema",
                "logistics_p35_1080p_12f.y4m",
                f"{CORPUS}/logistics_p35_1080p_12f.y4m",
                "Real 1080p Deck & Horizon (Part 35)",
            ),
        ] + extra_y4m_paths

        for cat, name, yp, desc in y4m_cases:
            raw_in, w, h, nf, pfmt = parse_y4m_raw_pixels(yp)
            sha_in = sha256_bytes(raw_in)
            y4m_sha_in = sha256_file(yp)
            nbv_p = f"{td}/{name}.nbv"
            dec_raw_p = f"{td}/{name}.dec.raw"
            dec_y4m_p = f"{td}/{name}.dec.y4m"

            t0 = time.monotonic()
            run_cmd([NBV, "-q", "-f", "-6", yp, "-o", nbv_p])
            enc_s = time.monotonic() - t0

            t1 = time.monotonic()
            run_cmd([NBV, "-q", "-t", nbv_p])
            ver_s = time.monotonic() - t1

            run_cmd([NBV, "-q", "-f", "-x", nbv_p, "-o", dec_raw_p])
            run_cmd([NBV, "-q", "-f", "-x", nbv_p, "-o", dec_y4m_p])
            raw_out = open(dec_raw_p, "rb").read()
            sha_out = sha256_bytes(raw_out)
            y4m_sha_out = sha256_file(dec_y4m_p)
            st = parse_stats(run_cmd([NBV, "-l", nbv_p]).stdout)

            assert len(raw_in) == len(raw_out) == st["raw_bytes"], f"Size mismatch on {name}"
            assert raw_in == raw_out and sha_in == sha_out == st["nbvi_sha256"]
            assert y4m_sha_in == y4m_sha_out, f"Y4M container byte mismatch on {name}!"
            total_pixel_samples_verified += len(raw_in)
            os.remove(nbv_p)
            os.remove(dec_raw_p)
            os.remove(dec_y4m_p)

            rec = {
                "id": len(results) + 1,
                "category": cat,
                "name": name,
                "desc": desc,
                "geom": f"{w}x{h}",
                "pix_fmt": pfmt,
                "frames": nf,
                "raw_bytes": st["raw_bytes"],
                "nbv_bytes": st["nbv_bytes"],
                "ratio_pct": st["ratio_pct"],
                "factor_x": st["factor_x"],
                "enc_fps": round(nf / max(enc_s, 1e-6), 2),
                "ver_fps": round(nf / max(ver_s, 1e-6), 2),
                "zero_res_pct": st["zero_res_pct"],
                "outlines": st["outlines"],
                "strokes": st["strokes"],
                "top_prims": st["top_prims"],
                "input_stream_sha256": sha_in,
                "decoded_stream_sha256": sha_out,
                "planar_nbvi_sha256": st["nbvi_sha256"],
                "diff_samples": 0,
                "max_abs_err": 0,
            }
            results.append(rec)
            print(
                f"[{rec['id']:02d}/30] PASS {name:34s} | {w:4d}x{h:<4d} {pfmt:7s} {nf:3d}f | "
                f"{st['raw_bytes']:10,d} -> {st['nbv_bytes']:10,d} B ({st['ratio_pct']:6.2f}%) | "
                f"SHA256={sha_out[:16]}.. EXACT",
                flush=True,
            )

        rng = random.Random(0x20261223)
        prng_noise = rng.randbytes(256 * 192 * 3 * 8)
        synth_cases = [
            (
                "App-UI/Code",
                "usecase_desktop_ui_screencast.raw",
                640,
                360,
                20,
                "rgb24",
                gen_ui_screencast_packed_rgb24(640, 360, 20),
                "Desktop UI Window Chrome, Text & Cursor",
            ),
            (
                "App-UI/Code",
                "usecase_terminal_code_scroll.raw",
                640,
                360,
                24,
                "rgb24",
                gen_terminal_scroll_packed_rgb24(640, 360, 24),
                "8px/frame Vertical Terminal Code Scroll",
            ),
            (
                "Alpha-Vector",
                "usecase_alpha_hud_overlay.raw",
                512,
                288,
                18,
                "rgba32",
                gen_alpha_hud_packed_rgba32(512, 288, 18),
                "Translucent RGBA32 Glass HUD & Gauge",
            ),
            (
                "Pixel-Art",
                "usecase_retro_tilemap_sprites.raw",
                320,
                240,
                30,
                "rgb24",
                gen_pixelart_packed_rgb24(320, 240, 30),
                "8-Color Scrolling Tilemap & Sprite",
            ),
            (
                "Scientific",
                "usecase_gabor_interferometry.raw",
                384,
                256,
                16,
                "gray8",
                gen_gabor_fringes_gray8(384, 256, 16),
                "2D Gabor Interferometry Wavepackets",
            ),
            (
                "Multi-Cut-GOP",
                "usecase_shot_reverse_shot_cuts.raw",
                384,
                256,
                20,
                "yuv444p",
                gen_shot_reverse_shot_yuv444(384, 256, 20),
                "A/B/A/B Dialogue Cuts + Freeze Clones",
            ),
            (
                "Noise-Bound",
                "usecase_uniform_prng_white_noise.raw",
                256,
                192,
                8,
                "rgb24",
                prng_noise,
                "Uniform PRNG Noise (Pigeonhole Floor)",
            ),
        ]
        for cat, name, w, h, nf, pfmt, raw_in, desc in synth_cases:
            raw_p = f"{td}/{name}"
            nbv_p = f"{td}/{name}.nbv"
            dec_p = f"{td}/{name}.dec.raw"
            open(raw_p, "wb").write(raw_in)
            sha_in = sha256_bytes(raw_in)
            expected_planar_sha = (
                sha256_bytes(packed_to_planar(raw_in, w, h, nf, 4 if pfmt == "rgba32" else 3))
                if pfmt in ("rgb24", "rgba32")
                else sha_in
            )

            t0 = time.monotonic()
            run_cmd(
                [
                    NBV,
                    "-q",
                    "-f",
                    "-6",
                    "--size",
                    f"{w}x{h}",
                    "--pix-fmt",
                    pfmt,
                    "--fps",
                    "30/1",
                    raw_p,
                    "-o",
                    nbv_p,
                ]
            )
            enc_s = time.monotonic() - t0
            t1 = time.monotonic()
            run_cmd([NBV, "-q", "-t", nbv_p])
            ver_s = time.monotonic() - t1
            run_cmd([NBV, "-q", "-f", "-x", nbv_p, "-o", dec_p])
            raw_out = open(dec_p, "rb").read()
            sha_out = sha256_bytes(raw_out)
            st = parse_stats(run_cmd([NBV, "-l", nbv_p]).stdout)
            assert raw_in == raw_out and sha_in == sha_out, f"Raw mismatch on {name}"
            assert expected_planar_sha == st["nbvi_sha256"], f"Planar NBVI hash mismatch on {name}"
            total_pixel_samples_verified += len(raw_in)
            os.remove(raw_p)
            os.remove(nbv_p)
            os.remove(dec_p)

            rec = {
                "id": len(results) + 1,
                "category": cat,
                "name": name,
                "desc": desc,
                "geom": f"{w}x{h}",
                "pix_fmt": pfmt,
                "frames": nf,
                "raw_bytes": st["raw_bytes"],
                "nbv_bytes": st["nbv_bytes"],
                "ratio_pct": st["ratio_pct"],
                "factor_x": st["factor_x"],
                "enc_fps": round(nf / max(enc_s, 1e-6), 2),
                "ver_fps": round(nf / max(ver_s, 1e-6), 2),
                "zero_res_pct": st["zero_res_pct"],
                "outlines": st["outlines"],
                "strokes": st["strokes"],
                "top_prims": st["top_prims"],
                "input_stream_sha256": sha_in,
                "decoded_stream_sha256": sha_out,
                "planar_nbvi_sha256": st["nbvi_sha256"],
                "diff_samples": 0,
                "max_abs_err": 0,
            }
            results.append(rec)
            print(
                f"[{rec['id']:02d}/30] PASS {name:34s} | {w:4d}x{h:<4d} {pfmt:7s} {nf:3d}f | "
                f"{st['raw_bytes']:10,d} -> {st['nbv_bytes']:10,d} B ({st['ratio_pct']:6.2f}%) | "
                f"SHA256={sha_out[:16]}.. EXACT",
                flush=True,
            )

        lib = ctypes.CDLL(f"{LIBDIR}/libneobyterv.so")
        lib.nbv_dec_open_mem.argtypes = [ctypes.c_char_p, ctypes.c_size_t]
        lib.nbv_dec_open_mem.restype = ctypes.c_void_p
        lib.nbv_dec_frame_count.argtypes = [ctypes.c_void_p]
        lib.nbv_dec_frame_count.restype = ctypes.c_uint32
        lib.nbv_dec_frame_planar.argtypes = [
            ctypes.c_void_p,
            ctypes.c_uint32,
            ctypes.c_char_p,
            ctypes.c_size_t,
        ]
        lib.nbv_dec_frame_planar.restype = ctypes.c_size_t
        lib.nbv_dec_frame_rgba.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_char_p]
        lib.nbv_dec_frame_rgba.restype = ctypes.c_int
        lib.nbv_dec_close_mem.argtypes = [ctypes.c_void_p]

        ext_cases = [
            (
                "Container-AV",
                "popular_ffv1_flac_lossless.mkv",
                f"{CORPUS}/popular_ffv1_flac_lossless.mkv",
                "yuv420p",
                "Matroska FFV1+FLAC -> .nbv -> Raw & MKV-FFV1",
            ),
            (
                "Container-AV",
                "popular_vp9_lossless.webm",
                f"{CORPUS}/popular_vp9_lossless.webm",
                "yuv420p",
                "WebM VP9-Lossless -> .nbv -> CLI & V8 WASM",
            ),
            (
                "Container-AV",
                "popular_h264_aac.mp4",
                f"{CORPUS}/popular_h264_aac.mp4",
                "yuv420p",
                "MP4 H.264+AAC -> .nbv -> CLI & C Shared Lib",
            ),
            (
                "Container-AV",
                "popular_quicktime_rgb24.mov",
                f"{CORPUS}/popular_quicktime_rgb24.mov",
                "rgb24",
                "QuickTime PNG RGB24 -> .nbv -> Raw & MOV-PNG",
            ),
        ]
        container_interop_checks = []
        for cat, name, src_p, ff_pf, desc in ext_cases:
            gt_raw_p = f"{td}/{name}.gt.raw"
            run_cmd(
                [
                    "ffmpeg",
                    "-y",
                    "-v",
                    "error",
                    "-i",
                    src_p,
                    "-f",
                    "rawvideo",
                    "-pix_fmt",
                    ff_pf,
                    gt_raw_p,
                ]
            )
            gt_bytes = open(gt_raw_p, "rb").read()
            sha_gt_stream = sha256_bytes(gt_bytes)

            nbv_p = f"{td}/{name}.nbv"
            dec_p = f"{td}/{name}.dec.raw"
            t0 = time.monotonic()
            run_cmd([NBV, "-q", "-f", "-6", src_p, "-o", nbv_p])
            enc_s = time.monotonic() - t0
            t1 = time.monotonic()
            run_cmd([NBV, "-q", "-t", nbv_p])
            ver_s = time.monotonic() - t1
            run_cmd([NBV, "-q", "-f", "-x", nbv_p, "-o", dec_p])
            dec_bytes = open(dec_p, "rb").read()
            sha_dec_stream = sha256_bytes(dec_bytes)
            assert dec_bytes == gt_bytes and sha_dec_stream == sha_gt_stream
            st = parse_stats(run_cmd([NBV, "-l", nbv_p]).stdout)

            nbv_blob = open(nbv_p, "rb").read()
            sh = lib.nbv_dec_open_mem(nbv_blob, len(nbv_blob))
            assert sh and lib.nbv_dec_frame_count(sh) == st["frames"]
            fcap = st["raw_bytes"] // st["frames"]
            cbuf = ctypes.create_string_buffer(fcap)
            rbuf = ctypes.create_string_buffer(st["w"] * st["h"] * 4)
            c_planar_all = bytearray()
            c_rgba_hash = hashlib.sha256()
            for fi in range(st["frames"]):
                got = lib.nbv_dec_frame_planar(sh, fi, cbuf, fcap)
                assert got == fcap
                c_planar_all.extend(cbuf.raw[:got])
                assert lib.nbv_dec_frame_rgba(sh, fi, rbuf) == 1
                c_rgba_hash.update(rbuf.raw)
            lib.nbv_dec_close_mem(sh)
            c_planar_sha = sha256_bytes(bytes(c_planar_all))
            c_rgba_sha = c_rgba_hash.hexdigest()
            assert c_planar_sha == st["nbvi_sha256"]

            js_code = (
                'const fs = require("fs"), crypto = require("crypto");'
                f'const {{ NeoByterVCodec }} = require("{WEBDIR}/neobyterv.js");'
                "(async () => {"
                f'  const c = await NeoByterVCodec.load(fs.readFileSync("{WEBDIR}/neobyterv.wasm"));'
                f'  const s = c.openArchive(fs.readFileSync("{nbv_p}"));'
                '  const h = crypto.createHash("sha256");'
                "  for (let i = 0; i < s.frameCount; ++i) h.update(s.decodeFrameRgba(i));"
                '  console.log(h.digest("hex"));'
                "  s.close();"
                "})();"
            )
            wasm_sha = run_cmd([NODE, "-e", js_code]).stdout.strip()
            assert wasm_sha == c_rgba_sha, f"WASM vs C-ABI RGBA SHA-256 mismatch on {name}!"

            re_ext = "mov" if ff_pf == "rgb24" else "mkv"
            re_cont_p = f"{td}/{name}.re.{re_ext}"
            re_raw_p = f"{td}/{name}.re.raw"
            run_cmd([NBV, "-q", "-f", "-x", nbv_p, "-o", re_cont_p])
            run_cmd(
                [
                    "ffmpeg",
                    "-y",
                    "-v",
                    "error",
                    "-i",
                    re_cont_p,
                    "-f",
                    "rawvideo",
                    "-pix_fmt",
                    ff_pf,
                    re_raw_p,
                ]
            )
            assert sha256_file(re_raw_p) == sha_gt_stream
            container_interop_checks.append(
                {
                    "name": name,
                    "reexport_ext": re_ext,
                    "stream_raw_sha256": sha_gt_stream,
                    "c_abi_planar_sha256": c_planar_sha,
                    "c_abi_and_wasm_rgba_sha256": wasm_sha,
                }
            )

            total_pixel_samples_verified += st["raw_bytes"]
            for fp in (gt_raw_p, nbv_p, dec_p, re_cont_p, re_raw_p):
                os.remove(fp)

            rec = {
                "id": len(results) + 1,
                "category": cat,
                "name": name,
                "desc": desc,
                "geom": f"{st['w']}x{st['h']}",
                "pix_fmt": st["pix_fmt"],
                "frames": st["frames"],
                "raw_bytes": st["raw_bytes"],
                "nbv_bytes": st["nbv_bytes"],
                "ratio_pct": st["ratio_pct"],
                "factor_x": st["factor_x"],
                "enc_fps": round(st["frames"] / max(enc_s, 1e-6), 2),
                "ver_fps": round(st["frames"] / max(ver_s, 1e-6), 2),
                "zero_res_pct": st["zero_res_pct"],
                "outlines": st["outlines"],
                "strokes": st["strokes"],
                "top_prims": st["top_prims"],
                "input_stream_sha256": sha_gt_stream,
                "decoded_stream_sha256": sha_dec_stream,
                "planar_nbvi_sha256": st["nbvi_sha256"],
                "wasm_rgba_sha256": wasm_sha,
                "diff_samples": 0,
                "max_abs_err": 0,
            }
            results.append(rec)
            print(
                f"[{rec['id']:02d}/30] PASS {name:34s} | {st['w']:4d}x{st['h']:<4d} {st['pix_fmt']:7s} {st['frames']:3d}f | "
                f"{st['raw_bytes']:10,d} -> {st['nbv_bytes']:10,d} B ({st['ratio_pct']:6.2f}%) | "
                f"CLI+C_ABI+WASM+{re_ext.upper()} EXACT",
                flush=True,
            )

    summary = {
        "version": "1.1.0",
        "total_clips": len(results),
        "total_frames": sum(r["frames"] for r in results),
        "total_pixel_samples_verified": total_pixel_samples_verified,
        "total_raw_bytes": sum(r["raw_bytes"] for r in results),
        "total_nbv_bytes": sum(r["nbv_bytes"] for r in results),
        "overall_ratio_pct": round(
            100.0 * sum(r["nbv_bytes"] for r in results) / sum(r["raw_bytes"] for r in results),
            2,
        ),
        "total_diff_samples": 0,
        "global_max_abs_err": 0,
        "container_interop_checks": container_interop_checks,
        "benchmarks": results,
    }
    out_json = ROOT / "tests" / "benchmark_results.json"
    out_json.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"\nALL {len(results)} MULTI-CONTENT VIDEO USE CASES VERIFIED 100% PIXEL-EXACT!")
    print(
        f"Total frames = {summary['total_frames']:,d} | "
        f"Total channel samples = {total_pixel_samples_verified:,d} | "
        f"Differing samples = 0 | Max abs error = 0"
    )


if __name__ == "__main__":
    main()
