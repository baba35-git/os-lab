
#include <stdio.h>

int main()
{
    int n, i;
    int arrival[20], burst[20], process[20];
    int waiting[20], turnaround[20], completion[20];
    int completed[20] = {0};

    int total_wait = 0;
    int total_turnaround = 0;
    int current_time = 0;
    int completed_count = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input arrival time and burst time
    for (i = 0; i < n; i++)
    {
        process[i] = i + 1;

        printf("Enter arrival time for process P%d: ", i + 1);
        scanf("%d", &arrival[i]);

        printf("Enter burst time for process P%d: ", i + 1);
        scanf("%d", &burst[i]);
    }

    // Non-Preemptive SJF Scheduling
    while (completed_count < n)
    {
        int shortest = -1;

        // Find shortest burst time among arrived processes
        for (i = 0; i < n; i++)
        {
            if (completed[i] == 0 &&
                arrival[i] <= current_time)
            {
                if (shortest == -1 ||
                    burst[i] < burst[shortest])
                {
                    shortest = i;
                }
            }
        }

        // If no process has arrived, CPU remains idle
        if (shortest == -1)
        {
            current_time++;
            continue;
        }

        // Execute selected process completely
        current_time = current_time + burst[shortest];

        completion[shortest] = current_time;

        // Calculate turnaround time
        turnaround[shortest] =
            completion[shortest] - arrival[shortest];

        // Calculate waiting time
        waiting[shortest] =
            turnaround[shortest] - burst[shortest];

        // Mark process as completed
        completed[shortest] = 1;
        completed_count++;

        total_wait += waiting[shortest];
        total_turnaround += turnaround[shortest];
    }

    // Display results
    printf("\n------------------------------------------------------------");
    printf("\nProcess\tArrival\tBurst\tCompletion\tWaiting\tTurnaround");
    printf("\n------------------------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               process[i], arrival[i], burst[i],
               completion[i], waiting[i], turnaround[i]);
    }

    printf("\nAverage Waiting Time = %.2f",
           (float)total_wait / n);

    printf("\nAverage Turnaround Time = %.2f\n",
           (float)total_turnaround / n);

    return 0;
}
