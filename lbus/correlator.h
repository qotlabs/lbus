// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>

#include <chrono>
#include <type_traits>
#include <atomic>

namespace lbus
{

class Correlator: public Device
{
public:
#	pragma pack(1)
	struct Settings
	{
		struct Timer
		{
			uint32_t top;		///< Exposure time in ms (1 ... 3.6e9)
		} timer;
		struct Input
		{
			uint16_t threshold;	///< Detection threshold in 10mV steps (0 ... 500)
			uint8_t edge;		///< Polarity: 0 - rising edge, 1 - falling edge
		} input[4];
		struct Singles
		{
			uint8_t eachEnable;	///< Channel enable for counting singles (bits 0 - 3)
			uint32_t eachTop;	///< Maximum number of counts in each of the channels (1 ... 2^24-1)
			uint8_t sumSelect;	///< Channel select for summing counts (bits 0 - 3)
			uint32_t sumTop;	///< Maximim number of the sum of counts (1 ... 2^24-1)
		} singles;
		struct StartStop
		{
			union
			{
				uint8_t startStopMux;
				struct
				{
				uint8_t stopMux		: 4;	///< Stop multiplexer (0 ... 3)
				uint8_t startMux	: 4;	///< Start multiplexer (0 ... 3)
				};
				struct
				{
				uint8_t stopChannel	: 2;	///< Stop channel (0 ... 3)
				uint8_t				: 2;
				uint8_t startChannel: 2;	///< Start channel (0 ... 3)
				uint8_t				: 2;
				};

			};
			uint8_t stopDelay;		///< Stop delay in 16 ns increments (0 ... 63)
			uint16_t windowLength;	///< Window length in 4ns increments (0 ... 15000)
			uint16_t windowFrom;	///< Beginning of the window in 2ns increments (0 ... 60000)
			uint8_t condSelect;		///< Select conditional correlation channels (bits 0 - 3)
			uint8_t histBinSize;	///< Histogram bin size: 0 - 4ns, 1 - 8ns, 2 - 16ns, 3 - 32ns, 4 - 64ns, 5 - 128 ns
			uint16_t histFrom;		///< Histogram start in 2 ns increments (0 ... 60000)
		} startStop[4];
		struct Coins
		{
			uint8_t eachEnable;	///< Module enable for counting coincidences (bits 0 - 3)
			uint32_t eachTop;	///< Maximum number of coincidences for each module (1 ... 2^24-1)
			uint8_t sumSelect;	///< Module select for summing coincidences (bits 0 - 3)
			uint32_t sumTop;	///< Maximim number of the sum of coinidences (1 ... 2^24-1)
		} coins;
		struct Output
		{
			uint8_t inSelect;	///< Mux input channels to output (bits 0 - 3)
			union
			{
				uint8_t invert;
				struct
				{
				uint8_t inInv	: 4;	///< Invert inputs
				uint8_t outInv	: 1;	///< Invert output
				uint8_t			: 3;
				};
			};
		} output;
	};

	union Status
	{
		uint16_t status;
		struct
		{
		uint16_t busy		: 1;	///< Measurement in progress
		uint16_t manual		: 1;	///< Stopped manually
		uint16_t timer		: 1;	///< Stopped by timer
		uint16_t single		: 4;	///< Stopped by singles
		uint16_t singleSum	: 1;	///< Stopped by sum of singles
		uint16_t coin		: 4;	///< Stopped by coins
		uint16_t coinSum	: 1;	///< Stopped by sum of coins
		uint16_t			: 1;
		uint16_t noinit		: 1;
		uint16_t error		: 1;	///< Internal error
		};
	};

	struct Results
	{
		uint16_t index;			///< Autoincremented measurement index (1 ... 65535)
		uint32_t time;			///< How much time in ms did the measurement take
		uint32_t singles[4];	///< Single counts
		uint32_t singlesSum;	///< Sum of singles
		uint32_t coins[4];		///< Coincidence counts
		uint32_t coinsSum;		///< Sum of coins
	};
#	pragma pack()

	struct Histogram
	{
		static constexpr size_t size = 256;	///< Size of arrays
		uint16_t counts[size];	///< Counts for a given bin
		uint32_t delays[size];	///< Corresponding delays in nanoseconds (bin positions)
		uint32_t binSizeNs() const { return delays[1] - delays[0];} ///< Returns bin size in nanoseconds
	};

	enum Polarity: uint8_t
	{
		risingEdge = 0,
		fallingEdge = 1,
	};
	enum HistogramBin: uint8_t
	{
		bin4ns = 0,
		bin8ns = 1,
		bin16ns = 2,
		bin32ns = 3,
		bin64ns = 4,
		bin128ns = 5,
	};

	using Counts = uint32_t;
	using Time = uint32_t;	///< Time values in milliseconds

	static constexpr Counts maxCounts = 0xFFFFFF;	///< Maximum possible counts
	static constexpr Time maxTime = 3600000000;		///< Maximum possible exposure time

	bool instant = true;		///< Get/set settings instantly (without caching)
	bool synchronous = true;	///< Whether functions like start() are synchronous
	unsigned checkTime = 100;	///< Time in ms for successive checks of status in wait()
	unsigned minWaitTime = 0;	///< Time in ms for the first check of status in wait()

	using Device::Device;

