 
#include <stdio.h>

void enqueue(int q[], int *rear, int *count, int cap, int p)
{
    q[*rear] = p;
    *rear = (*rear + 1) % cap;
    (*count)++;
}

int dequeue(int q[], int *front, int *count, int cap)
{
    int p = q[*front];
    *front = (*front + 1) % cap;
    (*count)--;
    return p;
}

int main()
{
    int n, tq = 3;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int AT[n], BT[n], CT[n], TAT[n], WT[n], RT[n];
    int rem[n], added[n];

    int q[n+1];
    int front = 0, rear = 0, count = 0;

    int time = 0, completed = 0;

    // Taking input
    for(int i = 0; i < n; i++)
    {
        printf("Enter AT and BT for P%d: ", i+1);
        scanf("%d %d", &AT[i], &BT[i]);

        rem[i] = BT[i];
        RT[i] = -1;
        added[i] = 0;
    }

    // Round Robin Scheduling
    while(completed < n)
    {
        // Add newly arrived processes
        for(int i = 0; i < n; i++)
        {
            if(AT[i] <= time && added[i] == 0)
            {
                enqueue(q, &rear, &count, n+1, i);
                added[i] = 1;
            }
        }

        // If ready queue is empty
        if(count == 0)
        {
            time++;
            continue;
        }

        int p = dequeue(q, &front, &count, n+1);

        // Calculate Response Time
        if(RT[p] == -1)
        {
            RT[p] = time - AT[p];
        }

        int run = 0;

        // Execute for time quantum
        while(run < tq && rem[p] > 0)
        {
            rem[p]--;
            time++;
            run++;

            // Add newly arrived processes
            for(int i = 0; i < n; i++)
            {
                if(AT[i] <= time && added[i] == 0)
                {
                    enqueue(q, &rear, &count, n+1, i);
                    added[i] = 1;
                }
            }
        }

        // Check completion
        if(rem[p] == 0)
        {
            CT[p] = time;
            completed++;
        }
        else
        {
            enqueue(q, &rear, &count, n+1, p);
        }
    }

    // Calculate TAT and WT
    for(int i = 0; i < n; i++)
    {
        TAT[i] = CT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
    }

    // Display result
    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\tRT\n");

    for(int i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i+1, AT[i], BT[i], CT[i], TAT[i], WT[i], RT[i]);
    }

    return 0;
}