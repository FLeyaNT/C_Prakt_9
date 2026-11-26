#include "fare_strategy.h"

int fare_regular(int base_price)
{
    return base_price;
}

int fare_reduced(int base_price)
{
    return base_price / 2;
}

int ticket_price(const Ticket *ticket, FareStrategy strategy)
{
    if (!ticket || !strategy) {
        return -1;
    }

    return strategy(ticket_base_price(ticket));
}
