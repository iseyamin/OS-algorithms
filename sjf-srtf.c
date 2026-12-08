
#include <stdio.h>

int main()
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int AT[n], BT[n];
    int CT[n], TAT[n], WT[n], RT[n];
    int rem[n];

    int time = 0, completed = 0;

    // Taking input
    for(int i = 0; i < n; i++)
    {
        printf("Enter AT and BT for P%d: ", i+1);
        scanf("%d %d", &AT[i], &BT[i]);

        rem[i] = BT[i];
        RT[i] = -1;
    }

    // SRTF Scheduling
    while(completed < n)
    {
        int p = -1;

        // Find process with shortest remaining time
        for(int i = 0; i < n; i++)
        {
            if(AT[i] <= time && rem[i] > 0)
            {
                if(p == -1 || rem[i] < rem[p])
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

        // Calculate Response Time
        if(RT[p] == -1)
        {
            RT[p] = time - AT[p];
        }

        // Execute for 1 time unit
        rem[p]--;
        time++;

        // Check completion
        if(rem[p] == 0)
        {
            CT[p] = time;
            completed++;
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