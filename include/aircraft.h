#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file aircraft.h
 * @brief Interface do módulo Aircraft (entidade + coleção).
 *
 * Encapsulamento:
 *  - AIRCRAFT e AIRCRAFT_HASH são opacos.
 */

#define AIRCRAFT_ID_MIN_LENGTH 3

#define AIRCRAFT_CAPACITY_MAX 1000

#define AIRCRAFT_RANGE_MAX 20000

typedef struct aircraft AIRCRAFT;
typedef struct aircraft_hash AIRCRAFT_HASH;

/* Entidade */
AIRCRAFT *create_aircraft(char **fields, int field_count);
void free_aircraft(AIRCRAFT *a);

/* Coleção */
AIRCRAFT_HASH *create_aircraft_hash(void);
void free_aircraft_hash(AIRCRAFT_HASH *aircrafts);
void insert_aircraft(AIRCRAFT_HASH *aircrafts, AIRCRAFT *aircraft);
AIRCRAFT *find_aircraft_by_id(const char *identifier, AIRCRAFT_HASH *aircrafts);
int aircraft_hash_size(const AIRCRAFT_HASH *aircrafts);

typedef void (*aircraft_iter_fn)(AIRCRAFT *aircraft, void *user_data);
void aircraft_hash_foreach(AIRCRAFT_HASH *aircrafts, aircraft_iter_fn fn, void *user_data);

/* Getters */
const char *get_aircraft_identifier(const AIRCRAFT *a);
const char *get_aircraft_manufacturer(const AIRCRAFT *a);
const char *get_aircraft_model(const AIRCRAFT *a);
int get_aircraft_year(const AIRCRAFT *a);
int get_aircraft_capacity(const AIRCRAFT *a);
int get_aircraft_range(const AIRCRAFT *a);

#ifdef __cplusplus
}
#endif

#endif
