// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#include <unistd.h>
#include <math.h>
#include <string.h>
#include <signal.h>
#include <getopt.h>
#include <err.h>
#include <time.h>

#include <lbus/heater.h>
#include <lbus/correlator.h>

#define COUNTERS 4
#define STEP     0.1
#define TIMESTEP 6.0
#define AVGTIME  0.5
#define NEAR     false
#define CORRELATOR	1
#define HEATER	10
//#define FAKE

using namespace lbus;

struct Parameters
{
	double t1 = 20;		// First temperature to measure
	double t2 = 25;		// Last temperature to measure
	double step = STEP;	// Temperature step
	double timestep = TIMESTEP;		// Time between steps
	double avgtime = AVGTIME;		// Measurement time for each point
	int sign = 1;		// sign = +1: t1 < t2, sign = -1: t1 > t2
	bool near = NEAR;	// If near == true then perform scan starting from the temperature
						// which is closer to the current temperature
	Address corrAddr = CORRELATOR;	// Correlator address
	Address heaterAddr = HEATER;	// Heater address
};

Heater heater;
Correlator correlator;

void print_usage(const char *prog_name)
{
	fprintf(stderr, "Usage: %s file t1 t2 options\n", prog_name);
	fprintf(stderr,
		"Scan temperature and measure coincidences.\n"
		"PARAMETERS\n"
		"  file                   Log file name.\n"
		"  t1                     First temperature to measure (deg).\n"
		"  t2                     Last temperature to measure (deg).\n"
		"OPTIONS\n"
		"  -?  --help             Display this usage information.\n"
		"  -s  --step <val>       Temperature step. Default: %.1f deg.\n"
		"  -t  --timestep <val>   Time between steps. Default: %.1f sec.\n"
		"  -a  --avgtime <val>    Measurement time for each point. Default: %.3f sec.\n"
		"  -n  --near             Select scan t1->t2 or t2->t1 depending on the current temperature. Default: %s.\n"
		"  -c  --correlator <val> LBUS correlator address. Default %d.\n"
		"  -h  --heater <val>     LBUS heater address. Default %d.\n"
		,
		STEP, TIMESTEP, AVGTIME, (NEAR ? "true" : "false"), CORRELATOR, HEATER);
	exit(-1);
	return;
}

void parse_options(int argc, char *argv[], Parameters &params)
{
	int option = 0;
	const char* const sopt = ":s:d:t:a:nc:h:";
	const struct option lopt[] = {
		{"help", no_argument, NULL, '?'},
		{"step", required_argument, NULL, 's'},
		{"timestep", required_argument, NULL, 't'},
		{"avgtime", required_argument, NULL, 'a'},
		{"near", no_argument, NULL, 'n'},
		{"correlator", required_argument, NULL, 'c'},
		{"heater", required_argument, NULL, 'h'},
		{NULL, 0, NULL, 0}};
	const char* program_name = argv[0];
	argc -= 3; argv += 3;	// Skip 3 parameters
	do
	{
		option = getopt_long_only(argc, argv, sopt, lopt, NULL);
		switch(option)
		{
		case '?':
			print_usage(program_name);
			break;
		case 's':
			if(sscanf(optarg, "%lf", &params.step) != 1)
				errx(-1, "cannot parse --step option!");
			break;
		case 't':
			if(sscanf(optarg, "%lf", &params.timestep) != 1)
				errx(-1, "cannot parse --timestep option!");
			break;
		case 'a':
			if(sscanf(optarg, "%lf", &params.avgtime) != 1)
				errx(-1, "cannot parse --avgtime option!");
			break;
		case 'n':
			params.near = !params.near;
			break;
		case 'c':
			if(sscanf(optarg, "%hhd", &params.corrAddr) != 1)
				errx(-1, "cannot parse --correlator option!");
			break;
		case 'h':
			if(sscanf(optarg, "%hhd", &params.heaterAddr) != 1)
				errx(-1, "cannot parse --heater option!");
			break;
		case -1:
			break;
		case ':':
			errx(-1, "missing argument for option -%c", optopt);
		default:
			errx(-1, "unknown option!");
		}
	}
	while(option != -1);
}

void print_header(FILE *file)
{
	int i;
	fprintf(file, "%8s", "Tset");
	fprintf(file, "%9s", "Tact");
	for(i = 0; i < COUNTERS; i++)
		fprintf(file, "%9s%d", "N", i+1);
	for(i = 0; i < COUNTERS; i++)
		fprintf(file, "%8s%d", "C", i+1);
	fprintf(file, "%9s", "Time");
	fprintf(file, "%11s\n", "MeasTime");
	return;
}

void print_data(FILE *file, double tset, double tact, const Correlator::Results &results, double time)
{
	int i;
	fprintf(file, "%8.2f", tset);
	fprintf(file, " %8.2f", tact);
	for(i = 0; i < COUNTERS; i++)
		fprintf(file, " %9d", results.singles[i]);
	for(i = 0; i < COUNTERS; i++)
		fprintf(file, " %8d", results.coins[i]);
	fprintf(file, " %8.1f", time);
	fprintf(file, " %10.3f\n", results.time/1000.);
	return;
}

