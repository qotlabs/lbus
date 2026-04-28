// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include "main.h"
#include <lbus/motors.h>

using namespace lbus;

void bindMotors(py::module &m)
{
	py::class_<Motors, Device> motors(m, "Motors");

	py::class_<Motors::Settings>(motors, "Settings")
		.def(py::init<>())
		.def_readwrite("zero", &Motors::Settings::zero,
			"Zero position in 0.1 deg steps (-3600 ... 3600)")
		.def_readwrite("angle", &Motors::Settings::angle,
			"Angle w.r.t. zero in 0.1 deg steps (-3600 ... 3600)")
		.def_readwrite("trajectory", &Motors::Settings::trajectory,
			"0 - shortest arc, 1 - single direction")
		.def_readwrite("status", &Motors::Settings::status,
			"See enum Status (0 ... 4)");

	py::enum_<Motors::Trajectory>(motors, "Trajectory")
		.value("shortest", Motors::Trajectory::shortest, "Move along the shortest arc")
		.value("unidir", Motors::Trajectory::unidir, "Move only in one direction")
		.export_values();

	py::enum_<Motors::Status>(motors, "Status")
		.value("no_init", Motors::Status::noinit, "Not initialized")
		.value("initing", Motors::Status::initing, "Initialization in progress")
		.value("ready", Motors::Status::ready, "Ready for moving")
		.value("moving", Motors::Status::moving, "Motors are moving")
		.value("init_error", Motors::Status::initError, "Error while init")
		.export_values();

	motors
		.def_readwrite("synchronous", &Motors::synchronous)
		.def_readwrite("check_time", &Motors::checkTime)
		.def(py::init<>())
		.def("get_allowed_pids", &Motors::getAllowedPids)
		.def("read_settings", py::overload_cast<unsigned>(&Motors::readSettings, py::const_))
		.def("write_settings", &Motors::writeSettings)
		.def("init", py::overload_cast<unsigned>(&Motors::init))
		.def("init", py::overload_cast<>(&Motors::init))
		.def("wait", py::overload_cast<unsigned>(&Motors::wait, py::const_))
		.def("wait", py::overload_cast<>(&Motors::wait, py::const_))
		.def("is_ready", py::overload_cast<unsigned>(&Motors::isReady, py::const_))
		.def("is_ready", py::overload_cast<>(&Motors::isReady, py::const_))
		.def("get_status", &Motors::getStatus)
		.def("move", &Motors::move)
		.def("move2", &Motors::move2)
		.def("get_zero", &Motors::getZero)
		.def("set_zero", &Motors::setZero)
		.def("get_angle", &Motors::getAngle)
		.def("get_trajectory", &Motors::getTrajectory)
		.def("set_trajectory", &Motors::setTrajectory)
		;
}
