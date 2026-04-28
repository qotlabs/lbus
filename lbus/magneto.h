// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>
#include <optional>

namespace lbus
{

/**
 * @brief Magneto device.
 *
 * The magneto device has two parts: DC current source and 3-axis compass
 * (magnetometer) sensor. The device has several pluggable DC and compass
 * channels.
 */
class Magneto: public Device
{
public:
	/**
	 * @brief DC channel settings.
	 *
	 * In base mode, when `ttl0 == 0` and `ttl1 == 0`, the output current value
	 * is determined by the variable `currSet0`.
	 * When any TTL input is enabled (`ttl0 == 1` and/or `ttl1 == 1`),
	 * the output current is either `currSet0` or `currSet1` depending on
	 * TTL input. This mode allows fast switch between two preconfigured
	 * currents.
	 */
#	pragma pack(1)
	struct SettingsDC	// Page 0, offset 0x01U
	{
		union
		{
			uint8_t control;
			struct
			{
			uint8_t enabled	: 1; ///< Whether the channel is enabled.
			uint8_t ttl0	: 1; ///< Switch currents by TTL0 input.
			uint8_t ttl1	: 1; ///< Switch currents by TTL1 input.
			uint8_t			: 5;
			};
		};
		int16_t currSet0;	///< Current setting when TTL input is low (* 1 mA).
		int16_t currSet1;	///< Current setting when TTL input is high (* 1 mA).
		int16_t currSetMax;	///< Maximal current setting (* 1 mA).
		int16_t slope;		///< Calibration slope.
		int16_t offset;		///< Calibration offset.

		/// Save parameters into the given property tree.
		void toJson(PropertyTree &tree) const;

		/// Load parameters from the given property tree.
		void fromJson(const PropertyTree &tree);
	};
#	pragma pack(0)

	/// Magnetic field measurement range of the compass.
	enum Range: uint8_t
	{
		gs0_88 = 0,	///< Range = 0.88 gauss.
		gs1_3 = 1,	///< Range = 1.3 gauss.
		gs1_9 = 2,	///< Range = 1.9 gauss.
		gs2_5 = 3,	///< Range = 2.5 gauss.
		gs4_0 = 4,	///< Range = 4.0 gauss.
		gs4_7 = 5,	///< Range = 4.7 gauss.
		gs5_6 = 6,	///< Range = 5.6 gauss.
		gs8_1 = 7,	///< Range = 8.1 gauss.
	};

	/// Compass data acquisition rate.
	enum SampleRate: uint8_t
	{
		rate0_75Hz = 0,	///< Rate = 0.75 Hz.
		rate1_5Hz = 1,	///< Rate = 1.5 Hz.
		rate3Hz = 2,	///< Rate = 3.0 Hz.
		rate7_5Hz = 3,	///< Rate = 7.5 Hz.
		rate15Hz = 4,	///< Rate = 15 Hz.
		rate30Hz = 5,	///< Rate = 30 Hz.
		rate75Hz = 6,	///< Rate = 75 Hz.
	};

	/// Number of samples for averaging compass readouts.
	enum Average: uint8_t
	{
		avg1 = 0,	///< No average.
		avg2 = 1,	///< Average over 2 samples.
		avg4 = 2,	///< Average over 4 samples.
		avg8 = 3,	///< Average over 8 samples.
	};

	/// Constant current bias mode for calibrating compass.
	enum Bias: uint8_t
	{
		zero = 0,		///< Zero bias.
		positive = 1,	///< Fixed bias with positive polarity.
		negative = 2,	///< Fixed bias with negative polarity.
	};

	/// Compass channel settings.
#	pragma pack(1)
	struct SettingsCompass // Page 1, offset 0x01U
	{
		Range range;		///< Measurement range.
		SampleRate rate;	///< Sample rate.
		Average average;	///< Number of averaged samples.
		Bias bias;			///< Bias mode.

		/// Save parameters into the given property tree.
		void toJson(PropertyTree &tree) const;

		/// Load parameters from the given property tree.
		void fromJson(const PropertyTree &tree);
	};
#	pragma pack()

	/// Measured magnetic induction over 3 axes.
	struct Induction // Page 1, offset 0x100U
	{
		float x; ///< X-axis magnetic induction in gauss.
		float y; ///< Y-axis magnetic induction in gauss.
		float z; ///< Z-axis magnetic induction in gauss.
	};

	using Device::Device;

	void open(const std::string &filename, Address addr) override;
	void close() override;
	std::set<PID> getAllowedPids() const override { return {14}; }

	/// Get the number of DC channels.
	unsigned getChannelNumDC() const noexcept { return channelNumDC; }

	/// Get the number of compass channels.
	unsigned getChannelNumCompass() const noexcept { return channelNumCompass; }

	/// Read DC settings for the given channel.
	SettingsDC readSettingsDC(unsigned channel) const;

	/// Read compass settings for the given channel.
	SettingsCompass readSettingsCompass(unsigned channel) const;

	/// Write DC settings for the given channel.
	void writeSettingsDC(unsigned channel, const SettingsDC &s);

	/// Write compass settings for the given channel.
	void writeSettingsCompass(unsigned channel, const SettingsCompass &s);

	/**
	 * @brief Set current values.
	 * @param channel - DC channel index.
	 * @param mA0 - current value in mA corresponding to `SettingsDC::currSet0`.
	 * @param mA1 - current value in mA corresponding to `SettingsDC::currSet1`.
	 *
	 * If `mA0` or `mA1` is null then this value is left untouched.
	 */
	void setCurrent(unsigned channel,
					std::optional<int16_t> mA0,
					std::optional<int16_t> mA1 = std::nullopt);

	/**
	 * @brief Get specified current value in mA.
	 * @param channel - DC channel index.
	 * @return Current value in mA corresponding to `SettingsDC::currSet0`.
	 */
	int16_t getCurrentSpecified(unsigned channel) const;

	/**
	 * @brief Get specified current value in mA.
	 * @param channel - DC channel index.
	 * @param[out] mA0 - current value in mA corresponding to
	 *                   `SettingsDC::currSet0`.
	 * @param[out] mA1 - current value in mA corresponding to
	 *                   `SettingsDC::currSet1`.
	 */
	void getCurrentSpecified(unsigned channel, int16_t &mA0, int16_t &mA1) const;

	/// Get the actual measured current value in mA for the given channel.
	int16_t getCurrentActual(unsigned channel) const;

	/// Measure magnetic induction for the given compass channel.
	Induction measure(unsigned channel) const;

	/**
	 * @brief Save calibration and LBUS address to device flash memory.
	 */
	void saveToFlash();

	/**
	 * @copydoc Device::toJson
	 */
	void toJson(PropertyTree &tree) const override;

	/**
	 * @copydoc Device::fromJson
	 */
	void fromJson(const PropertyTree &tree) override;

protected:
	AddressField addressField() const noexcept override { return {true, 3, 0x300U}; }

private:
	uint8_t channelNumDC = 0;
	uint8_t channelNumCompass = 0;
};

} // namespace lbus
