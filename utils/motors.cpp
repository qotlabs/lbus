// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include <lbus/motors.h>

#include <iostream>
#include <string>
#include <cstring>

using lbus::Motors;
using lbus::Lbus;

enum class Command
{
	status,
	init,
	traj,
	move,
	zero
};

struct Parameters
{
	static constexpr int allMotors = -1;
	int motor;
	Command cmd;
	union
	{
		Motors::Trajectory traj;
		double angle;
	};
};

void printFormat()
{
	std::cout <<
	"Формат:\n"
	"motors N {status | init | traj | move | zero} [angle]\n"
	"N - номер двигателя (1..4 или all)\n"
	"status - прочитать текущие значения\n"
	"init - начальная установка\n"
	"traj (value) - shortest - двигаться по кратчайшей дуге,\n"
	"               unidir - двигаться всегда в положительном направлении\n"
	"move (angle) - переместиться в положение angle (в градусах)\n"
	"zero (angle) - установить нулевое положение, равное angle (в градусах);\n"
	"               значение сохраняется в энергонезависимой памяти"
	<< std::endl;
}

template<typename T> T ston(const char *str, size_t *pos);
template<> int ston(const char *str, size_t *pos) { return std::stoi(str, pos); }
template<> double ston(const char *str, size_t *pos) { return std::stod(str, pos); }

template<typename T>
bool strToNum(const char *str, T &num)
{
	size_t pos;
	try
	{
		num = ston<T>(str, &pos);
	}
	catch(std::logic_error &)
	{
		return false;
	}
	if(str[pos] != '\0')
		return false;
	return true;
}

void parse(int argc, const char *argv[], Parameters &p)
{
	auto motorArg = argv[1];
	auto cmdArg = argv[2];
	auto paramArg = argv[3];

	if(argc < 3)
	{
		printFormat();
		exit(-1);
	}

	if(strcmp(motorArg, "all") == 0)
	{
		p.motor = Parameters::allMotors;
	}
	else
	{
		bool success = strToNum(motorArg, p.motor);
		if(!success || p.motor < 1 || p.motor > 4 )
		{
			std::cerr << "Указан неверный номер мотора = '" << motorArg
					  << "'. Возможные значения 1..4 или all" << std::endl;
			exit(-1);
		}
		p.motor -= 1; // Start numeration from 0
	}

	if(strcmp(cmdArg, "status") == 0)
	{
		p.cmd = Command::status;
	}
	else if(strcmp(cmdArg, "init") == 0)
	{
		p.cmd = Command::init;
	}
	else if(argc < 4)
	{
		printFormat();
		exit(-1);
	}
	else if(strcmp(cmdArg, "traj") == 0)
	{
		p.cmd = Command::traj;
		if(strcmp(paramArg, "shortest") == 0)
			p.traj = Motors::shortest;
		else if(strcmp(paramArg, "unidir") == 0)
			p.traj = Motors::unidir;
		else
		{
			std::cerr << "Для команды traj указан неверный параметр = '" << paramArg
					  << "'.  Возможные значения 'shortest' или 'unidir'" << std::endl;
			exit(-1);
		}
	}
	else if(strcmp(cmdArg, "move") == 0)
	{
		p.cmd = Command::move;
		if(!strToNum(paramArg, p.angle))
		{
			std::cerr << "Указан неверный угол поворота = '"
					  << paramArg << "'" << std::endl;
			exit(-1);
		}
	}
	else if(strcmp(cmdArg, "zero") == 0)
	{
		p.cmd = Command::zero;
		if(!strToNum(paramArg, p.angle))
		{
			std::cerr << "Указан неверный нулевой угол = '"
					  << paramArg << "'" << std::endl;
			exit(-1);
		}
	}
	else
	{
		std::cerr << "Указана неверная команда = '" << cmdArg << "'" << std::endl;
		exit(-1);
	}
}

void process(Motors &motors, const Parameters &p)
{
	switch(p.cmd)
	{
	case Command::status:
		Motors::Settings s;
		motors.readSettings(p.motor, s);
		std::cout.setf(std::ios::fixed, std::ios::floatfield);
		std::cout.precision(1);
		std::cout << "zero: " << 0.1*s.zero << " град\n"
				  << "angle: " << 0.1*s.angle << " град\n"
				  << "traj: " << (s.trajectory == Motors::unidir ? "unidir" : "shortest") << "\n"
				  << "status: ";
		switch(s.status)
		{
		case Motors::noinit: std::cout << "не инициализирован" << std::endl; break;
		case Motors::initing: std::cout << "идёт начальная установка" << std::endl; break;
		case Motors::ready: std::cout << "готов" << std::endl; break;
		case Motors::moving: std::cout << "движется" << std::endl; break;
		case Motors::initError: std::cout << "ошибка при начальной установке" << std::endl; break;
		}
		break;
	case Command::init:
		motors.init(p.motor);
		break;
	case Command::traj:
		motors.setTrajectory(p.motor, p.traj);
		break;
	case Command::move:
		motors.move(p.motor, p.angle);
		break;
	case Command::zero:
		motors.setZero(p.motor, p.angle);
		break;
	}
}

int motorIdToAddress(int &id)
{
	constexpr int addr01 = 2;	// Address of motors 0 and 1
	constexpr int addr23 = 3;	// Address of motors 2 and 3
	switch(id)
	{
	case 0: case 1:
		return addr01;
	case 2: case 3:
		id -= 2;
		return addr23;
	}
	return 0;
}

int main(int argc, const char *argv[])
{
	Parameters p;
	parse(argc, argv, p);
	auto buses = Lbus::scan();
	if(buses.empty())
	{
		std::cerr << "Шина LBUS <=> USB не подключена" << std::endl;
		return -1;
	}
	std::string &bus = buses.front();
	try
	{
		if(p.motor != Parameters::allMotors)
		{
			std::cout << "Мотор " << std::to_string(p.motor + 1) << std::endl;
			Motors motors;
			motors.open(bus, motorIdToAddress(p.motor));
			process(motors, p);
		}
		else
		{
			Motors motors1, motors2;
			motors1.synchronous = false;
			motors2.synchronous = false;
			p.motor = 0;
			motors1.open(bus, motorIdToAddress(p.motor));
			std::cout << "Мотор 1" << std::endl;
			process(motors1, p);
			p.motor++;
			std::cout << "\nМотор 2" << std::endl;
			process(motors1, p);
			p.motor++;
			motors2.open(bus, motorIdToAddress(p.motor));
			std::cout << "\nМотор 3" << std::endl;
			process(motors2, p);
			p.motor++;
			std::cout << "\nМотор 4" << std::endl;
			process(motors2, p);
			if(p.cmd == Command::init || p.cmd == Command::move)
			{
				motors1.wait();
				motors2.wait();
			}
		}
	}
	catch(lbus::Exception &e)
	{
		std::cerr << "Ошибка LBUS\n" << e.what() << std::endl;
		return -1;
	}
	catch(std::exception &e)
	{
		std::cerr << "Непредвиденная ошибка\n" << e.what() << std::endl;
		return -1;
	}
	std::cout << "Выполнено успешно" << std::endl;
	return 0;
} 
