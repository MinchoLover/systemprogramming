/* 민찬 / Signal & Time 2025, 4~5쪽 */
#include "shell.h"
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

int main(void)
{
    char cmdline[MAXLINE];

    setup_signals();
    while(1){
        printf("%% ");
        fgets(cmdline, MAXLINE, stdin);
        if(feof(stdin) || ferror(stdin))
            return 0;

        eval(cmdline);
    }
}

void eval(char *cmdline){
    char *argv[MAXARGS];
    char buf[MAXLINE];
    int bg;
    pid_t pid;

    strcpy(buf, cmdline);
    bg = parseline(buf, argv);
    if(argv[0] == NULL){return;}

    if(strcmp(argv[0], "ALARM") == 0){
        command_alarm(argv);
        return;
    }

    if(!builtin_command(argv)){
        if((pid = fork()) == 0){
            signal(SIGINT, SIG_DFL);
            execvp(argv[0], argv);
            perror(argv[0]);
            _exit(1);
        }

        if(pid < 0)
            return;

        int status;
        if(waitpid(pid, &status, 0) < 0)
            perror("waitfg: waitpid error");
    }
}

int parseline(char *buf, char **argv){
    char *delim;
    int argc;
    int bg;
    char *newline = strchr(buf, '\n');

    if(newline != NULL)
        *newline = ' ';
    while(*buf == ' ')
        buf++;

    argc = 0;
    while(*buf){
        if(argc == MAXARGS - 1){
            argv[0] = NULL;
            return 1;
        }

        argv[argc++] = buf;
        delim = strchr(buf, ' ');
        if(delim == NULL)
            break;
        *delim = '\0';
        buf = delim + 1;
        while(*buf == ' ')
            buf++;
    }

    argv[argc] = NULL;
    if(argc == 0){return 1;}
    if((bg =(*argv[argc - 1] == '&')) != 0){
        argv[--argc] = NULL;
    }
    return bg;
}
