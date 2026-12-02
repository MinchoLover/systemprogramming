/* 팀원 / Signal & Time 2025, 5쪽 */
#include "shell.h"
#include<unistd.h>
#include<stdlib.h>
#include <stdio.h>
#include <string.h>


int builtin_command(char **argv)
{
    /* strcmp로 argv[0] 내용 검사 */
    /* argv[0]가 cd인 경우 */
    if (strcmp(argv[0], "cd") == 0) {
        /* 경로 변수 char const 형 pointer pass 선언 */
        char const *pass;
        /* 경로 명령 인자 argv[1]이 비어있을 경우 검사하여 비어있을 경우 경로를 HOME으로 설정
           (pass에 getenv로 HOME 주소 할당) */
        if(argv[1] ==NULL){
         
         pass = getenv("HOME");
            /* HOME 경로 주소가 비어있을 경우 오류 출력 및 1 반환 */
            if(pass==NULL){
            fprintf(stderr,"cd: HOME not set\n");
            return 1;
           }
         
        }
        /* argv[2]가 비어있지 않을 경우 오류 출력(너무 많은 명령어 인자) */
        else if(argv[2]!=NULL){
            fprintf(stderr,"cd: too many arguments\n");
            return 1;
        }
       
        /* argv[1]이 비어있지 않은 경우 argv[1]을 pass에 할당 */
        else if(argv[1] !=NULL){
          pass = argv[1];
    
        } 
        /* pass를 chdir(실패시 -1반환)을 사용하여 검사 후 실패시 오류 출력 */
        if(chdir(pass)==-1){
            perror("cd");
         }    
        
        return 1;
    }

    /* argv[0]가 exit나 logout인 경우 */
    if (strcmp(argv[0], "exit") == 0 || strcmp(argv[0], "logout") == 0) {
        /* exit 실행하여 셸 종료 */
        exit(0);
    }

    /* argv[0]가 DIR인 경우 */
    if (strcmp(argv[0], "DIR") == 0) {
        /* 주소를 받을 문자열 pass 선언 */
        const char* pass;

        /* argv[1]이 비어있을 경우 오류 출력 */
        if(argv[1]==NULL){
            fprintf(stderr, "usage: DIR path\n");
        return 1;
        }
    /* argv[2]가 비어있지 않을 경우 오류 출력 */
    else if(argv[2]!=NULL){
        fprintf(stderr, "DIR: too many arguments\n");
        return 1;
    }
    /* argv[1]가 비어있지 않고 argv[2]가 비어있을 경우
       pass에 argv[1]값 할당 후 command_dir 함수 실행 */
    else{
        pass=argv[1];
    command_dir(pass);

    }
        return 1;
    }

    return 0;
}
