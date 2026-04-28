// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/lbus.h>

using namespace lbus;

void bindLbus(py::module &m)
{
	py::class_<PacketHeader>(m, "PacketHeader")
		.def(py::init<>())
		.def_property("page", BITFIELD(PacketHeader, page), "Memory page")
		.def_property("error", BITFIELD(PacketHeader, error), "Error indicator")
		.def_property("write", BITFIELD(PacketHeader, write), "1 - write, 0 - read")
		.def_property("addr", BITFIELD(PacketHeader, addr), "Device address")
		.def_readwrite("offset", &PacketHeader::offset)
		.def_readwrite("length", &PacketHeader::length);

	py::class_<Lbus>(m, "Lbus")
		.def(py::init<>())
		.def(py::init<const std::string &>())
		.def_static("scan", py::overload_cast<>(&Lbus::scan))
		.def("open", &Lbus::open)
		.def("close", &Lbus::close)
		.def("read", [](const Lbus &bus, Address addr, Page page,
						Offset offset, Length length) {
			std::vector<char> v(length);
			bus.read(v.data(), addr, page, offset, length);
			return py::bytes(v.data(), length);
		})
		.def("write", [](const Lbus &bus, const py::bytes &data, Address addr,
						 Page page, Offset offset) {
			char *buffer;
			ssize_t length;
			if(PYBIND11_BYTES_AS_STRING_AND_SIZE(data.ptr(), &buffer, &length))
				py::pybind11_fail("Unable to extract bytes contents!");
			bus.write(buffer, addr, page, offset, length);
		})
		.def("get_bus_path", &Lbus::getBusPath)
		.def("is_opened", &Lbus::isOpened)
		.def_static("is_address_valid", &Lbus::isAddressValid);
}