	void open(const std::string &filename, Address addr) override;
	std::set<PID> getAllowedPids() const override { return {3}; }
	const Settings &readSettings();
	void readSettings(Settings &s) { s = readSettings(); }
	void writeSettings(const Settings &s);
	void writeSettings() { writeSettings(settings); }
	void getStatus(Status &status) const;
	Status getStatus() const { Status s{}; getStatus(s); return s; }
	void getResults(Results &results) const;
	Results getResults() const { Results r{}; getResults(r); return r; }
	void getHistogram(uint8_t module, Histogram &histogram) const;
	Histogram getHistogram(uint8_t module) const { Histogram h{}; getHistogram(module, h); return h; }
	void start(bool start = true);
	void stop() { start(false); }
	Status wait() const;
	bool isBusy() const { return getStatus().busy; }

#	undef _LBUS_IS_OPENED_GUARD
#	define _LBUS_IS_OPENED_GUARD \
		if(!isOpened()) \
			throw Exception(std::string("Correlator::") + __func__ + ": device is not opened");

#	undef _LBUS_GET_SETTINGS_VAL
#	define _LBUS_GET_SETTINGS_VAL(field) { \
		_LBUS_IS_OPENED_GUARD \
		if(instant) \
			read(&settings.field, 0, offsetof(Settings, field)); \
		return settings.field; \
	};

#	undef _LBUS_SET_SETTINGS_VAL
#	define _LBUS_SET_SETTINGS_VAL(field, val, min, max) { \
		_LBUS_IS_OPENED_GUARD \
		if(!(min <= val && val <= max)) \
			throw Exception(std::string("Correlator::") + __func__ + ": invalid value = " + \
							std::to_string(val) + " is given"); \
		settings.field = val; \
		if(instant) \
			write(&val, 0, offsetof(Settings, field)); \
	};

	Time getExposureTime() {_LBUS_GET_SETTINGS_VAL(timer.top)}
	void setExposureTime(Time ms) {_LBUS_SET_SETTINGS_VAL(timer.top, ms, 1, maxTime)}
	void setExposureTime(std::chrono::milliseconds time) { setExposureTime(time.count()); }
	Counts getCoinsEachTop() {_LBUS_GET_SETTINGS_VAL(coins.eachTop)}
	void setCoinsEachTop(Counts max) {_LBUS_SET_SETTINGS_VAL(coins.eachTop, max, 1, maxCounts)}
	Counts getCoinsSumTop() {_LBUS_GET_SETTINGS_VAL(coins.sumTop)}
	void setCoinsSumTop(Counts max) {_LBUS_SET_SETTINGS_VAL(coins.sumTop, max, 1, maxCounts)}
	Counts getSinglesEachTop() {_LBUS_GET_SETTINGS_VAL(singles.eachTop)}
	void setSinglesEachTop(Counts max) {_LBUS_SET_SETTINGS_VAL(singles.eachTop, max, 1, maxCounts)}
	Counts getSinglesSumTop() {_LBUS_GET_SETTINGS_VAL(singles.sumTop)}
	void setSinglesSumTop(Counts max) {_LBUS_SET_SETTINGS_VAL(singles.sumTop, max, 1, maxCounts)}
	uint16_t getDelay(uint8_t module);
	void setDelay(uint8_t module, uint16_t delay);
	void getDelays(uint16_t delays[4]);
	void setDelays(const uint16_t delays[4]);

	static unsigned histBinToNanoseconds(HistogramBin bin);
	static unsigned histBinToNanoseconds(std::underlying_type<HistogramBin>::type bin)
	{
		return histBinToNanoseconds(static_cast<HistogramBin>(bin));
	}

	static constexpr Settings defaultSettings() noexcept { Settings s{}; defaultSettings(s); return s; }
	static constexpr void defaultSettings(Settings &s) noexcept
	{
		s.timer.top = maxTime;

		s.input[0].threshold = 100;
		s.input[0].edge = risingEdge;
		s.input[1].threshold = 100;
		s.input[1].edge = risingEdge;
		s.input[2].threshold = 100;
		s.input[2].edge = risingEdge;
		s.input[3].threshold = 100;
		s.input[3].edge = risingEdge;

		s.singles.eachEnable = 0x0F;
		s.singles.eachTop = maxCounts;
		s.singles.sumSelect = 0x0F;
		s.singles.sumTop = maxCounts;

		s.startStop[0].startMux = 0;
		s.startStop[0].stopMux = 2;
		s.startStop[0].stopDelay = 10;
		s.startStop[0].windowLength = 1;
		s.startStop[0].windowFrom = 80;
		s.startStop[0].condSelect = 1 << 0;
		s.startStop[0].histBinSize = bin4ns;
		s.startStop[0].histFrom = 0;

		s.startStop[1].startMux = 0;
		s.startStop[1].stopMux = 3;
		s.startStop[1].stopDelay = 10;
		s.startStop[1].windowLength = 1;
		s.startStop[1].windowFrom = 80;
		s.startStop[1].condSelect = 1 << 1;
		s.startStop[1].histBinSize = bin4ns;
		s.startStop[1].histFrom = 0;

		s.startStop[2].startMux = 1;
		s.startStop[2].stopMux = 2;
		s.startStop[2].stopDelay = 10;
		s.startStop[2].windowLength = 1;
		s.startStop[2].windowFrom = 80;
		s.startStop[2].condSelect = 1 << 2;
		s.startStop[2].histBinSize = bin4ns;
		s.startStop[2].histFrom = 0;

		s.startStop[3].startMux = 1;
		s.startStop[3].stopMux = 3;
		s.startStop[3].stopDelay = 10;
		s.startStop[3].windowLength = 1;
		s.startStop[3].windowFrom = 80;
		s.startStop[3].condSelect = 1 << 3;
		s.startStop[3].histBinSize = bin4ns;
		s.startStop[3].histFrom = 0;

		s.coins.eachEnable = 0x0F;
		s.coins.eachTop = maxCounts;
		s.coins.sumSelect = 0x0F;
		s.coins.sumTop = maxCounts;

		s.output.inSelect = 0;
	}

private:
	Settings settings{};
	std::atomic_bool stopRequested{true};
};

} // namespace lbus
