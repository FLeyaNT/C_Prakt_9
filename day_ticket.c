#include "ticket_internal.h"
#include <stdlib.h>

typedef struct {
    Ticket base;
    int day;
} DayTicket;

static const char *day_type(const Ticket *self)
{
    (void)self;
    return "DayTicket";
}

static int day_is_valid(const Ticket *self, int day)
{
    const DayTicket *ticket = (const DayTicket *)self;
    return day == ticket->day;
}

static void day_destroy(Ticket *self)
{
    free((DayTicket *)self);
}

static const TicketVTable DAY_VTABLE = {
    day_type,
    day_is_valid,
    ticket_use_unlimited,
    day_destroy
};

Ticket *day_ticket_create(int first_day)
{
    DayTicket *ticket = malloc(sizeof *ticket);
    if (!ticket) {
        return NULL;
    }
    *ticket = (DayTicket){
        .base = {&DAY_VTABLE, 100},
        .day = first_day
    };
    return &ticket->base;
}
