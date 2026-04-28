#!/usr/bin/env python3

import subprocess
from pathlib import Path

from setuptools import Extension, setup
from setuptools.command.build_ext import build_ext

BUILD_TYPE = 'Release'


class BuildExt(build_ext):
    def build_extension(self, ext: Extension) -> None:
        cmake_src = Path(__file__).parent.parent.resolve()
        cmake_build = Path(self.build_temp).resolve()
        cmake_lib = Path(self.build_lib).resolve()

        subprocess.run(['cmake', '-S', cmake_src, '-B', cmake_build,
                        f'-DCMAKE_BUILD_TYPE={BUILD_TYPE}',
                        f'-DCMAKE_LIBRARY_OUTPUT_DIRECTORY={cmake_lib}'],
                       check=True)
        subprocess.run(['cmake', '--build', cmake_build, '--target', 'pylbus',
                        '--parallel', '8'], check=True)

setup(
    name = 'lbus',
    version = '0.4.3',
    author = 'Quantum Optical Technologies Laboratories',
    license = 'LGPL-3.0-or-later',
    description = 'Python bindings for C++ LBUS API library',
    ext_modules = [Extension('lbus', [])],
    cmdclass = {'build_ext': BuildExt}
)
