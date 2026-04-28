// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/channel_device.h>

namespace lbus
{

namespace detail
{

struct PockelsSwitchTraits
{
#	pragma pack(1)
	struct Settings	// Page 0, offset 0x01U
	{
		uint8_t led;		///< LED on/off (4 bits)
		uint8_t timeMax;	///< Maximum time
		uint8_t freqDiv;	///< Frequency divisor
	};

	struct Channel	// Page 0, offset = 0x100U + 6*channelId
	{
		uint8_t delayCoarse;	///< Delay coarse
		uint8_t delayFine;		///< Delay fine
		uint32_t input;			///< Input signal
	};
#	pragma pack()

	static constexpr Offset settingsOffset = 0x01;
	static constexpr uint8_t channelNum = 0;
};

} // namespace detail

class PockelsSwitch: public ChannelDevice<detail::PockelsSwitchTraits>
{
public:
	using Base = ChannelDevice<detail::PockelsSwitchTraits>;

	using Base::Base;

	~PockelsSwitch();

	void open(const std::string &filename, Address addr) override;
	void close() override;
	std::set<PID> getAllowedPids() const override { return {10}; }
};

} // namespace lbus
