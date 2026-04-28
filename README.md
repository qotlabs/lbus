# LBUS

LBUS is an acronym for Laboratory BUS. This library provides API for interfacing with LBUS devices. The library has C++ version and Python bindings to it.

## C++ library
LBUS API depends on [Boost Property Tree](https://www.boost.org/doc/libs/latest/doc/html/property_tree.html) library for config support. On Ubuntu you can install it via APT:
```bash
sudo apt install libboost-dev
```

Configure cmake by executing the following command from the repository directory:
```bash
cmake -S . -B build
```
Then build LBUS libraries and DEB packages:
```bash
cmake --build ./build --target package
```
Now you can install DEB packages to your system:
```bash
cd ./build
sudo apt install ./liblbus_0.4.4_amd64.deb ./liblbus-dev_0.4.4_amd64.deb
```

## Python bindings

Before building LBUS Python module you should install [pybind11](https://pybind11.readthedocs.io/en/stable/) library. On Ubuntu you can install it via APT:
```bash
sudo apt install python3-pybind11
```

Ensure that C++ version of LBUS API is installed via `liblbus` and `liblbus-dev` packages. To build and install the Python bindings, execute the following command from the repository directory:
```bash
pip3 install ./python/
```

# License

Copyright © 2019-2026, [Quantum Optical Technologies Laboratories](https://www.qotlabs.org/en).

LBUS is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

LBUS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See COPYING and COPYING.LESSER for more details.