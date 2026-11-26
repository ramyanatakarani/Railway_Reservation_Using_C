#include "project.h"
int last_id=1000;
int main()
{
    ps *confirmed_head = NULL;
    ps *waiting_head = NULL;
    int op;
    read_file(&confirmed_head, &waiting_head);
    while (1)
    {
        printf(BLUE"\n-------RAILWAY RESERVATION SYSTEM-------\n"RESET);
        printf(YELLOW"1.Book ticket\n2.Cancel ticket\n3.Search Booking\n4.Display Confirmed passengers\n5.Display waiting list\n6.Exit\n"RESET);
        printf("\nEnter your choice: ");
        scanf("%d", &op);
        switch (op)
        {
        case 1:
            book_ticket(&confirmed_head, &waiting_head);
            break;
        case 2:
            cancel_ticket(&confirmed_head, &waiting_head);
            break;
        case 3:
            search_booking(confirmed_head, waiting_head);
            break;
        case 4:
            display_confirmed(confirmed_head);
            break;
        case 5:
            display_waiting(waiting_head);
            break;
        case 6:
            save_file(confirmed_head, waiting_head);
            exit(0);
        default:
            printf(RED"Invalid option\n"RESET);
        }
    }
}
