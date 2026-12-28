#!/usr/bin/env python3
# tdd red->green verification suite for neobyterv visual-progress studio guis
# (windows win32 .exe, macos universal2 neobyterv.app, linux studio server, and wasm web studio).

import json
import os
import socket
import struct
import subprocess
import time
import urllib.request
from pathlib import Path

NBV_DIR = Path("/home/nate/neobyterv")
SCRATCH = Path("/mnt/n/scratch")


def run_cmd(argv, env=None, cwd=None, check=True):
    merged = os.environ.copy()
    merged["TMPDIR"] = str(SCRATCH)
    if env:
        merged.update(env)
    res = subprocess.run(
        [str(a) for a in argv],
        cwd=str(cwd) if cwd else None,
        env=merged,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    if check and res.returncode != 0:
        raise RuntimeError(
            f"command {argv} failed (rc={res.returncode}):\n"
            f"stdout={res.stdout}\nstderr={res.stderr}"
        )
    return res


def verify_pe_gui(path: Path, expected_machine: int):
    data = path.read_bytes()
    assert data[:2] == b"MZ", f"{path}: missing MZ magic"
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    assert data[pe_off:pe_off + 4] == b"PE\x00\x00", f"{path}: missing PE signature"
    machine = struct.unpack_from("<H", data, pe_off + 4)[0]
    assert machine == expected_machine, f"{path}: machine 0x{machine:04X} != 0x{expected_machine:04X}"
    opt_off = pe_off + 24
    opt_magic = struct.unpack_from("<H", data, opt_off)[0]
    assert opt_magic in (0x10B, 0x20B), f"{path}: bad optional header magic"
    subsystem = struct.unpack_from("<H", data, opt_off + 68)[0]
    assert subsystem == 2, f"{path}: expected WINDOWS_GUI subsystem 2, got {subsystem}"


def verify_universal2_macho(path: Path):
    data = path.read_bytes()
    magic, narch = struct.unpack_from(">II", data, 0)
    assert magic == 0xCAFEBABE and narch == 2, f"{path}: invalid Universal2 header"
    cpus = set()
    for i in range(2):
        cputype, _, off, sz, align = struct.unpack_from(">iiIII", data, 8 + i * 20)
        assert align >= 14 and (off % 16384) == 0, f"{path}: slice {i} not 16 KiB aligned"
        slice_magic = struct.unpack_from("<I", data, off)[0]
        assert slice_magic == 0xFEEDFACF, f"{path}: slice {i} invalid Mach-O 64 magic"
        assert off + sz <= len(data)
        cpus.add(cputype)
    assert cpus == {0x01000007, 0x0100000C}, f"{path}: missing x86_64 or arm64 slice ({cpus})"


def test_4a_cross_platform_gui_binaries():
    build_script = NBV_DIR / "scripts" / "build_guis.py"
    assert build_script.is_file(), f"missing {build_script}"
    run_cmd(["python3", str(build_script)], cwd=NBV_DIR)

    verify_pe_gui(NBV_DIR / "bin" / "neobyterv-gui-windows-x86_64.exe", 0x8664)
    verify_pe_gui(NBV_DIR / "bin" / "neobyterv-gui-windows-arm64.exe", 0xAA64)
    verify_pe_gui(NBV_DIR / "bin" / "neobyterv-gui-windows-x86.exe", 0x014C)

    app_bin = NBV_DIR / "gui" / "macos" / "NeobyterV.app" / "Contents" / "MacOS" / "NeobyterV"
    plist = NBV_DIR / "gui" / "macos" / "NeobyterV.app" / "Contents" / "Info.plist"
    assert app_bin.is_file() and plist.is_file()
    assert "nbv" in plist.read_text()
    verify_universal2_macho(app_bin)
    verify_universal2_macho(NBV_DIR / "bin" / "neobyterv-gui-macos-universal")

    linux_gui = NBV_DIR / "bin" / "neobyterv-gui-linux-arm64"
    assert linux_gui.is_file() and linux_gui.read_bytes()[:4] == b"\x7fELF"
    print("[PASS] 4a: windows win32 .exe (x64/arm64/x86), macos universal2 NeobyterV.app, and linux studio gui built & verified")


def test_4b_live_linux_visual_progress_studio_telemetry_and_thumbnails():
    linux_gui = NBV_DIR / "bin" / "neobyterv-gui-linux-arm64"
    run_cmd([str(linux_gui), "--self-test"])

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.bind(("127.0.0.1", 0))
        port = s.getsockname()[1]

    env = os.environ.copy()
    env["TMPDIR"] = str(SCRATCH)
    proc = subprocess.Popen(
        [str(linux_gui), "--port", str(port), "--no-browser"],
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    try:
        base = f"http://127.0.0.1:{port}"
        html = None
        for _ in range(40):
            try:
                with urllib.request.urlopen(base + "/", timeout=2) as r:
                    html = r.read().decode("utf-8")
                    break
            except Exception:
                time.sleep(0.1)
        assert html and "536,870,912" in html, "studio index html did not load"

        with urllib.request.urlopen(base + "/api/synth-demo", timeout=30) as r:
            res = json.loads(r.read().decode("utf-8"))
        assert res.get("ok") is True

        with urllib.request.urlopen(base + "/api/telemetry", timeout=5) as r:
            tel = json.loads(r.read().decode("utf-8"))
        assert tel["done_frames"] >= 4
        assert tel["patterns_evaluated_total"] >= 65536
        assert tel["has_src_thumb"] == 1 and tel["has_vec_thumb"] == 1 and tel["has_heatmap_thumb"] == 1

        for kind in ("src", "vec", "heat"):
            with urllib.request.urlopen(f"{base}/api/thumb/{kind}.bmp", timeout=5) as r:
                bmp = r.read()
            assert bmp[:2] == b"BM" and len(bmp) == 54 + 160 * 90 * 3
            assert any(b != 0 for b in bmp[54:]), f"{kind}.bmp is completely blank"

        print(
            f"[PASS] 4b: live visual-progress studio served 3x 160x90 rgb canvases & "
            f"{tel['patterns_evaluated_total']:,} evaluated math patterns"
        )
    finally:
        proc.terminate()
        try:
            proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            proc.kill()


def test_4c_wasm_visual_progress_and_web_studio():
    wasm_path = NBV_DIR / "web" / "neobyterv.wasm"
    player_html = (NBV_DIR / "web" / "player.html").read_text()
    assert wasm_path.is_file() and wasm_path.read_bytes()[:8] == b"\x00asm\x01\x00\x00\x00"
    assert "heatmapCanvas" in player_html and "vecPredCanvas" in player_html
    assert "536,870,912" in player_html

    js_probe = (
        "const fs = require('fs');"
        "const NBV = require('./web/neobyterv.js');"
        "(async () => {"
        "  const c = await NBV.NeoByterVCodec.load(fs.readFileSync('./web/neobyterv.wasm'));"
        "  const W = 96, H = 64, NF = 3;"
        "  const raw = new Uint8Array(W * H * 4 * NF);"
        "  for (let i = 0; i < raw.length; i += 4) {"
        "    raw[i] = (i * 3) & 255; raw[i+1] = (i * 5) & 255; raw[i+2] = 140; raw[i+3] = 255;"
        "  }"
        "  const nbv = c.encodeRgbaFrames(raw, W, H, NF, { fpsNum: 24, fpsDen: 1, gopSize: 3, level: 6 });"
        "  const vp = c.lastVisualProgress();"
        "  if (!vp || vp.patternsEvaluatedTotal < 65536) process.exit(2);"
        "  const s = c.openArchive(nbv);"
        "  const d0 = s.decodeFrameRgba(0);"
        "  for (let i = 0; i < W * H * 4; i++) { if (d0[i] !== raw[i]) process.exit(3); }"
        "  s.close();"
        "  console.log('WASM_VP_PATTERNS=' + vp.patternsEvaluatedTotal);"
        "})().catch(e => { console.error(e); process.exit(1); });"
    )
    r = run_cmd(["node", "-e", js_probe], cwd=NBV_DIR)
    assert "WASM_VP_PATTERNS=" in r.stdout
    print(f"[PASS] 4c: wasm 536.87m-manifold studio & node verification ({r.stdout.strip()})")


if __name__ == "__main__":
    test_4a_cross_platform_gui_binaries()
    test_4b_live_linux_visual_progress_studio_telemetry_and_thumbnails()
    test_4c_wasm_visual_progress_and_web_studio()
