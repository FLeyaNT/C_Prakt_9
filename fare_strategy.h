#ifndef FARE_STRATEGY_H
#define FARE_STRATEGY_H

#include "ticket.h"

typedef int (*FareStrategy)(int base_price);

int fare_regular(int base_price);

int fare_reduced(int base_price);

int ticket_price(const Ticket *ticket, FareStrategy strategy);

#endif