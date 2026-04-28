// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include "main.h"
#include <lbus/channel_device.h>
#include <string>

template<typename Derived>
auto bindChannelDevice(py::module &m, const char *name)
{
	using namespace	lbus;

	// Bind base class
	using Base = typename Derived::Base;
	using Channel = typename Base::Channel;
	std::string baseName = "Base";
	baseName += name;
	py::class_<Base, Device> base(m, baseName.c_str());
	base
		.def(py::init<>())
		.def("get_channel_num", &Base::getChannelNum)
		.def("read_settings",
			 py::overload_cast<>(&Base::readSettings, py::const_))
		.def("write_settings", &Base::writeSettings, py::arg("s"))
		.def("get_channel",
			 py::overload_cast<unsigned>(&Base::getChannel, py::const_),
			 py::arg("channel_id"))
		.def("set_channel", &Base::setChannel,
			 py::arg("channel_id"), py::arg("params"))
		.def("get_channels",
			 py::overload_cast<>(&Base::getChannels, py::const_))
		.def("set_channels",
			 py::overload_cast<const std::vector<Channel>&>(&Base::setChannels),
			 py::arg("params"));

	// Bind derived class
	py::class_<Derived, Base> derived(m, name);
	derived
		.def(py::init<>());
	return derived;
}
