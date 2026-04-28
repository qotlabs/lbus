// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "coils.h"

using namespace lbus;

#define _CHANNEL_NUM_GUARD \
	if(channel > 3) \
		throw Exception(std::string("Coils::") + __func__ + ": invalid channel number = " + \
						std::to_string(channel) + " is given");

Coils::Current Coils::getCurrent(unsigned channel) const
{
	_CHANNEL_NUM_GUARD
	Current mA;
	read(&mA, 0, 0x00U + offsetof(Settings, currSet) +
		 sizeof(Settings::currSet[0]) * channel);
	return mA;
}

void Coils::getCurrents(Current mA[4]) const
{
	read(reinterpret_cast<char*>(mA), 0, 0x00U + offsetof(Settings, currSet),
		 sizeof(Settings::currSet));
}

void Coils::getCurrents(Current &mA0, Current &mA1, Current &mA2, Current &mA3) const
{
	Current mA[4];
	getCurrents(mA);
	mA0 = mA[0];
	mA1 = mA[1];
	mA2 = mA[2];
	mA3 = mA[3];
}

void Coils::setCurrent(unsigned channel, Current mA)
{
	_CHANNEL_NUM_GUARD
	write(&mA, 0, 0x00U + offsetof(Settings, currSet) +
		  sizeof(Settings::currSet[0]) * channel);
}

void Coils::setCurrents(const Current mA[4])
{
	write(reinterpret_cast<const char*>(mA), 0, 0x00U + offsetof(Settings, currSet),
		  sizeof(Settings::currSet));
}

void Coils::setCurrents(Current mA0, Current mA1, Current mA2, Current mA3)
{
	Current mA[4] = {mA0, mA1, mA2, mA3};
	setCurrents(mA);
}

Coils::Current Coils::getMaxCurrent() const
{
	Current i;
	read(&i, 0, 0x00U + offsetof(Settings, currSetMax));
	return i;
}

void Coils::setMaxCurrent(Current mA)
{
	write(&mA, 0, 0x00U + offsetof(Settings, currSetMax));
}

void Coils::saveToFlash()
{
	uint8_t we = 1;
	write(&we, 0, 0x300U);
}
