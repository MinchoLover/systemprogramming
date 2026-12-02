# Mini Shell 팀 과제 골격

VS Code 터미널에서 빌드하고 실행한다. 현재는 Ctrl+D로 종료한다.

```sh
make
./minishell
make clean
```

## 역할 분담

| 담당 | 파일 | 구현할 부분 |
| --- | --- | --- |
| 민찬 | `shellex.c` | `main`, `eval`, `parseline`과 전경 외부 명령 실행 |
| 민찬 | `alarm.c` | `setup_signals`, `command_alarm`, 파일 내부의 `alarm_handler` |
| 혁진 | `builtin.c` | `builtin_command`의 `cd`, `exit`, `logout`, `DIR` 분기 |
| 혁진 | `dir.c` | `command_dir`와 `display_file_info` |
| 공통 | `shell.h`, `Makefile` | 호출 규약과 빌드 |

## 파일 구성

```text
.
├── Makefile      빌드(make)와 정리(make clean) 규칙, 실행 파일 minishell 생성
├── shell.h       공통 상수(MAXLINE, MAXARGS)와 모든 함수 선언
├── shellex.c     main, eval, parseline: 입력 반복, 단어 나누기, 명령 분기, 외부 명령 실행
├── alarm.c       setup_signals, alarm_handler, command_alarm: 신호 처리와 ALARM
├── builtin.c     builtin_command: cd, exit, logout, DIR 인자 검사
└── dir.c         command_dir, display_file_info: DIR 디렉터리 출력
```

모든 `.c` 파일은 `shell.h`를 포함해 다른 파일의 함수를 호출한다. `alarm_handler`는 `static`이라 `alarm.c` 안에서만 보인다.

## 함수 호출 그래프

직접 작성한 함수 사이의 호출 관계다. 

                  main
      ┌─────────────┴─────────────┐
setup_signals                   eval
      ┌───────────────┬───────────┴──────┬─────────────────────┐
  parseline     command_alarm     builtin_command     fork/execvp/waitpid
                      │                  │
                alarm_handler       command_dir
                                         │
                                 display_file_info



함수별로 사용하는 라이브러리 함수와 시스템 호출은 다음과 같다.

| 함수 | 파일 | 호출하는 라이브러리 함수·시스템 호출 |
| --- | --- | --- |
| `main` | `shellex.c` | `printf`, `fflush`, `fgets` |
| `eval` | `shellex.c` | `strcpy`, `strcmp`, `fork`, `signal`, `execvp`, `perror`, `_exit`, `waitpid` |
| `parseline` | `shellex.c` | `strchr`, `strcspn`, `strcmp` |
| `setup_signals` | `alarm.c` | `signal` |
| `alarm_handler` | `alarm.c` | `write` |
| `command_alarm` | `alarm.c` | `strchr`, `strlen`, `atoi`, `alarm` |
| `builtin_command` | `builtin.c` | `strcmp`, `getenv`, `chdir`, `perror`, `fprintf`, `exit` |
| `command_dir` | `dir.c` | `opendir`, `readdir`, `closedir`, `perror` |
| `display_file_info` | `dir.c` | `snprintf`, `lstat`, `localtime`, `strftime`, `printf`, `perror`, `fprintf` |

## 참고한 강의자료

- **Signal & Time 2025 4~5쪽**의 함수 선언, 읽기·실행 흐름, `MAXLINE=8192`, `MAXARGS=128`을 사용했다. 과제용으로 `% ` 프롬프트, 개행·인자 수 검사, 전경 실행 정책, `ALARM` 분기를 추가했다. `execvp`와 `exit`/`logout`은 TODO로 표시했다.
- **File System Programming 26~27쪽**에서 `display_file_info` 선언과 디렉터리 순회 순서를 가져왔다. 과제용 `command_dir`에 순회를 넣고, 파일 정보는 `lstat`과 지정된 형식으로 출력할 예정이다.
- **Make 2025 5쪽**의 기본 빌드·정리 규칙을 사용했다. 실행 파일 이름은 `minishell`이며 빌드 의존성에 `shell.h`도 넣었다.

## 호출 규약

- `parseline`은 `buf` 안의 문자열을 가리키는 포인터를 최대 127개 넣고 `argv`를 NULL로 끝낸다. 반환값 `0`은 전경 명령, `1`은 끝에 단독 `&`가 있거나 실행할 명령이 없는 경우다. 단독 `&`는 `argv`에서 뺀다. 빈 입력이나 인자 초과에서는 `argv[0]`이 NULL이다. `eval`은 이를 먼저 확인하고, 명령에 `&`가 붙으면 실행을 거부한다.
- `eval`은 `ALARM`을 직접 처리하고 나머지는 `builtin_command`에 넘긴다. `builtin_command`는 인식한 명령에 `1`을 반환한다. 내장 명령이 실패해도 `1`이다. `0`을 반환하면 `eval`의 외부 명령 분기로 간다.
- `command_dir(argv[1])`에는 DIR 경로 또는 NULL이 들어간다. `display_file_info`에는 디렉터리 경로와 현재 항목을 넘긴다.
- `command_alarm(argv)`의 `argv[1]`은 시간 인자 또는 NULL이다. `setup_signals`는 `alarm.c` 내부의 `alarm_handler`를 등록한다.

## 구현 후 확인할 동작

`팀 과제물 설명 (2).docx` 기준이다.

- `ls`, `pwd`, `date`, `cat`, `cp`, `rm`, `rmdir`, `mv`, `mkdir`를 `fork` → `execvp` → `waitpid`로 실행한다. 임시 폴더에서 지정 옵션을 넣어 Linux 명령과 비교한다.
- `cd path`와 `cd` 후 위치를 `pwd`로 확인한다. 인자가 없으면 `$HOME`으로 이동한다. `exit`와 `logout`은 각각 새 셸에서 확인한다.
- `DIR path`는 타입(`d`/`f`/`l`/`-`), 크기(바이트), 수정 시각(`YYYY-MM-DD-HH-MM`), 권한(8진수), 이름 순으로 출력한다. 필드 사이는 공백 두 칸이다. 폴더·파일·링크를 넣어 확인한다.
- `ALARM min:sec`의 분과 초는 각각 0~59다. 생략 시 10초다. `ALARM 0:1`과 `ALARM`에서 시간이 지나면 `Alarm Arrived!!`가 나오는지 본다. 범위 밖 입력도 따로 확인한다.
- 터미널에서 Ctrl+C와 Ctrl+Z를 눌러 셸이 계속 동작하는지 본다. 가산점은 Ctrl+C로 전경 자식만 종료되는지 확인한다.



