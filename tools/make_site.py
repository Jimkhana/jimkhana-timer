#!/usr/bin/env python3
"""Assemble the browser installer site.

    tools/make_site.py <bins_dir> <out_dir> <version>

<bins_dir> holds one merged image per PlatformIO environment, named
<env>.bin (env = <board>-<sensor>, e.g. c3-beam). The script copies the
installer (web/) to the root of <out_dir>, puts each image under firmware/
with an ESP Web Tools manifest next to it, and writes firmware/index.json,
which the installer reads to offer only the combinations that were actually
built.
Served by GitHub Pages at install.jimkhana.com (custom domain in Settings > Pages).
SPDX-License-Identifier: MIT
"""
import json
import pathlib
import shutil
import sys

# PlatformIO board prefix -> chip family as ESP Web Tools names it.
CHIP = {"c3": "ESP32-C3", "tdisplay": "ESP32-S3"}


def main(bins_dir, out_dir, version):
    root = pathlib.Path(__file__).resolve().parent.parent
    bins, out = pathlib.Path(bins_dir), pathlib.Path(out_dir)
    if out.exists():
        shutil.rmtree(out)
    shutil.copytree(root / "web", out)
    fw = out / "firmware"
    fw.mkdir()

    builds = []
    for image in sorted(bins.glob("*.bin")):
        env = image.stem
        board, _, sensor = env.partition("-")
        if board not in CHIP or not sensor:
            sys.exit(f"{image.name}: expected <board>-<sensor>.bin with board in {sorted(CHIP)}")
        shutil.copy(image, fw / image.name)
        manifest = {
            "name": f"Jimkhana ({env})",
            "version": version,
            "new_install_prompt_erase": True,
            # The timer does not speak Improv Wi-Fi: do not wait for it.
            "new_install_improv_wait_time": 0,
            "builds": [{
                "chipFamily": CHIP[board],
                "parts": [{"path": image.name, "offset": 0}],
            }],
        }
        (fw / f"{env}.json").write_text(json.dumps(manifest, indent=2) + "\n")
        builds.append({"env": env, "board": board, "sensor": sensor,
                       "size": image.stat().st_size})

    if not builds:
        sys.exit(f"no .bin files in {bins}")
    (fw / "index.json").write_text(json.dumps(
        {"version": version, "builds": builds}, indent=2) + "\n")
    print(f"{len(builds)} builds, version {version}: "
          + ", ".join(b["env"] for b in builds))


if __name__ == "__main__":
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    main(*sys.argv[1:])
