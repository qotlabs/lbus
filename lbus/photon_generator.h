// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/channel_device.h>

namespace lbus
{

namespace detail
{

struct PhotonGeneratorTraits
{
#	pragma pack(1)
	struct Settings	// Page 0, offset 0x00U
	{
		uint8_t led;	///< LED on/off (bit 0)
		union
		{
			uint8_t behaviorControl;	///< Configuration register
			struct
			{
			uint8_t doubleFreq : 1;		///< Doubling-frequency mode on/off
			uint8_t            : 7;
			};
		};
		uint8_t seriesLength;		///< Series length
		uint8_t earlierTimeCorr;	///< Earlier time correction
	};

	struct Channel	// Page 0, offset = 0x100U + 2*channelId
	{
		uint8_t delayCoarse;	///< Delay coarse
		uint8_t delayFine;		///< Delay fine
	};
#	pragma pack()

	static constexpr Offset settingsOffset = 0x00;
	static constexpr uint8_t channelNum = 7;
};

} // namespace detail

class PhotonGenerator: public ChannelDevice<detail::PhotonGeneratorTraits>
{
public:
	using Base = ChannelDevice<detail::PhotonGeneratorTraits>;

	using Base::Base;

	std::set<PID> getAllowedPids() const override { return {11}; }
};

} // namespace lbus
