#ifndef MAIN_PARSER_H
#define MAIN_PARSER_H

#include "airport.h"
#include "aircraft.h"
#include "flight.h"
#include "passenger.h"
#include "reservation.h"

AIRPORT_HASH *load_airports(const char *directory);
AIRCRAFT_HASH *load_aircrafts(const char *directory);
FLIGHT_LIST *load_flights(const char *directory, AIRCRAFT_HASH *aircrafts);
PASSENGER_HASH *load_passengers(const char *directory);
RESERVATION_LIST *load_reservations(const char *directory, FLIGHT_LIST *flights, PASSENGER_HASH *passengers);
void load_data(const char *csv_directory, const char *commands_file);

#endif