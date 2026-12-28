#!/usr/bin/env python3
# builds cross-platform neobyterv visual-progress studio guis:
#   - windows win32 .exe (x86_64, arm64, x86, subsystem=windows)
#   - macos universal2 (arm64 + x86_64, 16 kib aligned) neobyterv.app cocoa bundle
#   - linux native visual-progress studio binary
#   - web/neobyterv.wasm 536.87m-equation webassembly reactor

import os
import shutil
import struct
import subprocess
import tempfile

NBV_ROOT = "/home/nate/neobyterv"
ZIG = "/mnt/n/scratch/zig-linux-aarch64-0.13.0/zig"
SCRATCH = "/mnt/n/scratch"


def run(cmd):
    env = os.environ.copy()
    env["TMPDIR"] = SCRATCH
    env["ZIG_GLOBAL_CACHE_DIR"] = f"{SCRATCH}/zig_cache"
    env["ZIG_LOCAL_CACHE_DIR"] = f"{SCRATCH}/zig_local_cache"
    p = subprocess.run(cmd, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if p.returncode != 0:
        raise RuntimeError(f"build failed ({p.returncode}): {' '.join(cmd)}\n{p.stdout}\n{p.stderr}")


def make_universal2(x64_path, arm64_path, out_path):
    d_x64 = open(x64_path, "rb").read()
    d_arm = open(arm64_path, "rb").read()
    align_bits = 14  # 16,384-byte slice alignment required by apple silicon arm64 macos
    align = 1 << align_bits
    off1 = align
    off2 = ((off1 + len(d_x64) + align - 1) // align) * align

    hdr = struct.pack(">II", 0xCAFEBABE, 2)
    hdr += struct.pack(">iiIII", 0x01000007, 3, off1, len(d_x64), align_bits)
    hdr += struct.pack(">iiIII", 0x0100000C, 0, off2, len(d_arm), align_bits)

    with open(out_path, "wb") as f:
        f.write(hdr)
        f.write(b"\x00" * (off1 - len(hdr)))
        f.write(d_x64)
        f.write(b"\x00" * (off2 - (off1 + len(d_x64))))
        f.write(d_arm)
    os.chmod(out_path, 0o755)


def main():
    os.makedirs(f"{NBV_ROOT}/bin", exist_ok=True)
    os.makedirs(f"{NBV_ROOT}/web", exist_ok=True)
    gui_src = f"{NBV_ROOT}/neobyterv_gui.c"
    core_src = f"{NBV_ROOT}/neobyterv.c"

    # 1. native linux studio gui
    linux_out = f"{NBV_ROOT}/bin/neobyterv-gui-linux-arm64"
    print(f"[build] linux studio gui -> {linux_out}", flush=True)
    run([
        "gcc", "-O3", "-s", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
        "-Werror=frame-larger-than=32768", "-Wno-unused-function",
        "-pthread", gui_src, "-o", linux_out, "-lm"
    ])

    # 2. windows win32 gdi 3-canvas studio (.exe: x86_64, arm64, x86)
    win_targets = [
        ("x86_64-windows-gnu", f"{NBV_ROOT}/bin/neobyterv-gui-windows-x86_64.exe", ["-Wl,--stack,16777216"]),
        ("aarch64-windows-gnu", f"{NBV_ROOT}/bin/neobyterv-gui-windows-arm64.exe", ["-Wl,--stack,16777216"]),
        ("x86-windows-gnu", f"{NBV_ROOT}/bin/neobyterv-gui-windows-x86.exe", ["-Wl,--stack,8388608"]),
    ]
    for target, out_exe, extra_ld in win_targets:
        print(f"[build] windows studio gui -> {out_exe}", flush=True)
        run([
            ZIG, "cc", "-target", target, "-O3", "-s",
            "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-Wno-unused-function",
            gui_src, "-Wl,--subsystem,windows", *extra_ld,
            "-luser32", "-lgdi32", "-lcomctl32", "-lcomdlg32", "-lshell32",
            "-o", out_exe,
        ])
        for ext in (".pdb", ".ilk"):
            p = out_exe[:-4] + ext
            if os.path.exists(p):
                os.remove(p)

    # 3. macos cocoa appkit universal2 studio (neobyterv.app)
    with tempfile.TemporaryDirectory(dir=SCRATCH) as td:
        m_x64 = f"{td}/nbv_gui_x64"
        m_arm = f"{td}/nbv_gui_arm64"
        for target, out_m in [("x86_64-macos", m_x64), ("aarch64-macos", m_arm)]:
            print(f"[build] macos cocoa studio slice ({target})...", flush=True)
            run([
                ZIG, "cc", "-target", target, "-O3",
                "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-Wno-unused-function",
                "-Wl,-stack_size,0x1000000", gui_src, "-pthread", "-lm",
                "-o", out_m,
            ])

        app_dir = f"{NBV_ROOT}/gui/macos/NeobyterV.app/Contents"
        os.makedirs(f"{app_dir}/MacOS", exist_ok=True)
        os.makedirs(f"{app_dir}/Resources", exist_ok=True)
        uni_app_bin = f"{app_dir}/MacOS/NeobyterV"
        make_universal2(m_x64, m_arm, uni_app_bin)
        shutil.copy2(uni_app_bin, f"{NBV_ROOT}/bin/neobyterv-gui-macos-universal")

        plist = """<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleName</key><string>NeobyterV</string>
  <key>CFBundleDisplayName</key><string>NeobyterV Visual-Progress Vector Studio</string>
  <key>CFBundleIdentifier</key><string>com.neobyter.neobyterv-studio</string>
  <key>CFBundleVersion</key><string>1.2.0</string>
  <key>CFBundleShortVersionString</key><string>1.2.0</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleExecutable</key><string>NeobyterV</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>CFBundleDocumentTypes</key>
  <array>
    <dict>
      <key>CFBundleTypeName</key><string>NeoByterV Lossless Vector Video (.nbv)</string>
      <key>CFBundleTypeRole</key><string>Viewer</string>
      <key>CFBundleTypeExtensions</key><array><string>nbv</string></array>
    </dict>
  </array>
</dict>
</plist>
"""
        with open(f"{app_dir}/Info.plist", "w", encoding="utf-8") as fp:
            fp.write(plist)

    # 4. webassembly 536.87m-manifold reactor (web/neobyterv.wasm)
    wasm_out = f"{NBV_ROOT}/web/neobyterv.wasm"
    print(f"[build] webassembly reactor -> {wasm_out}", flush=True)
    run([
        ZIG, "cc", "-target", "wasm32-wasi", "-DNBV_NO_MAIN=1", "-O3", "-s",
        "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-Wno-unused-function",
        "-mexec-model=reactor", "-Wl,--export-dynamic",
        core_src, "-o", wasm_out,
    ])
    print("[build] all neobyterv visual-progress studio guis & wasm reactor built!", flush=True)


if __name__ == "__main__":
    main()
