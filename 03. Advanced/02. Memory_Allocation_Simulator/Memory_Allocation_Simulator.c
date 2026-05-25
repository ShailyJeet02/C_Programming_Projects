#include <stdio.h>

#define MAX 20

// Function declarations
void firstFit();
void bestFit();
void worstFit();

int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================");
        printf("\n Memory Allocation Simulator");
        printf("\n====================================");

        printf("\n1. First Fit");
        printf("\n2. Best Fit");
        printf("\n3. Worst Fit");
        printf("\n4. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                firstFit();
                break;

            case 2:
                bestFit();
                break;

            case 3:
                worstFit();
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
// First Fit Memory Allocation
// --------------------------------------------------
void firstFit()
{
    int blockSize[MAX], processSize[MAX];
    int allocation[MAX];
    int m, n, i, j;

    printf("\n===== First Fit Memory Allocation =====");

    // Input number of memory blocks
    printf("\nEnter number of memory blocks: ");
    scanf("%d", &m);

    // Input block sizes
    for (i = 0; i < m; i++)
    {
        printf("Enter size of Block %d: ", i + 1);
        scanf("%d", &blockSize[i]);
    }

    // Input number of processes
    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    // Input process sizes
    for (i = 0; i < n; i++)
    {
        printf("Enter size of Process %d: ", i + 1);
        scanf("%d", &processSize[i]);

        allocation[i] = -1; // Initially not allocated
    }

    // First Fit Logic
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            // Check if block can fit process
            if (blockSize[j] >= processSize[i])
            {
                allocation[i] = j;

                // Reduce remaining memory
                blockSize[j] -= processSize[i];

                break;
            }
        }
    }

    // Display result
    printf("\nProcess No.\tProcess Size\tBlock No.");

    for (i = 0; i < n; i++)
    {
        printf("\n%d\t\t%d\t\t", i + 1, processSize[i]);

        if (allocation[i] != -1)
            printf("%d", allocation[i] + 1);
        else
            printf("Not Allocated");
    }

    printf("\n");
}

// --------------------------------------------------
// Best Fit Memory Allocation
// --------------------------------------------------
void bestFit()
{
    int blockSize[MAX], processSize[MAX];
    int allocation[MAX];
    int m, n, i, j, bestIdx;

    printf("\n===== Best Fit Memory Allocation =====");

    printf("\nEnter number of memory blocks: ");
    scanf("%d", &m);

    for (i = 0; i < m; i++)
    {
        printf("Enter size of Block %d: ", i + 1);
        scanf("%d", &blockSize[i]);
    }

    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter size of Process %d: ", i + 1);
        scanf("%d", &processSize[i]);

        allocation[i] = -1;
    }

    // Best Fit Logic
    for (i = 0; i < n; i++)
    {
        bestIdx = -1;

        for (j = 0; j < m; j++)
        {
            if (blockSize[j] >= processSize[i])
            {
                if (bestIdx == -1 ||
                    blockSize[j] < blockSize[bestIdx])
                {
                    bestIdx = j;
                }
            }
        }

        if (bestIdx != -1)
        {
            allocation[i] = bestIdx;

            blockSize[bestIdx] -= processSize[i];
        }
    }

    // Display result
    printf("\nProcess No.\tProcess Size\tBlock No.");

    for (i = 0; i < n; i++)
    {
        printf("\n%d\t\t%d\t\t", i + 1, processSize[i]);

        if (allocation[i] != -1)
            printf("%d", allocation[i] + 1);
        else
            printf("Not Allocated");
    }

    printf("\n");
}

// --------------------------------------------------
// Worst Fit Memory Allocation
// --------------------------------------------------
void worstFit()
{
    int blockSize[MAX], processSize[MAX];
    int allocation[MAX];
    int m, n, i, j, worstIdx;

    printf("\n===== Worst Fit Memory Allocation =====");

    printf("\nEnter number of memory blocks: ");
    scanf("%d", &m);

    for (i = 0; i < m; i++)
    {
        printf("Enter size of Block %d: ", i + 1);
        scanf("%d", &blockSize[i]);
    }

    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter size of Process %d: ", i + 1);
        scanf("%d", &processSize[i]);

        allocation[i] = -1;
    }

    // Worst Fit Logic
    for (i = 0; i < n; i++)
    {
        worstIdx = -1;

        for (j = 0; j < m; j++)
        {
            if (blockSize[j] >= processSize[i])
            {
                if (worstIdx == -1 ||
                    blockSize[j] > blockSize[worstIdx])
                {
                    worstIdx = j;
                }
            }
        }

        if (worstIdx != -1)
        {
            allocation[i] = worstIdx;

            blockSize[worstIdx] -= processSize[i];
        }
    }

    // Display result
    printf("\nProcess No.\tProcess Size\tBlock No.");

    for (i = 0; i < n; i++)
    {
        printf("\n%d\t\t%d\t\t", i + 1, processSize[i]);

        if (allocation[i] != -1)
            printf("%d", allocation[i] + 1);
        else
            printf("Not Allocated");
    }

    printf("\n");
}