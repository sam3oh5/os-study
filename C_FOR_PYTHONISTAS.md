# 파이썬 사용자를 위한 C 빠른 가이드

이 저장소의 예제 코드를 읽기 위한 최소한의 C 문법만 모았습니다.
**파이썬으로 같은 일을 어떻게 쓸지** 와 비교하면 빨리 익숙해집니다.

---

## 1. 프로그램의 뼈대

```c
#include <stdio.h>     // 파이썬의 import 와 비슷 (라이브러리 선언 가져오기)

int main(void) {       // def main(): 와 비슷. 단, 무조건 이 함수가 진입점
    printf("hi\n");    // print("hi") 와 비슷. \n 은 줄바꿈
    return 0;          // 0 = 정상 종료, 0이 아닌 값 = 에러
}
```

- `#include <X.h>` : 파이썬의 `import X` 비슷. 표준 함수 사용을 위해 선언만 끌어옴.
- 파이썬은 들여쓰기로 블록을 구분하지만, C는 `{ ... }` 중괄호로 구분.
- 모든 문장 끝에 **세미콜론** `;` 필요.

## 2. 변수 / 타입

C는 **모든 변수에 타입을 박아야** 합니다.

```c
int   x = 10;          // x = 10  (정수)
long  y = 100000L;     // 더 큰 정수
double f = 3.14;       // 실수
char  c = 'A';         // 한 글자(작은따옴표)
char *s = "hello";     // 문자열 (사실은 char 들의 배열을 가리키는 포인터)
```

- 파이썬의 `int`는 사실상 무한 정수. C의 `int`는 보통 32비트 → 오버플로 주의.
- 파이썬 `str`은 한 단위지만, C에서는 **`\0`(널 문자)으로 끝나는 char 배열**.

## 3. 포인터 — 가장 큰 진입장벽

```c
int  x = 10;
int *p = &x;     // p 는 "x 의 주소" 를 담음.  파이썬 id(x) 같은 개념
*p = 20;         // p 가 가리키는 곳에 20 을 쓴다 → x 가 20 이 됨
```

- `&x` = "x 가 사는 메모리 주소" (파이썬 `id(x)` 비슷, 단 진짜 주소)
- `*p` 두 가지 뜻:
  - 변수 선언에서 `int *p` : "p는 int 를 가리키는 포인터"
  - 식에서 `*p` : "p가 가리키는 값을 꺼낸다" (역참조)
- `NULL` = 포인터가 아무것도 안 가리킴 (파이썬 `None`)

> **왜 포인터가 필요한가?**
> 함수에 값을 전달할 때 C는 무조건 *복사*입니다. 함수가 외부 변수를 바꾸려면
> 변수의 **주소**를 받아야 합니다. 파이썬은 객체 참조를 자동으로 넘기니 이런 게 안 보일 뿐.

## 4. 메모리 동적 할당

파이썬은 GC 가 알아서 청소하지만 C는 **직접 할당하고 직접 해제** 합니다.

```c
int *arr = malloc(100 * sizeof(int));  // 100칸짜리 int 배열
arr[0] = 1;
free(arr);                              // 다 쓰면 반드시 반납
```

`malloc` 안 풀면 메모리 누수, 두 번 풀면 크래시.

## 5. 함수 정의

```c
int add(int a, int b) {        // def add(a: int, b: int) -> int:
    return a + b;
}
```

- 반환 타입 → 함수명 → 매개변수 타입과 이름.
- `void` = "값 없음". `void f()` = 반환 없음. `f(void)` = 인자 없음.
- `static` 이 함수 앞에 붙으면 "이 파일 안에서만 보이는 함수" 라는 뜻 (파이썬의 `_private` 컨벤션 비슷).

## 6. 자주 보이는 패턴

| C | 파이썬 |
|---|--------|
| `int n = sizeof(arr)/sizeof(arr[0]);` | `n = len(arr)` |
| `printf("%d\n", x);` | `print(x)` |
| `printf("%s = %d\n", name, x);` | `print(f"{name} = {x}")` |
| `for (int i = 0; i < n; i++) {}` | `for i in range(n):` |
| `if (p == NULL) { ... }` | `if p is None:` |
| `struct Foo { int a; char *b; };` | `@dataclass class Foo: a:int; b:str` |
| `arr[i]` | `arr[i]` (똑같음) |

### printf 형식 지정자

- `%d` 정수, `%ld` long 정수, `%zu` size_t
- `%f` 실수, `%.3f` 소수점 3자리
- `%s` 문자열, `%c` 한 글자
- `%p` 포인터(주소) 출력

## 7. 시스템 콜 / 라이브러리 함수

이 저장소의 예제들은 **운영체제와 직접 대화하는 함수** 들을 자주 씁니다.
처음 보면 낯서니 미리 한 줄씩.

| 함수 | 하는 일 | 파이썬 비유 |
|------|---------|-------------|
| `write(fd, buf, n)` | 파일/출력에 바이트 직접 쓰기 | `os.write(fd, b"...")` |
| `read(fd, buf, n)` | 파일에서 바이트 읽기 | `os.read(fd, n)` |
| `open / close` | 파일 열고 닫기 | `os.open / os.close` |
| `fork()` | 프로세스 복제 | `os.fork()` (윈도우엔 없음) |
| `wait / waitpid` | 자식 종료 기다리기 | `os.wait` |
| `getpid()` | 내 프로세스 ID | `os.getpid()` |
| `pthread_create` | 새 스레드 시작 | `threading.Thread().start()` |
| `pthread_mutex_lock` | 락 획득 | `lock.acquire()` |
| `pthread_cond_wait` | 조건 대기 | `cond.wait()` |
| `malloc / free` | 동적 할당/해제 | (자동, 파이썬은 GC) |
| `select / poll / epoll` | 여러 fd 감시 | `selectors` 모듈 |

## 8. 빌드 / 실행

```bash
gcc -Wall -O2 -pthread example.c -o example   # 컴파일 (= 파이썬엔 없는 단계)
./example                                      # 실행
```

- `-Wall` 모든 경고 켜기
- `-O2` 최적화
- `-pthread` POSIX 스레드 라이브러리 링크 (스레드 쓰는 예제에 필요)

---

여기까지 읽었으면 각 장의 `*.c` 예제는 거의 영어처럼 읽힙니다.
모르는 함수가 나오면 위 표나 `man 함수이름` (예: `man fork`)을 찾아보세요.
