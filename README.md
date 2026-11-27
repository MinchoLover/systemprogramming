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
| 팀원 | `builtin.c` | `builtin_command`의 `cd`, `exit`, `logout`, `DIR` 분기 |
| 팀원 | `dir.c` | `command_dir`와 `display_file_info` |
| 공통 | `shell.h`, `Makefile` | 호출 규약과 빌드 |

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

## 팀 합의가 필요한 항목

| 항목 | 논의할 선택 |
| --- | --- |
| DIR 실행 뒤 작업 디렉터리 | 호출 당시 위치를 유지할지, 지정 경로로 바꿀지. 과제의 `(cd path ; ls -l)` 표현과 채점 예시 확인. |
| DIR 경로 생략·숨김 항목 | 경로 생략 시 오류 또는 현재 디렉터리. 숨김 이름의 포함 여부와 `.`·`..` 제외 규칙. |
| ALARM 재설정·`0:0` | 기존 예약이 있을 때 새 예약으로 교체할지. 명세 범위에 포함된 `0:0`의 알림 시점을 과제 예시에서 확인. |
| 오류·추가 인자 | 잘못된 경로와 형식, 초과 인자의 메시지. 명세 목록 밖 외부 명령을 허용할지. |

## AI 사용과 수정·검증 기록

과제 원문은 AI가 만든 코드를 수정 없이 그대로 사용하는 것을 금지한다. 각자 맡은 부분을 구현한 뒤 수정 내용과 실행 결과를 적는다.

| 담당 | AI 도움 범위 | 직접 수정한 내용과 이유 | 실행한 명령·환경·실제 결과 |
| --- | --- | --- | --- |
| 초기 골격 | Codex가 파일을 나누고 파서 경계 처리, TODO, Makefile, README 초안을 작성했다. 주석과 README도 다듬었다. | 팀원 구현 전 | 아래 골격 검증 기록 |
| 민찬 | 구현 시 기록 | 구현 시 기록 | 실행 후 기록 |
| 팀원 | 구현 시 기록 | 구현 시 기록 | 실행 후 기록 |

### 골격 검증 기록

- 2026-11-27 macOS, Apple Clang 17, GNU Make 3.81에서 `make`와 `make clean`을 실행했다. 실행 파일 생성과 정리를 확인했다.
- 실행 파일에 입력을 보내 `% ` 프롬프트, 빈 입력, EOF, 전경 전용 정책, 명령별 TODO 분기를 확인했다.
- `-std=c11 -Wall -Wextra -Werror -pedantic`으로도 빌드했다. 파서를 직접 호출해 전경·`&` 반환값, 개행 없는 입력, 127개 토큰 허용과 128개 토큰 거부를 확인했다.
- 실제 외부 명령 실행, 내장 명령의 효과, DIR 출력, 알람 타이머, 터미널 시그널은 구현 후 검증 항목이다.
