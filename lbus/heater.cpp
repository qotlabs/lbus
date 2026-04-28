// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "heater.h"

#include <chrono>
#include <thread>
#include <cmath>

using namespace lbus;

Heater::State Heater::getState() const
{
	State s;
	read(&s, 0, 0x100U + offsetof(Status, state));
	return s;
}

void Heater::turnOn(bool on)
{
	uint8_t cmd = on;
	write(&cmd, 0, 0x100U + offsetof(Status, state));
	std::this_thread::sleep_for(std::chrono::milliseconds(checkTime));
	State state = getState();
	if(on && state == suspended)
		throw Exception("Heater::turnOn: cannot turn on temperature controller"
						"(current state = 0 - suspended)");
	else if(!on && state != suspended)
		throw Exception("Heater::turnOn: cannot turn off temperature controller"
						"(current state = " + std::to_string(state) + ")");
}

double Heater::getTemperatureActual() const
{
	int32_t t;
	read(&t, 0, 0x100U + offsetof(Status, temperature));
	return 0.01*t;
}

double Heater::getTemperatureSpecified() const
{
	int32_t tempInt;
	read(&tempInt, 0, 0x00U + offsetof(Settings, tempSet));
	return 0.01*tempInt;
}

void Heater::setTemperature(double tempDeg)
{
	int32_t tempInt = std::lround(100.*tempDeg);
	write(&tempInt, 0, 0x00U + offsetof(Settings, tempSet));
	if(synchronous)
		wait();
}

Heater::State Heater::wait() const
{
	State s = State::active;
	for(unsigned t = 0; t < timeout || timeout == 0; t++)
	{
		s = getState();
		if(s == reached || s == suspended)
			break;
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	return s;
}
