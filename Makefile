# 공통. Make 2025, 5쪽의 기본 빌드와 정리 규칙을 적용한다.
CFLAGS = -g -Wall

all: minishell

minishell: shellex.c builtin.c dir.c alarm.c shell.h
	$(CC) $(CPPFLAGS) $(CFLAGS) shellex.c builtin.c dir.c alarm.c -o minishell

clean:
	rm -f minishell
	rm -rf minishell.dSYM

.PHONY: all clean
