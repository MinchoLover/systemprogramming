/* 혁진 / File System Programming, 26~27쪽 */
#define _POSIX_C_SOURCE 200809L
#include "shell.h"
#include <dirent.h>
#include <stdio.h>
#include<limits.h>
#include<sys/stat.h>
#include<time.h>


void command_dir(const char *path)
{

    DIR *dst;
    struct dirent* dread;
    /* dst에 opendir로 입력받은 경로를 넣음
       성공시 DIR* 반환(디렉터리를 가리키는 스트림) */
    dst = opendir(path);
    /* opendir이 실패하면 오류 출력 후 리턴 */
    if(dst==NULL){
        perror("DIR");
        return;

    }

    /* 반복문 조건속에 readdir을 NULL이 나올 때까지 반복호출 */
    while((dread = readdir(dst))!=NULL){

    /* 첫 글자가 .이면 건너뜀 */
    if(dread->d_name[0]=='.')
    continue;
      /* 그렇지 않으면 display_file_info에 넘겨 한 줄을 출력 */
      display_file_info(path, dread);
    }
    /* NULL이 나올 때까지 위 과정을 반복 */

    /* closedir로 디렉터리를 닫아 파일 디스크립터 해제 */
    closedir(dst);
}

void display_file_info(const char *path, const struct dirent *entry)
{
 /* 전체 경로를 담을 문자 배열 생성(크기는 Linux에선 4096) */
 char pathbuf[PATH_MAX];
 /* 파일정보를 담는 구조체(타입, 권한, 크기, 시간정보 등) */
 struct stat st;
 /* 시간정보를 담을 문자열배열 */
 char timebuf[32];
 /* 초 단위를 연,월,일,시,분으로 나눈 구조체를 가리키는 포인터 */
 struct tm * t;
 /* 경로와 파일이름을 붙여서 pathbuf에 할당 */
 int i=snprintf(pathbuf, sizeof(pathbuf), "%s/%s", path, entry->d_name);
 /* 파일 타입 글자를 담을 변수선언 */
 char m;
/* snprintf가 실패하거나 경로가 배열보다 길어서 뒤가 잘린 경우 오류 출력 */
if(i<0 || (size_t)i >= sizeof(pathbuf)){
 fprintf(stderr, "DIR: path too long\n");
 return;
}
/* lstat으로 파일 정보를 st에 채움과 동시에 실패시 오류 출력 */
if(lstat(pathbuf, &st)==-1){
    perror(pathbuf);
    return;
}

/* st_mode의 타입을 매크로로 검사, 디렉터리면 d, 일반 파일이면 f,
   심볼릭 링크면 l, 그외에는 -을 m에 할당 */
if(S_ISDIR(st.st_mode)){
    m='d';
}

else if(S_ISREG(st.st_mode)){
   m='f';
}

else if(S_ISLNK(st.st_mode)){
    m='l';
}

else{
    m='-';
}

/* localtime으로 시간을 연,월,일,시,분으로 나눈 구조체로 바꿔서 t에 담음 */
t=localtime(&st.st_mtime);
/* localtime이 실패하면 오류 출력 */
if(t==NULL){
    fprintf(stderr,"time error\n");
    return;
}
/* t의 날짜를 순서대로 timebuf에 작성 */
strftime(timebuf, sizeof(timebuf), "%Y-%m-%d-%H-%M", t);
/* 파일의 정보를 한 줄에 출력 */
printf("%c  %lld  %s  %o  %s\n", m, (long long)st.st_size, timebuf,(unsigned int)(st.st_mode&0777), entry->d_name);



}
