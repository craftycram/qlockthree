"""Builds firmware-complete.bin next to firmware.bin.

It contains bootloader, partition table and firmware in one file, for flashing a new
board over USB at address 0x0. The offsets differ per chip, so they are taken from
PlatformIO instead of being written down here.
"""
Import("env")


def merge(source, target, env):
    images = [*env.get("FLASH_EXTRA_IMAGES", []), ("$ESP32_APP_OFFSET", "$BUILD_DIR/${PROGNAME}.bin")]
    return env.Execute(
        " ".join(
            [
                '"$PYTHONEXE" "$OBJCOPY" --chip',
                env.BoardConfig().get("build.mcu"),
                'merge_bin -o "$BUILD_DIR/${PROGNAME}-complete.bin"',
                *(f'{offset} "{path}"' for offset, path in images),
            ]
        )
    )


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", merge)
