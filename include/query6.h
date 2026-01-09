#ifndef QUERY6_H
#define QUERY6_H

#include "passenger.h"
#include "reservation.h"
#include "flight.h"

void query6_exec(const char *nationality,
                PASSENGER_HASH *passengers,
                RESERVATION_LIST *reservations,
                FLIGHT_LIST *flights);

#endif
