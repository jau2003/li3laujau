#ifndef FLIGHT_H
#define FLIGHT_H

#include <stdbool.h>
#include <stdio.h>
#include "aircraft.h"
#include "airport.h"

typedef struct flight *FLIGHT;
typedef struct flight_list *FLIGHT_LIST;

// Getters
const char *get_flight_id(FLIGHT f);
const char *get_flight_departure(FLIGHT f);
const char *get_flight_actual_departure(FLIGHT f);
const char *get_flight_arrival(FLIGHT f);
const char *get_flight_actual_arrival(FLIGHT f);
const char *get_flight_gate(FLIGHT f);
const char *get_flight_status(FLIGHT f);
const char *get_flight_origin(FLIGHT f);
const char *get_flight_destination(FLIGHT f);
const char *get_flight_aircraft(FLIGHT f);
const char *get_flight_airline(FLIGHT f);
const char *get_flight_tracking_url(FLIGHT f);

// Verifica se o voo está cancelado
bool is_flight_cancelled(FLIGHT f);

// Funções principais
FLIGHT init_flight(char *line_m, FILE *error_file, AIRCRAFT_HASH aircrafts);
FLIGHT_LIST init_flight_list();
void free_flight(FLIGHT f);
void free_flight_list(FLIGHT_LIST flights);

void add_flight(FLIGHT_LIST flights, FLIGHT flight);
FLIGHT_LIST load_flights(const char *directory, AIRCRAFT_HASH aircrafts);

// Acesso à lista interna (para queries)
void *get_flights_array(FLIGHT_LIST flights);
int get_flights_count(FLIGHT_LIST flights);

#endif