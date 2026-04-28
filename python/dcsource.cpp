// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/dcsource.h>

using namespace lbus;

void bindDCSource(py::module &m)
{
	py::class_<DCSource, Device> dcsource(m, "DCSource");

	py::class_<DCSource::Settings>(dcsource, "Settings")
		.def(py::init<>())
		.def_readwrite("curr_set", &DCSource::Settings::currSet,
			"Current setting (* 0.1 mA)")
		.def_readwrite("curr_set_max", &DCSource::Settings::currSetMax,
			"Maximal current setting (* 1 mA)");

	py::class_<DCSource::Status>(dcsource, "Status")
		.def(py::init<>())
		.def_readwrite("state", &DCSource::Status::state,
			"On read: state, on write: 0 - off, 1 - on")
		.def_readwrite("i_lim", &DCSource::Status::iLim,
			"Current limit")
		.def_readwrite("cs_flags", &DCSource::Status::csFlags,
			"DC source flags")
		.def_readwrite("i_phd", &DCSource::Status::iPhd,
			"Photodiode current")
		.def_readwrite("hs_temp", &DCSource::Status::hsTemp,
			"Heat sink temperature")
		.def_readwrite("hs_flags", &DCSource::Status::hsFlags,
			"Heat sink flags");

	py::enum_<DCSource::State>(dcsource, "State")
		.value("off", DCSource::State::off)
		.value("on", DCSource::State::on)
		.export_values();

	dcsource
		.def_readwrite("check_time", &DCSource::checkTime,
			"Time in ms for state check in turn_on()")
		.def(py::init<>())
		.def("get_allowed_pids", &DCSource::getAllowedPids)
		.def("read_settings", py::overload_cast<>(&DCSource::readSettings, py::const_))
		.def("write_settings", &DCSource::writeSettings)
		.def("get_status", py::overload_cast<>(&DCSource::getStatus, py::const_))
		.def("get_state", &DCSource::getState)
		.def("is_on", &DCSource::isOn)
		.def("turn_on", &DCSource::turnOn, py::arg("on") = true)
		.def("turn_off", &DCSource::turnOff)
		.def("get_current", &DCSource::getCurrent, "Returns current in mA")
		.def("set_current", &DCSource::setCurrent);
}
