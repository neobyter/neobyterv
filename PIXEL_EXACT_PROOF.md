# neobyterv v1.1.0 -- Standalone Cryptographic & Pixel-Exact Verification Proof

This document records the empirical, independently reproducible proof of 100%
pixel-by-pixel lossless reconstruction for `neobyterv` (`v1.1.0`, `.nbv` `NBV1`)
across **30 video sequences**, **8 content categories**, and **all 6 supported
pixel formats** (`yuv420p`, `yuv422p`, `yuv444p`, `gray8`, `rgb24`, `rgba32`).

## 1. Aggregate Verification Summary

- **Codec binary & version**: `neobyterv 1.1.0 (aarch64)` (`NBV1` protocol v1)
- **Total distinct video sequences tested**: `30`
- **Total decoded video frames verified**: `956`
- **Total raw pixel channel bytes verified**: `603,294,720` bytes
- **Total compressed `.nbv` archive bytes**: `93,500,670` bytes (`15.50%` aggregate)
- **Differing pixel channel samples across all 30 clips**: **`0`** (out of `603,294,720`)
- **Global maximum absolute pixel error (`max_abs_err`)**: **`0`** (`MSE = 0.0`, `PSNR = infinity dB`)
- ** Built-in self-test & sanitizer status**: `17/17` `--test` stages + `16/16` ASan/UBSan white-box TDD cycles + `8/8` corrupt/tamper negative tests passed

## 2. What Is Guaranteed (and Honest Boundaries of Export Modes)

To prevent ambiguity between native `.nbv` coding and external container/view exports:

1. **Native `.nbv` (`NBV1`) round-trip is 100% sample-exact**: Every frame plane
   (`Y/U/V`, `Gray`, `R/G/B`, or `R/G/B/A`) is reconstructed exclusively with
   deterministic fixed-point integer vector primitives (`Stage-A` + `Stage-B`)
   closed by modular arithmetic mod `256` (`Stage-C`: `(src - pred) & 0xFF` and
   `(pred + res) & 0xFF`). Every `NBVF` frame header stores the uncompressed
   planar frame's 256-bit `FIPS 180-4 SHA-256`, and the `NBVI` footer stores the
   whole-stream planar `SHA-256`. Any 1-bit mismatch aborts `-t` and `-x` with
   a non-zero exit status.
2. **Built-in raw exports (`.raw`/`.yuv`/`.rgb`, `.y4m` on YUV/Gray, `.ppm`/`.pgm`/`.pam` dir, `.bmp` on RGB/Gray)**:
   Written directly by `neobyterv` in pure C with zero `ffmpeg` invocation and
   verified byte-identical to the input pixel stream (`input_stream_sha256 ==
   decoded_stream_sha256`). Exporting an `rgb24`/`rgba32` `.nbv` to `.y4m` applies
   8-bit BT.601 RGB-to-YUV444 conversion, which is a lossy colorspace projection.
3. **W3C `.svg` export (`--export-svg`) is an analytical vector-layer inspection view**:
   It renders the `Stage-A` polygon outlines and `Stage-B` mathematical primitives
   *before* `Stage-C` modular residual closure, so `.svg` files are exact only on
   `LEAF_EXACT` (`L1 == 0`) regions and approximate elsewhere.
4. **External `ffmpeg` container exports (`.mkv`, `.mov`, `.mp4`, `.webm`)**:
   - `.mkv` (`-c:v ffv1 -level 3 -c:a copy`): pixel-exact video + bit-exact copied `NBVA` audio.
   - `.mov` on `rgb24`/`rgba32` (`-c:v png -c:a alac`): pixel-exact video (including alpha) + ALAC audio.
   - `.mp4` (`-c:v libx264`/`libx264rgb -qp 0 -c:a flac -strict -2`): 8-bit `QP 0` lossless video (drops `rgba32` alpha) + FLAC audio.
   - `.webm` (`-c:v libvpx-vp9 -lossless 1 -c:a libopus -b:a 192k`): lossless VP9 video paired with **lossy** 192 kbps Opus audio (WebM specification does not permit FLAC/ALAC/PCM audio).
5. **Incompressible uniform random noise (`Clip #26`)**:
   By the Pigeonhole Principle, uniform random pixel bytes cannot be compressed
   losslessly below 100%; `neobyterv` stores incompressible frames via `RAW_STORED`
   (`100.06%`, `+727 B` framing over `1,179,648 B`) with `0` pixel error.

## 3. Summary Table Across All 30 Multi-Content Video Sequences (Preset `-6`)

