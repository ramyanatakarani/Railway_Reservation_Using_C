#include "project.h"
extern int last_id;
int valid_journey(char *from, char *to)
{
    int i, from_pos = -1, to_pos = -1;
    char *stations[] = {"sangam", "nellore", "tirupathi", "chittor", "banglore"};
    for (i = 0; i < 5; i++)
    {
        if (strcmp(from, stations[i]) == 0)
            from_pos = i;
        if (strcmp(to, stations[i]) == 0)
            to_pos = i;
    }
    if (from_pos == -1 || to_pos == -1 || from_pos >= to_pos)
        return 0;
    else
        return 1;
}

int generate_booking_id(void)
{
    last_id++;
    return last_id;
}

void add_end(ps **head, ps *new)
{
    ps *temp;
    new->next = NULL;
    if (*head == NULL)
    {
        *head = new;
        return;
    }
    temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = new;
}

void display_confirmed(ps *head)
{
    ps *temp;

    if (head == NULL)
    {
        printf(RED"No confirmed passengers\n"RESET);
        return;
    }

    temp = head;

    printf("\n");
    printf(GREEN"                     CONFIRMED PASSENGERS DETAILS\n"RESET);
    printf(BOLD"----------------------------------------------------------------------------\n"RESET);

    printf(CYAN"%-6s %-12s %-6s %-12s  %-12s  %-10s %-10s\n",
           "ID", "Name", "Age", "From", "To", "Berth No", "Berth Type"RESET);

    printf(BOLD"----------------------------------------------------------------------------\n"BOLD);

    while (temp != NULL)
    {
        printf("%-6d %-12s %-6d %-12s  %-12s  %-10d %-10s\n",
               temp->id,
               temp->name,
               temp->age,
               temp->from,
               temp->to,
               temp->berth_no,
               temp->berth_type);

        temp = temp->next;
    }

    printf(BOLD"----------------------------------------------------------------------------\n"RESET);
}

void display_waiting(ps *head)
{
    ps *temp;

    if (head == NULL)
    {
        printf(RED"No waiting passengers\n"RESET);
        return;
    }

    temp = head;

    printf("\n");
    printf(RED"                     WAITING PASSENGERS DETAILS\n"RESET);
    printf(BOLD"----------------------------------------------------------------------------\n"RESET);

    printf(CYAN"%-6s %-12s %-6s %-12s  %-12s  %-10s %-10s\n",
           "ID", "Name", "Age", "From", "To", "Berth No", "Berth Type"RESET);

    printf(BOLD"----------------------------------------------------------------------------\n"RESET);

    while (temp != NULL)
    {
        printf("%-6d %-12s %-6d %-12s  %-12s  %-10d %-10s\n",
               temp->id,
               temp->name,
               temp->age,
               temp->from,
               temp->to,
               temp->berth_no,
               temp->berth_type);

        temp = temp->next;
    }

    printf(BOLD"----------------------------------------------------------------------------\n"RESET);
}

void save_file(ps *confirm_head, ps *wait_head)
{
    FILE *fp;

    // save confirmed passengers
    fp = fopen("Confirmed.txt", "w");
    if (fp == NULL)
    {
        printf(RED"confirmed.txt file opening failed\n"RESET);
        return;
    }

    ps *temp;
    temp = confirm_head;
    while (temp)
    {
        fprintf(fp, "%d %s %d %s %s %d %s\n",
                temp->id,
                temp->name,
                temp->age,
                temp->from,
                temp->to,
                temp->berth_no,
                temp->berth_type);
        temp = temp->next;
    }
    fclose(fp);

    // save confirmed passengers
    fp = fopen("Waiting.txt", "w");
    if (fp == NULL)
    {
        printf(RED"Waiting.txt file opening failed\n"RESET);
        return;
    }

    temp = wait_head;
    while (temp)
    {
        fprintf(fp, "%d %s %d %s %s %d %s\n",
                temp->id,
                temp->name,
                temp->age,
                temp->from,
                temp->to,
                temp->berth_no,
                temp->berth_type);
        temp = temp->next;
    }
    fclose(fp);
    printf(GREEN"Data saved successfully\n"RESET);
}

void read_file(ps **confirm_head, ps **wait_head)
{
    FILE *fp = fopen("Confirmed.txt", "r");
    if (fp == 0)
    {
        printf(RED"Confirmed.txt file not present\n"RESET);
        return;
    }
    ps *new, *last;
    while (1)
    {
        new = malloc(sizeof(ps));
        if (fscanf(fp, "%d %s %d %s %s %d %s\n",
                   &new->id,
                   new->name,
                   &new->age,
                   new->from,
                   new->to,
                   &new->berth_no,
                   new->berth_type) == -1)
        {
            free(new);
            break;
        }
        new->next = 0;
        if (*confirm_head == 0)
            *confirm_head = new;
        else
        {
            last = *confirm_head;
            while (last->next)
                last = last->next;
            last->next = new;
        }
        if (new->id > last_id)
            last_id = new->id;
    }

    fp = fopen("Waiting.txt", "r");
    if (fp == 0)
    {
        printf(RED"Waiting.txt file not present\n"RESET);
        return;
    }
    while (1)
    {
        new = malloc(sizeof(ps));
        if (fscanf(fp, "%d %s %d %s %s %d %s\n",
                   &new->id,
                   new->name,
                   &new->age,
                   new->from,
                   new->to,
                   &new->berth_no,
                   new->berth_type) == -1)
        {
            free(new);
            break;
        }
        new->next = 0;
        if (*wait_head == 0)
            *wait_head = new;
        else
        {
            last = *wait_head;
            while (last->next)
                last = last->next;
            last->next = new;
        }
        if (new->id > last_id)
            last_id = new->id;
    }
}

void search_booking(ps *confirm_head, ps *wait_head)
{
    if (confirm_head == 0 && wait_head == 0)
    {
        printf(RED"No details available to search id\n"RESET);
        return;
    }
    ps *temp = confirm_head;
    int f = 0;
    int id;
    printf("Enter booking id to search: ");
    scanf("%d", &id);
    while (temp)
    {
        if (temp->id == id)
        {
            f = 1;
            printf(GREEN"id found in CONFIRMED LIST\n"RESET);
            printf("%d %s %d %s %s %d %s\n",
                   temp->id,
                   temp->name,
                   temp->age,
                   temp->from,
                   temp->to,
                   temp->berth_no,
                   temp->berth_type);
            return;
        }
        temp = temp->next;
    }
    temp = wait_head;
    while (temp)
    {
        if (temp->id == id)
        {
            f = 1;
            printf(GREEN"id found in WAITING LIST\n"RESET);
            printf("%d %s %d %s %s %d %s\n",
                   temp->id,
                   temp->name,
                   temp->age,
                   temp->from,
                   temp->to,
                   temp->berth_no,
                   temp->berth_type);
        }
        temp = temp->next;
    }
    if (f == 0)
        printf(RED"Id not found\n"RESET);
}