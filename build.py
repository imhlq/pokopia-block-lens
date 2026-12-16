"""Build the Windows and Linux JADE for Pokopia package with Zig."""

import argparse
from pathlib import Path
import os
import platform
import shutil
import subprocess
import sys
import tomllib
import zipfile


HERE = Path(__file__).resolve().parent
OUTPUT = HERE / "build"
SDK = HERE / "vendor/modtopia"
SOURCES = ["mod.c", "block_target.c", "block_names.c", "block_status.c"]

TARGETS = {
    "windows-x64": ("x86_64-windows-gnu", "mod.dll", "overlay.c",
                    ["-luser32", "-lgdi32", "-lole32", "-luuid", "-lwindowscodecs", "-lmsimg32"]),
    "linux-x64": ("x86_64-linux-gnu.2.17", "mod.so", "overlay_linux.c", ["-lc", "-lm"]),
    "linux-arm64": ("aarch64-linux-gnu.2.17", "mod.so", "overlay_linux.c", ["-lc", "-lm"]),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--install", action="store_true", help="copy the package to Recompia's mods folder")
    parser.add_argument("--game-dir", type=Path, default=HERE.parent.parent,
                        help="Recompia folder containing tools/build/zig and mods")
    parser.add_argument("--zig", type=Path, help="path to a Zig executable")
    parser.add_argument("--all-platforms", action="store_true", help="build Windows and both Linux targets")
    args = parser.parse_args()
    game = args.game_dir.resolve()
    if args.all_platforms:
        platforms = TARGETS
    elif os.name == "nt" and platform.machine().lower() in ("amd64", "x86_64"):
        platforms = ("windows-x64",)
    elif sys.platform == "linux" and platform.machine() in ("x86_64", "aarch64"):
        platforms = ("linux-x64" if platform.machine() == "x86_64" else "linux-arm64",)
    else:
        parser.error("Use --all-platforms to cross-compile from this host")

    zig_name = "zig.exe" if os.name == "nt" else "zig"
    bundled_zig = game / "tools/build/zig" / zig_name
    if args.zig:
        zig = args.zig.resolve()
    elif platforms == ("windows-x64",) and bundled_zig.is_file():
        zig = bundled_zig
    else:
        zig = Path(shutil.which(zig_name) or zig_name).resolve()
    if not zig.is_file():
        parser.error(f"Zig not found at {zig}")

    OUTPUT.mkdir(exist_ok=True)
    env = dict(os.environ,
               ZIG_GLOBAL_CACHE_DIR=str(OUTPUT / "zig-global"),
               ZIG_LOCAL_CACHE_DIR=str(OUTPUT / "zig-local"))
    binaries = {}
    for target_platform in platforms:
        target, filename, overlay, libraries = TARGETS[target_platform]
        binary = OUTPUT / target_platform / filename
        binary.parent.mkdir(exist_ok=True)
        subprocess.run(
            [zig, "cc", "-target", target, "-std=c11", "-O2", "-s",
             "-Wall", "-Wextra", "-Werror", "-I", SDK / "sdk/include", "-shared",
             *SOURCES, overlay, *libraries, "-o", binary],
            cwd=HERE, env=env, check=True,
        )
        binaries[f"bin/{target_platform}/{filename}"] = binary

    manifest = HERE / "mod.toml"
    metadata = tomllib.loads(manifest.read_text(encoding="utf-8"))
    name = f"{metadata['id']}-{metadata['version']}.pkmod"
    package = OUTPUT / name
    with zipfile.ZipFile(package, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        archive.write(manifest, "mod.toml")
        for path, binary in binaries.items():
            archive.write(binary, path)
        archive.write(HERE / "README.md", "README.md")
        archive.write(HERE / "LICENSE", "licenses/JADE-for-Pokopia-LICENSE")
        archive.write(SDK / "LICENSE", "licenses/Modtopia-LICENSE")
    print(f"Built {package}")
    if args.install:
        destination = game / "mods" / name
        staged = destination.with_suffix(".tmp")
        shutil.copyfile(package, staged)
        staged.replace(destination)
        print(f"Installed {destination}")


if __name__ == "__main__":
    main()