| # | Category | Sequence | Geometry & Format | Frames | Raw Bytes | `.nbv` Bytes | Ratio | `0`-Res Pixels | Max Err | SHA-256 Match |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|---|
| 01 | Camera-Master | `akiyo_qcif_300f_full.y4m` | `176x144` `yuv420p` | 300 | 11,404,800 | 1,847,046 | 16.20% | 50.3% | `0` | `EXACT` |
| 02 | Camera-Master | `coastguard_mono_64f.y4m` | `176x144` `gray8` | 64 | 1,622,016 | 1,065,249 | 65.67% | 16.4% | `0` | `EXACT` |
| 03 | Camera-Master | `FourPeople_720p60_24f.y4m` | `1280x720` `yuv420p` | 24 | 33,177,600 | 10,364,952 | 31.24% | 4.9% | `0` | `EXACT` |
| 04 | Camera-Master | `KristenAndSara_720p60_24f.y4m` | `1280x720` `yuv420p` | 24 | 33,177,600 | 10,037,053 | 30.25% | 4.7% | `0` | `EXACT` |
| 05 | Camera-Master | `svt_mobcal_720p50_24f.y4m` | `1280x720` `yuv420p` | 24 | 33,177,600 | 16,947,972 | 51.08% | 4.1% | `0` | `EXACT` |
| 06 | Camera-Master | `svt_intotree_422_720p50_12f.y4m` | `1280x720` `yuv422p` | 12 | 22,118,400 | 10,483,893 | 47.40% | 10.8% | `0` | `EXACT` |
| 07 | Camera-Master | `svt_intotree_444_720p50_12f.y4m` | `1280x720` `yuv444p` | 12 | 33,177,600 | 16,234,429 | 48.93% | 11.6% | `0` | `EXACT` |
| 08 | Camera-Master | `tum_blue_sky_1080p25_12f.y4m` | `1920x1080` `yuv420p` | 12 | 37,324,800 | 11,678,638 | 31.29% | 8.1% | `0` | `EXACT` |
| 09 | Vector-CGI | `cc0_sita_vector_360p24_48f.y4m` | `640x360` `yuv420p` | 48 | 16,588,800 | 3,159,970 | 19.05% | 9.0% | `0` | `EXACT` |
| 10 | Vector-CGI | `ccby_sintel_2kmaster_480p24_36f.y4m` | `854x480` `yuv420p` | 36 | 22,135,680 | 88,190 | 0.40% | 97.7% | `0` | `EXACT` |
| 11 | Vector-CGI | `holistic_scene_320x240_24f.y4m` | `320x240` `yuv420p` | 24 | 2,764,800 | 17,161 | 0.62% | 98.9% | `0` | `EXACT` |
| 12 | Real-Cinema | `logistics_p01_1080p_12f.y4m` | `1920x1080` `yuv420p` | 12 | 37,324,800 | 2,020,146 | 5.41% | 65.7% | `0` | `EXACT` |
| 13 | Real-Cinema | `logistics_p12_1080p_12f.y4m` | `1920x1080` `yuv420p` | 12 | 37,324,800 | 117,723 | 0.32% | 96.8% | `0` | `EXACT` |
| 14 | Real-Cinema | `logistics_p35_1080p_12f.y4m` | `1920x1080` `yuv420p` | 12 | 37,324,800 | 1,454,322 | 3.90% | 83.8% | `0` | `EXACT` |
| 15 | Real-Cinema | `logistics_p05_transit_720p_16f.y4m` | `1280x720` `yuv420p` | 16 | 22,118,400 | 714,766 | 3.23% | 79.2% | `0` | `EXACT` |
| 16 | Real-Cinema | `logistics_p21_port_720p_16f.y4m` | `1280x720` `yuv420p` | 16 | 22,118,400 | 100,330 | 0.45% | 93.0% | `0` | `EXACT` |
| 17 | Real-Cinema | `logistics_p48_opensea_720p_16f.y4m` | `1280x720` `yuv420p` | 16 | 22,118,400 | 95,292 | 0.43% | 93.6% | `0` | `EXACT` |
| 18 | Real-Cinema | `logistics_p74_night_720p_16f.y4m` | `1280x720` `yuv420p` | 16 | 22,118,400 | 1,146,793 | 5.18% | 70.2% | `0` | `EXACT` |
| 19 | Real-Cinema | `logistics_p103_land_720p_16f.y4m` | `1280x720` `yuv420p` | 16 | 22,118,400 | 2,183,273 | 9.87% | 48.2% | `0` | `EXACT` |
| 20 | App-UI/Code | `usecase_desktop_ui_screencast.raw` | `640x360` `rgb24` | 20 | 13,824,000 | 20,330 | 0.15% | 99.7% | `0` | `EXACT` |
| 21 | App-UI/Code | `usecase_terminal_code_scroll.raw` | `640x360` `rgb24` | 24 | 16,588,800 | 49,871 | 0.30% | 99.7% | `0` | `EXACT` |
| 22 | Alpha-Vector | `usecase_alpha_hud_overlay.raw` | `512x288` `rgba32` | 18 | 10,616,832 | 21,558 | 0.20% | 97.5% | `0` | `EXACT` |
| 23 | Pixel-Art | `usecase_retro_tilemap_sprites.raw` | `320x240` `rgb24` | 30 | 6,912,000 | 34,672 | 0.50% | 100.0% | `0` | `EXACT` |
| 24 | Scientific | `usecase_gabor_interferometry.raw` | `384x256` `gray8` | 16 | 1,572,864 | 159,205 | 10.12% | 30.7% | `0` | `EXACT` |
| 25 | Multi-Cut-GOP | `usecase_shot_reverse_shot_cuts.raw` | `384x256` `yuv444p` | 20 | 5,898,240 | 8,098 | 0.14% | 73.7% | `0` | `EXACT` |
| 26 | Noise-Bound | `usecase_uniform_prng_white_noise.raw` | `256x192` `rgb24` | 8 | 1,179,648 | 1,180,375 | 100.06% | 0.0% | `0` | `EXACT` |
| 27 | Container-AV | `popular_ffv1_flac_lossless.mkv` | `854x480` `yuv420p` | 36 | 22,135,680 | 198,603 | 0.90% | 97.7% | `0` | `EXACT` |
| 28 | Container-AV | `popular_vp9_lossless.webm` | `854x480` `yuv420p` | 36 | 22,135,680 | 88,140 | 0.40% | 97.7% | `0` | `EXACT` |
| 29 | Container-AV | `popular_h264_aac.mp4` | `854x480` `yuv420p` | 36 | 22,135,680 | 125,116 | 0.57% | 98.8% | `0` | `EXACT` |
| 30 | Container-AV | `popular_quicktime_rgb24.mov` | `640x360` `rgb24` | 16 | 11,059,200 | 1,857,504 | 16.80% | 5.6% | `0` | `EXACT` |

