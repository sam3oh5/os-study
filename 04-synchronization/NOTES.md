# 04. 프로세스 동기화

## 1. 임계 구역 문제 (Critical Section)

여러 스레드가 공유 자원에 접근할 때, **한 번에 한 스레드만** 들어가도록 보호해야 하는 코드 영역을 임계 구역이라고 합니다.

해결책이 만족해야 할 3대 조건:

1. **상호 배제(Mutual Exclusion)** — 동시에 한 스레드만 임계구역.
2. **진행(Progress)** — 임계구역에 아무도 없으면 들어가려는 스레드 중 하나는 반드시 들어가야.
3. **유한 대기(Bounded Waiting)** — 한번 요청하면 기약 없는 대기는 안 됨 (기아 방지).

## 2. Race Condition

명령어 수준에서 보면 `counter++` 는

```
LOAD  R1, [counter]
ADD   R1, 1
STORE R1, [counter]
```

세 단계입니다. 두 스레드가 끼어들면 **서로의 갱신을 덮어씁니다(lost update)**.

## 3. 동기화 도구

### Mutex (Mutual Exclusion Lock)
- `lock()` / `unlock()` 두 연산. 한 스레드만 잠금 보유.
- 보유하지 않은 스레드의 unlock은 미정의 동작 → 항상 짝 맞춰야.

### Semaphore (세마포어)
- 정수 카운터 + 두 원자 연산: `wait(P)`, `signal(V)`.
- **이진 세마포어** = 사실상 mutex.
- **카운팅 세마포어** = 자원이 N개 있을 때 그 수만큼 동시 접근 허용.

### Condition Variable
- "조건이 만족될 때까지 자고, 누가 깨워줘야 일어남."
- 보통 mutex와 짝으로 사용 (`pthread_cond_wait` 호출 시 mutex를 잠시 풀고 대기).

### Spinlock
- 락 못 얻으면 잠들지 않고 **계속 폴링**.
- 짧은 임계구역 + 멀티코어 환경에서 컨텍스트 스위치 비용을 피하고 싶을 때.

### Atomic 연산
- `fetch_add`, `compare_and_swap` 등 하드웨어가 보장하는 원자 연산.
- 락 없이 lock-free 자료구조 구현에 사용.

## 4. 고전 동기화 문제

- **생산자–소비자(Producer–Consumer)** : 유한 버퍼. 비어있으면 소비자 대기, 가득 차면 생산자 대기.
- **독자–저자(Readers–Writers)** : 읽기는 동시에 OK, 쓰기는 배타적.
- **식사하는 철학자(Dining Philosophers)** : 5명, 포크 5개. 데드락/기아 회피 연습용.

## 5. 동기화 시 흔한 실수

- 락을 한 곳에서만 풀고 다른 분기에서 안 푸는 경우 → **락 누수**
- 조건변수에서 `if`로 검사 → **spurious wakeup**으로 깨질 수 있어 항상 `while`로 재검사
- 락 안에서 블로킹 I/O → 다른 스레드들이 줄줄이 대기

## 실습

`mutex_demo.c` — 02장의 race condition을 mutex로 고친 버전. 정확히 2N이 나옵니다.
