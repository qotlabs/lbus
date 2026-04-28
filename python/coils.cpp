// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include "array.h"
#include <lbus/coils.h>

using namespace lbus;

void bindCoils(py::module &m)
{
	py::class_<Coils, Device> coils(m, "Coils");

	class_<Coils::Settings>(coils, "Settings")
		.def(py::init<>())
		.def_array("curr_set", &Coils::Settings::currSet,
			"Current setting (* 1 mA)")
		.def_readwrite("curr_set_max", &Coils::Settings::currSetMax,
			"Maximal current setting (* 1 mA)");

	class_<Coils::Calibration>(coils, "Calibration")
		.def(py::init<>())
		.def_array("slope", &Coils::Calibration::slope)
		.def_array("offset", &Coils::Calibration::offset);

	coils
		.def(py::init<>())
		.def("get_allowed_pids", &Coils::getAllowedPids)
		.def("read_settings", py::overload_cast<>(&Coils::readSettings, py::const_))
		.def("write_settings", &Coils::writeSettings)
		.def("get_calibration", py::overload_cast<>(&Coils::getCalibration, py::const_))
		.def("set_calibration", &Coils::setCalibration)
		.def("get_current", &Coils::getCurrent)
		.def("get_currents", [](const Coils &coils) {
			std::array<Coils::Current, 4> mA;
			coils.getCurrents(mA.data());
			return mA;
		})
		.def("set_current", &Coils::setCurrent)
		.def("set_currents", [](Coils &coils, const std::array<Coils::Current, 4> &mA)
			{ coils.setCurrents(mA.data()); })
		.def("get_max_current", &Coils::getMaxCurrent)
		.def("set_max_current", &Coils::setMaxCurrent)
		.def("save_to_flash", &Coils::saveToFlash)
		.def_property_readonly_static("default_calibration", [](py::object)
			{ return Coils::defaultCalibration(); });
}