## 4. Full 256-Bit Cryptographic SHA-256 Ledger (Input vs Decoded vs `NBVI`)

For YUV/Gray planar streams, `input_stream_sha256`, `decoded_stream_sha256`, and
internal `planar_nbvi_sha256` are identical 64-hex-digit digests. For packed
`rgb24`/`rgba32` `.raw` streams, `input_stream_sha256 == decoded_stream_sha256`
verifies the packed `RGB`/`RGBA` byte stream while `planar_nbvi_sha256` verifies
the de-interleaved `R, G, B[, A]` planes stored in the `NBVI` footer.

### [01/30] `akiyo_qcif_300f_full.y4m` -- Newsreader Talking Head (300f QCIF YUV420P)
- Geometry / Format / Frames: `176x144` | `yuv420p` | `300` frames
- Size & Throughput: `11,404,800 B` -> `1,847,046 B` (`16.20%`, `6.17x`) | encode `8.64 fps`, verify `881.97 fps`
- Vector Topology: `78` RDP outlines, `152` strokes, `50.3%` zero-residual pixels | top primitives: `inter-skip:124191, palette-contour:15410, inter-mv-half:4658`
- Input Raw Pixel Stream SHA-256  : `e1efee0e95c6d27aefe2294a727768334db8466e67bf4a49cf8f5b2fb8b49108`
- Decoded Raw Pixel Stream SHA-256: `e1efee0e95c6d27aefe2294a727768334db8466e67bf4a49cf8f5b2fb8b49108`
- Internal Planar `NBVI` SHA-256  : `e1efee0e95c6d27aefe2294a727768334db8466e67bf4a49cf8f5b2fb8b49108`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [02/30] `coastguard_mono_64f.y4m` -- Panning Riverboat & Water Ripples (GRAY8)
- Geometry / Format / Frames: `176x144` | `gray8` | `64` frames
- Size & Throughput: `1,622,016 B` -> `1,065,249 B` (`65.67%`, `1.52x`) | encode `3.87 fps`, verify `844.64 fps`
- Vector Topology: `0` RDP outlines, `357` strokes, `16.4%` zero-residual pixels | top primitives: `palette-contour:16586, inter-skip:11463, inter-mv-half:5905`
- Input Raw Pixel Stream SHA-256  : `27ead4d1f8f4f8e5d2b0f2c7bbc1994ad07078e9b60fb04ad07aa308712acec5`
- Decoded Raw Pixel Stream SHA-256: `27ead4d1f8f4f8e5d2b0f2c7bbc1994ad07078e9b60fb04ad07aa308712acec5`
- Internal Planar `NBVI` SHA-256  : `27ead4d1f8f4f8e5d2b0f2c7bbc1994ad07078e9b60fb04ad07aa308712acec5`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [03/30] `FourPeople_720p60_24f.y4m` -- 4-Person Conference Discussion (720p60)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `24` frames
- Size & Throughput: `33,177,600 B` -> `10,364,952 B` (`31.24%`, `3.20x`) | encode `1.07 fps`, verify `13.44 fps`
- Vector Topology: `116` RDP outlines, `64` strokes, `4.9%` zero-residual pixels | top primitives: `inter-mv-half:67644, solid-rect:50932, inter-skip:45504`
- Input Raw Pixel Stream SHA-256  : `4730e95233db8be382b77cf280a5022db3e0a10bd880f60383bd8e4a19023a24`
- Decoded Raw Pixel Stream SHA-256: `4730e95233db8be382b77cf280a5022db3e0a10bd880f60383bd8e4a19023a24`
- Internal Planar `NBVI` SHA-256  : `4730e95233db8be382b77cf280a5022db3e0a10bd880f60383bd8e4a19023a24`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [04/30] `KristenAndSara_720p60_24f.y4m` -- 2-Person Studio Conversation (720p60)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `24` frames
- Size & Throughput: `33,177,600 B` -> `10,037,053 B` (`30.25%`, `3.31x`) | encode `1.29 fps`, verify `13.05 fps`
- Vector Topology: `133` RDP outlines, `64` strokes, `4.7%` zero-residual pixels | top primitives: `solid-rect:76870, inter-mv-half:64538, inter-skip:25951`
- Input Raw Pixel Stream SHA-256  : `c78da45fa06657bd03f6a46d38bfeb330a6e73199a604c096e453fb2cc206baf`
- Decoded Raw Pixel Stream SHA-256: `c78da45fa06657bd03f6a46d38bfeb330a6e73199a604c096e453fb2cc206baf`
- Internal Planar `NBVI` SHA-256  : `c78da45fa06657bd03f6a46d38bfeb330a6e73199a604c096e453fb2cc206baf`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [05/30] `svt_mobcal_720p50_24f.y4m` -- Dense Calendar Text & Moving Train (720p50)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `24` frames
- Size & Throughput: `33,177,600 B` -> `16,947,972 B` (`51.08%`, `1.96x`) | encode `0.48 fps`, verify `17.80 fps`
- Vector Topology: `142` RDP outlines, `256` strokes, `4.1%` zero-residual pixels | top primitives: `inter-mv-half:73226, inter-skip:59962, blank-delta-wed:24595`
- Input Raw Pixel Stream SHA-256  : `2d3811d1613085572ab0eafc820ba51183e0945697de58dc6c046ce7626da929`
- Decoded Raw Pixel Stream SHA-256: `2d3811d1613085572ab0eafc820ba51183e0945697de58dc6c046ce7626da929`
- Internal Planar `NBVI` SHA-256  : `2d3811d1613085572ab0eafc820ba51183e0945697de58dc6c046ce7626da929`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [06/30] `svt_intotree_422_720p50_12f.y4m` -- Broadcast 4:2:2 Foliage Pan (YUV422P)
- Geometry / Format / Frames: `1280x720` | `yuv422p` | `12` frames
- Size & Throughput: `22,118,400 B` -> `10,483,893 B` (`47.40%`, `2.11x`) | encode `0.40 fps`, verify `13.22 fps`
- Vector Topology: `139` RDP outlines, `384` strokes, `10.8%` zero-residual pixels | top primitives: `inter-mv-half:35908, palette-contour:34453, solid-rect:15720`
- Input Raw Pixel Stream SHA-256  : `c99b03bd389bbca59f0473a66ce98ccda23e744739b650467a6796e9c27e6bcb`
- Decoded Raw Pixel Stream SHA-256: `c99b03bd389bbca59f0473a66ce98ccda23e744739b650467a6796e9c27e6bcb`
- Internal Planar `NBVI` SHA-256  : `c99b03bd389bbca59f0473a66ce98ccda23e744739b650467a6796e9c27e6bcb`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [07/30] `svt_intotree_444_720p50_12f.y4m` -- Un-subsampled 4:4:4 Foliage Pan (YUV444P)
- Geometry / Format / Frames: `1280x720` | `yuv444p` | `12` frames
- Size & Throughput: `33,177,600 B` -> `16,234,429 B` (`48.93%`, `2.04x`) | encode `0.22 fps`, verify `9.00 fps`
- Vector Topology: `130` RDP outlines, `384` strokes, `11.6%` zero-residual pixels | top primitives: `inter-mv-half:61457, palette-contour:55439, solid-rect:27494`
- Input Raw Pixel Stream SHA-256  : `0bcd745953dfdd540aba47ef63899c280409098aa685d42070de8191c173f21c`
- Decoded Raw Pixel Stream SHA-256: `0bcd745953dfdd540aba47ef63899c280409098aa685d42070de8191c173f21c`
- Internal Planar `NBVI` SHA-256  : `0bcd745953dfdd540aba47ef63899c280409098aa685d42070de8191c173f21c`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [08/30] `tum_blue_sky_1080p25_12f.y4m` -- 1080p Rotational Canopy & Sky Gradient
- Geometry / Format / Frames: `1920x1080` | `yuv420p` | `12` frames
- Size & Throughput: `37,324,800 B` -> `11,678,638 B` (`31.29%`, `3.20x`) | encode `0.38 fps`, verify `6.20 fps`
- Vector Topology: `578` RDP outlines, `416` strokes, `8.1%` zero-residual pixels | top primitives: `inter-mv-half:107512, solid-rect:106865, inter-skip:28359`
- Input Raw Pixel Stream SHA-256  : `deb75f474f9ba7a38026bdb10a068e5cbc2e09921894bb0ba41ef30a03bb5e22`
- Decoded Raw Pixel Stream SHA-256: `deb75f474f9ba7a38026bdb10a068e5cbc2e09921894bb0ba41ef30a03bb5e22`
- Internal Planar `NBVI` SHA-256  : `deb75f474f9ba7a38026bdb10a068e5cbc2e09921894bb0ba41ef30a03bb5e22`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [09/30] `cc0_sita_vector_360p24_48f.y4m` -- 2D Vector Cel Animation (CC0 Sita Sings)
- Geometry / Format / Frames: `640x360` | `yuv420p` | `48` frames
- Size & Throughput: `16,588,800 B` -> `3,159,970 B` (`19.05%`, `5.25x`) | encode `3.38 fps`, verify `70.63 fps`
- Vector Topology: `168` RDP outlines, `97` strokes, `9.0%` zero-residual pixels | top primitives: `inter-mv-half:82473, inter-skip:68232, solid-rect:14357`
- Input Raw Pixel Stream SHA-256  : `d9759f1669b0cba55581fc996aad2b2f0ba3004690535c32b42023c6566d5f45`
- Decoded Raw Pixel Stream SHA-256: `d9759f1669b0cba55581fc996aad2b2f0ba3004690535c32b42023c6566d5f45`
- Internal Planar `NBVI` SHA-256  : `d9759f1669b0cba55581fc996aad2b2f0ba3004690535c32b42023c6566d5f45`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [10/30] `ccby_sintel_2kmaster_480p24_36f.y4m` -- 3D CGI Cinema & Titles (CC-BY Sintel)
- Geometry / Format / Frames: `854x480` | `yuv420p` | `36` frames
- Size & Throughput: `22,135,680 B` -> `88,190 B` (`0.40%`, `251.00x`) | encode `21.07 fps`, verify `76.89 fps`
- Vector Topology: `13` RDP outlines, `68` strokes, `97.7%` zero-residual pixels | top primitives: `inter-skip:19147, outline-keep:1318, solid-rect:946`
- Input Raw Pixel Stream SHA-256  : `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Decoded Raw Pixel Stream SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Internal Planar `NBVI` SHA-256  : `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [11/30] `holistic_scene_320x240_24f.y4m` -- Analytical Zernike, Stroke & Phantom Ref
- Geometry / Format / Frames: `320x240` | `yuv420p` | `24` frames
- Size & Throughput: `2,764,800 B` -> `17,161 B` (`0.62%`, `161.11x`) | encode `3.58 fps`, verify `535.03 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `98.9%` zero-residual pixels | top primitives: `intra-bc-2d:1704, palette-contour:570, cfl-luma-linear:152`
- Input Raw Pixel Stream SHA-256  : `a6fd7f0cc1f80d58d4645a45aca289b9da967f1e697d915dff733fcf948f3b54`
- Decoded Raw Pixel Stream SHA-256: `a6fd7f0cc1f80d58d4645a45aca289b9da967f1e697d915dff733fcf948f3b54`
- Internal Planar `NBVI` SHA-256  : `a6fd7f0cc1f80d58d4645a45aca289b9da967f1e697d915dff733fcf948f3b54`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [12/30] `logistics_p01_1080p_12f.y4m` -- Real 1080p Factory Opening (Part 01)
- Geometry / Format / Frames: `1920x1080` | `yuv420p` | `12` frames
- Size & Throughput: `37,324,800 B` -> `2,020,146 B` (`5.41%`, `18.48x`) | encode `1.58 fps`, verify `6.82 fps`
- Vector Topology: `14` RDP outlines, `32` strokes, `65.7%` zero-residual pixels | top primitives: `inter-mv-half:77606, inter-skip:70260, solid-rect:54706`
- Input Raw Pixel Stream SHA-256  : `4311c4cc78cfd2ace5aefcbbe374d7757b1504ee8631c562fa88b54c81df27e7`
- Decoded Raw Pixel Stream SHA-256: `4311c4cc78cfd2ace5aefcbbe374d7757b1504ee8631c562fa88b54c81df27e7`
- Internal Planar `NBVI` SHA-256  : `4311c4cc78cfd2ace5aefcbbe374d7757b1504ee8631c562fa88b54c81df27e7`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [13/30] `logistics_p12_1080p_12f.y4m` -- Real 1080p Static Lock-Off (Part 12)
- Geometry / Format / Frames: `1920x1080` | `yuv420p` | `12` frames
- Size & Throughput: `37,324,800 B` -> `117,723 B` (`0.32%`, `317.06x`) | encode `4.03 fps`, verify `12.87 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `96.8%` zero-residual pixels | top primitives: `inter-skip:85893, solid-rect:39804, intra-bc-2d:5191`
- Input Raw Pixel Stream SHA-256  : `c0c9311059f2f612f242f7eb80cc7fce25c79465ef73a4caa044d328b51e0038`
- Decoded Raw Pixel Stream SHA-256: `c0c9311059f2f612f242f7eb80cc7fce25c79465ef73a4caa044d328b51e0038`
- Internal Planar `NBVI` SHA-256  : `c0c9311059f2f612f242f7eb80cc7fce25c79465ef73a4caa044d328b51e0038`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [14/30] `logistics_p35_1080p_12f.y4m` -- Real 1080p Deck & Horizon (Part 35)
- Geometry / Format / Frames: `1920x1080` | `yuv420p` | `12` frames
- Size & Throughput: `37,324,800 B` -> `1,454,322 B` (`3.90%`, `25.66x`) | encode `0.77 fps`, verify `9.79 fps`
- Vector Topology: `55` RDP outlines, `33` strokes, `83.8%` zero-residual pixels | top primitives: `inter-skip:120313, solid-rect:15645, intra-bc-2d:9553`
- Input Raw Pixel Stream SHA-256  : `9ff7a6902a24f335af59a54e2f8fb6c0e25475118f117781124420fe0ee1f599`
- Decoded Raw Pixel Stream SHA-256: `9ff7a6902a24f335af59a54e2f8fb6c0e25475118f117781124420fe0ee1f599`
- Internal Planar `NBVI` SHA-256  : `9ff7a6902a24f335af59a54e2f8fb6c0e25475118f117781124420fe0ee1f599`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [15/30] `logistics_p05_transit_720p_16f.y4m` -- Real 720p Maritime/Transit Scene (Part 05)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `16` frames
- Size & Throughput: `22,118,400 B` -> `714,766 B` (`3.23%`, `30.94x`) | encode `4.49 fps`, verify `26.20 fps`
- Vector Topology: `20` RDP outlines, `32` strokes, `79.2%` zero-residual pixels | top primitives: `inter-skip:56672, solid-rect:8698, inter-mv-half:6173`
- Input Raw Pixel Stream SHA-256  : `eb6aed6065bddcd00782dcb4127b95e40056d81e9f1dc0b3ab8aa05814e8e8e9`
- Decoded Raw Pixel Stream SHA-256: `eb6aed6065bddcd00782dcb4127b95e40056d81e9f1dc0b3ab8aa05814e8e8e9`
- Internal Planar `NBVI` SHA-256  : `eb6aed6065bddcd00782dcb4127b95e40056d81e9f1dc0b3ab8aa05814e8e8e9`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [16/30] `logistics_p21_port_720p_16f.y4m` -- Real 720p Port/Industrial Motion (Part 21)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `16` frames
- Size & Throughput: `22,118,400 B` -> `100,330 B` (`0.45%`, `220.46x`) | encode `8.75 fps`, verify `23.86 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `93.0%` zero-residual pixels | top primitives: `inter-skip:51741, solid-rect:18759, intra-bc-2d:4265`
- Input Raw Pixel Stream SHA-256  : `14100e517131fe4a23175c6e08c6b293aa190aeb710ac1a080542b2eb2628838`
- Decoded Raw Pixel Stream SHA-256: `14100e517131fe4a23175c6e08c6b293aa190aeb710ac1a080542b2eb2628838`
- Internal Planar `NBVI` SHA-256  : `14100e517131fe4a23175c6e08c6b293aa190aeb710ac1a080542b2eb2628838`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [17/30] `logistics_p48_opensea_720p_16f.y4m` -- Real 720p Open-Sea Horizon & Waves (Part 48)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `16` frames
- Size & Throughput: `22,118,400 B` -> `95,292 B` (`0.43%`, `232.11x`) | encode `8.96 fps`, verify `22.83 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `93.6%` zero-residual pixels | top primitives: `inter-skip:47578, solid-rect:17645, intra-bc-2d:3495`
- Input Raw Pixel Stream SHA-256  : `74cdbb51873a23aa2717aa4c3d40c5960fd6833925a5ecaf4dca1c6534d3398b`
- Decoded Raw Pixel Stream SHA-256: `74cdbb51873a23aa2717aa4c3d40c5960fd6833925a5ecaf4dca1c6534d3398b`
- Internal Planar `NBVI` SHA-256  : `74cdbb51873a23aa2717aa4c3d40c5960fd6833925a5ecaf4dca1c6534d3398b`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [18/30] `logistics_p74_night_720p_16f.y4m` -- Real 720p Nocturnal Low-Light Grain (Part 74)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `16` frames
- Size & Throughput: `22,118,400 B` -> `1,146,793 B` (`5.18%`, `19.29x`) | encode `3.79 fps`, verify `25.71 fps`
- Vector Topology: `48` RDP outlines, `32` strokes, `70.2%` zero-residual pixels | top primitives: `inter-skip:101650, solid-rect:8426, inter-mv-half:5741`
- Input Raw Pixel Stream SHA-256  : `083eaa185ac0ecc5f602158ca30e008d3c516ca2c35f4eb544193a9e729858c1`
- Decoded Raw Pixel Stream SHA-256: `083eaa185ac0ecc5f602158ca30e008d3c516ca2c35f4eb544193a9e729858c1`
- Internal Planar `NBVI` SHA-256  : `083eaa185ac0ecc5f602158ca30e008d3c516ca2c35f4eb544193a9e729858c1`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [19/30] `logistics_p103_land_720p_16f.y4m` -- Real 720p Overland Late-Journey Scene (Part 103)
- Geometry / Format / Frames: `1280x720` | `yuv420p` | `16` frames
- Size & Throughput: `22,118,400 B` -> `2,183,273 B` (`9.87%`, `10.13x`) | encode `2.73 fps`, verify `21.09 fps`
- Vector Topology: `72` RDP outlines, `32` strokes, `48.2%` zero-residual pixels | top primitives: `inter-skip:110929, inter-mv-half:29512, solid-rect:14030`
- Input Raw Pixel Stream SHA-256  : `447321cbb38741977b25bcef7cb96535e38b4a5fd0b718ec1fb340eeb59a2aa2`
- Decoded Raw Pixel Stream SHA-256: `447321cbb38741977b25bcef7cb96535e38b4a5fd0b718ec1fb340eeb59a2aa2`
- Internal Planar `NBVI` SHA-256  : `447321cbb38741977b25bcef7cb96535e38b4a5fd0b718ec1fb340eeb59a2aa2`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [20/30] `usecase_desktop_ui_screencast.raw` -- Desktop UI Window Chrome, Text & Cursor
- Geometry / Format / Frames: `640x360` | `rgb24` | `20` frames
- Size & Throughput: `13,824,000 B` -> `20,330 B` (`0.15%`, `679.98x`) | encode `7.84 fps`, verify `60.26 fps`
- Vector Topology: `85` RDP outlines, `64` strokes, `99.7%` zero-residual pixels | top primitives: `inter-skip:9111, solid-rect:2752, intra-bc-2d:2394`
- Input Raw Pixel Stream SHA-256  : `28d4ae12c3545c640d7a140ade23d2cc0280d8cf13e15aa3ef03872599c761ba`
- Decoded Raw Pixel Stream SHA-256: `28d4ae12c3545c640d7a140ade23d2cc0280d8cf13e15aa3ef03872599c761ba`
- Internal Planar `NBVI` SHA-256  : `acb4760e77e02b50519a651e593a78629d6f14437296b92a0e7909d10b783376`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [21/30] `usecase_terminal_code_scroll.raw` -- 8px/frame Vertical Terminal Code Scroll
- Geometry / Format / Frames: `640x360` | `rgb24` | `24` frames
- Size & Throughput: `16,588,800 B` -> `49,871 B` (`0.30%`, `332.63x`) | encode `4.39 fps`, verify `47.48 fps`
- Vector Topology: `144` RDP outlines, `128` strokes, `99.7%` zero-residual pixels | top primitives: `inter-skip:7157, palette-contour:3585, cfl-luma-linear:1175`
- Input Raw Pixel Stream SHA-256  : `06cf986143e48161d309ee8d5b276da8f0e15182daad91688ba20ed6dcb6dbe0`
- Decoded Raw Pixel Stream SHA-256: `06cf986143e48161d309ee8d5b276da8f0e15182daad91688ba20ed6dcb6dbe0`
- Internal Planar `NBVI` SHA-256  : `a679944a1c842a4b0eab4fe6e41a3bacd50afc343353ebac58513c7b27b2288e`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [22/30] `usecase_alpha_hud_overlay.raw` -- Translucent RGBA32 Glass HUD & Gauge
- Geometry / Format / Frames: `512x288` | `rgba32` | `18` frames
- Size & Throughput: `10,616,832 B` -> `21,558 B` (`0.20%`, `492.48x`) | encode `2.48 fps`, verify `61.94 fps`
- Vector Topology: `21` RDP outlines, `24` strokes, `97.5%` zero-residual pixels | top primitives: `inter-skip:2446, inter-mv-half:910, solid-rect:560`
- Input Raw Pixel Stream SHA-256  : `4c1f0c7faa710d686a6f8ba1b38862b0c8bc99f05f4af9e58d2c04839086907d`
- Decoded Raw Pixel Stream SHA-256: `4c1f0c7faa710d686a6f8ba1b38862b0c8bc99f05f4af9e58d2c04839086907d`
- Internal Planar `NBVI` SHA-256  : `d07ccf54ef3a502533344fd39e18873a62ee1f04787790ffb2025fe8c9ac0b6b`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [23/30] `usecase_retro_tilemap_sprites.raw` -- 8-Color Scrolling Tilemap & Sprite
- Geometry / Format / Frames: `320x240` | `rgb24` | `30` frames
- Size & Throughput: `6,912,000 B` -> `34,672 B` (`0.50%`, `199.35x`) | encode `5.96 fps`, verify `143.53 fps`
- Vector Topology: `55` RDP outlines, `0` strokes, `100.0%` zero-residual pixels | top primitives: `inter-skip:5002, palette-contour:1865, inter-mv-half:610`
- Input Raw Pixel Stream SHA-256  : `01a6db52b187145a17b46d872bf0de244caa9114f3dd85d1ef751f474c6aee2b`
- Decoded Raw Pixel Stream SHA-256: `01a6db52b187145a17b46d872bf0de244caa9114f3dd85d1ef751f474c6aee2b`
- Internal Planar `NBVI` SHA-256  : `b9d14e85ff39464a94ea0c2dc6ae47f459ead3b9dd1a67dafb9953628ef713dc`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [24/30] `usecase_gabor_interferometry.raw` -- 2D Gabor Interferometry Wavepackets
- Geometry / Format / Frames: `384x256` | `gray8` | `16` frames
- Size & Throughput: `1,572,864 B` -> `159,205 B` (`10.12%`, `9.88x`) | encode `5.47 fps`, verify `200.60 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `30.7%` zero-residual pixels | top primitives: `inter-skip:7360, inter-mv-half:4368, solid-rect:1189`
- Input Raw Pixel Stream SHA-256  : `b4bb25671968892def19820289b262f8a2208c73f44bafaa1f63b408dd9c5018`
- Decoded Raw Pixel Stream SHA-256: `b4bb25671968892def19820289b262f8a2208c73f44bafaa1f63b408dd9c5018`
- Internal Planar `NBVI` SHA-256  : `b4bb25671968892def19820289b262f8a2208c73f44bafaa1f63b408dd9c5018`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [25/30] `usecase_shot_reverse_shot_cuts.raw` -- A/B/A/B Dialogue Cuts + Freeze Clones
- Geometry / Format / Frames: `384x256` | `yuv444p` | `20` frames
- Size & Throughput: `5,898,240 B` -> `8,098 B` (`0.14%`, `728.36x`) | encode `1.69 fps`, verify `132.47 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `73.7%` zero-residual pixels | top primitives: `inter-skip:18792, inter-mv-half:13824, solid-rect:4608`
- Input Raw Pixel Stream SHA-256  : `eab93f63b7f3d6109bb1f376f1a8896bb75654eb21e757a151373fb797d16d8f`
- Decoded Raw Pixel Stream SHA-256: `eab93f63b7f3d6109bb1f376f1a8896bb75654eb21e757a151373fb797d16d8f`
- Internal Planar `NBVI` SHA-256  : `eab93f63b7f3d6109bb1f376f1a8896bb75654eb21e757a151373fb797d16d8f`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [26/30] `usecase_uniform_prng_white_noise.raw` -- Uniform PRNG Noise (Pigeonhole Floor)
- Geometry / Format / Frames: `256x192` | `rgb24` | `8` frames
- Size & Throughput: `1,179,648 B` -> `1,180,375 B` (`100.06%`, `1.00x`) | encode `1.14 fps`, verify `195.59 fps`
- Vector Topology: `0` RDP outlines, `0` strokes, `0.0%` zero-residual pixels | top primitives: `raw-stored`
- Input Raw Pixel Stream SHA-256  : `543a927594ed26b76734336fec5096e24d823e1be6a91a132b81b946b28df2c5`
- Decoded Raw Pixel Stream SHA-256: `543a927594ed26b76734336fec5096e24d823e1be6a91a132b81b946b28df2c5`
- Internal Planar `NBVI` SHA-256  : `6afe2fd44c627df5a818876da7c88033f4b394eb866b48694cd124a95105879f`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [27/30] `popular_ffv1_flac_lossless.mkv` -- Matroska FFV1+FLAC -> .nbv -> Raw & MKV-FFV1
- Geometry / Format / Frames: `854x480` | `yuv420p` | `36` frames
- Size & Throughput: `22,135,680 B` -> `198,603 B` (`0.90%`, `111.46x`) | encode `17.40 fps`, verify `74.14 fps`
- Vector Topology: `13` RDP outlines, `68` strokes, `97.7%` zero-residual pixels | top primitives: `inter-skip:19147, outline-keep:1318, solid-rect:946`
- Input Raw Pixel Stream SHA-256  : `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Decoded Raw Pixel Stream SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Internal Planar `NBVI` SHA-256  : `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [28/30] `popular_vp9_lossless.webm` -- WebM VP9-Lossless -> .nbv -> CLI & V8 WASM
- Geometry / Format / Frames: `854x480` | `yuv420p` | `36` frames
- Size & Throughput: `22,135,680 B` -> `88,140 B` (`0.40%`, `251.14x`) | encode `20.14 fps`, verify `77.49 fps`
- Vector Topology: `13` RDP outlines, `68` strokes, `97.7%` zero-residual pixels | top primitives: `inter-skip:19147, outline-keep:1318, solid-rect:946`
- Input Raw Pixel Stream SHA-256  : `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Decoded Raw Pixel Stream SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Internal Planar `NBVI` SHA-256  : `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [29/30] `popular_h264_aac.mp4` -- MP4 H.264+AAC -> .nbv -> CLI & C Shared Lib
- Geometry / Format / Frames: `854x480` | `yuv420p` | `36` frames
- Size & Throughput: `22,135,680 B` -> `125,116 B` (`0.57%`, `176.92x`) | encode `19.68 fps`, verify `74.18 fps`
- Vector Topology: `12` RDP outlines, `67` strokes, `98.8%` zero-residual pixels | top primitives: `inter-skip:25394, outline-keep:1337, solid-rect:993`
- Input Raw Pixel Stream SHA-256  : `585f7a7aec7c82431cf43647b00f38718c9047297a306bfe46b91c6dfbffd75e`
- Decoded Raw Pixel Stream SHA-256: `585f7a7aec7c82431cf43647b00f38718c9047297a306bfe46b91c6dfbffd75e`
- Internal Planar `NBVI` SHA-256  : `585f7a7aec7c82431cf43647b00f38718c9047297a306bfe46b91c6dfbffd75e`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

