
#include <stdio.h>

int main()
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int AT[n], BT[n];
    int CT[n], TAT[n], WT[n], RT[n];
    int done[n];

    int time = 0, completed = 0;

    // Taking input
    for(int i = 0; i < n; i++)
    {
        printf("Enter AT and BT for P%d: ", i+1);
        scanf("%d %d", &AT[i], &BT[i]);

        done[i] = 0;
    }

    // SJF Scheduling
    while(completed < n)
    {
        int p = -1;

        // Find process with shortest burst time
        for(int i = 0; i < n; i++)
        {
            if(AT[i] <= time && done[i] == 0)
            {
                if(p == -1 || BT[i] < BT[p])
                {
                    p = i;
                }
            }
        }

        // If no process has arrived
        if(p == -1)
        {
            time++;
            continue;
        }

        RT[p] = time - AT[p];

        // Execute process completely
        time = time + BT[p];

        CT[p] = time;
        done[p] = 1;
        completed++;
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