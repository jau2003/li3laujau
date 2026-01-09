#ifndef FLIGHT_H
#define FLIGHT_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file flight.h
 * @brief Interface do módulo Flight (entidade + coleção).
 *
 * Encapsulamento:
 *  - FLIGHT e FLIGHT_LIST são opacos.
 */

#define FLIGHT_ID_LENGTH 7

typedef struct flight FLIGHT;
typedef struct flight_list FLIGHT_LIST;

/* Entidade */
FLIGHT *create_flight(char **fields, int field_count);
void free_flight(FLIGHT *f);

/* Coleção */
FLIGHT_LIST *create_flight_list(void);
void free_flight_list(FLIGHT_LIST *flights);
void add_flight(FLIGHT_LIST *flights, FLIGHT *flight);
FLIGHT *find_flight_by_id(FLIGHT_LIST *flights, const char *flight_id);

int flight_list_count(const FLIGHT_LIST *flights);
FLIGHT *flight_list_get_at(FLIGHT_LIST *flights, int index);

typedef void (*flight_iter_fn)(FLIGHT *flight, void *user_data);
void flight_list_foreach(FLIGHT_LIST *flights, flight_iter_fn fn, void *user_data);

/* Getters */
const char *get_flight_id(const FLIGHT *f);
const char *get_flight_departure(const FLIGHT *f);
const char *get_flight_actual_departure(const FLIGHT *f);
const char *get_flight_arrival(const FLIGHT *f);
const char *get_flight_actual_arrival(const FLIGHT *f);
const char *get_flight_gate(const FLIGHT *f);
const char *get_flight_status(const FLIGHT *f);
const char *get_flight_origin(const FLIGHT *f);
const char *get_flight_destination(const FLIGHT *f);
const char *get_flight_aircraft(const FLIGHT *f);
const char *get_flight_airline(const FLIGHT *f);
const char *get_flight_tracking_url(const FLIGHT *f);

/* Auxiliares */
bool is_flight_cancelled(const FLIGHT *f);

#ifdef __cplusplus
}
#endif

#endif
