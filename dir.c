/* 팀원 / File System Programming, 26~27쪽 */
#include "shell.h"

#include <dirent.h>
#include <stdio.h>

void command_dir(const char *path)
{
    /* TODO: opendir → readdir → display_file_info → closedir */
    fputs("DIR: TODO list directory\n", stderr);
}

void display_file_info(const char *path, const struct dirent *entry)
{
    /* TODO: path와 entry->d_name으로 경로를 만든 뒤 lstat과 과제 출력 형식 적용 */
}
