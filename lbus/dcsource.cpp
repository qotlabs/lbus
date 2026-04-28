// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "dcsource.h"

#include <chrono>
#include <thread>
#include <cmath>

using namespace lbus;

DCSource::State DCSource::getState() const
{
	State s;
	read(&s, 0, 0x100U + offsetof(Status, state));
	return s;
}

void DCSource::turnOn(bool on)
{
	uint8_t cmd = on;
	write(&cmd, 0, 0x100U);
	std::this_thread::sleep_for(std::chrono::milliseconds(checkTime));
	cmd = getState();
	if(cmd != on)
		throw Exception("DCSource::turnOn: cannot turn on/off controller"
						"(current state = " + std::to_string(cmd) + ")");
}

double DCSource::getCurrent() const
{
	int16_t currInt;
	read(&currInt, 0, 0x00U + offsetof(Settings, currSet));
	return 0.1*currInt;
}

void DCSource::setCurrent(double mA)
{
	int16_t currInt = std::lround(10.*mA);
	write(&currInt, 0, 0x00U + offsetof(Settings, currSet));
}
