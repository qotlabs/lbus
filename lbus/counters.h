// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

#include <atomic>

namespace lbus
{

class Counters: public Device
{
public:
#	pragma pack(1)
	struct Settings	// Offset 0x00U
	{
		uint16_t timeTop;	///< Exposure time (* 10 ms, 1 ... 50000)
		uint16_t countsTop;	///< Maximum number of counts (1 ... 65535)
	};

	struct Results	// Offset 0x04U
	{
		uint8_t status;		///< See enum Status
		uint8_t index;		///< Autoincremented measurement index
		uint32_t time;		///< Actual measurement time (* 0.1 ms)
		uint16_t counts1;	///< Detected counts in channel #1
		uint16_t counts2;	///< Detected counts in channel #2
	};
#	pragma pack()

	enum Status: uint8_t
	{
		unknown = 0,			///< Unknown (no measurements were performed so far)
		busy = 1,				///< Measurement in progress
		stoppedByTimer = 2,		///< Stopped by timer
		stoppedByCounts = 3,	///< Max counts reached
		stoppedManually = 4,	///< Stopped manually
	};

	using Counts = uint16_t;
	using Time = uint16_t;

	static constexpr Counts maxCounts = 0xFFFF;	///< Maximum possible counts
	static constexpr Time maxTime = 50000;		///< Maximum possible exposure time

	bool synchronous = true;	///< Whether functions like start() are synchronous
	unsigned checkTime = 100;	///< Time in ms for successive checks of status in wait()
	unsigned minWaitTime = 0;	///< Time in ms for the first check of status in wait()

	std::set<PID> getAllowedPids() const override { return {1}; }
	void readSettings(Settings &s) const { read(&s, 0, 0x00U); }
	Settings readSettings() const { Settings s; readSettings(s); return s; }
	void writeSettings(const Settings &s) { write(&s, 0, 0x00U); }
	void getStatus(Status &s) const { read(&s, 0, 0x04U + offsetof(Results, status)); }
	Status getStatus() const { Status s; getStatus(s); return s; }
	void getResults(Results &r) const { read(&r, 0, 0x04U); }
	Results getResults() const {Results r; getResults(r); return r; }
	bool isBusy() const { return getStatus() == busy; }
	void start(bool start = true);
	void stop() { start(false); }
	Status wait() const;

	// Convenience overloads
	void readSettings(Counts &counts, double &timeMs) const;
	void writeSettings(Counts counts, double timeMs);
	void getResults(Counts &n1, Counts &n2, double &timeMs) const;

private:
	std::atomic_bool stopRequested{true};
};

} // namespace lbus
