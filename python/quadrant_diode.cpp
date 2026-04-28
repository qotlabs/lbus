// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>
// SPDX-FileContributor: Ivan Bobrov

#include "main.h"
#include <lbus/quadrant_diode.h>

using namespace lbus;

void bindQuadrantDiode(py::module &m)
{
	py::class_<QuadrantDiode, PinDiode> diode(m, "QuadrantDiode");

	using Difference = QuadrantDiode::Difference;
	py::class_<Difference>(diode, "Difference")
		.def(py::init<>())
		.def_readwrite("current", &Difference::current,
			"Current diffirential intensity")
		.def_readwrite("avg01", &Difference::avg01,
			"Diffirential intensity averaged over 0.1 sec")
		.def_readwrite("avg1", &Difference::avg1,
			"Differential intensity averaged over 1 sec")
		.def_readwrite("avg10", &Difference::avg10,
			"Differential intensity averaged over 10 sec");

	diode
		.def(py::init<>())
		.def_readwrite("rotate90", &QuadrantDiode::rotate90,
			"Whether to swap X and Y channels")
		.def("get_allowed_pids", &QuadrantDiode::getAllowedPids)
		.def("get_difference", py::overload_cast<bool>(&QuadrantDiode::getDifference, py::const_),
			 py::arg("vertical"), "Measure differential intensity")
		.def("get_difference_x", py::overload_cast<>(&QuadrantDiode::getDifferenceX, py::const_),
			"Measure differential intensity over X channel")
		.def("get_difference_y", py::overload_cast<>(&QuadrantDiode::getDifferenceY, py::const_),
			"Measure differential intensity over Y channel");
}
