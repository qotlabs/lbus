// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include "channel_device.h"
#include <lbus/photon_generator.h>

using namespace lbus;

void bindPhotonGenerator(py::module &m)
{
	auto photonGenerator = bindChannelDevice<PhotonGenerator>(m, "PhotonGenerator");

	using Settings = PhotonGenerator::Settings;
	py::class_<Settings>(photonGenerator, "Settings")
		.def(py::init<>())
		.def_readwrite("led", &Settings::led, "LED on/off (bit 0)")
		.def_readwrite("behavior_control", &Settings::behaviorControl,
			"Configuration register")
		.def_property("double_freq", BITFIELD(Settings, doubleFreq),
			"Doubling-frequency mode on/off")
		.def_readwrite("series_length", &Settings::seriesLength, "Series length")
		.def_readwrite("earlier_time_corr", &Settings::earlierTimeCorr,
			"Earlier time correction");

	using Channel = PhotonGenerator::Channel;
	py::class_<Channel>(photonGenerator, "Channel")
		.def(py::init<>())
		.def_readwrite("delay_coarse", &Channel::delayCoarse, "Delay coarse")
		.def_readwrite("delay_fine", &Channel::delayFine, "Delay fine");
}
