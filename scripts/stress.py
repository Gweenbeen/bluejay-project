# Copyright (c) 2026 Justin Wallace
# stress.py - Stress test

from pathlib import Path
import sys

count = int(sys.argv[1])

with Path("stress.bj").open("w") as f:
    f.write("module stress;\n")
    f.write("func main(void) -> int\n{\n")

    for i in range(count):
        f.write(f"\tint variable_{i} := {i};\n")

    f.write("\treturn 0;\n}\n")
