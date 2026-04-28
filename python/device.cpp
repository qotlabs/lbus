// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/device.h>

using namespace lbus;

class DeviceWrapper: public Device
{
public:
	py::bytes _read(Page page, Offset offset, Length length) const
	{
		std::vector<char> v(length);
		Device::read(v.data(), page, offset, length);
		return py::bytes(v.data(), length);
	}

	void _write(const py::bytes &data, Page page, Offset offset) const
	{
		char *buffer;
		ssize_t length;
		if(PYBIND11_BYTES_AS_STRING_AND_SIZE(data.ptr(), &buffer, &length))
			py::pybind11_fail("Unable to extract bytes contents!");
		Device::write(buffer, page, offset, length);
	}
};

void bindDevice(py::module &m)
{
	py::class_<Device> device(m, "Device");

	using Info = Device::Info;
	py::class_<Info>(device, "Info")
		.def(py::init<>())
		.def_readwrite("lbus_rev", &Info::lbusRev,
			"LBUS version")
		.def_readwrite("vendor_id", &Info::vendorId,
			"Vendor identifier")
		.def_readwrite("product_id", &Info::productId,
		 	"Product identifier")
		.def_readwrite("serial", &Info::serial,
			"Serial number")
		.def_readwrite("revision", &Info::revision,
			"Software version")
		.def_readwrite("rev_minor", &Info::revMinor,
			"Minor compatible protocol version")
		.def_readwrite("rev_major", &Info::revMajor,
			"Major compatible protocol version");

	device
		.def_readonly_static("invalid_address", &Device::invalidAddress)
		.def_readonly_static("invalid_pid", &Device::invalidPid)
		.def_readonly_static("string_size", &Device::stringSize)
		.def(py::init<>())
		.def("open", &Device::open, py::arg("bus"), py::arg("addr"))
		.def("close", &Device::close)
		.def("is_opened", &Device::isOpened)
		.def("get_bus_path", &Device::getBusPath)
		.def("get_address", &Device::getAddress)
		.def("set_address", &Device::setAddress, py::arg("addr"))
		.def("get_info", py::overload_cast<>(&Device::getInfo, py::const_))
		.def("get_product_id", &Device::getProductId)
		.def("get_allowed_pids", &Device::getAllowedPids)
		.def("get_name", py::overload_cast<>(&Device::getName, py::const_))
		.def("get_description",
			py::overload_cast<>(&Device::getDescription, py::const_))
		.def("set_description",
			py::overload_cast<const std::string&>(&Device::setDescription),
			py::arg("str"))
		.def("get_brightness", &Device::getBrightness)
		.def("set_brightness", &Device::setBrightness, py::arg("b"))
		.def("_read", [](const Device &d, Page page, Offset offset, Length length) {
			return static_cast<const DeviceWrapper &>(d)._read(page, offset, length);
		}, py::arg("page"), py::arg("offset"), py::arg("length"))
			.def("_write", [](const Device &d, const py::bytes &data, Page page,
							  Offset offset) {
			static_cast<const DeviceWrapper &>(d)._write(data, page, offset);
		}, py::arg("data"), py::arg("page"), py::arg("offset"));
}
