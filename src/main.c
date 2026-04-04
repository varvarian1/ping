#include <stdio.h>
#include <stdlib.h>

#include "../include/ping.h"
#include "../include/cli_parser.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Too few arguments!\n", stderr);
        return -1;
    }

    parser(argc, argv);

    return 0;
}
