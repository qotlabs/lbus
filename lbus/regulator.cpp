// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "regulator.h"
#include "json.h"
#include <algorithm>

using namespace lbus;

void Regulator::Settings::toJson(PropertyTree &tree) const
{
    tree.put<unsigned>("led", led);
    tree.put<unsigned>("behavior", behavior);
    tree.put("amplifier", amplifier);
    tree.put("integrator", integrator);
    tree.put("differentiator", differentiator);
    tree.put("filter", filter);
}

void Regulator::Settings::fromJson(const PropertyTree &tree)
{
    led = tree.get<unsigned>("led", 0);
    behavior = tree.get<unsigned>("behavior", 0);
    amplifier = tree.get<uint32_t>("amplifier", 1);
    integrator = tree.get<uint32_t>("integrator", 0);
    differentiator = tree.get<uint32_t>("differentiator", 0);
    filter = tree.get<uint32_t>("filter", 10);
}

bool Regulator::Sequence::isValid(const uint8_t indeces[8]) noexcept
{
	auto compare = [](uint8_t a, uint8_t b)
	{
		return (a == 0) ? false :
			   (b == 0) ? true : a <= b;
	};
	const uint8_t max = *std::max_element(indeces, indeces + 8);
	return max <= 8 && std::is_sorted(indeces, indeces + 8, compare);
}

bool Regulator::Sequence::isValid() const noexcept
{
	return isValid(ddsSwitch) && isValid(rampSwitch) &&
		   isValid(memory) && isValid(phaseShift);
}

void Regulator::Sequence::toJson(PropertyTree &tree) const
{
    putArray(tree, "timeInterval", timeInterval);
    putArray<unsigned>(tree, "ddsSwitch", ddsSwitch);
    putArray<unsigned>(tree, "rampSwitch", rampSwitch);
	putArray<unsigned>(tree, "memory", memory);
    putArray<unsigned>(tree, "phaseShift", phaseShift);
    tree.put("rampDecrement", rampDecrement);
    tree.put("rampIncrement", rampIncrement);
}

void Regulator::Sequence::fromJson(const PropertyTree &tree)
{
    getArray(tree, "timeInterval", timeInterval);
    getArray<unsigned>(tree, "ddsSwitch", ddsSwitch);
    getArray<unsigned>(tree, "rampSwitch", rampSwitch);
	getArray<unsigned>(tree, "memory", memory);
    getArray<unsigned>(tree, "phaseShift", phaseShift);
    rampDecrement = tree.get<uint32_t>("rampDecrement", 1);
    rampIncrement = tree.get<uint32_t>("rampIncrement", 1);
}

Regulator::Mode Regulator::getMode() const
{
	Mode m;
	read(&m, 0, sizeof(Settings));
	return m;
}

void Regulator::setMode(Mode mode)
{
	write(&mode, 0, sizeof(Settings));
}

Regulator::Signal Regulator::getManualInput() const
{
	Signal s;
	read(&s, 0, sizeof(Settings) + 0x01U);
	return s;
}

void Regulator::setManualInput(Signal input)
{
	write(&input, 0, sizeof(Settings) + 0x01U);
}

Regulator::Signal Regulator::getTargetOutput() const
{
	Signal s;
	read(&s, 0, sizeof(Settings) + 0x05U);
	return s;
}

void Regulator::setTargetOutput(Signal output)
{
	write(&output, 0, sizeof(Settings) + 0x05U);
}

uint32_t Regulator::getDdsFrequency() const
{
	uint32_t Hz;
	read(&Hz, 0, sizeof(Settings) + 0x09U);
	return Hz;
}

void Regulator::setDdsFrequency(uint32_t Hz)
{
	write(&Hz, 0, sizeof(Settings) + 0x09U);
}

Regulator::RampLimitType Regulator::getRampLimitType() const
{
	RampLimitType l;
	read(&l, 2, 0x00U);
	return l;
}

void Regulator::setRampLimitType(RampLimitType l)
{
	write(&l, 2, 0x00U);
}

