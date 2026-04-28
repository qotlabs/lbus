// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include "array.h"
#include <lbus/regulator.h>

using namespace lbus;

#define GET_SEQ(getter, type) \
	[](const Regulator &r) { std::array<type, 8> a; r.getter(a.data()); return a; }

#define SET_SEQ(setter, type) \
	[](Regulator &r, const std::array<type, 8> &a) { r.setter(a.data()); }

void bindRegulator(py::module &m)
{
	py::class_<Regulator, Device> regulator(m, "Regulator");

	using Settings = Regulator::Settings;
	py::class_<Settings>(regulator, "Settings")
		.def(py::init<>())
		.def_readwrite("led", &Settings::led, "LED on/off (bit 0)")
		.def_readwrite("behavior", &Settings::behavior, "Behavior control")
		.def_property("dds", BITFIELD(Settings, dds), "Enable DDS")
		.def_property("external_manual_synchro", BITFIELD(Settings, externalManualSynchro),
			"Enable external synchronization input")
		.def_property("analog_input", BITFIELD(Settings, analogInput),
			"Enable analog input")
		.def_property("invert_output", BITFIELD(Settings, invertOutput),
			"Invert output signal")
		.def_readwrite("amplifier", &Settings::amplifier, "Amplifier coefficient")
		.def_readwrite("integrator", &Settings::integrator, "Integral coefficient")
		.def_readwrite("differentiator", &Settings::differentiator, "Differential coefficient")
		.def_readwrite("filter", &Settings::filter, "Filter coefficient");

	using Status = Regulator::Status;
	py::class_<Status>(regulator, "Status")
		.def(py::init<>())
		.def_readwrite("process_input", &Status::processInput,
			"Input to the regulated process")
		.def_readwrite("actual_output", &Status::actualOutput,
			"Actual output from the regulated process");

	using Sequence = Regulator::Sequence;
	class_<Sequence>(regulator, "Sequence")
		.def(py::init<>())
		.def_array("time_interval", &Sequence::timeInterval,
			"Time intervals (* 20 ns) for different events in the sequence")
		.def_array("dds_switch", &Sequence::ddsSwitch,
			"Enable or disable DDS output (depending on the setting invertOutput)")
		.def_array("ramp_switch", &Sequence::rampSwitch,
			"Apply amplitude ramp to the output signal in the given time intervals")
		.def_array("memory", &Sequence::memory,
			"Use manual output value instead of memorized value from the previous "
			"regulated interval.")
		.def_array("phase_shift", &Sequence::phaseShift,
			"Apply phase shift by 180 degrees to the signal in the given time intervals")
		.def_readwrite("ramp_decrement", &Sequence::rampDecrement, "Ramp decrement speed")
		.def_readwrite("ramp_increment", &Sequence::rampIncrement, "Ramp increment speed")
		.def("is_valid", py::overload_cast<>(&Sequence::isValid, py::const_),
			"Check whether this sequence is valid");

	using Mode = Regulator::Mode;
	py::enum_<Mode>(regulator, "Mode")
		.value("manual", Mode::manual,
			"Turn off regulator, only manual output is relevant")
		.value("normal", Mode::normal,
			"Turn on regulator, target input is relevant")
		.export_values();

	using RampLimitType = Regulator::RampLimitType;
	py::enum_<RampLimitType>(regulator, "RampLimitType")
		.value("upper", RampLimitType::upper, "Upper ramp limit")
		.value("lower", RampLimitType::lower, "Lower ramp limit")
		.export_values();

	regulator
		.def(py::init<>())
		.def("get_allowed_pids", &Regulator::getAllowedPids)
		.def("read_settings", py::overload_cast<>(&Regulator::readSettings, py::const_))
		.def("write_settings", &Regulator::writeSettings)
		.def("get_status", py::overload_cast<>(&Regulator::getStatus, py::const_))
		.def("get_mode", &Regulator::getMode)
		.def("set_mode", &Regulator::setMode)
		.def("get_manual_input", &Regulator::getManualInput)
		.def("set_manual_input", &Regulator::setManualInput)
		.def("get_target_output", &Regulator::getTargetOutput)
		.def("set_target_output", &Regulator::setTargetOutput)
		.def("get_dds_frequency", &Regulator::getDdsFrequency, "Get DDS frequency in Hertz")
		.def("set_dds_frequency", &Regulator::setDdsFrequency, py::arg("Hz"),
			 "Set DDS frequency in Hertz")
		.def("get_ramp_limit_type", &Regulator::getRampLimitType)
		.def("set_ramp_limit_type", &Regulator::setRampLimitType)
		.def("read_sequence", py::overload_cast<>(&Regulator::readSequence, py::const_))
		.def("write_sequence", &Regulator::writeSequence)
		.def("get_seq_time_interval",
			 py::overload_cast<unsigned>(&Regulator::getSeqTimeInterval, py::const_),
			 py::arg("interval"))
		.def("set_seq_time_interval",
			 py::overload_cast<unsigned, uint32_t>(&Regulator::setSeqTimeInterval),
			 py::arg("interval"), py::arg("time"))
		.def("get_seq_time_interval", GET_SEQ(getSeqTimeInterval, uint32_t))
		.def("set_seq_time_interval", SET_SEQ(setSeqTimeInterval, uint32_t))
		.def("get_seq_dds_switch", GET_SEQ(getSeqDdsSwitch, uint8_t))
		.def("set_seq_dds_switch", SET_SEQ(setSeqDdsSwitch, uint8_t))
		.def("get_seq_ramp_switch", GET_SEQ(getSeqRampSwitch, uint8_t))
		.def("set_seq_ramp_switch", SET_SEQ(setSeqRampSwitch, uint8_t))
		.def("get_seq_memory", GET_SEQ(getSeqMemory, uint8_t))
		.def("set_seq_memory", SET_SEQ(setSeqMemory, uint8_t))
		.def("get_seq_phase_shift", GET_SEQ(getSeqPhaseShift, uint8_t))
		.def("set_seq_phase_shift", SET_SEQ(setSeqPhaseShift, uint8_t))
		;
}
