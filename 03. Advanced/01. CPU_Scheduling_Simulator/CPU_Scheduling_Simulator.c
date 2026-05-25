#include <stdio.h>

// Maximum number of processes
#define MAX 20

// Function declarations
void fcfs();
void sjf();
void roundRobin();

int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================");
        printf("\n CPU Scheduling Simulator");
        printf("\n====================================");

        printf("\n1. FCFS Scheduling");
        printf("\n2. SJF Scheduling");
        printf("\n3. Round Robin Scheduling");
        printf("\n4. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                fcfs();
                break;

            case 2:
                sjf();
                break;

            case 3:
                roundRobin();
                break;

            case 4:
                printf("\nProgram Ended Successfully.\n");
                return 0;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}

// --------------------------------------------------
// FCFS Scheduling Algorithm
// --------------------------------------------------
void fcfs()
{
    int n, i;
    int bt[MAX]; // Burst Time
    int wt[MAX]; // Waiting Time
    int tat[MAX]; // Turnaround Time

    float avgWT = 0, avgTAT = 0;

    printf("\n===== FCFS Scheduling =====");

    // Input number of processes
    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    // Input burst times
    for (i = 0; i < n; i++)
    {
        printf("Enter Burst Time for Process P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    // First process waiting time is always 0
    wt[0] = 0;

    // Calculate waiting time
    for (i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    // Calculate turnaround time
    for (i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    // Display results
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time");

    for (i = 0; i < n; i++)
    {
        printf("\nP%d\t%d\t\t%d\t\t%d",
               i + 1, bt[i], wt[i], tat[i]);
    }

    // Average calculations
    printf("\n\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);
}

// --------------------------------------------------
// SJF Scheduling Algorithm
// --------------------------------------------------
void sjf()
{
    int n, i, j;
    int bt[MAX], wt[MAX], tat[MAX], p[MAX];

    float avgWT = 0, avgTAT = 0;

    printf("\n===== SJF Scheduling =====");

    // Input number of processes
    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    // Input burst times
    for (i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("Enter Burst Time for Process P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    // Sorting burst times using Bubble Sort
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (bt[j] > bt[j + 1])
            {
                // Swap burst time
                int temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                // Swap process number
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    // First process waiting time = 0
    wt[0] = 0;

    // Calculate waiting time
    for (i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    // Calculate turnaround time
    for (i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    // Display output
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time");

    for (i = 0; i < n; i++)
    {
        printf("\nP%d\t%d\t\t%d\t\t%d",
               p[i], bt[i], wt[i], tat[i]);
    }

    printf("\n\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);
}

// --------------------------------------------------
// Round Robin Scheduling Algorithm
// --------------------------------------------------
void roundRobin()
{
    int n, i, time = 0, remain, quantum;

    int bt[MAX], rem_bt[MAX];
    int wt[MAX] = {0};
    int tat[MAX];

    float avgWT = 0, avgTAT = 0;

    printf("\n===== Round Robin Scheduling =====");

    // Input number of processes
    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    remain = n;

    // Input burst times
    for (i = 0; i < n; i++)
    {
        printf("Enter Burst Time for Process P%d: ", i + 1);
        scanf("%d", &bt[i]);

        // Copy original burst time
        rem_bt[i] = bt[i];
    }

    // Input time quantum
    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    // Round Robin Logic
    while (remain != 0)
    {
        for (i = 0; i < n; i++)
        {
            if (rem_bt[i] > 0)
            {
                // If remaining burst time is greater than quantum
                if (rem_bt[i] > quantum)
                {
                    time += quantum;
                    rem_bt[i] -= quantum;
                }
                else
                {
                    // Process completed
                    time += rem_bt[i];

                    wt[i] = time - bt[i];

                    rem_bt[i] = 0;

                    remain--;
                }
            }
        }
    }

    // Calculate turnaround time
    for (i = 0; i < n; i++)
    {
        tat[i] = bt[i] + wt[i];

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    // Display results
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time");

    for (i = 0; i < n; i++)
    {
        printf("\nP%d\t%d\t\t%d\t\t%d",
               i + 1, bt[i], wt[i], tat[i]);
    }

    printf("\n\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);
}