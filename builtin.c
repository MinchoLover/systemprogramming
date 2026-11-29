/* 혁진 / Signal & Time 2025, 5쪽 */
#include "shell.h"
#include<unistd.h>
#include<stdlib.h>
#include <stdio.h>
#include <string.h>


int builtin_command(char **argv)
{
    if (strcmp(argv[0], "cd") == 0) {
        /* TODO: 셸에서 chdir. 인자가 없으면 HOME 사용. */
        char const *pass;
        if(argv[1] ==NULL){
         
         pass = getenv("HOME");
            if(pass==NULL){
            fprintf(stderr,"cd: HOME not set\n");
            return 1;
           }
         
        }
        else if(argv[2]!=NULL){
            fprintf(stderr,"cd: too many arguments\n");
            return 1;
        }
       
        else if(argv[1] !=NULL){
          pass = argv[1];
    
        } 
        if(chdir(pass)==-1){
            perror("cd");
         }    
        
        return 1;
    }

    if (strcmp(argv[0], "exit") == 0 || strcmp(argv[0], "logout") == 0) {
        /* TODO: 셸 종료 */
        exit(0);
    }

    if (strcmp(argv[0], "DIR") == 0) {
        /* TODO: DIR 인자 검사 */
        const char* pass;

        if(argv[1]==NULL){
            fprintf(stderr, "usage: DIR path\n");
        return 1;
        }
    else if(argv[2]!=NULL){
        fprintf(stderr, "DIR: too many arguments\n");
        return 1;
    }
    else{
        pass=argv[1];
    command_dir(pass);

    }
        return 1;
    }

    return 0;
}
