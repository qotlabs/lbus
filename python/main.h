// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

void bindLbus(py::module &m);
void bindDevice(py::module &m);
void bindCoils(py::module &m);
void bindCorrelator(py::module &m);
void bindCounters(py::module &m);
void bindDCSource(py::module &m);
void bindHeater(py::module &m);
void bindMagneto(py::module &m);
void bindMotors(py::module &m);
void bindPhotonGenerator(py::module &m);
void bindPinDiode(py::module &m);
void bindPockelsSwitch(py::module &m);
void bindRegulator(py::module &m);
void bindQuadrantDiode(py::module &m);

/**
 * @brief Helper macro that defines a pair getter/setter for a given struct and
 * its field.
 *
 * This macro is useful in `py::class_::def_property`, when binding bitfields,
 * hence its name. We cannot simply use `def_readwrite` for this case, because
 * no address of a bitfield exists.
 */
#define BITFIELD(Struct, field)													\
	[](const Struct &s) { return s.field; },									\
	[](Struct &s, decltype(Struct::field) val) { s.field = val; }
