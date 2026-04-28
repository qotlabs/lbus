// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <vector>
#include <string>
#include <stdexcept>
#include <cstdint>

namespace lbus
{

using Address = uint8_t;
using Page = uint8_t;
using Offset = uint16_t;
using Length = uint16_t;

class Exception: public std::runtime_error
{
public:
	using runtime_error::runtime_error;
};

#pragma pack(1)
struct PacketHeader
{
	union
	{
		uint8_t control;
		struct
		{
		uint8_t page	: 2;	///< Memory page
		uint8_t error	: 1;	///< Error indicator
		uint8_t write	: 1;	///< 1 - write, 0 - read
		uint8_t addr	: 4;	///< Device address
		};
	};
	uint16_t offset;
	uint8_t length;
};
#pragma pack()

class Lbus
{
public:
	Lbus() noexcept: fd(-1) {}
	explicit Lbus(const std::string &filename);
	Lbus(const Lbus&) = delete;
	Lbus& operator=(const Lbus&) = delete;
	Lbus(Lbus &&other) noexcept;
	Lbus& operator=(Lbus &&other) noexcept;

	static void scan(std::vector<std::string> &buses);
	static std::vector<std::string> scan() { std::vector<std::string> b; scan(b); return b; }
	void open(const std::string &bus);
	void close();
	void read(char *data, Address addr, Page page, Offset offset, Length length) const;
	void write(const char *data, Address addr, Page page, Offset offset, Length length) const;
	const std::string& getBusPath() const noexcept { return busPath; }
	bool isOpened() const noexcept { return fd != -1; }
	static constexpr bool isAddressValid(Address addr) noexcept { return 1 <= addr && addr <= 15; }

	template<typename T> void read(T *ptr, Address addr, Page page, Offset offset) const
	{
		read(reinterpret_cast<char*>(ptr), addr, page, offset, sizeof(T));
	}
	template<typename T> void write(const T *ptr, Address addr, Page page, Offset offset) const
	{
		write(reinterpret_cast<const char*>(ptr), addr, page, offset, sizeof(T));
	}

	~Lbus();

private:
	static constexpr uint8_t maxSmallLength = 250;
	std::string busPath;
	int fd;
	void smallRead(char *data, Address addr, Page page, Offset offset, uint8_t length) const;
	void hugeRead(char *data, Address addr, Page page, Offset offset, Length length) const;
};

} // namespace lbus
