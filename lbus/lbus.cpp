// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "lbus.h"
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <regex>
#include <filesystem>

using namespace lbus;
namespace fs = std::filesystem;

constexpr uint8_t Lbus::maxSmallLength;

Lbus::Lbus(Lbus &&other) noexcept:
	busPath(std::move(other.busPath))
{
	fd = other.fd;
	other.fd = -1;
}

Lbus& Lbus::operator=(Lbus &&other) noexcept
{
	busPath = std::move(other.busPath);
	std::swap(fd, other.fd);
	return *this;
}

Lbus::Lbus(const std::string &filename):
	Lbus()
{
	open(filename);
}

Lbus::~Lbus()
{
	try
	{
		close();
	}
	catch(...) {};
}

void Lbus::scan(std::vector<std::string> &buses)
{
	buses.clear();
	auto devDir = fs::directory_iterator("/dev");
	static const std::regex regex("lbus_usb(_serial)?[0-9]+");
	for(auto &fn: devDir)
		if(std::regex_match(std::string(fn.path().filename()), regex))
			buses.push_back(fn.path());
}

void Lbus::open(const std::string &bus)
{
	busPath = bus;
	close();
	fd = ::open(bus.c_str(), O_RDWR | O_SYNC);
	if(fd == -1)
		throw Exception("Lbus::open: cannot open '" + bus + "' (errno = " +
						std::to_string(errno) + ")");
}

void Lbus::close()
{
	if(fd == -1)
		return;
	auto err = ::close(fd);
	if(err)
		throw Exception("Lbus::close: cannot close device (errno = " +
						std::to_string(errno) + ")");
	fd = -1;
}

void Lbus::read(char *data, Address addr, Page page, Offset offset, Length length) const
{
	if(length <= maxSmallLength)
		smallRead(data, addr, page, offset, length);
	else
		hugeRead(data, addr, page, offset, length);
}

void Lbus::smallRead(char *data, Address addr, Page page, Offset offset, uint8_t length) const
{
	if(fd == -1)
		throw Exception("Lbus::read: device is not opened");
	if(!isAddressValid(addr))
		throw Exception("Lbus::read: invalid address = " + std::to_string(addr));
	PacketHeader header;
	header.page = page;
	header.error = 0;
	header.write = 0;
	header.addr = addr;
	header.offset = offset;
	header.length = length;
	uint8_t rxbuf[255];
	memcpy(rxbuf, &header, sizeof(header));
	auto fullLength = ::read(fd, rxbuf, sizeof(rxbuf));
	if(fullLength < 0)
		throw Exception("Lbus::read: cannot read data (errno = " +
						std::to_string(errno) + ")");
	memcpy(data, rxbuf + sizeof(header), length);
}

void Lbus::hugeRead(char *data, Address addr, Page page, Offset offset, Length length) const
{
	while(length)
	{
		uint8_t subLength = (length > maxSmallLength) ? maxSmallLength : length;
		smallRead(data, addr, page, offset, subLength);
		offset += subLength;
		data += subLength;
		length -= subLength;
	}
}

void Lbus::write(const char *data, Address addr, Page page, Offset offset, Length length) const
{
	if(fd == -1)
		throw Exception("Lbus::write: device is not opened");
	if(!isAddressValid(addr))
		throw Exception("Lbus::write: invalid address = " + std::to_string(addr));
	PacketHeader header;
	header.page = page;
	header.error = 0;
	header.write = 1;
	header.addr = addr;
	header.offset = offset;
	header.length = length;
	uint8_t txbuf[255];
	memcpy(txbuf, &header, sizeof(header));
	memcpy(txbuf + sizeof(header), data, length);
	auto fullLength = ::write(fd, txbuf, sizeof(header) + length);
	if(fullLength < 0)
		throw Exception("Lbus::write: cannot write data (errno = " +
						std::to_string(errno) + ")");
}
