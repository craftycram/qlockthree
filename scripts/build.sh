#!/bin/bash

# qlockthree build script, a shortcut for the common PlatformIO commands.
# Without BOARD, the board selected in platformio.ini (default_envs) is used.

set -e

cd "$(dirname "$0")/.."

COMMAND=${1:-build}
BOARD=$2

all_boards() {
    sed -n 's/^\[env:\(.*\)\].*/\1/p' boards.ini
}

# Pass "-e BOARD" only if a board was given
run() {
    pio run ${BOARD:+-e "$BOARD"} "$@"
}

case $COMMAND in
    build)
        run
        ;;

    upload)
        run -t upload
        ;;

    upload-wifi)
        run -t upload --upload-port "${3:-qlockthree.local}"
        ;;

    monitor)
        pio device monitor ${BOARD:+-e "$BOARD"}
        ;;

    upload-monitor | um)
        run -t upload -t monitor
        ;;

    clean)
        run -t clean
        ;;

    boards)
        all_boards
        ;;

    # Builds all boards and collects the files of a GitHub release in release/
    release)
        if [ -n "$2" ]; then
            echo "The version comes from CURRENT_VERSION in include/config.h, change it there." >&2
            exit 1
        fi
        VERSION=$(sed -n 's/^#define CURRENT_VERSION "\(.*\)".*/\1/p' include/config.h)

        pio run $(all_boards | sed 's/^/-e /')

        rm -rf release
        mkdir -p release/usb
        for board in $(all_boards); do
            # Clocks look for exactly this name when they update themselves (auto_updater.cpp)
            cp ".pio/build/$board/firmware.bin" "release/qlockthree-$board-$VERSION.bin"
            cp ".pio/build/$board/firmware-complete.bin" "release/usb/qlockthree-$board-$VERSION-complete.bin"
        done
        # One archive instead of a file per board: every release file makes the release
        # description longer, and clocks up to v1.1.0 load all of it into RAM.
        (cd release/usb && zip -q "../qlockthree-usb-images-$VERSION.zip" *.bin)
        rm -r release/usb
        ls -l release
        ;;

    help | -h | --help)
        cat <<EOF
Usage: $0 COMMAND [BOARD]

  build                Build firmware (default)
  upload               Build and upload over USB
  upload-wifi          Build and upload over WiFi ($0 upload-wifi [BOARD] [HOST])
  monitor              Open serial monitor
  upload-monitor (um)  Build, upload over USB and monitor
  clean                Clean build files
  boards               List all boards
  release              Build all boards and collect the release files in release/

Without BOARD, the board selected in platformio.ini is used.
EOF
        ;;

    *)
        echo "Unknown command: $COMMAND (see '$0 help')" >&2
        exit 1
        ;;
esac
