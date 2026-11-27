/* 민찬 / Signal & Time 2025, 4~5쪽 */
#include "shell.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void){
    char cmdline[MAXLINE];

    setup_signals();
    while(1){
        printf("%% ");
        fflush(stdout);
        if(fgets(cmdline, MAXLINE, stdin) == NULL)
            return ferror(stdin) ? 1 : 0;

        /* TODO: 시그널로 끊긴 입력과 긴 줄 처리 */
        eval(cmdline);
    }
}

void eval(char *cmdline)
{
    char *argv[MAXARGS];
    char buf[MAXLINE];
    int bg;

    strcpy(buf, cmdline);
    bg = parseline(buf, argv);
    /* 과제에서는 전경 실행만 지원한다. */
    if(argv[0] == NULL || bg)
        return;

    if(strcmp(argv[0], "ALARM") == 0){
        command_alarm(argv);
        return;
    }

    if(!builtin_command(argv)){
        pid_t pid;
        int status;

        if((pid = fork()) == 0){
            /* TODO: 가산점용 전경 자식 SIGINT 처리. */
            execvp(argv[0], argv);
            perror(argv[0]);
            _exit(1);
        }

        if(pid < 0)
            return;

        while(waitpid(pid, &status, 0) < 0){
            if(errno != EINTR)
                break;
        }
    }
}

int parseline(char *buf, char **argv)
{
    char *delim;
    int argc = 0;
    int bg;

    buf[strcspn(buf, "\n")] = '\0';
    while(*buf == ' ')
        buf++;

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
    if(argc == 0)
        return 1;
    bg = strcmp(argv[argc - 1], "&") == 0;
    if(bg)
        argv[--argc] = NULL;
    return bg;
}
