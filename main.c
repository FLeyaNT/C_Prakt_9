#include "ticket_factory.h"
#include "fare_strategy.h"
#include <stdio.h>

static void show_use(Ticket *ticket, int day)
{
    int allowed = ticket_use(ticket, day);
    printf("  day %d: %s\n", day, allowed ? "allowed" : "denied");
}

int main(void)
{
    Ticket *tickets[] = {
        ticket_create("single", 10),
        ticket_create("day", 10),
        ticket_create("season", 10)
    };

    if (!tickets[0] || !tickets[1] || !tickets[2]) {
        for (int i = 0; i < 3; i++) {
            ticket_destroy(tickets[i]);
        }
        fputs("Could not create tickets.\n", stderr);
        return 1;
    }

    const int days[3][3] = {{10, 10, 11}, {10, 10, 11}, {10, 39, 40}};

    for (int i = 0; i < 3; i++) {
        Ticket *ticket = tickets[i];
        printf("%s: regular=%d, reduced=%d\n", ticket_type(ticket),
               ticket_price(ticket, fare_regular),
               ticket_price(ticket, fare_reduced));

        for (int j = 0; j < 3; j++) {
            show_use(ticket, days[i][j]);
        }
        ticket_destroy(ticket);
    }
    return 0;
}