### [30/30] `popular_quicktime_rgb24.mov` -- QuickTime PNG RGB24 -> .nbv -> Raw & MOV-PNG
- Geometry / Format / Frames: `640x360` | `rgb24` | `16` frames
- Size & Throughput: `11,059,200 B` -> `1,857,504 B` (`16.80%`, `5.95x`) | encode `3.68 fps`, verify `34.28 fps`
- Vector Topology: `6` RDP outlines, `32` strokes, `5.6%` zero-residual pixels | top primitives: `inter-mv-half:73264, inter-skip:21766, solid-rect:10785`
- Input Raw Pixel Stream SHA-256  : `3496bfb91110bdd940bbe32ecb7af53cc093fae344c018b785c27fa04aa9a8b4`
- Decoded Raw Pixel Stream SHA-256: `3496bfb91110bdd940bbe32ecb7af53cc093fae344c018b785c27fa04aa9a8b4`
- Internal Planar `NBVI` SHA-256  : `432ce55b966603e7d63d515cb21a4191e12bb970c7a103bdee27a1f98c50cce9`
- Pixel Comparison: `diff_samples = 0`, `max_abs_err = 0`, `PSNR = inf dB`

## 5. Cross-Runtime Parity Proof (Native CLI vs C Shared Library vs V8 WebAssembly vs Container Re-Export)

