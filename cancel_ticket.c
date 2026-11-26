#include "project.h"
void cancel_ticket(ps **confirm_head, ps **wait_head)
{
    int id, berth_no;
    int from_pos, to_pos;
    int cancel_from, cancel_to;
    int i;
    ps *del, *temp, *prev = NULL;
    char from[20], to[20];
    char berth_type[10];
    char *stations[] = {"sangam", "nellore", "tirupathi", "chittor", "banglore"};
    // get booking id
    printf("Enter booking id to cancel: ");
    scanf("%d", &id);
    del = *confirm_head;
    while (del != NULL && del->id != id)
    {
        prev = del;
        del = del->next;
    }
    if (del == NULL)
    {
        printf(RED"Booking id not found\n"RESET);
        return;
    }

    // remove node from confirmed list
    if (prev == NULL)
        *confirm_head = del->next;
    else
        prev->next = del->next;

    // save cancelled berth details
    strcpy(from, del->from);
    strcpy(to, del->to);
    berth_no = del->berth_no;
    strcpy(berth_type, del->berth_type);
    free(del);
    printf(GREEN"Ticket cancelled successfully\n"RESET);

    // find cancelled journey positions
    cancel_from = -1;
    cancel_to = -1;
    for (i = 0; i < 5; i++)
    {
        if (strcmp(from, stations[i]) == 0)
            cancel_from = i;
        if (strcmp(to, stations[i]) == 0)
            cancel_to = i;
    }

    // traverse waiting list
    temp = *wait_head;
    prev = NULL;
    while (temp)
    {
        from_pos = -1;
        to_pos = -1;
        for (i = 0; i < 5; i++)
        {
            if (strcmp(temp->from, stations[i]) == 0)
                from_pos = i;
            if (strcmp(temp->to, stations[i]) == 0)
                to_pos = i;
        }

        // check whether journey fits in cancelled section
        if (from_pos >= cancel_from && to_pos <= cancel_to)
        {
            // assign cancelled berth to waiting passenger
            temp->berth_no = berth_no;
            strcpy(temp->berth_type, berth_type);

            // remove passenger from waiting list
            if (prev == NULL)
                *wait_head = temp->next;
            else
                prev->next = temp->next;

            // add passenger to confirmed
            temp->next = NULL;
            add_end(confirm_head, temp);
            printf(GREEN"Waiting passenger promoted successfully\n"RESET);
            printf("Booking id: %d\n", temp->id);
            printf("berth Number: %d\n", temp->berth_no);
            printf("Berth type: %s\n", temp->berth_type);
            return;
        }

        // move to next waiting passenger
        prev = temp;
        temp = temp->next;
    }
    printf(RED"No suitable passenger found in waiting list\n"GREEN);
}
