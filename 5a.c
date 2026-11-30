
#include <stdio.h>

int main() {
    int n, i, timeQuantum, currentTime = 0;

    int arrival[20], burst[20], remaining[20];
    int completion[20], waiting[20], turnaround[20];

    int added[20] = {0}, queue[10000];
    int front = 0, rear = 0, completed = 0;

    int totalWait = 0, totalTurnaround = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter arrival time and burst time for P%d: ", i + 1);
        scanf("%d %d", &arrival[i], &burst[i]);

        remaining[i] = burst[i];
        completion[i] = waiting[i] = turnaround[i] = 0;
    }

    printf("Enter time quantum: ");
    scanf("%d", &timeQuantum);

    while (completed < n) {

        // Add newly arrived processes to the queue
        for (i = 0; i < n; i++) {
            if (!added[i] && arrival[i] <= currentTime) {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        // If queue is empty, increase current time
        if (front == rear) {
            currentTime++;
            continue;
        }

        // Select process from the front
        int p = queue[front++];

        // Find execution time
        int slice = remaining[p] < timeQuantum ?
                    remaining[p] : timeQuantum;

        // Execute process
        currentTime += slice;
        remaining[p] -= slice;

        // Add newly arrived processes
        for (i = 0; i < n; i++) {
            if (!added[i] && arrival[i] <= currentTime) {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        // If process is not finished, add it to the queue again
        if (remaining[p] > 0) {
            queue[rear++] = p;
        }
        else {
            completion[p] = currentTime;

            turnaround[p] = completion[p] - arrival[p];
            waiting[p] = turnaround[p] - burst[p];

            totalWait += waiting[p];
            totalTurnaround += turnaround[p];

            completed++;
        }
    }

    printf("\nProcess\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               i + 1, arrival[i], burst[i], completion[i],
               waiting[i], turnaround[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n",
           (float)totalWait / n);

    printf("Average Turnaround Time = %.2f\n",
           (float)totalTurnaround / n);

    return 0;
}

