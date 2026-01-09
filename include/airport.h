#ifndef AIRPORT_H
#define AIRPORT_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file airport.h
 * @brief Interface do módulo Airport (entidade + coleção).
 *
 * Encapsulamento:
 *  - A estrutura AIRPORT é opaca (não expõe campos).
 *  - A estrutura AIRPORT_HASH é opaca (não expõe a implementação/GLib).
 */

#define AIRPORT_CODE_LENGTH 3

typedef struct airport AIRPORT;
typedef struct airport_hash AIRPORT_HASH;

/* Entidade */
AIRPORT *create_airport(char **fields, int field_count);
void free_airport(AIRPORT *a);

/* Coleção */
AIRPORT_HASH *create_airport_hash(void);
void free_airport_hash(AIRPORT_HASH *airport_hash);
void insert_airport(AIRPORT_HASH *airport_hash, AIRPORT *airport);
AIRPORT *find_airport_by_code(const char *code, AIRPORT_HASH *airports);
int airport_hash_size(const AIRPORT_HASH *airports);

typedef void (*airport_iter_fn)(AIRPORT *airport, void *user_data);
void airport_hash_foreach(AIRPORT_HASH *airports, airport_iter_fn fn, void *user_data);

/* Getters */
const char *get_airport_code(const AIRPORT *a);
const char *get_airport_name(const AIRPORT *a);
const char *get_airport_city(const AIRPORT *a);
const char *get_airport_country(const AIRPORT *a);
double get_airport_latitude(const AIRPORT *a);
double get_airport_longitude(const AIRPORT *a);
const char *get_airport_icao(const AIRPORT *a);
const char *get_airport_type(const AIRPORT *a);

#ifdef __cplusplus
}
#endif

#endif
