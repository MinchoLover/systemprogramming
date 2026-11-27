#ifndef SHELL_H
#define SHELL_H

/* Signal & Time 2025, 4~5쪽 */
#define MAXLINE 8192
#define MAXARGS 128

/* cmdline은 끝의 NUL까지 MAXLINE 바이트 이내다. */
void eval(char *cmdline);

/* argv는 MAXARGS칸이며 buf 안의 문자열을 가리킨다. 인자 목록은 NULL로 끝난다.
 * 0은 전경, 1은 끝의 & 또는 실행할 명령 없음(argv[0] == NULL).
 */
int parseline(char *buf, char **argv);

/* argv[0]이 있을 때 호출한다. 1은 내장 명령(실패 포함), 0은 외부 명령 후보. */
int builtin_command(char **argv);

/* 과제에서 추가한 함수 */
void setup_signals(void);
void command_alarm(char **argv); /* argv[1]은 min:sec 또는 NULL. */
void command_dir(const char *path); /* DIR의 경로 또는 NULL. */

/* File System Programming, 26쪽 */
struct dirent;
void display_file_info(const char *path, const struct dirent *entry);

#endif
