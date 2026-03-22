#include <stdio.h>
#include <stdlib.h>

#include "../include/ping.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Too few arguments!\n", stderr);
        return -1;
    }
    
    const char *ip = argv[argc-1];
    unsigned long timeout_ms = 1000;
    unsigned long pingTime = 0;

    int result = ping(ip, timeout_ms, &pingTime);
    if (result >= 0)
    {
        printf("Ping to %s: RTT = %lu ms\n", ip, pingTime);
    }
    else
    {
        printf("Failed to ping %s\n", ip);
    }

    return 0;
}
