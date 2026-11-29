/* 팀원 / Signal & Time 2025, 5쪽 */
#include "shell.h"

#include <stdio.h>
#include <string.h>

int builtin_command(char **argv)
{
    if (strcmp(argv[0], "cd") == 0) {
        /* TODO: 셸에서 chdir. 인자가 없으면 HOME 사용. */
        fputs("cd: TODO change directory\n", stderr);
        return 1;
    }

    if (strcmp(argv[0], "exit") == 0 || strcmp(argv[0], "logout") == 0) {
        /* TODO: 셸 종료 */
        fprintf(stderr, "%s: TODO exit shell\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[0], "DIR") == 0) {
        if (argv[1] != NULL && argv[2] != NULL) {
            fputs("usage: DIR [path]\n", stderr);
            return 1;
        }
        command_dir(argv[1]);
        return 1;
    }

    return 0;
}
