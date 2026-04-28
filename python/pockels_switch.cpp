// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include "channel_device.h"
#include <lbus/pockels_switch.h>

using namespace lbus;

void bindPockelsSwitch(py::module &m)
{
	auto pockelsSwitch = bindChannelDevice<PockelsSwitch>(m, "PockelsSwitch");

	using Settings = PockelsSwitch::Settings;
	py::class_<Settings>(pockelsSwitch, "Settings")
		.def(py::init<>())
		.def_readwrite("led", &Settings::led, "LED on/off (4 bits)")
		.def_readwrite("time_max", &Settings::timeMax, "Maximum time")
		.def_readwrite("freq_div", &Settings::freqDiv, "Frequency divisor");

	using Channel = PockelsSwitch::Channel;
	py::class_<Channel>(pockelsSwitch, "Channel")
		.def(py::init<>())
		.def_readwrite("delay_coarse", &Channel::delayCoarse, "Delay coarse")
		.def_readwrite("delay_fine", &Channel::delayFine, "Delay fine")
		.def_readwrite("input", &Channel::input, "Input signal");
}
