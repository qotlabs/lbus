// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "device.h"
#include "json.h"

#include <stddef.h>
#include <cstring>

using namespace lbus;

constexpr Address Device::invalidAddress;
constexpr Device::PID Device::invalidPid;
constexpr size_t Device::stringSize;

Device::Device(Device &&other) noexcept:
	lbus(std::move(other.lbus)),
	address(other.address)
{
	other.address = invalidAddress;
}

Device& Device::operator=(Device &&other) noexcept
{
	lbus = std::move(other.lbus);
	std::swap(address, other.address);
	return *this;
}

void Device::open(const std::string &filename, Address addr)
{
	if(!Lbus::isAddressValid(addr))
		throw Exception("Device::open: wrong device address = " + std::to_string(addr) +
						" is given");
	close();
	lbus.open(filename);
	address = addr;
	PID actualPid;
	const std::set<PID> allowedPids = getAllowedPids();
	try
	{
		actualPid = getProductId();
	}
	catch(Exception &)
	{
		address = invalidAddress;
		throw Exception("Device::open: no device found at address = " + std::to_string(addr) +
						". Or, probably, another error occured");
	}
	const bool checkPid = !allowedPids.empty(); // Skip PID checking if opened as Device.
	if(checkPid && allowedPids.count(actualPid) == 0)
	{
		address = invalidAddress;
		auto p = allowedPids.begin();
		std::string msg = "Device::open: device with product ID = " + std::to_string(actualPid)
				+ " at address = " + std::to_string(addr) + " is found, but one of PIDs = "
				+ std::to_string(*p);
		for(++p; p != allowedPids.end(); ++p)
			msg += ", " + std::to_string(*p);
		msg += " is expected";
		throw Exception(msg);
	}
}

void Device::close()
{
	address = invalidAddress;
	lbus.close();
}

Device::~Device()
try
{
	close();
}
catch(...) {};

void Device::setAddress(Address addr)
{
	auto af = addressField();
	if(!af.supported)
		throw Exception("Device::setAddress: function is not supported");
	if(!Lbus::isAddressValid(addr))
		throw Exception("Device::setAddress: wrong device address = " +
						std::to_string(addr) + " is given");
	if(addr == address)
		return;
	write(&addr, af.page, af.offset);
	close();
}

void Device::getInfo(Info &info) const
{
	read(&info, 3, 0x00U);
}

Device::PID Device::getProductId() const
{
	PID id;
	read(&id, 3, offsetof(Info, productId));
	return id;
}

void Device::getName(char *str) const
{
	read(str, 3, 0x100U, stringSize);
}

std::string Device::getName() const
{
	char str[stringSize];
	getName(str);
	return std::string(str);
}

void Device::getDescription(char *str) const
{
	read(str, 3, 0x200U, stringSize);
}

std::string Device::getDescription() const
{
	char str[stringSize];
	getDescription(str);
	return std::string(str);
}

void Device::setDescription(const char *str, size_t length)
{
	if(length > stringSize - 1)
		throw Exception("Device::setDescription: length = " + std::to_string(length) +
						" must not exceed " + std::to_string(stringSize - 1));
	length += 1; // Include terminating null byte
	write(str, 3, 0x200U, length);
}

void Device::setDescription(const char *str)
{
	setDescription(str, strlen(str));
}

uint8_t Device::getBrightness() const
{
	uint8_t b;
	read(&b, 3, 0x80U);
	return b;
}

void Device::setBrightness(uint8_t b)
{
	write(&b, 3, 0x80U);
}

void Device::toJson(PropertyTree &tree) const
{
	if(!isOpened())
		throw Exception("Device::toJson: device is not opened");
	tree.put("lbus", lbus.getBusPath());
	tree.put<int>("address", address);
}

void Device::fromJson(const PropertyTree &tree)
{
	open(tree.get("lbus", "/dev/lbus_usb0"),
		 tree.get<int>("address", 1));
}