Each container test below decoded the `.nbv` archive across four independent paths:
(1) `neobyterv -x` CLI raw output, (2) `lib/libneobyterv.so` C ABI `nbv_dec_frame_planar`
+ `nbv_dec_frame_rgba`, (3) Node.js/V8 executing `web/neobyterv.wasm` `decodeFrameRgba`,
and (4) lossless `.mkv` (`FFV1`) or `.mov` (`PNG`) re-export decoded back via `ffmpeg`.

- **`popular_ffv1_flac_lossless.mkv`** (lossless `.mkv` re-export):
  - Source `ffmpeg` Raw & CLI `-x` & Re-Exported `.mkv` SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
  - C ABI `nbv_dec_frame_planar` & `NBVI` Planar SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
  - C ABI `nbv_dec_frame_rgba` == V8 `neobyterv.wasm` RGBA SHA-256: `2d559db65ed35edd0457f34d1e03d86b59d0071fed3e069550fe9580c4329b01`
- **`popular_vp9_lossless.webm`** (lossless `.mkv` re-export):
  - Source `ffmpeg` Raw & CLI `-x` & Re-Exported `.mkv` SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
  - C ABI `nbv_dec_frame_planar` & `NBVI` Planar SHA-256: `23c0352e68d752c7350c1d92d19d2f36ea28c7968e583bf9837bfd227bd0be5f`
  - C ABI `nbv_dec_frame_rgba` == V8 `neobyterv.wasm` RGBA SHA-256: `2d559db65ed35edd0457f34d1e03d86b59d0071fed3e069550fe9580c4329b01`
