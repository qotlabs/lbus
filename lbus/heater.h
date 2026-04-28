// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

namespace lbus
{

class Heater: public Device
{
public:
#	pragma pack(1)
	struct Settings	// Offset 0x00U
	{
		int32_t tempSet;		///< Temperature setting (* 0.01 deg)
		uint8_t fit;			///< Sensor characteristic approximation (1 - linear, 2 - Steinhart-Hart)
		int16_t pointTemp0;		///< Reference temperature of linear sensor (* 1.0 deg)
		uint32_t pointRes0;		///< Reference resistance of linear sensor (* 0.1 Ohm)
		int32_t pointSlope;		///< Slope of linear sensor characteristic (* 1e-6 1/deg)
		int16_t pointTemp1;		///< Temperature at point 1 of termistor characteristic (* 1 deg)
		uint32_t pointRes1;		///< Resistance at point 1 of termistor characteristic (* 0.1 Ohm)
		int16_t pointTemp2;		///< Point 2 temperature
		uint32_t pointRes2;		///< Point 2 resistance
		int16_t pointTemp3;		///< Point 3 temperature
		uint32_t pointRes3;		///< Point 3 resistance
		int8_t negative;		///< Negative polarity of feedback
		int16_t gain;			///< Gain (* 0.01 V/deg)
		uint32_t tau1;			///< tau1 (* 0.01 s)
		uint32_t tau2;			///< tau2 (* 0.01 s)
		uint16_t softSwitch;	///< Time of soft switch (* 1 s)
		uint16_t uPwr;			///< Power voltage (* 0.1 V)
		int16_t uActMfs;		///< Full scale of output voltage < 0 (* 0.1 V)
		int16_t uActPfs;		///< Full scale of output voltage > 0 (* 0.1 V)
		int16_t tempSetMin;		///< Minimal temperature setting (* 1.0 deg)
		int16_t tempSetMax;		///< Maximal temperature setting (* 1.0 deg)
		int16_t tempMin;		///< Minimal allowable temperature (* 1.0 deg)
		int16_t tempMax;		///< Maximal allowable temperature (* 1.0 deg)
		uint16_t tempDev;		///< Allowable temperature deviation (absolute value) (* 0.1 deg)
	};

	struct Status	// Offset 0x100U
	{
		uint8_t state;			///< On read: state, on write: 0 - off, 1 - on
		uint32_t resistance;	///< Sensor resistance
		int32_t temperature;	///< Sensor temperature (* 0.01 deg)
		int16_t uAct;			///< Voltage on Peltier element
		uint16_t uPwr;			///< Power on Peltier element (* 0.1 V)
	};
#	pragma pack()

	enum Fit: uint8_t
	{
		linear = 1,			///< Linear sensor characteristic fit
		steinhartHart = 2,	///< Steinhart - Hart sensor characteristic fit
	};
	enum State: uint8_t
	{
		suspended = 0,	///< Turned off
		startup = 1,	///< PWM DAC is turning on
		rampon = 2,		///< Smooth turn on
		active = 3,		///< Active
		reached = 4,	///< Temperature reached its setting
	};

	bool synchronous = true;	///< Whether functions like setTemperature() are synchronous
	unsigned checkTime = 100;	///< Time in ms for state check in turnOn()
	unsigned timeout = 0;		///< Timeout for wait() in seconds (0 = infinity)

	using Device::Device;

	std::set<PID> getAllowedPids() const override { return {6}; }
	void readSettings(Settings &s) const { read(&s, 0, 0x00U); }
	Settings readSettings() const { Settings s; readSettings(s); return s; }
	void writeSettings(const Settings &s) {	write(&s, 0, 0x00U); }
	void getStatus(Status &s) const { read(&s, 0, 0x100U); }
	Status getStatus() const { Status s; getStatus(s); return s; }
	State getState() const;

	void turnOn(bool on = true);
	void turnOff() { turnOn(false); }
	bool isOn() const { return getState() != suspended; }
	bool isReached() const { return getState() == reached; }

	/// Return actual temperature from sensor in degrees.
	double getTemperatureActual() const;

	/// Return specified temperature in degrees.
	double getTemperatureSpecified() const;

	void setTemperature(double tempDeg);

	/**
	 * @brief Wait until `state == reached` or suspended for maximum time
	 * specified by `timeoutSec`.
	 * @param timeoutSec - timeout in seconds. If `timeoutSec == 0` then wait
	 * forever.
	 * @return Current heater state.
	 */
	State wait() const;

	static constexpr Settings defaultSettings() noexcept { Settings s{}; defaultSettings(s); return s; }
	static constexpr void defaultSettings(Settings &s) noexcept
	{
		s.tempSet = 2500;
		s.fit = steinhartHart;
		s.pointTemp1 = 0;
		s.pointRes1 = 326500;
		s.pointTemp2 = 25;
		s.pointRes2 = 100000;
		s.pointTemp3 = 50;
		s.pointRes3 = 36030;
		s.negative = 1;
		s.gain = 100;
		s.tau1 = 43000;
		s.tau2 = 500;
		s.softSwitch = 200;
		s.uPwr = 120;
		s.uActMfs = 0;
		s.uActPfs = 100;
		s.tempSetMin = 18;
		s.tempSetMax = 40;
		s.tempMin = 15;
		s.tempMax = 45;
		s.tempDev = 1;
	}

protected:
	AddressField addressField() const noexcept override { return {true, 0, sizeof(Settings)}; }
};

} // namespace lbus
