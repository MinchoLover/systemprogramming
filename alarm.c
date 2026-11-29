/* 민찬 / ALARM과 시그널 */
#include "shell.h"
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

//핸들러에서 Alarm Arrived!! 출력
static void alarm_handler(int signo){
    const char msg[] = "Alarm Arrived!!\n";
    write(STDOUT_FILENO,msg,sizeof(msg)-1);
}

void setup_signals(void){
    /* TODO: SIGALRM 핸들러 등록, SIGINT와 SIGTSTP에서 셸 보호 */
    signal(SIGALRM, alarm_handler); //신호 오면 핸들러 실행
    signal(SIGINT,SIG_IGN); //ctrl+c를 무시하도록 설정
    signal(SIGTSTP,SIG_IGN); //ctrl+z를 무시하도록 설정
}

void command_alarm(char **argv){
    //명령 인자를 입력하지 않을 시 10초를 기본값으로 함
    char *min =argv[1];
    if(min==NULL){
        alarm(10);
        return;
    }

    char *colon = strchr(min,':'); //strchr(): 문자열에서 지정한 문자가 처음 나오는 위치를 찾아줌
    if(colon==NULL || colon==min || colon[1]=='\0'){return;}

    char *sec=colon+1;
    if(colon-min>2 || strlen(sec)>2){return;}
    for(char *p= min; *p; p++){
        if(p != colon && (*p < '0' || *p > '9')){return;}
    }

    int minutes=atoi(min); //문자열 -> int
    int seconds=atoi(sec);
    if(minutes>59 || seconds>59){return;}//분,초는 0~59

    int result = minutes*60 + seconds; //전체 초 계산
    alarm(result);
    if(result==0){
        alarm_handler(SIGALRM);
    }
}
