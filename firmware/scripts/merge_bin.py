# Jimkhana: after each build, merge bootloader + partitions + boot_app0 + app
# into one image that is flashed at offset 0x0:
#   .pio/build/<env>/firmware-merged.bin
# The browser installer (web/) and GitHub releases ship this file, so a user
# needs nothing but a browser or `esptool.py write_flash 0x0 <file>`.
# SPDX-License-Identifier: MIT
Import("env")  # noqa: F821  (provided by PlatformIO/SCons)


def merge_bin(source, target, env):
    mcu = env.BoardConfig().get("build.mcu", "esp32")
    images = []
    for offset, path in env.get("FLASH_EXTRA_IMAGES", []):
        images += [offset, env.subst(path)]
    images += [env.subst("$ESP32_APP_OFFSET"), str(target[0])]
    out = env.subst("$BUILD_DIR/firmware-merged.bin")
    # "keep" leaves flash mode/frequency/size exactly as the build set them.
    cmd = [
        "$PYTHONEXE", "$OBJCOPY", "--chip", mcu, "merge_bin", "-o", out,
        "--flash_mode", "keep", "--flash_freq", "keep", "--flash_size", "keep",
    ] + images
    env.Execute(" ".join('"%s"' % a if " " in a else a for a in cmd))


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", merge_bin)  # noqa: F821
