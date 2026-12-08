
#include <stdio.h>

int main()
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int AT[n], BT[n], CT[n], TAT[n], WT[n], RT[n];
    int start[n];
    int time = 0;

    for(int i = 0; i < n; i++)
    {
        printf("Enter AT and BT for P%d: ", i+1);
        scanf("%d %d", &AT[i], &BT[i]);
    }

    for(int i = 0; i < n; i++)
    {
        if(time < AT[i])
        {
            time = AT[i];
        }

        start[i] = time;

        RT[i] = start[i] - AT[i];

        time = time + BT[i];

        CT[i] = time;

        TAT[i] = CT[i] - AT[i];

        WT[i] = TAT[i] - BT[i];
    }

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\tRT\n");

    for(int i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i+1, AT[i], BT[i], CT[i], TAT[i], WT[i], RT[i]);
    }

    return 0;
}