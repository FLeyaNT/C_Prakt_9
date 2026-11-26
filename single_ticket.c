#include "ticket_internal.h"
#include <stdlib.h>

typedef struct {
    Ticket base;
    int first_day;
    int used;
} SingleTicket;

static const char *single_type(const Ticket *self)
{
    (void)self;
    return "SingleTicket";
}

static int single_is_valid(const Ticket *self, int day)
{
    const SingleTicket *ticket = (const SingleTicket *)self;
    return day >= ticket->first_day && !ticket->used;
}

static int single_use(Ticket *self, int day)
{
    SingleTicket *ticket = (SingleTicket *)self;
    if (!single_is_valid(self, day)) {
        return 0;
    }
    ticket->used = 1;
    return 1;
}

static void single_destroy(Ticket *self)
{
    free((SingleTicket *)self);
}

static const TicketVTable SINGLE_VTABLE = {
    single_type,
    single_is_valid,
    single_use,
    single_destroy
};

Ticket *single_ticket_create(int first_day)
{
    SingleTicket *ticket = malloc(sizeof *ticket);
    if (!ticket) {
        return NULL;
    }
    *ticket = (SingleTicket){
        .base = {&SINGLE_VTABLE, 60},
        .first_day = first_day,
        .used = 0
    };
    return &ticket->base;
}
