# 운영체제(OS) 학습 저장소

운영체제의 핵심 개념을 단계별로 정리한 노트와, 각 개념을 직접 확인해볼 수 있는 C 예제 코드를 함께 담는 저장소입니다.

## 학습 로드맵

| 장 | 주제 | 폴더 |
|----|------|------|
| 01 | 운영체제 개요 (역할, 구조, 시스템 콜) | [`01-introduction`](./01-introduction) |
| 02 | 프로세스와 스레드 (PCB, fork, pthread) | [`02-process-thread`](./02-process-thread) |
| 03 | CPU 스케줄링 (FCFS, SJF, RR, MLFQ) | [`03-scheduling`](./03-scheduling) |
| 04 | 프로세스 동기화 (race, mutex, semaphore) | [`04-synchronization`](./04-synchronization) |
| 05 | 교착상태 (Deadlock, 은행원 알고리즘) | [`05-deadlock`](./05-deadlock) |
| 06 | 메모리 관리 (연속할당, 페이징, 세그멘테이션) | [`06-memory`](./06-memory) |
| 07 | 가상 메모리 (Demand paging, 페이지 교체) | [`07-virtual-memory`](./07-virtual-memory) |
| 08 | 파일 시스템 (inode, 디렉터리 구조) | [`08-file-system`](./08-file-system) |
| 09 | 입출력 시스템 (인터럽트, DMA, 버퍼링) | [`09-io-system`](./09-io-system) |

각 폴더에는 다음 두 가지가 들어 있습니다.

- `NOTES.md` — 핵심 개념 요약 (이론)
- `*.c` — 개념을 직접 실습하는 예제 코드

> **C가 낯설다면** [`C_FOR_PYTHONISTAS.md`](./C_FOR_PYTHONISTAS.md) 를 먼저 한 번 훑어보세요.
> 파이썬과 비교해서 포인터, 메모리, printf 같은 핵심만 한 페이지로 정리해뒀습니다.

## 빌드 / 실행 방법

대부분의 예제는 Linux + gcc 환경을 가정합니다.

```bash
gcc -Wall -O2 -pthread example.c -o example
./example
```

## 추천 학습 순서

1. 01 → 02 → 03 순서대로 "프로세스 중심" 개념을 잡습니다.
2. 04 → 05 로 "동시성/동기화" 흐름을 이어갑니다.
3. 06 → 07 로 "메모리"를 정리합니다.
4. 08 → 09 는 시스템 외곽(저장 / 입출력)을 다룹니다.

## 함께 보면 좋은 자료

- *Operating System Concepts* (Silberschatz 외) — 일명 공룡책
- *Operating Systems: Three Easy Pieces* (Remzi) — 무료 PDF 제공
- MIT 6.S081 / 6.1810 강의 자료 — xv6 기반 실습
