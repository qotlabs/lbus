// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

namespace lbus
{

#ifdef LBUS_CHANNEL_DEVICE_CHANNEL_NUM_GUARD
	#warning LBUS_CHANNEL_DEVICE_CHANNEL_NUM_GUARD macro is already defined
#endif
#define LBUS_CHANNEL_DEVICE_CHANNEL_NUM_GUARD									\
	if(channelId >= channelNum)													\
		throw Exception(std::string("ChannelDevice::") + __func__ +				\
			": invalid channel id = " +	std::to_string(channelId) + " is given");

/**
 * @brief Template for LBUS device with simple channel-based interface
 *
 * Template argument @c Traits should be the following structure:
 * @code
 * struct Traits
 * {
 *     struct Settings;
 *     struct Channel;
 *     static constexpr Offset settingsOffset;
 *     static constexpr uint8_t channelNum;
 * };
 * @endcode
 * @c Settings is the LBUS device settings struct that has offset determined by
 * @c settingsOffset. Parameters of each channel are determined by @c Channel.
 * The number of channels @c channelNum is set at construction. Later it can
 * be changed, e.g., when device is opened.
 */
template<typename Traits>
class ChannelDevice: public Device
{
public:
	using Settings = typename Traits::Settings;
	using Channel = typename Traits::Channel;

	using Device::Device;

	unsigned getChannelNum() const noexcept
	{
		return channelNum;
	}

	void readSettings(Settings &s) const
	{
		read(&s, 0, Traits::settingsOffset);
	}

	Settings readSettings() const
	{
		Settings s;
		readSettings(s);
		return s;
	}

	void writeSettings(const Settings &s)
	{
		write(&s, 0, Traits::settingsOffset);
	}

	void getChannel(unsigned channelId, Channel &params) const
	{
		LBUS_CHANNEL_DEVICE_CHANNEL_NUM_GUARD
		read(&params, 0, 0x100U + channelId*sizeof(Channel));
	}

	Channel getChannel(unsigned channelId) const
	{
		Channel p;
		getChannel(channelId, p);
		return p;
	}

	void setChannel(unsigned channelId, const Channel &params)
	{
		LBUS_CHANNEL_DEVICE_CHANNEL_NUM_GUARD
		write(&params, 0, 0x100U + channelId*sizeof(Channel));
	}

	void getChannels(Channel *params) const
	{
		read(reinterpret_cast<char*>(params), 0, 0x100U,
			 sizeof(Channel)*channelNum);
	}

	void getChannels(std::vector<Channel> &params) const
	{
		params.resize(channelNum);
		getChannels(params.data());
	}

	std::vector<Channel> getChannels() const
	{
		std::vector<Channel> v;
		getChannels(v);
		return v;
	}

	void setChannels(const Channel *params)
	{
		write(reinterpret_cast<const char*>(params), 0, 0x100U,
			  sizeof(Channel)*channelNum);
	}

	void setChannels(const std::vector<Channel> &params)
	{
		if(params.size() != channelNum)
			throw Exception("ChannelDevice::setChannels: size of params vector = " +
				std::to_string(params.size()) + " must be equal to the number of "
				"channels = " + std::to_string(channelNum));
		setChannels(params.data());
	}

protected:
	uint8_t channelNum = Traits::channelNum; // Number of channels
};

#undef LBUS_CHANNEL_DEVICE_CHANNEL_NUM_GUARD

} // namespace lbus
