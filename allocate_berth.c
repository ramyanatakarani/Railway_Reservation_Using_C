#include "project.h"
int allocate_berth(ps *head, int age, char *from, char *to, int *berth_no, char *berth_type)
{
    char *stations[] = {"sangam", "nellore", "tirupathi", "chittor", "banglore"};
    int order[10];
    int i, j;
    int from_pos = -1, to_pos = -1;
    int old_from, old_to;
    int overlap;
    ps *temp;
    for (i = 0; i < 5; i++)
    {
        if (strcmp(from, stations[i])== 0)
            from_pos = i;
        if (strcmp(to, stations[i]) == 0)
            to_pos = i;
    }
    if (age > 60)
    {
        for (i = 0; i < 10; i++)
            order[i] = i + 1;
    }
    else
    {
        for (i = 0; i < 5; i++)
        {
            order[2 * i] = i + 1;
            order[2 * i + 1] = i + 6;
        }
    }
    for (i = 0; i < 10; i++)
    {
        overlap = 0;
        temp = head;
        while (temp)
        {
            if (temp->berth_no == order[i])
            {
                old_from = -1;
                old_to = -1;
                for (j = 0; j < 5; j++)
                {
                    if (strcmp(temp->from, stations[j]) == 0)
                        old_from = j;
                    if (strcmp(temp->to, stations[j]) == 0)
                        old_to = j;
                }
                if (from_pos < old_to && old_from < to_pos)
                {
                    overlap = 1;
                    break;
                }
            }
            temp = temp->next;
        }
        if (overlap == 0)
        {
            *berth_no = order[i];
            if (order[i] <= 5)
                strcpy(berth_type, "Lower");
            else
                strcpy(berth_type, "upper");
            return 1;
        }
    }
    return 0;
}
