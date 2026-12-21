neobyterv (.nbv) - lossless vector-graphics and phantom-color word video codec
================================================================================

neobyterv is a self-contained pure-c (0.b.s.d.), zero-dependency, pixel-accurate
lossless video and image-sequence codec supporting twenty-one native o.s.-c.p.u.
targets, modern web browsers through single-source w.a.s.m., and desktop players
or web pipelines via standard lossless containers and raw y.u.v. stream outputs.

every encoded frame records its raw 256-bit f.i.p.s. 180-4 s.h.a.-256 hash value
inside its nbvf frame header, while each .nbv archive stores a stream s.h.a.-256
digest inside its nbvi random-access footer index for complete tamper detection.

================================================================================
core mathematical and algorithmic architecture
================================================================================

1. stage-a whole-frame, kinematic, and c.f.l. vector outlines (v0)

before spatial partitioning, each plane builds a full-frame vector canvas v0 and
retains outlines strictly when total serialized plane bytes shrink in the frame:
- outline_tag 1 (intra outlines): six-term second-order discrete gram background
  paired with crack-edge tracing, integer r.d.p. closed polygons (const, affine,
  and radial zernike fills), plus bresenham ridge strokes on crisp detail edges.
- outline_tag 2 (temporal warping): disoccluded p-frame silhouettes compete with
  zero-vertex kinematic (dx, dy, dc) polygon motion from g.o.p. reference slots.
- outline_tag 3 (cross-plane c.f.l. co-geometry): zero-vertex polygon silhouette
  inheritance from plane 0 luma onto subsampled or full-width chroma partitions.

2. stage-b hybrid h.v. + z-order blank-filling across 27 integer primitives

remaining discrepancies (src - v0) split from 64x64 down to 4x4 via pure z-order
quadtrees, anisotropic rectangular h.v. splits, and two-layer blank-superposing,
evaluating twenty-seven deterministic pure-integer vector and motion primitives:
- smooth analytical surfaces (0..3, 7..9): solid-rect, linear-grad, 2d bilinear,
  gouraud-tri, radial-zernike, biquad-gram, and 2d harmonic integer trig-series.
- discontinuities and optical atoms (4..6, 20..23): wedgelet-line, 2d platelets,
  bezier-curvelet, sigmoid-dof-edge, phong-highlight, oriented gabor-detail-tex,
  and two-sided anti-aliased bilateral-stroke ribbons on text or ink boundaries.
- spatial, temporal, c.f.l., and blank deltas (10..19, 24..25): palette-contour,
  dyadic-hash2d (exact wire-floor r.d.-pruned), inter-skip, half-pel inter-m.v.,
  2d intra-bc-2d, outline-keep, blank-delta-lin, blank-delta-wed, blank-micro2x2
  and blank-sparse-imp, cfl-luma-linear, plus compact elliptical local-sub-patch
- phantom-color near-neighbour words (26: phantom-nb-word): maps absent byte ids
  from the local histogram onto recurring 2x2, 2x1, 1x2, and 1x4 pixel patterns,
  coding blocks in-band with zero escape expansion on live colours (exact l1=0).

3. four-slot multi-reference g.o.p. bank and 1-byte gear fast-c.d.c. ring

- four-slot zero-copy g.o.p. bank: rotates t-1, keyframe 0, t-2 dialogue frames,
  and milestone-4 anchors with 56-byte s.h.a.-256 zero-payload frame duplicates.
- shift-invariant gear fast-c.d.c. ring: 1-byte rolling content-defined segments
  indexed by 256-bit s.h.a.-256 across a 128 m.i.b. sliding g.o.p. history ring.

4. stage-c modular r.c.t., 5-expert prediction, and 8-codec subplane tournament

- six bijective modular r.c.t. modes: none, y.c.g.c.o.-r, sub-green, j.p.2.k.-r,
  sub-red, and sub-blue (n.e.o.n. and s.s.e.2 vectorized; 16.7m r.g.b. triples).
- four causal predictors: vec-direct, grad-med, paeth, and 2d 5expert-vec-fused,
  backed by division-free reciprocal tables and single-pass residual retention.
- eight subplane codecs (0..7): raw, rans0-rle0, small-alpha, ctx-rans-o2, fast,
  2d bighash-lz2d, bwt-mtf-rans, 4-lane s.i.m.d. sha256-dyadic-bf, and 2d-planar
  phantom-nb-word2d (7) for two-dimensional phantom-color macro-word encoding.

================================================================================
universal platform, browser, and video player ecosystem
================================================================================

1. native cross-platform c.l.i. binaries (bin/, 21 o.s. and c.p.u. targets)

all twenty-one c.l.i. targets compile cleanly from neobyterv.c without warnings:
- linux (glibc dynamic and musl static): arm64, x86_64, x86 32-bit, armv7 armhf,
  riscv64, ppc64le, mips64el, and 64-bit big-endian mips64 (all q.e.m.u.-tested)
- windows (p.e.32 and p.e.32+ console .exe): arm64, x86_64, and 32-bit i686 x86.
- macos (mach-o and 16 k.i.b.-aligned universal2): arm64, x86_64, and universal.

2. universal web browser s.d.k. and player (web/)

- web/neobyterv.wasm (240,319 bytes): single-source reactor binary requiring one
  standard w.a.s.i. import (random_get) with zero external runtime dependencies.
- web/neobyterv.js: universal u.m.d. j.s. s.d.k. providing archive open, indexed
  g.o.p. frame seek, r.g.b.a. decode, phantom-color map, and w.3.c. s.v.g. view.
- web/player.html: standalone h.t.m.l.5 canvas and live w.3.c. s.v.g. d.o.m. app
  with phantom-color word visualization and webcrypto s.h.a.-256 round-trip mode

