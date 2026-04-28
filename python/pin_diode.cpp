// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>
// SPDX-FileContributor: Ivan Bobrov

#include "main.h"
#include <lbus/pin_diode.h>

using namespace lbus;

void bindPinDiode(py::module &m)
{
	py::class_<PinDiode, Device> pinDiode(m, "PinDiode");

	using Intensity = PinDiode::Intensity;
	py::class_<Intensity>(pinDiode, "Intensity")
		.def(py::init<>())
		.def_readwrite("current", &Intensity::current,
			"Current intensity")
		.def_readwrite("avg01", &Intensity::avg01,
			"Intensity averaged over 0.1 sec")
		.def_readwrite("avg1", &Intensity::avg1,
			"Intensity averaged over 1 sec")
		.def_readwrite("avg10", &Intensity::avg10,
			"Intensity averaged over 10 sec")
		.def_readwrite("range", &Intensity::range,
			"Current range");

	py::class_<PinDiode::Settings>(pinDiode, "Settings")
		.def(py::init<>())
		.def_readwrite("range", &PinDiode::Settings::range, "Specified range");

	py::enum_<PinDiode::Range>(pinDiode, "Range")
		.value("automatic", PinDiode::Range::automatic, "Select range automatically")
		.value("full", PinDiode::Range::full, "Full range = 1101.10 uA")
		.value("uA207", PinDiode::Range::uA207, "Range = 207.35 uA")
		.value("uA43", PinDiode::Range::uA43, "Range = 43.1 uA")
		.value("uA6", PinDiode::Range::uA6, "Range = 5.9529 uA")
		.value("uA1", PinDiode::Range::uA1, "Range = 1.10108 uA")
		.export_values();

	pinDiode
		.def(py::init<>())
		.def_readwrite("scale", &PinDiode::scale, "Scale factor in mW/au")
		.def("get_allowed_pids", &PinDiode::getAllowedPids)
		.def("get_intensity", py::overload_cast<>(&PinDiode::getIntensity, py::const_),
			"Measure intensity")
		.def("get_range_actual", &PinDiode::getRangeActual, "Return actual diode range")
		.def("get_range_specified", &PinDiode::getRangeSpecified, "Return specified range")
		.def("set_range", &PinDiode::setRange, "Specify new range");
}
