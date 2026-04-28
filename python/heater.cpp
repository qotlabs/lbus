// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/heater.h>

using namespace lbus;

void bindHeater(py::module &m)
{
	py::class_<Heater, Device> heater(m, "Heater");

	py::class_<Heater::Settings>(heater, "Settings")
		.def(py::init<>())
		.def_readwrite("temp_set", &Heater::Settings::tempSet,
			"Temperature setting (* 0.01 deg)")
		.def_readwrite("fit", &Heater::Settings::fit,
			"Sensor characteristic approximation (1 - linear, 2 - Steinhart-Hart)")
		.def_readwrite("point_temp0", &Heater::Settings::pointTemp0,
			"Reference temperature of linear sensor (* 1.0 deg)")
		.def_readwrite("point_res0", &Heater::Settings::pointRes0,
			"Reference resistance of linear sensor (* 0.1 Ohm)")
		.def_readwrite("point_slope", &Heater::Settings::pointSlope,
			"Slope of linear sensor characteristic (* 1e-6 1/deg)")
		.def_readwrite("point_temp1", &Heater::Settings::pointTemp1,
			"Temperature at point 1 of termistor characteristic (* 1 deg)")
		.def_readwrite("point_res1", &Heater::Settings::pointRes1,
			"Resistance at point 1 of termistor characteristic (* 0.1 Ohm)")
		.def_readwrite("point_temp2", &Heater::Settings::pointTemp2,
			"Point 2 temperature")
		.def_readwrite("point_res2", &Heater::Settings::pointRes2,
			"Point 2 resistance")
		.def_readwrite("point_temp3", &Heater::Settings::pointTemp3,
			"Point 3 temperature")
		.def_readwrite("point_res3", &Heater::Settings::pointRes3,
			"Point 3 resistance")
		.def_readwrite("negative", &Heater::Settings::negative,
			"Negative polarity of feedback")
		.def_readwrite("gain", &Heater::Settings::gain,
			"Gain (* 0.01 V/deg)")
		.def_readwrite("tau1", &Heater::Settings::tau1,
			"tau1 (* 0.01 s)")
		.def_readwrite("tau2", &Heater::Settings::tau2,
			"tau2 (* 0.01 s)")
		.def_readwrite("soft_switch", &Heater::Settings::softSwitch,
			"Time of soft switch (* 1 s)")
		.def_readwrite("u_pwr", &Heater::Settings::uPwr,
			"Power voltage (* 0.1 V)")
		.def_readwrite("u_act_mfs", &Heater::Settings::uActMfs,
			"Full scale of output voltage < 0 (* 0.1 V)")
		.def_readwrite("u_act_pfs", &Heater::Settings::uActPfs,
			"Full scale of output voltage > 0 (* 0.1 V)")
		.def_readwrite("temp_set_min", &Heater::Settings::tempSetMin,
			"Minimal temperature setting (* 1.0 deg)")
		.def_readwrite("temp_set_max", &Heater::Settings::tempSetMax,
			"Maximal temperature setting (* 1.0 deg)")
		.def_readwrite("temp_min", &Heater::Settings::tempMin,
			"Minimal allowable temperature (* 1.0 deg)")
		.def_readwrite("temp_max", &Heater::Settings::tempMax,
			"Maximal allowable temperature (* 1.0 deg)")
		.def_readwrite("temp_dev", &Heater::Settings::tempDev,
			"Allowable temperature deviation (absolute value) (* 0.1 deg)");

	py::class_<Heater::Status>(heater, "Status")
		.def(py::init<>())
		.def_readwrite("state", &Heater::Status::state,
			"On read: state, on write: 0 - off, 1 - on")
		.def_readwrite("resistance", &Heater::Status::resistance,
			"Sensor resistance")
		.def_readwrite("temperature", &Heater::Status::temperature,
			"Sensor temperature (* 0.01 deg)")
		.def_readwrite("u_act", &Heater::Status::uAct,
			"Voltage on Peltier element")
		.def_readwrite("u_pwr", &Heater::Status::uPwr,
			"Power on Peltier element (* 0.1 V)");

	py::enum_<Heater::Fit>(heater, "Fit")
		.value("linear", Heater::Fit::linear,
			   "Linear sensor characteristic fit")
		.value("steinhart_hart", Heater::Fit::steinhartHart,
			   "Steinhart - Hart sensor characteristic fit")
		.export_values();

	py::enum_<Heater::State>(heater, "State")
		.value("suspended", Heater::State::suspended, "Turned off")
		.value("startup", Heater::State::startup, "PWM DAC is turning on")
		.value("rampon", Heater::State::rampon, "Smooth turn on")
		.value("active", Heater::State::active, "Active")
		.value("reached", Heater::State::reached, "Temperature reached its setting")
		.export_values();

	heater
		.def_readwrite("synchronous", &Heater::synchronous,
			"Whether functions like setTemperature() are synchronous")
		.def_readwrite("check_time", &Heater::checkTime,
			"Time in ms for state check in turnOn()")
		.def_readwrite("timeout", &Heater::timeout,
			"Timeout for wait() in seconds (0 = infinity)")
		.def(py::init<>())
		.def("get_allowed_pids", &Heater::getAllowedPids)
		.def("read_settings", py::overload_cast<>(&Heater::readSettings, py::const_))
		.def("write_settings", &Heater::writeSettings)
		.def("get_status", py::overload_cast<>(&Heater::getStatus, py::const_))
		.def("get_state", &Heater::getState)
		.def("turn_on", &Heater::turnOn, py::arg("on") = true)
		.def("turn_off", &Heater::turnOff)
		.def("is_on", &Heater::isOn)
		.def("is_reached", &Heater::isReached)
		.def("get_temperature_actual", &Heater::getTemperatureActual,
			"Returns actual temperature from sensor in degrees")
		.def("get_temperature_specified", &Heater::getTemperatureSpecified,
			"Returns specified temperature in degrees")
		.def("set_temperature", &Heater::setTemperature)
		.def("wait", &Heater::wait)
		.def_property_readonly_static("default_settings", [](py::object)
			{ return Heater::defaultSettings(); });
}
