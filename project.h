#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"
#define RESET   "\033[0m"

typedef struct passenger
{
    int id;
    char name[30];
    int age;
    char from[20];
    char to[20];
    int berth_no;
    char berth_type[10];
    struct passenger *next;
} ps;

extern int last_id;

int allocate_berth(ps *, int, char *, char *,int *,char *);
void book_ticket(ps **, ps **);
void cancel_ticket(ps **, ps **);
void search_booking(ps*, ps*);
void display_confirmed(ps *);
void display_waiting(ps *);

int valid_journey(char *, char *);
int generate_booking_id(void);
void add_end(ps **head, ps *new);
void save_file(ps *s, ps *);
void read_file(ps **, ps **);
