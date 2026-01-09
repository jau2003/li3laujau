#ifndef PASSENGER_H
#define PASSENGER_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file passenger.h
 * @brief Interface do módulo Passageiro (entidade + coleção).
 *
 * Encapsulamento:
 *  - PASSENGER e PASSENGER_HASH são opacos.
 */

typedef struct passenger PASSENGER;
typedef struct passenger_hash PASSENGER_HASH;

/* Entidade */
PASSENGER *create_passenger(char **fields, int field_count);
void free_passenger(PASSENGER *p);

/* Coleção */
PASSENGER_HASH *create_passenger_hash(void);
void free_passenger_hash(PASSENGER_HASH *passengers);
void insert_passenger(PASSENGER_HASH *passengers, PASSENGER *p);
PASSENGER *find_passenger_by_doc(const char *doc, PASSENGER_HASH *passengers);
int passenger_hash_size(const PASSENGER_HASH *passengers);

typedef void (*passenger_iter_fn)(PASSENGER *p, void *user_data);
void passenger_hash_foreach(PASSENGER_HASH *passengers, passenger_iter_fn fn, void *user_data);

/* Getters */
const char *get_passenger_document_number(const PASSENGER *p);
const char *get_passenger_first_name(const PASSENGER *p);
const char *get_passenger_last_name(const PASSENGER *p);
const char *get_passenger_dob(const PASSENGER *p);
const char *get_passenger_nationality(const PASSENGER *p);
const char *get_passenger_gender(const PASSENGER *p);
const char *get_passenger_email(const PASSENGER *p);
const char *get_passenger_phone(const PASSENGER *p);
const char *get_passenger_address(const PASSENGER *p);
const char *get_passenger_photo(const PASSENGER *p);

#ifdef __cplusplus
}
#endif

#endif
