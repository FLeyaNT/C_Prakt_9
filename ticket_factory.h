#ifndef TICKET_FACTORY_H
#define TICKET_FACTORY_H

#include "ticket.h"
#include <stddef.h>

typedef Ticket *(*TicketConstructor)(int first_day);

typedef struct {
    const char *kind;
    TicketConstructor create;
} TicketFactoryEntry;

Ticket *ticket_create(const char *kind, int first_day);

Ticket *ticket_create_from(
    const TicketFactoryEntry entries[],
    size_t count,
    const char *kind,
    int first_day
);

#endif