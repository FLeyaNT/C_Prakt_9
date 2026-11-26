#include "ticket_factory.h"
#include <string.h>

Ticket *single_ticket_create(int first_day);

Ticket *day_ticket_create(int first_day);

Ticket *season_ticket_create(int first_day);

Ticket *ticket_create_from(
    const TicketFactoryEntry entries[],
    size_t count,
    const char *kind,
    int first_day
)
{
    if (!entries || !kind || first_day < 0) {
        return NULL;
    }

    for (size_t i = 0; i < count; i++) {
        if (entries[i].kind && entries[i].create &&
            strcmp(entries[i].kind, kind) == 0) {
            return entries[i].create(first_day);
        }
    }

    return NULL;
}

Ticket *ticket_create(const char *kind, int first_day)
{
    static const TicketFactoryEntry entries[] = {
        {"single", single_ticket_create},
        {"day", day_ticket_create},
        {"season", season_ticket_create}
    };

    return ticket_create_from(
        entries,
        sizeof entries / sizeof entries[0],
        kind,
        first_day
    );
}