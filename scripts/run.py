# Copyright (c) 2026 Justin Wallace
# run.py - Build script

from build import run_cmd
from build import rm_path

if __name__ == "__main__":
	rm_path("bin")

	run_cmd("cmake --build build")
	run_cmd("start cmd /k bin\\bjc.exe -c content/test1.bj -o out.s")
	# run_cmd("start cmd /k bin\\bjc.exe -c content/stress.bj -o out.s")