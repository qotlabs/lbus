// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include "array.h"
#include <lbus/correlator.h>

using namespace lbus;

void bindCorrelator(py::module &m)
{
	py::class_<Correlator, Device> correlator(m, "Correlator");

	using Settings = Correlator::Settings;
	class_<Settings> settings(correlator, "Settings");
	settings
		.def(py::init<>())
		.def_readwrite("timer", &Settings::timer)
		.def_array("input", &Settings::input)
		.def_readwrite("singles", &Settings::singles)
		.def_array("start_stop", &Settings::startStop)
		.def_readwrite("coins", &Settings::coins)
		.def_readwrite("output", &Settings::output);

	using Timer = Settings::Timer;
	py::class_<Timer>(settings, "Timer")
		.def(py::init<>())
		.def_readwrite("top", &Timer::top,
			"Exposure time in ms (1 ... 3.6e9)");

	using Input = Settings::Input;
	class_<Input>(settings, "Input")
		.def(py::init<>())
		.def_readwrite("threshold", &Input::threshold,
			"Detection threshold in 10mV steps (0 ... 500)")
		.def_readwrite("edge", &Input::edge,
			"Polarity: 0 - rising edge, 1 - falling edge");

	using Singles = Settings::Singles;
	py::class_<Singles>(settings, "Singles")
        .def(py::init<>())
		.def_readwrite("each_enable", &Singles::eachEnable,
	    	"Channel enable for counting singles (bits 0 - 3)")
		.def_readwrite("each_top", &Singles::eachTop,
	        "Maximum number of counts in each of the channels (1 ... 2^24-1)")
		.def_readwrite("sum_select", &Singles::sumSelect,
	        "Channel select for summing counts (bits 0 - 3)")
		.def_readwrite("sum_top", &Singles::sumTop,
			"Maximim number of the sum of counts (1 ... 2^24-1)");

	using StartStop = Settings::StartStop;
	py::class_<StartStop>(settings, "StartStop")
		.def(py::init<>())
		.def_property("stop_channel", BITFIELD(StartStop, stopChannel),
			"Stop channel (0 ... 3)")
		.def_property("start_channel", BITFIELD(StartStop, startChannel),
			"Start channel (0 ... 3)")
		.def_readwrite("stop_delay", &StartStop::stopDelay,
			"Stop delay in 16 ns increments (0 ... 63)")
		.def_readwrite("window_length", &StartStop::windowLength,
			"Window length in 4 ns increments (0 ... 15000)")
		.def_readwrite("window_from", &StartStop::windowFrom,
			"Beginning of the window in 2 ns increments (0 ... 60000)")
		.def_readwrite("cond_select", &StartStop::condSelect,
		    "Select conditional correlation channels (bits 0 - 3)")
		.def_readwrite("hist_bin_size", &StartStop::histBinSize,
			"Histogram bin size: 0-4 ns, 1-8 ns, 2-16 ns, 3-32 ns, 4-64 ns, 5-128 ns")
		.def_readwrite("hist_from", &StartStop::histFrom,
			"Histogram start in 2 ns increments (0 ... 60000)");

	using Coins = Settings::Coins;
	py::class_<Coins>(settings, "Coins")
	    .def(py::init<>())
		.def_readwrite("each_enable", &Coins::eachEnable,
	    	"Module enable for counting coincidences (bits 0 - 3)")
		.def_readwrite("each_top", &Coins::eachTop,
	    	"Maximum number of coincidences for each module (1 ... 2^24-1)")
		.def_readwrite("sum_select", &Coins::sumSelect,
	    	"Module select for summing coincidences (bits 0 - 3)")
		.def_readwrite("sum_top", &Coins::sumTop,
			"Maximim number of the sum of coinidences (1 ... 2^24-1)");

	using Output = Settings::Output;
	py::class_<Output>(settings, "Output")
		.def(py::init<>())
		.def_readwrite("in_select", &Output::inSelect,
			"Mux input channels to output (bits 0 - 3)")
		.def_property("in_inv", BITFIELD(Output, inInv),
			"Invert inputs")
		.def_property("out_inv", BITFIELD(Output, outInv),
			"Invert output");

	using Status = Correlator::Status;
	py::class_<Correlator::Status>(correlator, "Status")
		.def(py::init<>())
		.def_property("busy", BITFIELD(Status, busy),
			"Measurement in progress")
		.def_property("manual", BITFIELD(Status, manual),
			"Stopped manually")
		.def_property("timer", BITFIELD(Status, timer),
			"Stopped by timer")
		.def_property("single", BITFIELD(Status, single),
			"Stopped by singles")
		.def_property("single_sum", BITFIELD(Status, singleSum),
			"Stopped by sum of singles")
		.def_property("coin", BITFIELD(Status, coin),
			"Stopped by coins")
		.def_property("coin_sum", BITFIELD(Status, coinSum),
			"Stopped by sum of coins")
		.def_property("no_init", BITFIELD(Status, noinit))
		.def_property("error", BITFIELD(Status, error),
			"Internal error");

	using Results = Correlator::Results;
	class_<Results>(correlator, "Results")
		.def(py::init<>())
		.def_readwrite("index", &Results::index,
			"Autoincremented measurement index (1 ... 65535)")
		.def_readwrite("time", &Results::time,
			"How much time in ms did the measurement take")
		.def_array("singles", &Results::singles,
			"Single counts")
		.def_readwrite("singles_sum", &Results::singlesSum,
			"Sum of singles")
		.def_array("coins", &Results::coins,
			"Coincidence counts")
		.def_readwrite("coins_sum", &Results::coinsSum,
			"Sum of coins");

	using Histogram = Correlator::Histogram;
	class_<Histogram>(correlator, "Histogram")
		.def(py::init<>())
		.def_readonly_static("size", &Histogram::size,
			"Size of arrays")
		.def_array("counts", &Histogram::counts,
			"Counts for a given bin")
		.def_array("delays", &Histogram::delays,
			"Corresponding delays in nanoseconds (bin positions)")
		.def("bin_size_ns", &Histogram::binSizeNs,
			"Returns bin size in nanoseconds");

	using Polarity = Correlator::Polarity;
	py::enum_<Polarity>(correlator, "Polarity")
		.value("rising_edge", Polarity::risingEdge)
		.value("falling_edge", Polarity::fallingEdge)
		.export_values();

	using HistogramBin = Correlator::HistogramBin;
	using HistBinUnderlying = std::underlying_type<HistogramBin>::type;
	py::enum_<Correlator::HistogramBin>(correlator, "HistogramBin")
		.value("bin_4_ns", HistogramBin::bin4ns)
		.value("bin_8_ns", HistogramBin::bin8ns)
		.value("bin_16_ns", HistogramBin::bin16ns)
		.value("bin_32_ns", HistogramBin::bin32ns)
		.value("bin_64_ns", HistogramBin::bin64ns)
		.value("bin_128_ns", HistogramBin::bin128ns)
		.export_values();

	correlator
		.def_readonly_static("max_counts", &Correlator::maxCounts,
			"Maximum possible counts")
		.def_readonly_static("max_time", &Correlator::maxTime,
			"Maximum possible exposure time")
		.def_readwrite("instant", &Correlator::instant,
			"Get/set settings instantly (without caching)")
		.def_readwrite("synchronous", &Correlator::synchronous,
			"Whether functions like start() are synchronous")
		.def_readwrite("check_time", &Correlator::checkTime,
			"Time in ms for successive checks of status in wait()")
		.def_readwrite("min_wait_time", &Correlator::minWaitTime,
			"Time in ms for the first check of status in wait()")
		.def(py::init<>())
		.def("open", &Correlator::open)
		.def("get_allowed_pids", &Correlator::getAllowedPids)
		.def("read_settings", py::overload_cast<>(&Correlator::readSettings))
		.def("write_settings", py::overload_cast<const Settings&>(&Correlator::writeSettings))
		.def("write_settings", py::overload_cast<>(&Correlator::writeSettings))
		.def("get_status", py::overload_cast<>(&Correlator::getStatus, py::const_))
		.def("get_results", py::overload_cast<>(&Correlator::getResults, py::const_))
		.def("get_histogram", py::overload_cast<uint8_t>(&Correlator::getHistogram, py::const_))
		.def("start", &Correlator::start, py::arg("start") = true)
		.def("stop", &Correlator::stop)
		.def("wait", &Correlator::wait)
		.def("is_busy", &Correlator::isBusy)
		.def("get_exposure_time", &Correlator::getExposureTime)
		.def("set_exposure_time",
			py::overload_cast<Correlator::Time>(&Correlator::setExposureTime))
		.def("get_coins_each_top", &Correlator::getCoinsEachTop)
		.def("set_coins_each_top", &Correlator::setCoinsEachTop)
		.def("get_coins_sum_top", &Correlator::getCoinsSumTop)
		.def("set_coins_sum_top", &Correlator::setCoinsSumTop)
		.def("get_singles_each_top", &Correlator::getSinglesEachTop)
		.def("set_singles_each_top", &Correlator::setSinglesEachTop)
		.def("get_singles_sum_top", &Correlator::getSinglesSumTop)
		.def("set_singles_sum_top", &Correlator::setSinglesSumTop)
		.def("get_delay", &Correlator::getDelay)
		.def("set_delay", &Correlator::setDelay)
		.def("set_delays", [](Correlator &c, const std::array<uint16_t, 4> &delays)
			{ c.setDelays(delays.data()); })
		.def("get_delays", [](Correlator &c) {
			std::array<uint16_t, 4> delays;
			c.getDelays(delays.data());
			return delays;
		})
		.def_static("hist_bin_to_nanoseconds",
			py::overload_cast<HistogramBin>(&Correlator::histBinToNanoseconds))
		.def_static("hist_bin_to_nanoseconds",
			py::overload_cast<HistBinUnderlying>(&Correlator::histBinToNanoseconds))
		.def_property_readonly_static("default_settings", [](py::object)
			{ return Correlator::defaultSettings(); });
}
