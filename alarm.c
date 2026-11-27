/* 민찬 / ALARM과 시그널 */
#include "shell.h"

#include <stdio.h>

/* TODO: static void alarm_handler(int signo)에서 "Alarm Arrived!!" 출력 */

void setup_signals(void)
{
    /* TODO: SIGALRM 핸들러 등록, SIGINT와 SIGTSTP에서 셸 보호 */
}

void command_alarm(char **argv)
{
    /* TODO: min:sec 검사 후 예약. 분과 초는 각각 0~59, 생략 시 10초. */
    fputs("ALARM: TODO schedule alarm\n", stderr);
}
