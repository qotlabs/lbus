// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "correlator.h"

#include <thread>

using namespace lbus;

constexpr Correlator::Counts Correlator::maxCounts;
constexpr Correlator::Time Correlator::maxTime;
constexpr size_t Correlator::Histogram::size;

void Correlator::open(const std::string &filename, Address addr)
{
	Device::open(filename, addr);
	readSettings();
}

const Correlator::Settings &Correlator::readSettings()
{
	read(&settings, 0, 0x00U);
	return settings;
}

void Correlator::writeSettings(const Settings &s)
{
	write(&s, 0, 0x00U);
	settings = s;
}

uint16_t Correlator::getDelay(uint8_t module)
{
	_LBUS_IS_OPENED_GUARD
	if(!(module < 4))
		throw Exception("Correlator::getDelay: invalid start/stop module number = " +
						std::to_string(module) + " is given");
	auto d = &settings.startStop[module].windowFrom;
	if(instant)
		read(d, 0, offsetof(Settings, startStop[0].windowFrom) +
				   module*sizeof(Settings::startStop[0]));
	return *d;
}

void Correlator::setDelay(uint8_t module, uint16_t delay)
{
	_LBUS_IS_OPENED_GUARD
	if(!(module < 4))
		throw Exception("Correlator::setDelay: invalid start/stop module number = " +
							std::to_string(module) + " is given");
	if(!(delay <= 60000))
		throw Exception("Correlator::setDelay: invalid delay = " +
						std::to_string(delay) + " is given");
	settings.startStop[module].windowFrom = delay;
	if(instant)
		write(&delay, 0, offsetof(Settings, startStop[0].windowFrom) +
						 module*sizeof(Settings::startStop[0]));
}

void Correlator::getDelays(uint16_t delays[4])
{
	for(int i = 0; i < 4; i++)
		delays[i] = getDelay(i);
}

void Correlator::setDelays(const uint16_t delays[4])
{
	for(int i = 0; i < 4; i++)
		setDelay(i, delays[i]);
}

void Correlator::getStatus(Status &status) const
{
	read(&status, 0, 0x100U);
}

void Correlator::getResults(Results &results) const
{
	read(&results, 0, 0x102U);
}

void Correlator::getHistogram(uint8_t module, Histogram &histogram) const
{
	if(!(module < 4))
		throw Exception("Correlator::readHistogram: invalid start/stop module number = " +
						std::to_string(module) + " is given");
	read(reinterpret_cast<char*>(histogram.counts), 0, 0x200 + 0x200*module, sizeof(histogram.counts));
	uint32_t binSizeNs = histBinToNanoseconds(settings.startStop[module].histBinSize);
	uint32_t delay = 2*settings.startStop[module].histFrom;
	for(auto &hd: histogram.delays)
	{
		hd = delay;
		delay += binSizeNs;
	}
	if(delay > 120000)
		throw Exception("Correlator::readHistogram: final delay in histogram = " +
						std::to_string(delay) + " ns is too large");
}

void Correlator::start(bool start)
{
	Status status = {start};
	write(&status, 0, 0x100U);
	stopRequested = !start;
	if(synchronous)
		wait();
}

Correlator::Status Correlator::wait() const
{
	using namespace std::chrono;
	unsigned time = 0;
	while(time < minWaitTime && !stopRequested)
	{
		std::this_thread::sleep_for(milliseconds(checkTime));
		time += checkTime;
	}
	Status s;
	do
	{
		getStatus(s);
		if(s.error)
			throw Exception("Correlator::wait: status indicates correlator internal error");
		if(s.busy)
			std::this_thread::sleep_for(milliseconds(checkTime));
	}
	while(s.busy);
	return s;
}

unsigned Correlator::histBinToNanoseconds(HistogramBin bin)
{
	switch(bin)
	{
	case bin4ns: return 4;
	case bin8ns: return 8;
	case bin16ns: return 16;
	case bin32ns: return 32;
	case bin64ns: return 64;
	case bin128ns: return 128;
	}
	throw Exception("Correlator::histBinToNanoseconds: invalid bin size = " +
					std::to_string(bin) + " is given");
}
