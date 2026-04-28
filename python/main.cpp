// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"

PYBIND11_MODULE(lbus, m)
{
	m.doc() = "LBUS API";
	bindLbus(m);
	bindDevice(m);
	bindCoils(m);
	bindCorrelator(m);
	bindCounters(m);
	bindDCSource(m);
	bindHeater(m);
	bindMagneto(m);
	bindMotors(m);
	bindPhotonGenerator(m);
	bindPinDiode(m);
	bindPockelsSwitch(m);
	bindRegulator(m);
	bindQuadrantDiode(m);
}
