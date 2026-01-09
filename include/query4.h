#ifndef QUERY4_H
#define QUERY4_H

#include "passenger.h"
#include "reservation.h"
#include "flight.h"

void query4_exec(const char *start_date, const char *end_date,
                PASSENGER_HASH *passengers,
                RESERVATION_LIST *reservations,
                FLIGHT_LIST *flights);

#endif