- **`popular_h264_aac.mp4`** (lossless `.mkv` re-export):
  - Source `ffmpeg` Raw & CLI `-x` & Re-Exported `.mkv` SHA-256: `585f7a7aec7c82431cf43647b00f38718c9047297a306bfe46b91c6dfbffd75e`
  - C ABI `nbv_dec_frame_planar` & `NBVI` Planar SHA-256: `585f7a7aec7c82431cf43647b00f38718c9047297a306bfe46b91c6dfbffd75e`
  - C ABI `nbv_dec_frame_rgba` == V8 `neobyterv.wasm` RGBA SHA-256: `6b2e6d9634223f7c76610aff41f37797f533d75da1df1bb9c0ca33d91adf5d04`
- **`popular_quicktime_rgb24.mov`** (lossless `.mov` re-export):
  - Source `ffmpeg` Raw & CLI `-x` & Re-Exported `.mov` SHA-256: `3496bfb91110bdd940bbe32ecb7af53cc093fae344c018b785c27fa04aa9a8b4`
  - C ABI `nbv_dec_frame_planar` & `NBVI` Planar SHA-256: `432ce55b966603e7d63d515cb21a4191e12bb970c7a103bdee27a1f98c50cce9`
  - C ABI `nbv_dec_frame_rgba` == V8 `neobyterv.wasm` RGBA SHA-256: `1c30537631cd4f47694e588f15e80286c4d0f39ce88daa3a20c1d2be09586974`

## 6. Reproducing This Proof From Scratch

Run the self-contained verification script from `/home/nate/neobyterv`:

```sh
gcc -O3 -Wall -Wextra -Wpedantic -Werror -Werror=frame-larger-than=32768 \
  -pthread neobyterv.c -o neobyterv -lm
./neobyterv --test
TMPDIR=/mnt/n/scratch python3 tests/run_extensive_pixel_proof.py
```
