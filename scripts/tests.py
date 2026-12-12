# Copyright (c) 2026 Justin Wallace
# build.py - Build script

from build import run_cmd
from build import rm_path

if __name__ == "__main__":
	rm_path("bin")

	run_cmd("cmake --build build")
	run_cmd("start cmd /k bin\\bjctest.exe")