
#include <stdio.h>

int main() {
    int n, i, currentTime = 0, completed = 0;

    int arrival[20], burst[20], priority[20], remaining[20];
    int completion[20], waiting[20], turnaround[20];

    int totalWait = 0, totalTurnaround = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter arrival time, burst time and priority for P%d: ", i + 1);
        scanf("%d %d %d", &arrival[i], &burst[i], &priority[i]);

        remaining[i] = burst[i];
        completion[i] = waiting[i] = turnaround[i] = 0;
    }

    // Continue until all processes are completed
    while (completed < n) {

        int selected = -1;

        // Find the arrived process with highest priority
        for (i = 0; i < n; i++) {

            if (arrival[i] <= currentTime && remaining[i] > 0) {

                if (selected == -1 ||
                    priority[i] < priority[selected]) {

                    selected = i;
                }
            }
        }

        // If no process has arrived, increase time
        if (selected == -1) {
            currentTime++;
            continue;
        }

        // Execute selected process for one time unit
        remaining[selected]--;
        currentTime++;

        // Check whether process is completed
        if (remaining[selected] == 0) {

            completion[selected] = currentTime;

            turnaround[selected] =
                completion[selected] - arrival[selected];

            waiting[selected] =
                turnaround[selected] - burst[selected];

            totalWait += waiting[selected];
            totalTurnaround += turnaround[selected];

            completed++;
        }
    }

    printf("\nProcess\tArrival\tBurst\tPriority\tCompletion\tWaiting\tTurnaround\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t\t%d\t%d\n",
               i + 1, arrival[i], burst[i], priority[i],
               completion[i], waiting[i], turnaround[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n",
           (float)totalWait / n);

    printf("Average Turnaround Time = %.2f\n",
           (float)totalTurnaround / n);

    return 0;
}

