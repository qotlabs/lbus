// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/lbus.h>
#include <lbus/json_fwd.h>
#include <set>
#include <string_view>

namespace lbus
{

class Device
{
public:
#	pragma pack(1)
	struct Info
	{
		uint32_t lbusRev;		///< LBUS version.
		uint32_t vendorId;		///< Vendor identifier.
		uint32_t productId;		///< Product identifier.
		uint32_t serial;		///< Serial number.
		uint16_t revision;		///< Software version.
		uint16_t revMinor;		///< Minor compatible protocol version.
		uint16_t revMajor;		///< Major compatible protocol version.
	};
#	pragma pack()

	using PID = uint32_t;

	static constexpr Address invalidAddress = -1;
	static constexpr PID invalidPid = 0;
	static constexpr size_t stringSize = 128;

	Device() noexcept: lbus(), address(invalidAddress) {}
	Device(const Device&) = delete;
	Device& operator=(const Device&) = delete;
	Device(Device &&other) noexcept;
	Device& operator=(Device &&other) noexcept;

	virtual void open(const std::string &filename, Address addr);
	virtual void close();
	bool isOpened() const noexcept { return address != invalidAddress && lbus.isOpened(); }
	const std::string& getBusPath() const noexcept { return lbus.getBusPath(); }
	Address getAddress() const noexcept { return address; }
	void setAddress(Address addr);
	void getInfo(Info &info) const;
	Info getInfo() const { Info info; getInfo(info); return info; }
	PID getProductId() const;
	virtual std::set<PID> getAllowedPids() const { return {}; }
	void getName(char *str) const;
	void getName(std::string &str) const { str = getName(); }
	std::string getName() const;
	void getDescription(char *str) const;
	void getDescription(std::string &str) const { str = getDescription(); }
	std::string getDescription() const;
	void setDescription(const char *str);
	void setDescription(const std::string &str) { setDescription(str.c_str(), str.length()); }
	uint8_t getBrightness() const;
	void setBrightness(uint8_t b);

	/**
	 * @brief Save parameters into the given property tree.
	 * @param[out] tree - a tree for writing the parameters.
	 */
	virtual void toJson(PropertyTree &tree) const;

	/**
	 * @brief Load parameters from the given property tree.
	 * @param[in] tree - a tree for reading the parameters.
	 *
	 * The method also (re)opens the device.
	 */
	virtual void fromJson(const PropertyTree &tree);

	virtual ~Device();

protected:
	/**
	 * @brief Availability and location of the address field for the particular
	 * device
	 *
	 * This structure determines whether LBUS address change is supported
	 * programmatically for a particular device, and if yes provides location
	 * of the address field in device memory (page and offset)
	 */
	struct AddressField
	{
		bool supported;
		Page page;
		Offset offset;
	};

	/**
	 * @brief Get information about address field for the device
	 *
	 * This method is called by @c Device::setAddress to determine if an address
	 * can be changed programmatically and if yes to get page and offset of the
	 * field in the device memory.
	 *
	 * Default implementation indicates that the address field is not supported.
	 *
	 * @return @c AddressField structure which provides all necessary
	 * information
	 *
	 * @see AddressField
	 */
	virtual AddressField addressField() const noexcept { return {false, 0, 0x00U}; }

	void read(char *data, Page page, Offset offset, Length length) const
	{
		lbus.read(data, address, page, offset, length);
	}

	void write(const char *data, Page page, Offset offset, Length length) const
	{
		lbus.write(data, address, page, offset, length);
	}

	template<typename T> void read(T *ptr, Page page, Offset offset) const
	{
		read(reinterpret_cast<char*>(ptr), page, offset, sizeof(T));
	}

	template<typename T> void write(const T *ptr, Page page, Offset offset) const
	{
		write(reinterpret_cast<const char*>(ptr), page, offset, sizeof(T));
	}

private:
	Lbus lbus;
	Address address;

	void setDescription(const char *str, size_t length);
};

template<typename T>
T fromString(std::string_view s);

} // namespace lbus
