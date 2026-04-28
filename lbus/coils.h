// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

namespace lbus
{

class Coils: public Device
{
public:
#	pragma pack(1)
	struct Settings	// Page 0, offset 0x00U
	{
		int16_t currSet[4];	///< Current setting (* 1 mA)
		int16_t currSetMax;	///< Maximal current setting (* 1 mA)
	};

	/**
	 * @brief Current calibration parameters.
	 *
	 * The current on DAC is `I = currSet*slope/1000 + offset`.
	 */
	struct Calibration	// Page 0, offset 0x200U
	{
		int16_t slope[4];
		int16_t offset[4];
	};
#	pragma pack()

	using Current = int16_t; ///< Value of current in mA

	using Device::Device;
	std::set<PID> getAllowedPids() const override { return {8}; }
	void readSettings(Settings &s) const { read(&s, 0, 0x00U); }
	Settings readSettings() const { Settings s; readSettings(s); return s; }
	void writeSettings(const Settings &s) { write(&s, 0, 0x00U); }
	void getCalibration(Calibration &c) const { read(&c, 0, 0x200U); }
	Calibration getCalibration() const { Calibration c; getCalibration(c); return c; }
	void setCalibration(const Calibration &c) { write(&c, 0, 0x200U); }
	Current getCurrent(unsigned channel) const;
	void getCurrents(Current mA[4]) const;
	void getCurrents(Current &mA0, Current &mA1, Current &mA2, Current &mA3) const;
	void setCurrent(unsigned channel, Current mA);
	void setCurrents(const Current mA[4]);
	void setCurrents(Current mA0, Current mA1, Current mA2, Current mA3);
	Current getMaxCurrent() const;
	void setMaxCurrent(Current mA);

	/**
	 * @brief Save calibration and LBUS address to device flash memory.
	 */
	void saveToFlash();

	static constexpr Calibration defaultCalibration() noexcept
	{
		Calibration c{};
		defaultCalibration(c);
		return c;
	}
	static constexpr void defaultCalibration(Calibration &c) noexcept
	{
		c.slope[0] = 620;
		c.slope[1] = 620;
		c.slope[2] = 620;
		c.slope[3] = 620;
		c.offset[0] = 2000;
		c.offset[1] = 2000;
		c.offset[2] = 2000;
		c.offset[3] = 2000;
	}

protected:
	AddressField addressField() const noexcept override { return {true, 0, 0x0BU}; }
};

} // namespace lbus