// Get current time in seconds from CLOCK_MONOTONIC
double current_time(void)
{
	struct timespec time;
	clock_gettime(CLOCK_MONOTONIC, &time);
	return time.tv_sec + 1.e-9 * time.tv_nsec;
}

// Wait until given time
void wait_until(double time)
{
	double currtime = current_time();
	while(currtime < time)
	{
		usleep(1000);	// 1ms resolution
		currtime = current_time();
	}
	return;
}

// SIGINT (Ctrl+C) callback function
void exit_handler(int sig __attribute__((unused)))
{
	try
	{
#ifndef FAKE
		heater.turnOff();
		correlator.stop();
#endif
	}
	catch(...)
	{
		errx(-1, "cannot turn off heater!");
	}
	printf("\n");
	exit(0);
}

int main(int argc, char *argv[])
{
	struct sigaction signal_act{};
	signal_act.sa_handler = exit_handler;
	sigaction(SIGINT, &signal_act, NULL);

	if(argc < 4)
	{
		print_usage(argv[0]);
		return -1;
	}

	Parameters params;
	FILE *file = fopen(argv[1], "w");
	if(!file)
		err(-1, "cannot open file '%s'!", argv[1]);
	if(sscanf(argv[2], "%lf", &params.t1) != 1)
		errx(-1, "cannot parse parameter 't1'!");
	if(sscanf(argv[3], "%lf", &params.t2) != 1)
		errx(-1, "cannot parse parameter 't2'!");

	parse_options(argc, argv, params);
	if(!(params.timestep > params.avgtime))
		errx(-1, "time step (%.1f sec) must be greater then measurement time (%.1f sec)!", params.timestep, params.avgtime);

	try
	{
#ifndef FAKE
		auto buses = Lbus::scan();
		if(buses.empty())
			errx(-1, "no LBUS <=> USB bridge is found!");

		correlator.open(buses.front(), params.corrAddr);
		auto corrSet = Correlator::defaultSettings();
		corrSet.timer.top = std::lround(params.avgtime * 1000.);
		correlator.writeSettings(corrSet);
		correlator.minWaitTime = corrSet.timer.top;

		heater.open(buses.front(), params.heaterAddr);

		Heater::Settings heaterSet;
		Heater::defaultSettings(heaterSet);
		heaterSet.tempSet = std::lround(params.t1 * 100.);
		/*heaterSet.negative = 0;
		heaterSet.gain = 200;
		heaterSet.tau1 = 8000;
		heaterSet.tau2 = 500;
		heaterSet.softSwitch = 200;
		heaterSet.uPwr = 120;
		heaterSet.uActMfs = -50;
		heaterSet.uActPfs = 50;*/
		heaterSet.tempSetMin = 15;
		heaterSet.tempSetMax = 90;
		heaterSet.tempMin = 10;
		heaterSet.tempMax = 100;
		heaterSet.tempDev = 5;
		heater.writeSettings(heaterSet);
#endif
		print_header(file);
		fflush(file);
		print_header(stdout);

		double tact = 0;
		if(params.near)
		{
#ifndef FAKE
			tact = heater.getTemperatureActual();
#else
			tact = 25.0;
#endif
			// If t2 is closer to tact than t1, then swap t1<->t2:
			if(fabs(tact - params.t2) < fabs(tact - params.t1))
			{
				tact = params.t1;
				params.t1 = params.t2;
				params.t2 = tact;
			}
		}
		params.step = fabs(params.step);
		if(params.t1 < params.t2)
		{
			params.sign = 1;
		}
		else
		{
			params.sign = -1;
			params.step = -params.step;
		}

#ifndef FAKE
		heater.turnOn();
		heater.setTemperature(params.t1);
#endif

		Correlator::Results results;
		double tset = params.t1;
		double start_time, curr_time;
		bool finish = false;
		start_time = current_time();
		heater.synchronous = false;
		do
		{
			curr_time = current_time();
#ifndef FAKE
			tact = heater.getTemperatureActual();
			correlator.start();
			correlator.getResults(results);
#else
			for(int i = 0; i < COUNTERS; i++)
			{
				results.coins[i] = 0;
				results.singles[i] = 0;
			}
			results.time = 1000.*params.avgtime + 0.5;
			tact = tset;
			usleep(1.e6 * params.avgtime);
#endif
			print_data(file, tset, tact, results, curr_time - start_time);
			fflush(file);
			print_data(stdout, tset, tact, results, curr_time - start_time);

			if((tset + params.step - params.t2) * params.sign < 1.e-6)
			{
				tset += params.step;
#ifndef FAKE
				heater.setTemperature(tset);
#endif
			}
			else
			{
				finish = true;
			}
			wait_until(curr_time + params.timestep);
		}
#ifndef FAKE
		while(!(finish && heater.isReached()));
#else
		while(!finish);
#endif

#ifndef FAKE
		heater.turnOff();
#endif
	}
	catch(lbus::Exception &e)
	{
		fclose(file);
		errx(-1, "LBUS error occured!\n%s", e.what());
	}
	catch(std::exception &e)
	{
		fclose(file);
		errx(-1, "unexpected exception caught!\n%s", e.what());
	}
	fclose(file);
	return EXIT_SUCCESS;
}
