"""Compresses the web interface (data/) before it is built into the firmware.

Saves about 30 KB of the 1.25 MB that fit into an over-the-air update. Browsers unpack
the files on their own. Edit the originals, the .gz files are generated.
"""
import gzip
from pathlib import Path

Import("env")

for name in env.GetProjectOption("board_build.embed_files").split():
    packed = Path(env.subst("$PROJECT_DIR"), name)
    data = gzip.compress(packed.with_suffix("").read_bytes(), 9, mtime=0)
    if not packed.exists() or packed.read_bytes() != data:
        packed.write_bytes(data)
