/*
 * neobyterv.js -- universal browser & node/deno/worker webassembly sdk for .nbv lossless video
 * spdx-license-identifier: mit or 0bsd
 * supports chrome, firefox, safari, edge, ios safari, android chrome, node.js, deno, bun.
 */
(function (root, factory) {
  if (typeof module === "object" && module.exports) {
    module.exports = factory();
  } else {
    root.NeoByterV = factory();
  }
})(typeof globalThis !== "undefined" ? globalThis : this, function () {
  "use strict";

  const PIX_NAMES = ["gray8", "rgb24", "rgba32", "yuv444p", "yuv422p", "yuv420p"];
  const UTF8_DECODER = typeof TextDecoder !== "undefined" ? new TextDecoder("utf-8") : null;

  class NBVSession {
    constructor(exportsObj, ptr, byteLength) {
      this._ex = exportsObj;
      this._ptr = ptr;
      this.fileBytes = byteLength >>> 0;
      this.width = this._ex.nbv_dec_width(ptr) >>> 0;
      this.height = this._ex.nbv_dec_height(ptr) >>> 0;
      this.frameCount = this._ex.nbv_dec_frame_count(ptr) >>> 0;
      this.pixFmtId = this._ex.nbv_dec_pix_fmt(ptr) >>> 0;
      this.pixFmt = PIX_NAMES[this.pixFmtId] || "unknown";
      this.fpsNum = this._ex.nbv_dec_fps_num(ptr) >>> 0;
      this.fpsDen = (this._ex.nbv_dec_fps_den(ptr) >>> 0) || 1;
      this.fps = this.fpsNum / this.fpsDen;
      this.gopSize = this._ex.nbv_dec_gop_size(ptr) >>> 0;
      const rawBig = this._ex.nbv_dec_total_raw_bytes(ptr);
      this.totalRawBytes = typeof rawBig === "bigint" ? Number(rawBig) : (rawBig >>> 0);
      this._rgbaBytes = this.width * this.height * 4;
      this._rgbaPtr = this._ex.nbv_mem_alloc(this._rgbaBytes);
      this._u32Ptr = this._ex.nbv_mem_alloc(4);
      this._svgPtr = 0;
      this._svgCap = 0;
      if (!this._rgbaPtr || !this._u32Ptr) {
        this.close();
        throw new Error("neobyterv: out of WASM memory allocating session buffers");
      }
    }

    frameTelemetry(frameIdx) {
      this._ensureOpen();
      const fi = frameIdx >>> 0;
      return {
        leaves: this._ex.nbv_dec_frame_leaves(this._ptr, fi) >>> 0,
        exactLeaves: this._ex.nbv_dec_frame_exact_leaves(this._ptr, fi) >>> 0,
        outlines: this._ex.nbv_dec_frame_outlines(this._ptr, fi) >>> 0
      };
    }

    _copyRgbaOut(targetBuf) {
      const view = new Uint8ClampedArray(this._ex.memory.buffer, this._rgbaPtr, this._rgbaBytes);
      if (targetBuf && targetBuf.byteLength >= this._rgbaBytes) {
        targetBuf.set(view);
        return targetBuf;
      }
      const copy = new Uint8ClampedArray(this._rgbaBytes);
      copy.set(view);
      return copy;
    }

    decodeFrameRgba(frameIdx, targetBuf) {
      this._ensureOpen();
      const ok = this._ex.nbv_dec_frame_rgba(this._ptr, frameIdx >>> 0, this._rgbaPtr);
      if (!ok) throw new Error(`neobyterv: SHA-256 verification or decode failed at frame ${frameIdx}`);
      return this._copyRgbaOut(targetBuf);
    }

    decodeFrameVecRgba(frameIdx, targetBuf) {
      this._ensureOpen();
      if (typeof this._ex.nbv_dec_frame_vec_rgba !== "function") {
        return this.decodeFrameRgba(frameIdx, targetBuf);
      }
      const ok = this._ex.nbv_dec_frame_vec_rgba(this._ptr, frameIdx >>> 0, this._rgbaPtr);
      if (!ok) throw new Error(`neobyterv: vector prediction decode failed at frame ${frameIdx}`);
      return this._copyRgbaOut(targetBuf);
    }

    decodeFramePhantomRgba(frameIdx, targetBuf) {
      this._ensureOpen();
      const ok = this._ex.nbv_dec_frame_phantom_rgba(this._ptr, frameIdx >>> 0, this._rgbaPtr, this._u32Ptr);
      if (!ok) throw new Error(`neobyterv: phantom-color decode failed at frame ${frameIdx}`);
      const phantomWordCount = new DataView(this._ex.memory.buffer).getUint32(this._u32Ptr, true);
      return { rgba: this._copyRgbaOut(targetBuf), phantomWordCount };
    }

    exportFrameSvg(frameIdx, maxBytes = 524288) {
      this._ensureOpen();
      const cap = maxBytes >>> 0;
      if (cap > this._svgCap) {
        if (this._svgPtr) this._ex.nbv_mem_free(this._svgPtr);
        this._svgPtr = this._ex.nbv_mem_alloc(cap);
        this._svgCap = this._svgPtr ? cap : 0;
      }
      if (!this._svgPtr) throw new Error("neobyterv: out of WASM memory allocating SVG buffer");
      const len = this._ex.nbv_dec_frame_svg_mem(this._ptr, frameIdx >>> 0, this._svgPtr, this._svgCap) >>> 0;
      if (!len) throw new Error("neobyterv: SVG buffer cap exceeded or frame invalid");
      const bytes = new Uint8Array(this._ex.memory.buffer, this._svgPtr, len);
      return (UTF8_DECODER || new TextDecoder("utf-8")).decode(bytes);
    }

    close() {
      if (this._ptr) {
        if (this._rgbaPtr) this._ex.nbv_mem_free(this._rgbaPtr);
        if (this._u32Ptr) this._ex.nbv_mem_free(this._u32Ptr);
        if (this._svgPtr) this._ex.nbv_mem_free(this._svgPtr);
        this._ex.nbv_dec_close_mem(this._ptr);
        this._rgbaPtr = 0;
        this._u32Ptr = 0;
        this._svgPtr = 0;
        this._svgCap = 0;
        this._ptr = 0;
      }
    }

    _ensureOpen() {
      if (!this._ptr) throw new Error("neobyterv: session already closed");
    }
  }

  class NeoByterVCodec {
    constructor(instance) {
      this.instance = instance;
      this.exports = instance.exports;
      if (typeof this.exports._initialize === "function") {
        this.exports._initialize();
      }
    }

    static async load(wasmSource = "./neobyterv.wasm") {
      let memRef = null;
      const imports = {
        wasi_snapshot_preview1: {
          random_get(bufPtr, bufLen) {
            if (!memRef) return 0;
            const out = new Uint8Array(memRef.buffer, bufPtr >>> 0, bufLen >>> 0);
            if (typeof crypto !== "undefined" && crypto.getRandomValues) {
              crypto.getRandomValues(out);
            } else {
              for (let i = 0; i < out.length; i++) out[i] = (i * 73 + 19) & 255;
            }
            return 0;
          }
        }
      };

      const finish = (inst) => {
        memRef = inst.exports.memory;
        return new NeoByterVCodec(inst);
      };

      if (wasmSource instanceof ArrayBuffer || ArrayBuffer.isView(wasmSource)) {
        return finish((await WebAssembly.instantiate(wasmSource, imports)).instance);
      }

      const resp = await fetch(wasmSource);
      if (!resp.ok) throw new Error(`Failed to fetch ${wasmSource}: HTTP ${resp.status}`);
      if (WebAssembly.instantiateStreaming) {
        try {
          return finish((await WebAssembly.instantiateStreaming(resp.clone(), imports)).instance);
        } catch (_) {
          /* fall back to arraybuffer instantiation when server omits application/wasm mime */
        }
      }
      return finish((await WebAssembly.instantiate(await resp.arrayBuffer(), imports)).instance);
    }

    openArchive(nbvBytes) {
      const u8 = nbvBytes instanceof Uint8Array ? nbvBytes : new Uint8Array(nbvBytes);
      const inPtr = this.exports.nbv_mem_alloc(u8.byteLength);
      if (!inPtr) throw new Error("neobyterv: WASM alloc failed");
      try {
        new Uint8Array(this.exports.memory.buffer, inPtr, u8.byteLength).set(u8);
        const sessPtr = this.exports.nbv_dec_open_mem(inPtr, u8.byteLength);
        if (!sessPtr) throw new Error("neobyterv: corrupt or invalid NBV1 stream");
        return new NBVSession(this.exports, sessPtr, u8.byteLength);
      } finally {
        this.exports.nbv_mem_free(inPtr);
      }
    }

    lastVisualProgress() {
      if (typeof this.exports.nbv_last_visual_progress_json !== "function") return null;
      const cap = 4096;
      const ptr = this.exports.nbv_mem_alloc(cap);
      if (!ptr) return null;
      try {
        const len = this.exports.nbv_last_visual_progress_json(ptr, cap) >>> 0;
        if (!len) return null;
        const txt = (UTF8_DECODER || new TextDecoder("utf-8")).decode(
          new Uint8Array(this.exports.memory.buffer, ptr, len)
        );
        const j = JSON.parse(txt);
        return {
          phase: j.phase,
          doneFrames: j.done_frames,
          totalFrames: j.total_frames,
          pct: j.pct,
          fps: j.fps,
          ratioPct: j.ratio_pct,
          exactZeroPct: j.exact_zero_pct,
          patternsEvaluatedFrame: j.patterns_evaluated_frame,
          patternsEvaluatedTotal: j.patterns_evaluated_total,
          overlapLayersActive: j.overlap_layers_active,
          vpStaticTilesSkipped: j.vp_static_tiles_skipped,
          vpHotspotTilesBoosted: j.vp_hotspot_tiles_boosted,
          dirtyTileMask: j.dirty_tile_mask,
          primHist: j.prim_hist
        };
      } finally {
        this.exports.nbv_mem_free(ptr);
      }
    }

    encodeRgbaFrames(rgbaAllFrames, width, height, nFrames, opts = {}) {
      const fpsNum = opts.fpsNum || 25;
      const fpsDen = opts.fpsDen || 1;
      const gopSize = opts.gopSize || 8;
      const level = opts.level || 6;
      const u8 = rgbaAllFrames instanceof Uint8Array
        ? rgbaAllFrames
        : new Uint8Array(rgbaAllFrames.buffer, rgbaAllFrames.byteOffset, rgbaAllFrames.byteLength);
      const expected = width * height * 4 * nFrames;
      if (u8.byteLength < expected) throw new Error("neobyterv: RGBA buffer smaller than width*height*4*nFrames");

      const inPtr = this.exports.nbv_mem_alloc(expected);
      const outCap = expected + 65536;
      const outPtr = this.exports.nbv_mem_alloc(outCap);
      if (!inPtr || !outPtr) {
        if (inPtr) this.exports.nbv_mem_free(inPtr);
        if (outPtr) this.exports.nbv_mem_free(outPtr);
        throw new Error("neobyterv: WASM memory allocation failed during encode");
      }
      try {
        new Uint8Array(this.exports.memory.buffer, inPtr, expected).set(u8.subarray(0, expected));
        const outLen = this.exports.nbv_enc_rgba_frames_mem(
          inPtr, width >>> 0, height >>> 0, nFrames >>> 0,
          fpsNum >>> 0, fpsDen >>> 0, gopSize >>> 0, level | 0,
          outPtr, outCap
        ) >>> 0;
        if (!outLen) throw new Error("neobyterv: in-memory NBV1 encode failed");
        return new Uint8Array(this.exports.memory.buffer, outPtr, outLen).slice();
      } finally {
        this.exports.nbv_mem_free(inPtr);
        this.exports.nbv_mem_free(outPtr);
      }
    }
  }

  return { NeoByterVCodec, NBVSession };
});
