// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>
// SPDX-FileContributor: Ivan Bobrov

#pragma once

#include <lbus/device.h>

namespace lbus
{

class PinDiode: public Device
{
public:
	/**
	 * @brief Measurement range.
	 *
	 * The range determines maximal intensity that can be measured without
	 * overload and readout resolution.
	 */
	enum Range: uint8_t
	{
		automatic = 0,	///< Select range automatically.
		full = 1,		///< Full range = 1101.10 uA.
		uA207 = 2,		///< Range = 207.35 uA.
		uA43 = 3,		///< Range = 43.1 uA.
		uA6 = 4,		///< Range = 5.9529 uA.
		uA1 = 5,		///< Range = 1.10108 uA.
	};

	enum Average: uint8_t
	{
		avgNone,	///< No average.
		avg01,		///< Average over 0.1 sec.
		avg1,		///< Average over 1 sec.
		avg10,		///< Average over 10 sec.
	};

	/**
	 * @brief Base structure for intensity measurements.
	 */
	struct Results
	{
		float current;	///< Current intensity.
		float avg01;	///< Intensity averaged over 0.1 sec.
		float avg1;		///< Intensity averaged over 1 sec.
		float avg10;	///< Intensity averaged over 10 sec.

		float get(Average avg) const;
	};

	/**
	 * @brief Intensity measured by the diode.
	 *
	 * Raw diode readout is multiplied by `scale` to convert it to milliwatts.
	 * Float values may be equal to infinity when overload happens for
	 * the present range.
	 *
	 * @see scale
	 */
	struct Intensity: Results
	{
		Range range;	///< Current range.
	};

#	pragma pack(1)
	struct Settings		// Offset 0x100U
	{
		Range range;	///< Specified range.
	};
#	pragma pack()

	/**
	 * @brief Scale factor in mW/au.
	 *
	 * This coefficient is used to convert raw diode readout to milliwatts when
	 * calculating intensity. Default value is 1 meaning that no conversion is
	 * performed.
	 *
	 * @see Intensity
	 */
	float scale = 1;

	/// Constructor.
	using Device::Device;

	std::set<PID> getAllowedPids() const override { return {9, 13}; }

	/**
	 * @brief Measure intensity.
	 * @param[out] results - structure to store the result.
	 */
	void getIntensity(Intensity &results) const;

	/// Measure intensity.
	Intensity getIntensity() const { Intensity r{}; getIntensity(r); return r; }

	/**
	 * @brief Return actual diode range.
	 * @return Actual range.
	 *
	 * Actual range may be different from the specified range if the latter is
	 * automatic.
	 */
	Range getRangeActual() const;

	/// Return specified range.
	Range getRangeSpecified() const;

	/// Specify new range.
	void setRange(Range range);

    /**
     * @copydoc Device::toJson
     */
    void toJson(PropertyTree &tree) const override;

    /**
     * @copydoc Device::fromJson
     */
    void fromJson(const PropertyTree &tree) override;

private:
	float convert(uint32_t intensity, uint8_t range) const;
};

std::string_view toString(PinDiode::Range r);

template<>
PinDiode::Range fromString(std::string_view s);

} // namespace lbus
