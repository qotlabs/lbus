// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "pin_diode.h"
#include "json.h"
#include <array>
#include <limits>

using namespace lbus;

namespace
{

#pragma pack(1)
struct RawIntensity // Offset 0x00U
{
	uint32_t current;
	uint32_t avg01;
	uint32_t avg1;
	uint32_t avg10;
	uint8_t range;
};
#pragma pack()

} // namespace

float PinDiode::Results::get(Average avg) const
{
	using A = Average;
	switch(avg)
	{
	case A::avgNone: return current;
	case A::avg01: return avg01;
	case A::avg1: return avg1;
	case A::avg10: return avg10;
	default:
		throw Exception("PinDiode::Results::get: unknown average type = " +
						std::to_string(static_cast<int>(avg)));
	}
}

float PinDiode::convert(uint32_t intensity, uint8_t range) const
{
	static constexpr std::array<uint32_t, 6> overload = {
		1'013'955'000,	// automatic
		1'013'955'000,	// full
		  192'620'000,	// uA207
		   31'710'000,	// uA43
			5'530'000,	// uA6
			1'022'000	// uA1
	};
	if(intensity < overload[range])
		return scale * intensity;
	else
		return std::numeric_limits<float>::infinity();
}

void PinDiode::getIntensity(Intensity &results) const
{
	RawIntensity raw;
	read(&raw, 0, 0x00U);
	if(raw.range > 5)
		throw Exception("PinDiode::getIntensity: encountered invalid range = " +
						std::to_string(raw.range));
	results.current = convert(raw.current, raw.range);
	results.avg01 = convert(raw.avg01, raw.range);
	results.avg1 = convert(raw.avg1, raw.range);
	results.avg10 = convert(raw.avg10, raw.range);
	results.range = static_cast<Range>(raw.range);
}

PinDiode::Range PinDiode::getRangeActual() const
{
	Range r;
	read(&r, 0, 0x00U + offsetof(RawIntensity, range));
	return r;
}

PinDiode::Range PinDiode::getRangeSpecified() const
{
	Range r;
	read(&r, 0, 0x100U + offsetof(Settings, range));
	return r;
}

void PinDiode::setRange(Range range)
{
	if(range > 5)
		throw Exception("PinDiode::setRange: invalid range = " + std::to_string(range) +
						" is given");
	write(&range, 0, 0x100U + offsetof(Settings, range));
}

void PinDiode::toJson(PropertyTree &tree) const
{
    Device::toJson(tree);
    tree.put("range", toString(getRangeSpecified()));
    tree.put("scale", scale);
}

void PinDiode::fromJson(const PropertyTree &tree)
{
    Device::fromJson(tree);
    setRange(fromString<Range>(tree.get("range", "automatic")));
    scale = tree.get<float>("scale", 1);
}

std::string_view lbus::toString(PinDiode::Range r)
{
    static constexpr std::array<std::string_view, 6> rangeStr = {
        "automatic", "full", "uA207", "uA43", "uA6", "uA1"
    };
    return rangeStr.at(r);
}

template<>
PinDiode::Range lbus::fromString(std::string_view s)
{
    using Range = PinDiode::Range;
    if(s == "automatic")
        return Range::automatic;
    else if(s == "full")
        return Range::full;
    else if(s == "uA207")
        return Range::uA207;
    else if(s == "uA43")
        return Range::uA43;
    else if(s == "uA6")
        return Range::uA6;
    else if(s == "uA1")
        return Range::uA1;
    else
        throw Exception("fromString: invalid range = " + std::string(s));
}
