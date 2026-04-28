// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "motors.h"

#include <thread>
#include <chrono>
#include <cmath>

using namespace lbus;

#define _MOTOR_NUM_GUARD \
	if(motor > 1) \
		throw Exception(std::string("Motors::") + __func__ + ": invalid motor number = " + \
						std::to_string(motor) + " is given");

void Motors::readSettings(unsigned motor, Settings &s) const
{
	_MOTOR_NUM_GUARD
	read(&s, 0, 0x100U*motor);
}

void Motors::writeSettings(unsigned motor, const Settings &s)
{
	_MOTOR_NUM_GUARD
	write(&s, 0, 0x100U*motor);
}

void Motors::init(unsigned motor)
{
	_MOTOR_NUM_GUARD
	const uint8_t i = 1;
	write(&i, 0, 0x100U*motor + offsetof(Settings, status));
	if(synchronous)
		wait(motor);
}

void Motors::init()
{
	const uint8_t i = 1;
	write(&i, 0, offsetof(Settings, status));
	write(&i, 0, 0x100U + offsetof(Settings, status));
	if(synchronous)
		wait();
}

Motors::Status Motors::wait(unsigned motor) const
{
	_MOTOR_NUM_GUARD
	Status s;
	do
		switch(s = getStatus(motor))
		{
		case noinit:
			throw Exception("Motors::wait: cannot wait for ready, because status = noinit");
			break;
		case initError:
			throw Exception("Motors::wait: cannot wait for ready, because status = initError");
			break;
		case moving: case initing:
			std::this_thread::sleep_for(std::chrono::milliseconds(checkTime));
			break;
		case ready:
			break;
		}
	while(s != ready);
	return s;
}

Motors::Status Motors::getStatus(unsigned motor) const
{
	_MOTOR_NUM_GUARD
	Status s;
	read(&s, 0, 0x100U*motor + offsetof(Settings, status));
	return s;
}

void Motors::move(unsigned motor, double deg)
{
	_MOTOR_NUM_GUARD
	deg = std::fmod(deg, 360);
	int16_t angleInt = std::lround(10.*deg);
	write(&angleInt, 0, 0x100U*motor + offsetof(Settings, angle));
	if(synchronous)
		wait(motor);
}

void Motors::move2(double deg1, double deg2)
{
	deg1 = std::fmod(deg1, 360);
	deg2 = std::fmod(deg2, 360);
	int16_t angleInt = std::lround(10.*deg1);
	write(&angleInt, 0, offsetof(Settings, angle));
	angleInt = std::lround(10.*deg2);
	write(&angleInt, 0, 0x100U + offsetof(Settings, angle));
	if(synchronous)
		wait();
}

double Motors::getZero(unsigned motor) const
{
	_MOTOR_NUM_GUARD
	int16_t angleInt;
	read(&angleInt, 0, 0x100U*motor + offsetof(Settings, zero));
	return angleInt/10.;
}

void Motors::setZero(unsigned motor, double deg)
{
	_MOTOR_NUM_GUARD
	deg = std::fmod(deg, 360);
	int16_t angleInt = std::lround(10.*deg);
	write(&angleInt, 0, 0x100U*motor + offsetof(Settings, zero));
}

double Motors::getAngle(unsigned motor) const
{
	_MOTOR_NUM_GUARD
	int16_t angleInt;
	read(&angleInt, 0, 0x100U*motor + offsetof(Settings, angle));
	return static_cast<double>(angleInt)/10.;
}

Motors::Trajectory Motors::getTrajectory(unsigned motor) const
{
	_MOTOR_NUM_GUARD
	Trajectory t;
	read(&t, 0, 0x100U*motor + offsetof(Settings, trajectory));
	return t;
}

void Motors::setTrajectory(unsigned motor, Trajectory t)
{
	_MOTOR_NUM_GUARD
	if(!(t == unidir || t == shortest))
		throw Exception("Motors::setTrajectory: invalid trajectory = " +
						std::to_string(t) + "is given");
	write(&t, 0, 0x100U*motor + offsetof(Settings, trajectory));
}
