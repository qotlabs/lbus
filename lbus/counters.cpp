// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "counters.h"

#include <thread>
#include <cmath>

using namespace lbus;

constexpr Counters::Counts Counters::maxCounts;
constexpr Counters::Time Counters::maxTime;

Counters::Status Counters::wait() const
{
	using namespace std::chrono;
	unsigned time = 0;
	while(time < minWaitTime && !stopRequested)
	{
		std::this_thread::sleep_for(milliseconds(checkTime));
		time += checkTime;
	}
	Status s;
	getStatus(s);
	while(s == busy)
	{
		std::this_thread::sleep_for(milliseconds(checkTime));
		getStatus(s);
	}
	return s;
}

void Counters::start(bool start)
{
	uint8_t cmd = start;
	write(&cmd, 0, 0x04U + offsetof(Results, status));
	stopRequested = !start;
	if(synchronous)
		wait();
}

void Counters::readSettings(Counts &counts, double &timeMs) const
{
	Settings s;
	readSettings(s);
	counts = s.countsTop;
	timeMs = 10*s.timeTop;
}

void Counters::writeSettings(Counts counts, double timeMs)
{
	Settings s;
	s.countsTop = counts;
	s.timeTop = std::lround(timeMs/10.);
	if(!(1 <= s.countsTop))
		throw Exception("Counters::writeSettings: invalid counts value = " +
						std::to_string(counts) + " is given");
	if(!(1 <= s.timeTop && s.timeTop <= maxTime))
		throw Exception("Counters::writeSettings: invalid timeMs value = " +
						std::to_string(timeMs) + " is given");
	writeSettings(s);
}

void Counters::getResults(Counts &n1, Counts &n2, double &timeMs) const
{
	Results r;
	getResults(r);
	n1 = r.counts1;
	n2 = r.counts2;
	timeMs = 0.1*r.time;
}
