#include "ticket_internal.h"
#include <stddef.h>

const char *ticket_type(const Ticket *ticket)
{
    return ticket ? ticket->vtable->type(ticket) : NULL;
}

int ticket_is_valid(const Ticket *ticket, int day)
{
    return ticket && day >= 0 && ticket->vtable->is_valid(ticket, day);
}

int ticket_use(Ticket *ticket, int day)
{
    return ticket && day >= 0 && ticket->vtable->use(ticket, day);
}

void ticket_destroy(Ticket *ticket)
{
    if (ticket) {
        ticket->vtable->destroy(ticket);
    }
}

int ticket_base_price(const Ticket *ticket)
{
    return ticket ? ticket->base_price : -1;
}

int ticket_use_unlimited(Ticket *self, int day)
{
    return ticket_is_valid(self, day);
}
