// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "magneto.h"
#include "json.h"
#include <limits>

using namespace lbus;

namespace
{

#pragma pack(1)
struct RawInduction
{
	uint8_t gain: 3;
	int16_t x	: 13;
	int16_t y;
	int16_t z;

	static float toGauss(int16_t data, float gain)
	{
		return (data == -4096) ? std::numeric_limits<float>::infinity() : data / gain;
	}
};

struct CurrSet
{
	int16_t currSet0;
	int16_t currSet1;
};

#pragma pack()

} // namespace

#define _CHANNEL_NUM_GUARD(channelNum)											\
	if(channel >= channelNum)													\
		throw Exception(std::string("Magneto::") + __func__ +					\
			": invalid channel = " + std::to_string(channel) + " is given");

void Magneto::SettingsDC::toJson(PropertyTree &tree) const
{
	tree.put<bool>("enabled", enabled);
	tree.put<bool>("ttl0", ttl0);
	tree.put<bool>("ttl1", ttl1);
	tree.put("currSet0", currSet0);
	tree.put("currSet1", currSet1);
	tree.put("currSetMax", currSetMax);
	tree.put("slope", slope);
	tree.put("offset", offset);
}

void Magneto::SettingsDC::fromJson(const PropertyTree &tree)
{
	enabled = tree.get("enabled", false);
	ttl0 = tree.get("ttl0", false);
	ttl1 = tree.get("ttl1", false);
	currSet0 = tree.get("currSet0", 0);
	currSet1 = tree.get("currSet0", 0);
	currSetMax = tree.get("currSet0", 0);
	slope = tree.get("slope", 0);
	offset = tree.get("offset", 0);
}

void Magneto::SettingsCompass::toJson(PropertyTree &tree) const
{
	tree.put<int>("range", range);
	tree.put<int>("rate", rate);
	tree.put<int>("average", average);
	tree.put<int>("bias", bias);
}

void Magneto::SettingsCompass::fromJson(const PropertyTree &tree)
{
	range = static_cast<Range>(tree.get<int>("range", Range::gs8_1));
	rate = static_cast<SampleRate>(tree.get<int>("range", SampleRate::rate75Hz));
	average = static_cast<Average>(tree.get<int>("average", Average::avg1));
	bias = static_cast<Bias>(tree.get<int>("bias", Bias::zero));
}

void Magneto::open(const std::string &filename, Address addr)
{
	Device::open(filename, addr);
	read(&channelNumDC, 0, 0x00U);
	read(&channelNumCompass, 1, 0x00U);
}

void Magneto::close()
{
	channelNumDC = 0;
	channelNumCompass = 0;
	Device::close();
}

Magneto::SettingsDC Magneto::readSettingsDC(unsigned channel) const
{
	_CHANNEL_NUM_GUARD(channelNumDC);
	SettingsDC s;
	read(&s, 0, 0x01U + sizeof(s) * channel);
	return s;
}

Magneto::SettingsCompass Magneto::readSettingsCompass(unsigned channel) const
{
	_CHANNEL_NUM_GUARD(channelNumCompass);
	SettingsCompass s;
	read(&s, 1, 0x01U + sizeof(s) * channel);
	return s;
}

void Magneto::writeSettingsDC(unsigned channel, const SettingsDC &s)
{
	_CHANNEL_NUM_GUARD(channelNumDC);
	write(&s, 0, 0x01U + sizeof(s) * channel);
}

void Magneto::writeSettingsCompass(unsigned channel, const SettingsCompass &s)
{
	_CHANNEL_NUM_GUARD(channelNumCompass);
	write(&s, 1, 0x01U + sizeof(s) * channel);
}

void Magneto::setCurrent(unsigned channel,
						 std::optional<int16_t> mA0,
						 std::optional<int16_t> mA1)
{
	_CHANNEL_NUM_GUARD(channelNumDC);
	const Offset offset = 0x01U + sizeof(SettingsDC) * channel +
						  offsetof(SettingsDC, currSet0);
	if(mA0.has_value())
	{
		if(mA1.has_value())
		{	// Write both
			const CurrSet data{mA0.value(), mA1.value()};
			write(&data, 0, offset);
		}
		else // Write currSet0
			write(&mA0.value(), 0, offset);
	}
	else if(mA1.has_value()) // Write currSet1
		write(&mA1.value(), 0, offset + sizeof(SettingsDC::currSet0));
}

int16_t Magneto::getCurrentSpecified(unsigned channel) const
{
	_CHANNEL_NUM_GUARD(channelNumDC);
	int16_t mA;
	read(&mA, 0, 0x01U + sizeof(SettingsDC) * channel + offsetof(SettingsDC, currSet0));
	return mA;
}

void Magneto::getCurrentSpecified(unsigned channel, int16_t &mA0, int16_t &mA1) const
{
	_CHANNEL_NUM_GUARD(channelNumDC);
	CurrSet data;
	read(&data, 0, 0x01U + sizeof(SettingsDC) * channel + offsetof(SettingsDC, currSet0));
	mA0 = data.currSet0;
	mA1 = data.currSet1;
}

int16_t Magneto::getCurrentActual(unsigned channel) const
{
	_CHANNEL_NUM_GUARD(channelNumDC);
	int16_t mA;
	read(&mA, 0, 0x100U + sizeof(mA) * channel);
	return mA;
}

Magneto::Induction Magneto::measure(unsigned channel) const
{
	static constexpr float gainTable[8] = {1370, 1090, 820, 660, 440, 390, 330, 230};
	_CHANNEL_NUM_GUARD(channelNumCompass);
	RawInduction raw;
	read(&raw, 1, 0x100U + sizeof(raw) * channel);
	const float gain = gainTable[raw.gain];
	return {RawInduction::toGauss(raw.x, gain),
			RawInduction::toGauss(raw.y, gain),
			RawInduction::toGauss(raw.z, gain)};
}

void Magneto::saveToFlash()
{
	uint8_t we = 1;
	write(&we, 3, 0x301U);
}

void Magneto::toJson(PropertyTree &tree) const
{
	Device::toJson(tree);
	for(unsigned ch = 0; ch < channelNumDC; ch++)
	{
		const SettingsDC s = readSettingsDC(ch);
		s.toJson(tree.put_child("dc." + std::to_string(ch), {}));
	}
	for(unsigned ch = 0; ch < channelNumCompass; ch++)
	{
		const SettingsCompass s = readSettingsCompass(ch);
		s.toJson(tree.put_child("compass." + std::to_string(ch), {}));
	}
}

void Magneto::fromJson(const PropertyTree &tree)
{
	Device::fromJson(tree);
	for(unsigned ch = 0; ch < channelNumDC; ch++)
	{
		SettingsDC s;
		s.fromJson(tree.get_child("dc." + std::to_string(ch), {}));
		writeSettingsDC(ch, s);
	}
	for(unsigned ch = 0; ch < channelNumCompass; ch++)
	{
		SettingsCompass s;
		s.fromJson(tree.get_child("compass." + std::to_string(ch), {}));
		writeSettingsCompass(ch, s);
	}
}
