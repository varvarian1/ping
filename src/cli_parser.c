#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/cli_parser.h"
#include "../include/ping.h"

void parser(int argc, char *argv[]) {
	int opt;
	int count = 1;

	while ((opt = getopt(argc, argv, "c:")) != -1) {
		switch (opt) {
			case 'c':
				count = atoi(optarg);
				if (count <= 0) {
					printf("Invalid count value. Using default 1\n");
					count = 1;
				}
				break;
		}
	}
	
	const char *ip = argv[argc-1];
	unsigned long timeout_ms = 1000;
	unsigned long pingTime = 0;

	int result = ping(ip, timeout_ms, &pingTime);
	for (int i = 0; i < count; i++) {
		//printf("Ping attempt %d\n", i+1);
		printf("Ping to %s: RTT = %lu ms\n", ip, pingTime);
	}
}
