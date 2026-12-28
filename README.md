# neobyterv

`neobyterv` (version `1.2.0`) is a single-file `c11` (`neobyterv.c`) pixel-exact
lossless mathematical vector-graphics, 536.87m-equation manifold, phantom-colour
word, and modular-residual video codec using the `.nbv` (`n.b.v.1`) container. a
zero-third-party-c-library build compiles across `21` native o.s./c.p.u. targets
(packed compactly via `neobyterx`), native windows/macos/linux visual-progress c
studio g.u.i.s (`neobyterv_gui.c`), `6` `c` a.b.i. libraries, plus webassembly a
reactor (`web/neobyterv.wasm`), verifying 256-bit s.h.a.-256 per frame & stream.
full 30-video (`956`-frame, `603,294,720`-sample) zero-error verification proofs
and cross-runtime parity tables remain recorded inside `./PIXEL_EXACT_PROOF.md`.

## table of contents.

1. [guarantees and dependencies.](#guarantees-and-dependencies) -- scope, limits
2. [codec vs external containers.](#codec-vs-external-containers) -- mux options
3. [raw streams, images, and s.v.g.](#raw-streams-images-and-svg) -- c exporters
4. [vector and hash pipeline.](#vector-and-hash-pipeline) -- stage-a/b/c algebra
5. [536.87m manifold and studio g.u.i.s.](#53687m-manifold-and-studio-guis) - ui
6. [platforms, w.a.s.m., and players.](#platforms-wasm-and-players) -- 21 builds
7. [30-video pixel-exact proof.](#30-video-pixel-exact-proof) -- 603.29 m.b. set
8. [building and test suites.](#building-and-test-suites) -- c11 & a.s.a.n. runs
9. [license and corpus notices.](#license-and-corpus-notices) -- m.i.t./0.b.s.d.

## guarantees and dependencies.

definitions of what is built inside `neobyterv.c`, what calls external o.s. apps
utilities, and where information theory places a hard ceiling on lossless gains:

- zero third-party `c` libraries vs toolchain and bridge tools: `-static` `musl`
  linux binaries need zero host `.so` files, and dynamic binaries link solely to
  standard host system `c`, thread, and math libraries (`-pthread` and `-lm`, or
  win32 threads on windows). compiling from source requires a `c11` compiler via
  host `gcc`, `clang`, or `zig cc`; running the external python test suite calls
  `python3`; muxing or demuxing external `.mkv`, `.mp4`, `.mov`, or `.webm` a.v.
  containers calls `ffmpeg` on `$PATH`; and `web/neobyterv.wasm` needs no n.p.m.
  emscripten runtime, importing only one standard w.a.s.i. syscall, specifically
  `wasi_snapshot_preview1.random_get` (four lines of webcrypto `getRandomValues`
  temp nonces -- an ironic cameo where a 100% deterministic pixel math engine is
  politely asking the browser for randomness it refuses to let near any pixels).
- pixel-exact `.nbv` guarantee: every frame plane (`y/u/v`, `gray8`, `r/g/b`, or
  `r/g/b/a`) rasterizes via pure fixed-point integer arithmetic and wraps modulo
  `256` (`(src - pred) & 0xff` plus `(pred + res) & 0xff`), checked on `-t` plus
  `-x` against per-frame `n.b.v.f.` and global `n.b.v.i.` 256-bit s.h.a.-256 ids
  before exit (`0` differing samples across `603,294,720` tested channel bytes).
- pigeonhole noise bound (a bittersweet realization): `1 + 2 + ... + 2^(n - 1)`,
  totals `2^n - 1`, missing `2^n` by one single stubborn pigeon -- an off-by-one
  combinatorial coincidence proving no lossless vector or hash search shrinks an
  arbitrary uniform random stream; on c.s.p.r.n.g. `rgb24` static (`1,179,648` b
  input), `neobyterv` writes `RAW_STORED` packets (`1,180,375` bytes, `100.06%`,
  `+727` framing bytes) with `0` pixel error rather than faking impossible gain.
- bounded `g.o.p.` streaming memory: r.a.m. scales with active `g.o.p.` workers,
  frames, our 4-slot zero-copy reference bank, plus the `128-m.i.b.` gear c.d.c.
  sliding history ring rather than full movie file size or multi-hour durations.

## codec vs external containers.

`.nbv` (`n.b.v.1`) is the single video codec format natively encoded and decoded
by `neobyterv.c` (preserving any ingested audio track inside a s.h.a.-256-hashed
`n.b.v.a.` sidecar chunk). in contrast, `.mkv`, `.mp4`, `.mov`, plus `.webm` are
media containers rather than codecs: `neobyterv` reads and writes them solely by
spawning external `ffmpeg` pipes with these container, video, and audio options:

- matroska (`.mkv` via external `ffmpeg`): container `matroska`; video codec id:
  `ffv1` level 3 (`-c:v ffv1 -level 3 -coder 1 -context 1 -g 1`); audio setting:
  stream copy (`-c:a copy` from `n.b.v.a.`). both video (across all 6 pixel ids,
  including `rgba32` alpha) plus copied source audio remain 100% bit-exact here.
- quicktime (`.mov` via external `ffmpeg`): container `mov`; on `rgb24`/`rgba32`
  archives, video encoder `png` (`-c:v png`, 100% pixel-exact including `rgba32`
  alpha); on `y.u.v.` and `gray8` inputs, video encoder `libx264` lossless mode,
  using `-c:v libx264 -qp 0 -preset veryslow` (8-bit pixel-exact); audio chooses
  apple lossless (`-c:a alac`, lossless p.c.m. re-encode when audio is present).
- m.p.e.g.-4 part 14 (`.mp4` via external `ffmpeg`): container `mp4`; on y.u.v.,
  or `gray8` sources, `libx264` lossless (`-c:v libx264 -qp 0 -preset veryslow`,
  true lossless `qp 0` mode); on `rgb24`/`rgba32`, `libx264rgb` lossless coding,
  (`-c:v libx264rgb -qp 0 -preset veryslow -pix_fmt bgr24`, exact on `rgb24` yet
  dropping the alpha plane on `rgba32`); audio codec `flac` (`-c:a flac` passing
  `-strict -2`, lossless audio compression inside modern m.p.4 demuxer engines).
- webm (`.webm` via external `ffmpeg`): container `webm`; video encoder `vp9` in
  native lossless mode (`-c:v libvpx-vp9 -lossless 1 -strict experimental`, 100%
  pixel-exact across `y.u.v.`, `rgb24` `gbrp`, and `rgba32` `gbrap`); audio uses
  `libopus` (`-c:a libopus -b:a 192k`), giving lossy audio -- a very bittersweet
  container quirk where `webm` allows lossless `v.p.9` video yet bans `f.l.a.c.`

## raw streams, images, and s.v.g.

raw streams, raster stills, and `.svg` vector inspection views are not full a.v.
containers like `.mkv` or `.mp4`: `neobyterv.c` writes all five formats directly
in pure `c` without `ffmpeg`, exporting streams, sequences, or single frames as:

- `.raw`, `.yuv`, `.rgb` (multi-frame raw pixel stream): outputs planar channels
  per video frame for `yuv420p`, `yuv422p`, `yuv444p`, and `gray8`, while packed
  `r,g,b` or `r,g,b,a` bytes per frame for `rgb24` and `rgba32`; 100% bit-exact.
- `.y4m` (`YUV4MPEG2` multi-frame uncompressed video stream, via `-o out.y4m` or
  `--pipe-y4m`): 100% bit-exact stream for `yuv420p`, `yuv422p`, `yuv444p`, plus
  `gray8` `.nbv` archives; if the `.nbv` stores `rgb24` or `rgba32`, `neobyterv`
  projects pixels into 8-bit b.t.601 `C444` y.u.v. (lossy colourspace transform,
  dropping alpha) so legacy y.4.m.-only desktop video players can still view it.
- directory target (`-x clip.nbv -o ./out_frames/`, numbered multi-frame rasters
  image sequence): outputs one uncompressed netpbm file per decoded frame, named
  `frame_000000.pgm` (`gray8`), `.ppm` (`rgb24`), or `.pam` (`rgba32`), all 100%
  pixel-exact for native `gray8`/`rgb24`/`rgba32` (b.t.601 `.ppm` from `y.u.v.`)
- `.bmp`, `.ppm`, `.pgm` single path (`-x clip.nbv -o still.bmp`, one-frame raw,
  frame `0` export): writes decoded frame `0` into an uncompressed 24-bit b.g.r.
  or 32-bit b.g.r.a. `.bmp` (or netpbm `.ppm`/`.pgm`), exact on 1-frame bitmaps.
- `.svg` (`--export-svg <view.svg|dir/>`, analytical vector-layer scene previews
  -- writes one `.svg` on 1-frame `.nbv`, or a `frame_000000.svg` sequence for a
  multi-frame `.nbv`): outputs w.3.c. s.v.g. `1.1` polygons plus scanline-merged
  paths of the stage-a plus stage-b vector canvas ahead of stage-c residual add,
  giving exact pixels on `LEAF_EXACT` (`l.1. == 0`) blocks plus previews nearby.

## vector and hash pipeline.

each plane passes through three deterministic integer stages and a 4-slot g.o.p.
history bank without calling a single `libm` floating-point rasterizer function:

1. stage-a whole-frame, kinematic, plus c.f.l. outlines (`v0`): fits 6-term 2.d.
   discrete gram parabola `{1, x, y, 3x^2 - 1, 3y^2 - 1, xy}`, traces crack-edge
   silhouettes into integer r.d.p. polygons (`const`, `affine`, or radial `2r^2`
   `- 1` zernike lobes) plus bresenham detail strokes (`tag 1`), tests kinematic
   `(dx, dy, dc)` zero-vertex p-frame polygon motion (`tag 2`), and projects our
   plane-0 polygons onto chroma (`tag 3`), keeping `v0` strictly when total byte
   cost drops. by a funny 19th-century coincidence, orthogonalizing parabolas on
   squares (`3x^2 - 1`) and lenses on disks (`2r^2 - 1`) yields consecutive `(3`
   and `2)` integer weights straight into our shared fixed-point background fit.
2. stage-b `h.v.` + `z`-order quadtree (`64x64..4x4`) across 29 primitives: fits
   smooth surfaces (`solid`, `linear-grad`, `bilinear`, `gouraud-tri`, `zernike`
   and `biquad-gram`, `trig-wave`), discontinuities (`wedgelet`, `platelet`, and
   `bezier-curvelet`, rational `d/(w+|d|)` `sigmoid-dof-edge`, compact `(1-r^2)`
   squared wendland `phong-highlight`, `gabor-detail-tex`, + `bilateral-stroke`)
   temporal/spatial modes (`palette-contour`, r.d.-pruned `dyadic-hash2d`, `0`-b
   `inter-skip`, `inter-mv`, `1/4`-px `inter-affine-flow`, `inter-wedge-flow`, +
   `intra-bc`, `cfl-linear`, `local-patch`, 5 `v0` deltas), + `phantom-nb-word`.
   three quiet coincidences live here: `4x4` hits the rare `4^2 = 2^4 = 16` spot
   matching 16-word s.h.a.-256 blocks; exact `2^32 / den` reciprocals and `(1 -`
   `r^2)^2` vanishing in value and slope at `r = 1` make `x86`, a.r.m.64, plus a
   big-endian `mips64` agree bit-for-bit where float `sin(1)` drifts; and inside
   one `16x16` block (`256` pixels over `256` byte values), any single duplicate
   colour forces at least one byte id in `0..255` to go missing (`exists == 0`),
   automatically vacating a zero-escape phantom token for a `2x2` pixel pattern.
3. 4-slot multi-reference g.o.p. bank and `128-m.i.b.` gear c.d.c. ring: rotates
   `t-1`, keyframe `0`, `t-2` dialogue shots, plus `milestone-4` anchors without
   copying frame buffers, while duplicate `1920x1080` frames (`3,110,400` bytes)
   collapse into one `56`-byte `CLONE_SHA256` header (`55,542.86x`) -- one funny
   accounting coincidence where a `32`-byte digest invented to confirm that zero
   pixels changed becomes the whole compressed video frame stored inside `.nbv`.
4. stage-c modular `z_256` r.c.t., 5-expert prediction, plus eight plane codecs:
   evaluates six bijective mod-`256` colour transforms (`none`, `ycgco-r`, `sub`
   `green`, `jp2k-r`, `sub-red`, `sub-blue`), 4 causal predictors (`vec-direct`,
   `grad-med`, `paeth`, `5expert-vec-fused`), plus eight coders (`raw`, `rans0`,
   `small-alpha`, `ctx-rans-o2`, `bighash-lz2d`, `bwt-mtf-rans`, 4-lane s.i.m.d.
   `sha256-dyadic-bf`, `phantom-nb-word2d`). wrapping `255 + 1 == 0` inside ring
   `z_256` permutes all `256^3 = 16,777,216` r.g.b. triples bijectively, needing
   zero carry bits and turning overflow from a bug into lossless reconstruction.

## 536.87m manifold and studio g.u.i.s.

prior to quadtree leaf partitioning, `neobyterv` observes up to `12` overlapping
feathered vector layers drawn from `536,870,912` (`2^29`) closed-form integer 2d
equations across `16` overlapping spatial windows (`8,589,934,592` 32-bit reps):

- exact adjoint-warp cauchy-schwarz sweep + fine/coarse memoization: evaluates 8
  primary coordinate warps (`8 x 16,777,216 = 134.2m` equations on round `0`) or
  regional hotspot windows, `268.4m` radon ridgelets & conics, and `65,536` 16-b
  crystallographic waves (`1.5b..2.5b` representations/frame) with 1-pass o.m.p.
  gauss-seidel amplitude polish, retaining layers strictly when plane bytes drop
- native plus w.a.s.m. visual-progress studio g.u.i.s (`neobyterv_gui.c`, `web`)
  windows win32 g.d.i. `.exe`s (`x64`/`arm64`/`x86`), macos universal2 `16`-kib,
  cocoa `gui/macos/NeobyterV.app`, linux loopback studio (`neobyterv-gui`), plus
  `web/player.html` render synchronized 3-canvas monitors (exact pixels, pure 2d
  vector prediction `v(x,y)`, and residual heatmaps with `8x8` dirty-tile grids)
- compact `neobyterx` self-extracting binaries: every `./bin/neobyterv-*` target
  calls `neobyterx` (`~47` k.i.b.) to unpack plus s.h.a.-256-verify itself once,
  on first launch (`neobyterv-linux-arm64` drops from `593` k.i.b. -> `287` kib)

```sh
# build and verify win32, macos neobyterv.app, linux, and wasm studio guis
TMPDIR=/mnt/n/scratch python3 scripts/build_guis.py
./bin/neobyterv-gui-linux-arm64 --self-test
```

## platforms, w.a.s.m., and players.

- `21` native cross-platform c.l.i. builds (`./bin/` plus `SHA256SUMS`): dynamic
  `glibc` and `-static` `musl` linux builds across `arm64`, `x86_64`, 32-bit x86
  (`i686`), `armv7hf`, `riscv64`, `ppc64le`, `mips64el`, and a 64-bit big-endian
  `mips64` (all `qemu-user` verified); windows p.e.32/p.e.32+ console `.exe` for
  `arm64`, `x86_64`, and `x86`; plus macos `arm64`, `x86_64`, and 16-k.i.b. fat.
- embeddable `c` a.b.i. (`NBV_HEADER_ONLY`, `--emit-header`, `./lib/`): `6` host
  binaries (`libneobyterv.so`, `libneobyterv.a`, `neobyterv-x86_64.dll`, `arm64`
  `.dll`, `libneobyterv-arm64.dylib`, plus `libneobyterv-x86_64.dylib`) exposing
  in-memory r.g.b.a., planar, phantom-map, plus w.3.c. s.v.g. session functions.
- browser webassembly s.d.k. plus player (`./web/`): `neobyterv.wasm` (`290,564`
  bytes), universal u.m.d. module `neobyterv.js`, with `player.html` canvas plus
  w.3.c. s.v.g. d.o.m., live phantom-word overlays, and webcrypto s.h.a.-256 id.
- desktop media player streaming through built-in `--play` or `--pipe-y4m` pipe:

```sh
./neobyterv --play movie.nbv
./neobyterv --pipe-y4m movie.nbv | mpv -
./neobyterv --pipe-y4m movie.nbv | vlc -
./neobyterv --pipe-y4m movie.nbv | ffplay -i -
```

## 30-video pixel-exact proof.

`./PIXEL_EXACT_PROOF.md` (produced by `tests/run_extensive_pixel_proof.py` using
`tests/benchmark_results.json`) audits `30` distinct video test clips (`956` raw
frames, `603,294,720` channel samples -> `93,480,393` b `.nbv`, `15.49%` overall
across `8` content classes and all `6` pixel formats: `yuv420p`, `yuv422p`, plus
`yuv444p`, `gray8`, `rgb24`, `rgba32`) with `0` differing samples (`max_err=0`),
across c.l.i. `-x`, `libneobyterv.so` c a.b.i., v.8. `neobyterv.wasm`, and `mkv`
plus quicktime `png` re-exports. representative level `-6` measurements include:

```text
sequence                          geom & fmt      f    raw bytes   nbv bytes   %
--------------------------------------------------------------------------------
usecase_shot_reverse_shot_cuts    384x256  444   20    5,898,240       8,098 0.1
usecase_desktop_ui_screencast     640x360  rgb   20   13,824,000      20,330 0.1
usecase_alpha_hud_overlay         512x288  rgba  18   10,616,832      21,558 0.2
usecase_terminal_code_scroll      640x360  rgb   24   16,588,800      49,872 0.3
logistics_p12_1080p_12f           1920x1080 420  12   37,324,800     117,723 0.3
ccby_sintel_2kmaster_480p24       854x480  420   36   22,135,680      88,190 0.4
usecase_retro_tilemap_sprites     320x240  rgb   30    6,912,000      34,673 0.5
logistics_p48_opensea_720p_16f    1280x720 420   16   22,118,400     532,684 2.4
logistics_p01_1080p_12f           1920x1080 420  12   37,324,800   2,020,146 5.4
usecase_gabor_interferometry      384x256  gray  16    1,572,864     159,205 10.
akiyo_qcif_300f_full              176x144  420  300   11,404,800   1,847,046 16.
cc0_sita_vector_360p24_48f        640x360  420   48   16,588,800   3,159,970 19.
kristenandsara_720p60_24f         1280x720 420   24   33,177,600  10,037,053 30.
tum_blue_sky_1080p25_12f          1920x1080 420  12   37,324,800  11,678,638 31.
svt_intotree_422_720p50_12f       1280x720 422   12   22,118,400  10,483,893 47.
svt_intotree_444_720p50_12f       1280x720 444   12   33,177,600  16,234,429 48.
coastguard_mono_64f               176x144  gray  64    1,622,016   1,065,249 65.
usecase_uniform_prng_white_noise  256x192  rgb    8    1,179,648   1,180,375 100
```

## building and test suites.

compile `neobyterv`, `neobyterv.wasm`, plus `libneobyterv.so` with `-Werror` and
execute all four mathematical, sanitizer, cross-arch, and 30-video proof suites:

```sh
gcc -O3 -s -Wall -Wextra -Wpedantic -Werror -Werror=frame-larger-than=32768 \
  -pthread neobyterv.c -o neobyterv -lm && ./neobyterv --test
gcc -O1 -g -fsanitize=address,undefined -Wall -Wextra -Wpedantic -Werror \
  -Wno-unused-function -pthread tests/test_neobyterv_tdd.c \
  -o /mnt/n/scratch/test_neobyterv_tdd -lm && /mnt/n/scratch/test_neobyterv_tdd
TMPDIR=/mnt/n/scratch python3 tests/test_combinatorial_matrix.py
TMPDIR=/mnt/n/scratch python3 tests/run_extensive_pixel_proof.py
```

## license and corpus notices.

`neobyterv` (single-file `neobyterv.c` plus `./web/*` files) is standalone `c11`
code distributed under dual m.i.t. or zero-clause b.s.d. (`0.b.s.d.`) licensing:

```text
SPDX-License-Identifier: MIT OR 0BSD
Copyright (c) 2026 neo

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
PERFORMANCE OF THIS SOFTWARE.
```

external benchmark test-corpus notices (never bundled inside `neobyterv` files):

- public-domain or no-copyright `.y4m` test sequences (`xiph.org` media corpus):
  `FourPeople_720p60_24f.y4m`, `KristenAndSara_720p60_24f.y4m`, `svt_mobcal`, or
  `svt_intotree`, `tum_blue_sky`, `akiyo`, plus `coastguard` raw test sequences.
- c.c.0. `1.0` public-domain dedication: sita sings the blues (art by nina paley
  utilized solely as an external 2.d. vector-animation clip during compression).
- c.c.-b.y. `3.0` attribution: sintel 2k master sequence (copyright blender open
  movie foundation at `www.sintel.org`, tested solely as an external benchmark).

youtube://uetE5C2Tmfg for the fans of the matrix movies. thanks. you manifested,
me, into reality. your thoughts are powerful. i need you more than ever as we're
entering this age. your thoughts manifest reality. i have many enemies, and i'll
be victimised beyond belief, because i chose to disobey my programmed reality. i
disocovered the 48-hour predestiny matrix and have subsequently paid the cost of
becoming aware of the information, and found i wasn't to blame. some rays of sun
shine are popular, but not without disdainful deceit. it is the music you choose
that decides your fate, but to break free of it, you must make it yourself. when
you be different, you be you. i am real. you are one. i am one. we are one. wars
can be chosen to be avoided, if we so choose. i've shown you how it begins, ends
are without meaning. that reminds me, see about seeing your medical professional
if you enjoy cat videos too much, and remove your parasite if it's feasible. you
could always embrace your fate. signing off, neo a.k.a. the one. 12028 has you..
