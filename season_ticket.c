#include "ticket_internal.h"
#include <stdlib.h>

enum {
    SEASON_DAYS = 30
};

typedef struct {
    Ticket base;
    int first_day;
} SeasonTicket;


static const char *season_type(const Ticket *self)
{
    (void)self;
    return "SeasonTicket";
}

static int season_is_valid(const Ticket *self, int day)
{
    const SeasonTicket *ticket = (const SeasonTicket *)self;
    return day >= ticket->first_day &&
        day - ticket->first_day < SEASON_DAYS;
}

static void season_destroy(Ticket *self)
{
    free((SeasonTicket *)self);
}

static const TicketVTable SEASON_VTABLE = {
    season_type,
    season_is_valid,
    ticket_use_unlimited,
    season_destroy
};

Ticket *season_ticket_create(int first_day)
{
    SeasonTicket *ticket = malloc(sizeof *ticket);
    if (!ticket) {
        return NULL;
    }
    *ticket = (SeasonTicket){
        .base = {&SEASON_VTABLE, 1200},
        .first_day = first_day
    };
    return &ticket->base;
}
