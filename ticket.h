#ifndef TICKET_H
#define TICKET_H

typedef struct Ticket Ticket;

const char *ticket_type(const Ticket *ticket);

int ticket_is_valid(const Ticket *ticket, int day);

int ticket_use(Ticket *ticket, int day);

void ticket_destroy(Ticket *ticket);

int ticket_base_price(const Ticket *ticket);

#endif