// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include <lbus/device.h>

using namespace lbus;

int main()
{
	Device device;
	auto buses = Lbus::scan();
	if(buses.empty())
		printf("No LBUS <=> USB bridges are found\n");
	for(auto &bus: buses)
	{
		printf("BUS: %s\n", bus.c_str());
		printf("ADDR   VID    PID   SER#     REV   MIN   MAJ     P_NAME, U_STRING\n");
		for(Address addr = 1; addr < 16; addr++)
		{
			try
			{
				device.open(bus, addr);
				Device::Info info;
				device.getInfo(info);
				char str[Device::stringSize];
				device.getName(str);
				printf("  %2d %5d  %5d  %5d     %03x   %03x   %03x     %s\n",
					   addr,
					   info.vendorId,
					   info.productId,
					   info.serial,
					   info.revision,
					   info.revMinor,
					   info.revMajor,
					   str);
				device.getDescription(str);

				printf("                                                     %s\n",
					   str);
			}
			catch(Exception &)
			{
				continue;
			}
		}
	}
	return 0;
}
