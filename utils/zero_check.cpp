#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>
#include <unistd.h>

#include <lbus/motors.h>

#define COUNTERS 4
#define CORRELATOR_MODE 2
#define AVGTIME 60.0
#define ZERO 0.0
#define STEP 1.0
#define INTERVAL 180.0

using namespace lbus;

int main(int argc, const char *argv[])
{
	int coins[COUNTERS];
	int singles[COUNTERS];
	double time;
	double phi = 0;
	int wpnum = 0;
	double avgtime = AVGTIME;
	double zero = ZERO;
	double step = STEP;
	double interval = INTERVAL;
	char filename[256] = "";
	FILE *file;

	if(argc == 2 || argc == 6)
	{
		wpnum = atoi(argv[1]);
		if( !(1 <= wpnum && wpnum <= 4) )
		{
			printf("Wrong waveplate number! (1..4 are allowed)\n");
			return -1;
		}
		sprintf(filename, "%s%d%s", "../data/zero_check/check", wpnum, ".dat");
		file = fopen(filename, "w");
		if(!file)
		{
			printf("Can't open file %s\n", filename);
			return -1;
		}
		if(argc == 6)
		{
			sscanf(argv[2], "%lf", &avgtime);
			sscanf(argv[3], "%lf", &zero);
			sscanf(argv[4], "%lf", &step);
			sscanf(argv[5], "%lf", &interval);
		}
	}
	else
	{
		printf(
		"Usage:\n"
		"%s wpnum\n"
		"%s wpnum avgtime (%.1f) zero (%.1f) step (%.1f) interval (%.1f)\n",
		argv[0], argv[0], AVGTIME, ZERO, STEP, INTERVAL);
		return -1;
	}

	Motors
	hw_init();
	hw_sleep();
	correlator_set(1000000, avgtime, CORRELATOR_MODE);
	motors_move( 0, 0, 0, 0, M_SYNC, M_UNIDIR);

	for(phi = -interval + zero; phi <= interval + zero + 0.01; phi += step)
	{
		switch(wpnum)
		{
			case 1:
				motors_move2(MOTOR1_ID, phi, 0, M_SYNC, M_UNIDIR);
				break;
			case 2:
				motors_move2(MOTOR1_ID, 0, phi, M_SYNC, M_UNIDIR);
				break;
			case 3:
				motors_move2(MOTOR2_ID, phi, 0, M_SYNC, M_UNIDIR);
				break;
			case 4:
				motors_move2(MOTOR2_ID, 0, phi, M_SYNC, M_UNIDIR);
				break;
		}
		correlator_start(coins, &time, CORRELATOR_MODE, singles);
		switch(wpnum)
		{
			case 1: case 2:
				fprintf(file, "%.1f\t%d\t%d\t%d\t%d\n", phi,
					coins[0], coins[2], singles[0], singles[2]);
				fprintf(stdout, "%.1f\t%d\t%d\t%d\t%d\n", phi,
					coins[0], coins[2], singles[0], singles[2]);
				break;
			case 3: case 4:
				fprintf(file, "%.1f\t%d\t%d\t%d\t%d\n", phi,
					coins[0], coins[1], singles[0], singles[2]);
				fprintf(stdout, "%.1f\t%d\t%d\t%d\t%d\n", phi,
					coins[0], coins[1], singles[0], singles[2]);
				break;
		}
		fflush(file);
	}
	hw_free();
	fclose(file);
	return EXIT_SUCCESS;
}

