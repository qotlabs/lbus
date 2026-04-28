// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

namespace lbus
{

class Motors: public Device
{
public:
#	pragma pack(1)
	struct Settings
	{
		int16_t zero;		///< Zero position in 0.1 deg steps (-3600 ... 3600)
		int16_t angle;		///< Angle w.r.t. zero in 0.1 deg steps (-3600 ... 3600)
		uint8_t	trajectory;	///< 0 - shortest arc, 1 - single direction
		uint8_t status;		///< See enum Status (0 ... 4)
	};
#	pragma pack()

	enum Trajectory: uint8_t
	{
		shortest = 0,	///< Move along the shortest arc
		unidir = 1,		///< Move only in one direction
	};
	enum Status: uint8_t
	{
		noinit = 0,		///< Not initialized
		initing = 1,	///< Initialization in progress
		ready = 2,		///< Ready for moving
		moving = 3,		///< Motors are moving
		initError = 4,	///< Error while init
	};

	bool synchronous = true;	///< Whether functions like move() are synchronous
	unsigned checkTime = 100;	///< Time in ms for successive checks of status in wait()

	using Device::Device;
	std::set<PID> getAllowedPids() const override { return {2}; }
	void readSettings(unsigned motor, Settings &s) const;
	Settings readSettings(unsigned motor) const { Settings s; readSettings(motor, s); return s; }
	void writeSettings(unsigned motor, const Settings &s);
	void init(unsigned motor);
	void init();
	Status wait(unsigned motor) const;
	void wait() const { wait(0); wait(1); }
	bool isReady(unsigned motor) const { return getStatus(motor) == ready; }
	bool isReady() const { return isReady(0) && isReady(1); }
	Status getStatus(unsigned motor) const;
	void move(unsigned motor, double deg);
	void move2(double deg1, double deg2);

	/// Return zero position in degrees.
	double getZero(unsigned motor) const;

	void setZero(unsigned motor, double deg);

	/// Return current angle in degrees.
	double getAngle(unsigned motor) const;

	Trajectory getTrajectory(unsigned motor) const;
	void setTrajectory(unsigned motor, Trajectory t);
};

} // namespace lbus
