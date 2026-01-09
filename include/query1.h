#ifndef QUERY1_H
#define QUERY1_H

#include "airport.h"
#include "flight.h"
#include "reservation.h"

void query1_exec(const char *code, AIRPORT_HASH *airports, FLIGHT_LIST *flights, RESERVATION_LIST *reservations);

#endif