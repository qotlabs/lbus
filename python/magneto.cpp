// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/magneto.h>
#include <pybind11/stl.h>

using namespace lbus;

void bindMagneto(py::module &m)
{
	py::class_<Magneto, Device> magneto(m, "Magneto");

	using SettingsDC = Magneto::SettingsDC;
	py::class_<SettingsDC>(magneto, "SettingsDC")
		.def(py::init<>())
		.def_property("enabled", BITFIELD(SettingsDC, enabled),
					  "Whether the channel is enabled.")
		.def_property("ttl0", BITFIELD(SettingsDC, ttl0),
					  "Switch currents by TTL0 input.")
		.def_property("ttl1", BITFIELD(SettingsDC, ttl1),
					  "Switch currents by TTL1 input.")
		.def_readwrite("curr_set0", &SettingsDC::currSet0,
					   "Current setting when TTL input is low (* 1 mA).")
		.def_readwrite("curr_set1", &SettingsDC::currSet1,
					   "Current setting when TTL input is high (* 1 mA).")
		.def_readwrite("curr_set_max", &SettingsDC::currSetMax,
					   "Maximal current setting (* 1 mA).")
		.def_readwrite("slope", &SettingsDC::slope,
					   "Calibration slope.")
		.def_readwrite("offset", &SettingsDC::offset,
					   "Calibration offset.");

	using Range = Magneto::Range;
	py::enum_<Range>(magneto, "Range")
		.value("gs_0_88", Range::gs0_88, "Range = 0.88 gauss.")
		.value("gs_1_3", Range::gs1_3, "Range = 1.3 gauss.")
		.value("gs_1_9", Range::gs1_9, "Range = 1.9 gauss.")
		.value("gs_2_5", Range::gs2_5, "Range = 2.5 gauss.")
		.value("gs_4_0", Range::gs4_0, "Range = 4.0 gauss.")
		.value("gs_4_7", Range::gs4_7, "Range = 4.7 gauss.")
		.value("gs_5_6", Range::gs5_6, "Range = 5.6 gauss.")
		.value("gs_8_1", Range::gs8_1, "Range = 8.1 gauss.")
		.export_values();

	using SampleRate = Magneto::SampleRate;
	py::enum_<SampleRate>(magneto, "SampleRate")
		.value("rate_0_75_Hz", SampleRate::rate0_75Hz, "Rate = 0.75 Hz.")
		.value("rate_1_5_Hz", SampleRate::rate1_5Hz, "Rate = 1.5 Hz.")
		.value("rate_3_Hz", SampleRate::rate3Hz, "Rate = 3.0 Hz.")
		.value("rate_7_5Hz", SampleRate::rate7_5Hz, "Rate = 7.5 Hz.")
		.value("rate_15_Hz", SampleRate::rate15Hz, "Rate = 15 Hz.")
		.value("rate_30_Hz", SampleRate::rate30Hz, "Rate = 30 Hz.")
		.value("rate_75_Hz", SampleRate::rate75Hz, "Rate = 75 Hz.")
		.export_values();

	using Average = Magneto::Average;
	py::enum_<Average>(magneto, "Average")
		.value("avg1", Average::avg1, "No average.")
		.value("avg2", Average::avg2, "Average over 2 samples.")
		.value("avg4", Average::avg4, "Average over 4 samples.")
		.value("avg8", Average::avg8, "Average over 8 samples.")
		.export_values();

	using Bias = Magneto::Bias;
	py::enum_<Bias>(magneto, "Bias")
		.value("zero", Bias::zero, "Zero bias.")
		.value("positive", Bias::positive, "Fixed bias with positive polarity.")
		.value("negative", Bias::negative, "Fixed bias with negative polarity.")
		.export_values();

	using SettingsCompass = Magneto::SettingsCompass;
	py::class_<SettingsCompass>(magneto, "SettingsCompass")
		.def(py::init<>())
		.def_readwrite("range", &SettingsCompass::range, "Measurement range.")
		.def_readwrite("rate", &SettingsCompass::rate, "Sample rate.")
		.def_readwrite("average", &SettingsCompass::average, "Number of averaged samples.")
		.def_readwrite("bias", &SettingsCompass::bias, "Bias mode.");

	using Induction = Magneto::Induction;
	py::class_<Induction>(magneto, "Induction")
		.def(py::init<>())
		.def_readwrite("x", &Induction::x, "X-axis magnetic induction in gauss.")
		.def_readwrite("y", &Induction::y, "Y-axis magnetic induction in gauss.")
		.def_readwrite("z", &Induction::z, "Z-axis magnetic induction in gauss.");

	magneto
		.def(py::init<>())
		.def("get_channel_num_dc", &Magneto::getChannelNumDC,
			 "Get the number of DC channels.")
		.def("get_channel_num_compass", &Magneto::getChannelNumCompass,
			 "Get the number of compass channels.")
		.def("read_settings_dc", &Magneto::readSettingsDC, py::arg("channel"),
			 "Read DC settings for the given channel.")
		.def("read_settings_compass", &Magneto::readSettingsCompass, py::arg("channel"),
			 "Read compass settings for the given channel.")
		.def("write_settings_dc", &Magneto::writeSettingsDC,
			 py::arg("channel"), py::arg("s"),
			 "Write DC settings for the given channel.")
		.def("write_settings_compass", &Magneto::writeSettingsCompass,
			 py::arg("channel"), py::arg("s"),
			 "Write compass settings for the given channel.")
		.def("set_current", &Magneto::setCurrent,
			 py::arg("channel"), py::arg("mA0"), py::arg("mA1") = std::nullopt,
			 "Set current values.")
		.def("get_current_specified",
			 py::overload_cast<unsigned>(&Magneto::getCurrentSpecified, py::const_),
			 py::arg("channel"), "Get specified current value in mA.")
		.def("get_current_specified2", [](const Magneto &self, unsigned channel) {
				std::tuple<int16_t, int16_t> mA;
				self.getCurrentSpecified(channel, std::get<0>(mA), std::get<1>(mA));
				return mA;
			 },
			 py::arg("channel"), "Get both specified current values in mA.")
		.def("get_current_actual", &Magneto::getCurrentActual, py::arg("channel"),
			 "Get the actual measured current value in mA for the given channel.")
		.def("measure", &Magneto::measure, py::arg("channel"),
			 "Measure magnetic induction for the given compass channel.")
		.def("save_to_flash", &Magneto::saveToFlash,
			 "Save calibration and LBUS address to device flash memory.");
}
