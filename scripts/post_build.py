"""Runs after every build.

1. Fails if firmware.bin does not fit into the app partition. PlatformIO's own check
   counts about 70 KB too little, so it misses images that are too large for an update.
2. Builds firmware-complete.bin next to firmware.bin: bootloader, partition table and
   firmware in one file, for flashing a new board over USB at address 0x0. The offsets
   differ per chip, so they are taken from PlatformIO instead of being written down here.
"""
from os.path import getsize

Import("env")


def check_size(source, target, env):
    size = getsize(env.subst("$BUILD_DIR/${PROGNAME}.bin"))
    limit = int(env.BoardConfig().get("upload.maximum_size"))
    print(f"Image: {size} of {limit} bytes in the app partition, {limit - size} left")
    if size > limit:
        print("Error: the firmware does not fit into the app partition")
        return 1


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


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", [check_size, merge])
