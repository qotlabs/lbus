// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "pockels_switch.h"

using namespace lbus;

template class lbus::ChannelDevice<detail::PockelsSwitchTraits>;

PockelsSwitch::~PockelsSwitch()
try
{
	close();
}
catch(...) {}

void PockelsSwitch::open(const std::string &filename, Address addr)
{
	Device::open(filename, addr);
	read(&channelNum, 0, 0x00U);
}

void PockelsSwitch::close()
{
	Device::close();
	channelNum = detail::PockelsSwitchTraits::channelNum;
}
