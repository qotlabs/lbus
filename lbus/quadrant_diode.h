// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>
// SPDX-FileContributor: Ivan Bobrov

#pragma once

#include <lbus/pin_diode.h>

namespace lbus
{

class QuadrantDiode: public PinDiode
{
public:
	/**
	 * @brief Differential intensity measured by the diode.
	 *
	 * Raw diode readout is multiplied by `scale` to convert it to milliwatts.
	 *
	 * @see scale
	 */
	struct Difference: Results {};

	bool rotate90 = false;	///< Whether to swap X and Y channels.

	/// Constructor.
	using PinDiode::PinDiode;
	std::set<PID> getAllowedPids() const override { return {13}; }
	
	/**
	 * @brief Measure differential intensity.
	 * @param[out] d - structure to store the result.
	 * @param vertical - if `true` then measure Y channel, otherwise measure
	 * X channel.
	 */
	void getDifference(Difference &d, bool vertical) const;

	/**
	 * @brief Measure differential intensity over X channel.
	 * @param[out] d - structure to store the result.
	 */
	void getDifferenceX(Difference &d) const { getDifference(d, false); }

	/**
	 * @brief Measure differential intensity over Y channel.
	 * @param[out] d - structure to store the result.
	 */
	void getDifferenceY(Difference &d) const { getDifference(d, true); }

	/**
	 * @brief Measure differential intensity.
	 * @param vertical - if `true` then measure Y channel, otherwise measure
	 * X channel.
	 * @return Measured difference.
	 */
	Difference getDifference(bool vertical) const
	{
		Difference d;
		getDifference(d, vertical);
		return d;
	}

	/**
	 * @brief Measure differential intensity over X channel.
	 * @return Measured difference.
	 */
	Difference getDifferenceX() const { Difference d; getDifferenceX(d); return d; }

	/**
	 * @brief Measure differential intensity over Y channel.
	 * @return Measured difference.
	 */
	Difference getDifferenceY() const { Difference d; getDifferenceY(d); return d; }
};

} // namespace lbus