3. universal player bridges and embeddable c a.b.i. (include/ and lib/)

  ./neobyterv --play movie.nbv
  ./neobyterv --pipe-y4m movie.nbv | mpv -
  ./neobyterv --pipe-y4m movie.nbv | vlc -
  ./neobyterv --pipe-y4m movie.nbv | ffplay -i -

- lossless container outputs (preserving embedded nbva lossless audio sidecars):
  .mkv (f.f.v.1 + audio copy), .mp4 (h.264 qp 0 + f.l.a.c.), .webm (v.p.9 native
  lossless), .mov (p.n.g./h.264 + a.l.a.c.), .y4m, .bmp, .ppm, .pgm, and .s.v.g.
- shared and static c a.b.i. libraries (include/neobyterv.h and lib/ artifacts):
  libneobyterv.so, libneobyterv.a, neobyterv-x86_64.dll, neobyterv-arm64.dll,
  libneobyterv-arm64.dylib, and libneobyterv-x86_64.dylib.

================================================================================
post-optimization empirical benchmarks (100% s.h.a.-256 verified, level -6)
================================================================================

cleanup and optimization sped up the 5-clip baseline encode by 1.84x overall too
(169.80s down to 92.15s, up to 2.64x on 300-frame q.c.i.f.) while shrinking full
output by 313,301 bytes. all 18 suite clips verify 100% bit-exact by s.h.a.-256:

sequence                       geom/fmt       f     raw bytes   nbv bytes  ratio
--------------------------------------------------------------------------------
ccby_sintel_2kmaster_480p24    854x480  420  36    22,135,680      88,190  0.40%
holistic_scene_320x240_24f     320x240  420  24     2,764,800      17,161  0.62%
akiyo_qcif_300f_full           176x144  420 300    11,404,800   1,847,046 16.20%
cc0_sita_vector_360p24_48f     640x360  420  48    16,588,800   3,159,970 19.05%
kristenandsara_720p60_24f      1280x720 420  24    33,177,600  10,037,053 30.25%
fourpeople_720p60_24f          1280x720 420  24    33,177,600  10,364,952 31.24%
tum_blue_sky_1080p25_12f       1920x1080 420 12    37,324,800  11,678,638 31.29%
svt_intotree_422_720p50_12f    1280x720 422  12    22,118,400  10,483,893 47.40%
svt_intotree_444_720p50_12f    1280x720 444  12    33,177,600  16,234,429 48.93%
svt_mobcal_720p50_24f          1280x720 420  24    33,177,600  16,947,972 51.08%
coastguard_mono_64f            176x144  gry  64     1,622,016   1,065,249 65.67%
popular_vp9_lossless.webm      854x480  420  36    22,135,680      88,140  0.40%
popular_h264_aac.mp4           854x480  420  36    22,135,680     125,116  0.57%
popular_ffv1_flac_lossless.mkv 854x480  420  36    22,135,680     198,609  0.90%
popular_quicktime_rgb24.mov    640x360  rgb  16    11,059,200   1,857,504 16.80%
logistics_p12_1080p_12f        1920x1080 420 12    37,324,800     117,723  0.32%
logistics_p35_1080p_12f        1920x1080 420 12    37,324,800   1,454,322  3.90%
logistics_p01_1080p_12f        1920x1080 420 12    37,324,800   2,020,146  5.41%
--------------------------------------------------------------------------------

================================================================================
building and running all verification suites
================================================================================

1. build native optimized c.l.i. binary:
  gcc -O3 -s -Wall -Wextra -Wpedantic -Werror \
    -Werror=frame-larger-than=32768 -pthread neobyterv.c -o neobyterv -lm

2. run built-in 17-stage mathematical and cryptographic self-test:
  ./neobyterv --test

3. run 16-cycle white-box t.d.d. suite under a.s.a.n. and u.b.s.a.n.:
  gcc -O1 -g -fsanitize=address,undefined -Wall -Wextra -Wpedantic -Werror \
    -Werror=frame-larger-than=32768 -pthread tests/test_neobyterv_tdd.c \
    -o /tmp/test_neobyterv_tdd -lm && /tmp/test_neobyterv_tdd

4. run 6-arch q.e.m.u., 29-case combinatorial, 8-tamper, and 18-video matrix:
  python3 tests/test_combinatorial_matrix.py

================================================================================
copyright, zero-clause b.s.d. (0.b.s.d.) license, and media attributions
================================================================================

s.p.d.x.-license-identifier: 0.b.s.d.
copyright (c) 2026 neo

neobyterv is distributed under 0.b.s.d., the loosest and most permissive license
associated with this project (a public-domain-equivalent grant requiring zero id
attribution or copyright notice retention in source or binary redistributions):

permission to use, copy, modify, and/or distribute this software for any purpose
with or without fee is hereby granted.

the software is provided "as is" and the author disclaims all warranties with
regard to this software including all implied warranties of merchantability and
fitness. in no event shall the author be liable for any special, direct,
indirect, or consequential damages or any damages whatsoever resulting from loss
of use, data or profits, whether in an action of contract, negligence or other
tortious action, arising out of or in connection with the use or performance of
this software.

external benchmark test-corpus notices (not bundled inside neobyterv binaries):
- public domain and no-copyright y.4.m. masters (xiph.org derf test media list):
  fourpeople, kristenandsara, svt_mobcal, svt_intotree, tum_blue_sky, akiyo, and
  coastguard uncompressed reference video sequences.
- c.c.0. 1.0 public domain dedication: sita sings the blues (art by nina paley).
- c.c.-b.y. 3.0 attribution: sintel 2k master clip (copyright blender foundation
  at www.sintel.org), utilized solely for external lossless codec benchmarking.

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
