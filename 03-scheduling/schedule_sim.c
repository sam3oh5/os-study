/*
 * schedule_sim.c
 *
 * FCFS, SJF(비선점), RR(선점) 세 가지 스케줄링 알고리즘으로
 * 평균 대기시간과 평균 반환시간을 계산해본다.
 *
 * 단순화 가정:
 *   - 모든 프로세스는 시각 0에 도착
 *   - I/O 버스트는 없다고 가정 (CPU only)
 *
 * 빌드: gcc -Wall -O2 schedule_sim.c -o schedule_sim
 * 실행: ./schedule_sim
 */

#include <stdio.h>
#include <string.h>

#define MAX 16

typedef struct {
    int id;
    int burst;
} Proc;

static void print_metrics(const char *name, double avg_wait, double avg_turn)
{
    printf("[%s] avg_wait=%.2f, avg_turnaround=%.2f\n", name, avg_wait, avg_turn);
}

/* FCFS: 입력 순서 그대로 처리 */
static void fcfs(const Proc *p, int n)
{
    int t = 0;
    double sum_wait = 0, sum_turn = 0;
    for (int i = 0; i < n; i++) {
        int wait = t;
        int turn = wait + p[i].burst;
        sum_wait += wait;
        sum_turn += turn;
        t += p[i].burst;
    }
    print_metrics("FCFS", sum_wait / n, sum_turn / n);
}

/* SJF (비선점): 매 라운드 가장 짧은 burst 선택 */
static void sjf(const Proc *p, int n)
{
    int done[MAX] = {0};
    int t = 0;
    double sum_wait = 0, sum_turn = 0;

    for (int k = 0; k < n; k++) {
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (done[i]) continue;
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

/* RR: time quantum 단위로 돌아가며 처리 */
static void rr(const Proc *p, int n, int q)
{
    int rem[MAX];
    int finish[MAX] = {0};
    for (int i = 0; i < n; i++) rem[i] = p[i].burst;

    int t = 0, done = 0;
    while (done < n) {
        for (int i = 0; i < n && done < n; i++) {
            if (rem[i] <= 0) continue;
            int run = rem[i] < q ? rem[i] : q;
            t += run;
            rem[i] -= run;
            if (rem[i] == 0) {
                finish[i] = t;
                done++;
            }
        }
    }

    double sum_wait = 0, sum_turn = 0;
    for (int i = 0; i < n; i++) {
        int turn = finish[i];          /* 도착시간 0 가정 */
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
    Proc procs[] = {
        {1, 24},
        {2,  3},
        {3,  3},
    };
    int n = sizeof(procs) / sizeof(procs[0]);

    puts("== Scheduling simulation (arrival = 0) ==");
    for (int i = 0; i < n; i++)
        printf("  P%d burst=%d\n", procs[i].id, procs[i].burst);

    fcfs(procs, n);
    sjf(procs, n);
    rr(procs, n, 4);
    return 0;
}
