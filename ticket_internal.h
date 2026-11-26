#ifndef TICKET_INTERNAL_H
#define TICKET_INTERNAL_H

#include "ticket.h"

typedef struct {
    const char *(*type)(const Ticket *self);
    int (*is_valid)(const Ticket *self, int day);
    int (*use)(Ticket *self, int day);
    void (*destroy)(Ticket *self);
} TicketVTable;

struct Ticket {
    const TicketVTable *vtable;
    int base_price;
};

int ticket_use_unlimited(Ticket *self, int day);

#endif