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
    /* TODO: opendir → readdir → display_file_info → closedir */
    DIR *dst;
    struct dirent* dread;
    dst = opendir(path);
    if(dst==NULL){
        perror("DIR");
        return;

    }
    
    while((dread = readdir(dst))!=NULL){
    
    if(dread->d_name[0]=='.')
    continue;
      display_file_info(path, dread);
    }
    closedir(dst);                                                                                                                                                                                                                                                                                                                                                                                                                                              
}

void display_file_info(const char *path, const struct dirent *entry)
{char pathbuf[PATH_MAX];
 struct stat st;
 char timebuf[32];
 struct tm * t;
 int i=snprintf(pathbuf, sizeof(pathbuf), "%s/%s", path, entry->d_name);
 char m;
if(i<0 || (size_t)i >= sizeof(pathbuf)){
 fprintf(stderr, "DIR: path too long\n");
 return;
}
if(lstat(pathbuf, &st)==-1){
    perror(pathbuf);
    return;
}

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

t=localtime(&st.st_mtime);
if(t==NULL){
    fprintf(stderr,"time error\n");
    return;
}
strftime(timebuf, sizeof(timebuf), "%Y-%m-%d-%H-%M", t);
printf("%c  %lld  %s  %o  %s\n", m, (long long)st.st_size, timebuf,(unsigned int)(st.st_mode&0777), entry->d_name);




 /* TODO: path와 entry->d_name으로 경로를 만든 뒤 lstat과 과제 출력 형식 적용 */
}
