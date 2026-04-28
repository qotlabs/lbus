// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

namespace lbus
{

class DCSource: public Device
{
public:
#	pragma pack(1)
	struct Settings	// Offset 0x00U
	{
		int16_t currSet;	///< Current setting (* 0.1 mA)
		int16_t currSetMax;	///< Maximal current setting (* 1 mA)
	};

	struct Status	// Offset 0x100U
	{
		uint8_t state;		///< On read: state, on write: 0 - off, 1 - on
		int16_t iLim;		///< Current limit
		uint8_t csFlags;	///< DC source flags
		int32_t iPhd;		///< Photodiode current
		int16_t hsTemp;		///< Heat sink temperature
		uint8_t hsFlags;	///< Heat sink flags
	};
#	pragma pack()

	enum State: uint8_t
	{
		off = 0,
		on = 1,
	};

	unsigned checkTime = 100;	///< Time in ms for state check in turnOn()

	std::set<PID> getAllowedPids() const override { return {7}; }
	void readSettings(Settings &s) const { read(&s, 0x00U, 0); }
	Settings readSettings() const { Settings s; readSettings(s); return s; }
	void writeSettings(const Settings &s) { write(&s, 0, 0x00U); }
	void getStatus(Status &s) const { read(&s, 0, 0x100U); }
	Status getStatus() const { Status s; getStatus(s); return s; }
	State getState() const;
	bool isOn() const { return getState() == on; }
	void turnOn(bool on = true);
	void turnOff() { turnOn(false); }

	/// Return current in mA.
	double getCurrent() const;

	void setCurrent(double mA);

protected:
	AddressField addressField() const noexcept override { return {true, 0, sizeof(Settings)}; }
};

} // namespace lbus
