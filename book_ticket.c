#include "project.h"
void book_ticket(ps **confirm_head, ps **wait_head)
{
    ps *new;
    int status;
    char berth_type[10];
    new = malloc(sizeof(ps));
    if (new == NULL)
    {
        printf(RED"Memory allocation failed\n"RESET);
        return;
    }
    printf("Enter passenger name: ");
    scanf("%s",new->name);
    printf("Enter passenger age: ");
    scanf("%d",&new->age);
    printf("Enter boarding station: ");
    scanf("%s", new->from);
    printf("Enter destination station: ");
    scanf("%s", new->to);
    if (valid_journey(new->from, new->to) == 0)
    {
        printf(RED"Invalid journey\n"RESET);
        free(new);
        return;
    }
    new->id = generate_booking_id();
    status = allocate_berth(*confirm_head, new->age, new->from, new->to, &new->berth_no, berth_type);
    if (status == 1)
    {
        strcpy(new->berth_type, berth_type);
        add_end(confirm_head, new);
        printf(GREEN"Ticket booked successfully\n"RESET);
    }
    else
    {
        new->berth_no = 0;
        strcpy(new->berth_type, "waiting");
        add_end(wait_head, new);
        printf(WHITE"No berth available,Added to waiting list...!\n"RESET);
    }
}