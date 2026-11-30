
#include <stdio.h>

int main()
{
    int n, i, j;
    int arrival[20], burst[20], process[20];
    int waiting[20], turnaround[20], completion[20];
    int total_wait = 0, total_turnaround = 0;
    int current_time = 0;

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

    // Sort processes according to arrival time
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (arrival[i] > arrival[j])
            {
                int temp;

                temp = arrival[i];
                arrival[i] = arrival[j];
                arrival[j] = temp;

                temp = burst[i];
                burst[i] = burst[j];
                burst[j] = temp;

                temp = process[i];
                process[i] = process[j];
                process[j] = temp;
            }
        }
    }

    // Calculate completion, waiting and turnaround time
    for (i = 0; i < n; i++)
    {
        // CPU remains idle until process arrives
        if (current_time < arrival[i])
        {
            current_time = arrival[i];
        }

        // Execute process completely
        current_time = current_time + burst[i];

        completion[i] = current_time;

        // Calculate turnaround time
        turnaround[i] = completion[i] - arrival[i];

        // Calculate waiting time
        waiting[i] = turnaround[i] - burst[i];

        total_wait += waiting[i];
        total_turnaround += turnaround[i];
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
