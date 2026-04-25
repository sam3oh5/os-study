/*
 * schedule_sim.c
 * ----------------------------------------------------------------------
 * 목적: FCFS, SJF(비선점), RR(선점) 세 가지 알고리즘을 직접 시뮬레이션해서
 *       평균 대기시간(waiting time) 과 평균 반환시간(turnaround time) 비교.
 *
 * 단순화 가정:
 *   - 모든 프로세스는 시각 0 에 동시에 도착
 *   - I/O 대기는 없음 (CPU 작업만)
 *
 * 핵심 용어:
 *   waiting     = ready 큐에서 기다린 시간
 *   turnaround  = 도착 시점부터 종료까지 총 시간 = waiting + burst
 *
 * 빌드: gcc -Wall -O2 schedule_sim.c -o schedule_sim
 * 실행: ./schedule_sim
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <string.h>

#define MAX 16        /* 프로세스 최대 개수 (배열 크기 상한) */

/*
 * struct = 여러 필드를 묶은 자료형.
 * 파이썬으로 치면 dataclass 한 개:
 *   @dataclass class Proc: id: int; burst: int
 *
 * typedef ... Proc; 로 별칭을 만들어서 그냥 'Proc' 이라고 쓸 수 있게 한다.
 */
typedef struct {
    int id;       /* 프로세스 번호 */
    int burst;    /* 이 프로세스가 CPU 를 쓰고 싶은 시간 (단위: tick) */
} Proc;

/* "출력 전용" 헬퍼. const char* 는 "문자열, 함수 안에서 못 바꿈" 이란 뜻. */
static void print_metrics(const char *name, double avg_wait, double avg_turn)
{
    /* %.2f = 소수점 2자리 실수 출력 */
    printf("[%s] avg_wait=%.2f, avg_turnaround=%.2f\n", name, avg_wait, avg_turn);
}

/* ------------------------------------------------------------------
 * FCFS (First-Come, First-Served)
 *   입력 순서대로 그냥 차례차례 실행.
 *   '큐에 도착한 순서로 처리' 하는 가장 단순한 정책.
 * ------------------------------------------------------------------ */
static void fcfs(const Proc *p, int n)
{
    int t = 0;                 /* 현재 시각 (지금까지 누적 실행 시간) */
    double sum_wait = 0, sum_turn = 0;

    for (int i = 0; i < n; i++) {
        int wait = t;                  /* i번째가 시작 직전까지 기다린 시간 */
        int turn = wait + p[i].burst;  /* 그 후 burst 만큼 더 돌아야 끝남 */
        sum_wait += wait;
        sum_turn += turn;
        t += p[i].burst;               /* 시각을 burst 만큼 진행 */
    }
    print_metrics("FCFS", sum_wait / n, sum_turn / n);
}

/* ------------------------------------------------------------------
 * SJF (Shortest Job First, 비선점)
 *   매 라운드마다 "아직 안 끝났고 burst 가 가장 짧은" 프로세스 선택.
 *   평균 대기시간이 이론상 가장 작다.
 * ------------------------------------------------------------------ */
static void sjf(const Proc *p, int n)
{
    int done[MAX] = {0};       /* done[i] == 1 이면 i번째 처리 끝남 */
    int t = 0;
    double sum_wait = 0, sum_turn = 0;

    /* n 번 반복 = 한 번에 한 프로세스씩 끝낸다는 뜻 */
    for (int k = 0; k < n; k++) {
        /* 아직 안 끝난 것들 중 가장 burst 짧은 인덱스 idx 찾기 */
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (done[i]) continue;     /* 이미 끝난 건 건너뜀 */
            if (idx == -1 || p[i].burst < p[idx].burst) idx = i;
        }
        int wait = t;
        int turn = wait + p[idx].burst;
        sum_wait += wait;
        sum_turn += turn;
        t += p[idx].burst;
        done[idx] = 1;
    }
    print_metrics("SJF ", sum_wait / n, sum_turn / n);
}

/* ------------------------------------------------------------------
 * RR (Round Robin, 선점)
 *   각 프로세스에 q (time quantum) 만큼만 CPU 를 주고, 다 못 끝내면
 *   큐 뒤로 보낸다. 시분할 OS 의 기본 아이디어.
 * ------------------------------------------------------------------ */
static void rr(const Proc *p, int n, int q)
{
    int rem[MAX];               /* rem[i] = i번째에 남은 burst */
    int finish[MAX] = {0};      /* finish[i] = 끝난 시각 */
    for (int i = 0; i < n; i++) rem[i] = p[i].burst;

    int t = 0, done = 0;
    /* 모두 끝날 때까지 큐를 빙빙 돈다 */
    while (done < n) {
        for (int i = 0; i < n && done < n; i++) {
            if (rem[i] <= 0) continue;          /* 끝난 건 건너뜀 */

            /* 남은 시간이 q 보다 적으면 그만큼만, 아니면 q 만큼 실행
             * (파이썬: run = min(rem[i], q)) */
            int run = rem[i] < q ? rem[i] : q;
            t += run;
            rem[i] -= run;
            if (rem[i] == 0) {
                finish[i] = t;
                done++;
            }
        }
    }

    /* 모두 끝난 뒤 지표 계산 (도착시각 0 가정) */
    double sum_wait = 0, sum_turn = 0;
    for (int i = 0; i < n; i++) {
        int turn = finish[i];
        int wait = turn - p[i].burst;
        sum_turn += turn;
        sum_wait += wait;
    }
    char name[16];
    snprintf(name, sizeof(name), "RR  q=%d", q);
    print_metrics(name, sum_wait / n, sum_turn / n);
}

int main(void)
{
    /* 배열 리터럴: 파이썬의 [Proc(1,24), Proc(2,3), Proc(3,3)] 와 같음. */
    Proc procs[] = {
        {1, 24},
        {2,  3},
        {3,  3},
    };
    /* 배열 길이 계산 관용구. 파이썬 len(procs) 에 해당.
     *   sizeof(전체) / sizeof(원소 한 개) */
    int n = sizeof(procs) / sizeof(procs[0]);

    puts("== Scheduling simulation (arrival = 0) ==");   /* puts = printf + 자동 \n */
    for (int i = 0; i < n; i++)
        printf("  P%d burst=%d\n", procs[i].id, procs[i].burst);

    fcfs(procs, n);
    sjf(procs, n);
    rr(procs, n, 4);    /* time quantum = 4 */
    return 0;
}