void Regulator::writeSequence(const Sequence &s)
{
	if(!s.isValid())
		throw Exception("Regulator::writeSequence: sequence is invalid");
	write(&s, 1, 0x00U);
}

uint32_t Regulator::getSeqTimeInterval(unsigned interval) const
{
	if(!(1 <= interval && interval <= 8))
		throw Exception("Regulator::getSeqTimeInterval: interval = " +
						std::to_string(interval) + " must be in the range [1, 8]");
	uint32_t time;
	read(&time, 1, offsetof(Sequence, timeInterval) + sizeof(time) * (interval - 1));
	return time;
}

void Regulator::setSeqTimeInterval(unsigned interval, uint32_t time)
{
	if(!(1 <= interval && interval <= 8))
		throw Exception("Regulator::setSeqTimeInterval: interval = " +
						std::to_string(interval) + " must be in the range [1, 8]");
	write(&time, 1, offsetof(Sequence, timeInterval) + sizeof(time) * (interval - 1));
}

#define GET_SEQ(field)															\
	read(reinterpret_cast<char*>(field), 1, offsetof(Sequence, field),			\
		 sizeof(Sequence::field));

#define SET_SEQ(field)															\
	if(!Sequence::isValid(field))												\
		throw Exception(std::string("Regulator::") + __func__ +					\
						": intervals are invalid");								\
	write(reinterpret_cast<const char*>(field), 1, offsetof(Sequence, field),	\
		  sizeof(Sequence::field));

void Regulator::getSeqTimeInterval(uint32_t timeInterval[8]) const
{
	GET_SEQ(timeInterval);
}

void Regulator::setSeqTimeInterval(const uint32_t timeInterval[8])
{
	write(reinterpret_cast<const char*>(timeInterval), 1,
		  offsetof(Sequence, timeInterval), sizeof(Sequence::timeInterval));
}

void Regulator::getSeqDdsSwitch(uint8_t ddsSwitch[8]) const { GET_SEQ(ddsSwitch); }
void Regulator::setSeqDdsSwitch(const uint8_t ddsSwitch[8]) { SET_SEQ(ddsSwitch); }

void Regulator::getSeqRampSwitch(uint8_t rampSwitch[8]) const { GET_SEQ(rampSwitch); }
void Regulator::setSeqRampSwitch(const uint8_t rampSwitch[8]) { SET_SEQ(rampSwitch); }

void Regulator::getSeqMemory(uint8_t memory[8]) const { GET_SEQ(memory); }
void Regulator::setSeqMemory(const uint8_t memory[8]) { SET_SEQ(memory); }

void Regulator::getSeqPhaseShift(uint8_t phaseShift[8]) const { GET_SEQ(phaseShift); }
void Regulator::setSeqPhaseShift(const uint8_t phaseShift[8]) { SET_SEQ(phaseShift); }

void Regulator::toJson(PropertyTree &tree) const
{
    Device::toJson(tree);

    Settings settings;
    readSettings(settings);
    settings.toJson(tree.put_child("settings", {}));

    tree.put<unsigned>("mode", getMode());
	tree.put("manualInput", getManualInput());
	tree.put("targetOutput", getTargetOutput());
    tree.put("ddsFrequency", getDdsFrequency());
	tree.put<unsigned>("rampLimitType", getRampLimitType());

    Sequence sequence;
    readSequence(sequence);
    sequence.toJson(tree.put_child("sequence", {}));
}

void Regulator::fromJson(const PropertyTree &tree)
{
    Device::fromJson(tree);

    Settings settings;
    settings.fromJson(tree.get_child("settings", {}));
    writeSettings(settings);

    setMode(static_cast<Mode>(tree.get<unsigned>("mode", Mode::normal)));
	setManualInput(tree.get<Signal>("manualInput", 0));
	setTargetOutput(tree.get<Signal>("targetOutput", 0));
    setDdsFrequency(tree.get<uint32_t>("ddsFrequency", 1e8));
	setRampLimitType(static_cast<RampLimitType>(tree.get<unsigned>("rampLimitType",
																   RampLimitType::upper)));

    Sequence sequence;
    sequence.fromJson(tree.get_child("sequence", {}));
    writeSequence(sequence);
}
