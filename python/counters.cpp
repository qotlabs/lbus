// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/counters.h>

using namespace lbus;

void bindCounters(py::module &m)
{
	py::class_<Counters, Device> counters(m, "Counters");

	py::class_<Counters::Settings>(counters, "Settings")
		.def(py::init<>())
		.def_readwrite("time_top", &Counters::Settings::timeTop,
			"Exposure time (* 10 ms, 1 ... 50000)")
		.def_readwrite("counts_top", &Counters::Settings::countsTop,
			"Maximum number of counts (1 ... 65535)");

	py::class_<Counters::Results>(counters, "Results")
		.def(py::init<>())
		.def_readwrite("status", &Counters::Results::status,
			"See enum Status")
		.def_readwrite("index", &Counters::Results::index,
			"Autoincremented measurement index")
		.def_readwrite("time", &Counters::Results::time,
			"Actual measurement time (* 0.1 ms)")
		.def_readwrite("counts1", &Counters::Results::counts1,
			"Detected counts in channel #1")
		.def_readwrite("counts2", &Counters::Results::counts2,
			"Detected counts in channel #2");

	py::enum_<Counters::Status>(counters, "Status")
		.value("unknown", Counters::Status::unknown,
			   "Unknown (no measurements were performed so far)")
		.value("busy", Counters::Status::busy,
			   "Measurement in progress")
		.value("stopped_by_timer", Counters::Status::stoppedByTimer,
			   "Stopped by timer")
		.value("stopped_by_counts", Counters::Status::stoppedByCounts,
			   "Max counts reached")
		.value("stopped_manually", Counters::Status::stoppedManually,
			   "Stopped manually")
		.export_values();

	counters
		.def_readonly_static("max_counts", &Counters::maxCounts,
			"Maximum possible counts")
		.def_readonly_static("max_time", &Counters::maxTime,
			"Maximum possible exposure time")
		.def_readwrite("synchronous", &Counters::synchronous,
			"Whether functions like start() are synchronous")
		.def_readwrite("check_time", &Counters::checkTime,
			"Time in ms for successive checks of status in wait()")
		.def_readwrite("min_wait_time", &Counters::minWaitTime,
			"Time in ms for the first check of status in wait()")
		.def(py::init<>())
		.def("get_allowed_pids", &Counters::getAllowedPids)
		.def("read_settings", py::overload_cast<>(&Counters::readSettings, py::const_))
		.def("write_settings",
			py::overload_cast<const Counters::Settings&>(&Counters::writeSettings))
		.def("get_status", py::overload_cast<>(&Counters::getStatus, py::const_))
		.def("get_results", py::overload_cast<>(&Counters::getResults, py::const_))
		.def("is_busy", &Counters::isBusy)
		.def("start", &Counters::start, py::arg("start") = true)
		.def("stop", &Counters::stop)
		.def("wait", &Counters::wait)
// TODO
//		.def("read_settings", [](const Counters &counters) {
//			using std::get;
//			std::tuple<Counters::Counts, double> res;
//			counters.readSettings(get<0>(res), get<1>(res));
//			return res;
//		})
//		.def("write_settings",
//			py::overload_cast<Counters::Counts, double>(&Counters::writeSettings),
//			py::arg("counts"), py::arg("time_ms"))
//		.def("get_results", [](const Counters &counters) {
//			using std::get;
//			std::tuple<Counters::Counts, Counters::Counts, double> res;
//			counters.getResults(get<0>(res), get<1>(res), get<2>(res));
//			return res;
//		})
		;
}
