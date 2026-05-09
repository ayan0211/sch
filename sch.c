#include <stdio.h>

struct Process {
    int pid, at, bt, wt, tat, rt, completed;
};

// ---------- FCFS ----------
void fcfs(struct Process p[], int n) {

    int i;
    float avg_wt = 0, avg_tat = 0;

    p[0].wt = 0;

    for(i = 0; i < n; i++) {

        if(i != 0)
            p[i].wt = p[i - 1].wt + p[i - 1].bt;

        p[i].tat = p[i].wt + p[i].bt;

        avg_wt += p[i].wt;
        avg_tat += p[i].tat;
    }

    printf("\nFCFS Scheduling\n");

    printf("Process\tWT\tTAT\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\n",
               p[i].pid, p[i].wt, p[i].tat);
    }

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);

    printf("\nGantt Chart:\n|");

    for(i = 0; i < n; i++) {
        printf(" P%d |", p[i].pid);
    }

    printf("\n0");

    int time = 0;

    for(i = 0; i < n; i++) {
        time += p[i].bt;
        printf("    %d", time);
    }

    printf("\n");
}

// ---------- SJF NON PREEMPTIVE ----------
void sjfNonPreemptive(struct Process p[], int n) {

    int i, j;

    // Sort according to burst time
    for(i = 0; i < n - 1; i++) {

        for(j = i + 1; j < n; j++) {

            if(p[i].bt > p[j].bt) {

                struct Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    float avg_wt = 0, avg_tat = 0;

    p[0].wt = 0;

    for(i = 0; i < n; i++) {

        if(i != 0)
            p[i].wt = p[i - 1].wt + p[i - 1].bt;

        p[i].tat = p[i].wt + p[i].bt;

        avg_wt += p[i].wt;
        avg_tat += p[i].tat;
    }

    printf("\nSJF Non-Preemptive\n");

    printf("Process\tWT\tTAT\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\n",
               p[i].pid, p[i].wt, p[i].tat);
    }

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

// ---------- SJF PREEMPTIVE ----------
void sjfPreemptive(struct Process p[], int n) {

    int completed = 0, time = 0, min, shortest;
    float avg_wt = 0, avg_tat = 0;

    for(int i = 0; i < n; i++) {
        p[i].rt = p[i].bt;
    }

    while(completed != n) {

        min = 9999;
        shortest = -1;

        for(int i = 0; i < n; i++) {

            if(p[i].at <= time &&
               p[i].rt > 0 &&
               p[i].rt < min) {

                min = p[i].rt;
                shortest = i;
            }
        }

        if(shortest == -1) {
            time++;
            continue;
        }

        p[shortest].rt--;

        time++;

        if(p[shortest].rt == 0) {

            completed++;

            p[shortest].tat =
                time - p[shortest].at;

            p[shortest].wt =
                p[shortest].tat - p[shortest].bt;

            avg_wt += p[shortest].wt;
            avg_tat += p[shortest].tat;
        }
    }

    printf("\nSJF Preemptive\n");

    printf("Process\tWT\tTAT\n");

    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\n",
               p[i].pid,
               p[i].wt,
               p[i].tat);
    }

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

// ---------- ROUND ROBIN ----------
void roundRobin(struct Process p[], int n, int tq) {

    int rem_bt[n];

    for(int i = 0; i < n; i++) {
        rem_bt[i] = p[i].bt;
    }

    int time = 0;
    float avg_wt = 0, avg_tat = 0;

    while(1) {

        int done = 1;

        for(int i = 0; i < n; i++) {

            if(rem_bt[i] > 0) {

                done = 0;

                if(rem_bt[i] > tq) {

                    time += tq;

                    rem_bt[i] -= tq;
                }
                else {

                    time += rem_bt[i];

                    p[i].wt = time - p[i].bt;

                    rem_bt[i] = 0;
                }
            }
        }

        if(done == 1)
            break;
    }

    for(int i = 0; i < n; i++) {

        p[i].tat = p[i].wt + p[i].bt;

        avg_wt += p[i].wt;
        avg_tat += p[i].tat;
    }

    printf("\nRound Robin Scheduling\n");

    printf("Process\tWT\tTAT\n");

    for(int i = 0; i < n; i++) {

        printf("P%d\t%d\t%d\n",
               p[i].pid,
               p[i].wt,
               p[i].tat);
    }

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

// ---------- MAIN ----------
int main() {

    int n, choice, tq;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {

        p[i].pid = i + 1;

        printf("\nEnter Arrival Time for P%d: ", i + 1);
        scanf("%d", &p[i].at);

        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &p[i].bt);
    }

    while(1) {

        printf("\n===== CPU Scheduling =====\n");

        printf("1. FCFS\n");
        printf("2. SJF Non-Preemptive\n");
        printf("3. SJF Preemptive\n");
        printf("4. Round Robin\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                fcfs(p, n);
                break;

            case 2:
                sjfNonPreemptive(p, n);
                break;

            case 3:
                sjfPreemptive(p, n);
                break;

            case 4:
                printf("Enter Time Quantum: ");
                scanf("%d", &tq);

                roundRobin(p, n, tq);

                break;

            case 5:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }
}