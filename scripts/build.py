# Copyright (c) 2026 Justin Wallace
# build.py - Build script

import os
import subprocess
import shutil
import sys

def run_cmd(cmd):
	try:
		subprocess.run(
			cmd.strip(), 
			check=True,
			shell=True
		)
	except FileNotFoundError as e:
		print(f"File not found ({e})")
		sys.exit(1)
	except subprocess.CalledProcessError as e:
		print(f"Something went wrong ({e})")
		sys.exit(1)

def rm_path(path):
	if os.path.exists(path):
		shutil.rmtree(path)

	os.mkdir(path)

def rm_path_all():
	build_path = "build"
	bin_path = "bin"

	rm_path(build_path)
	rm_path(bin_path)

if __name__ == '__main__':
	rm_path_all()
	
	run_cmd("cmake build -S . -B build -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -G Ninja")