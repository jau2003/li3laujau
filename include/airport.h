#ifndef AIRPORT_H
#define AIRPORT_H

// Opaque pointer type
typedef struct airport* AIRPORT;
typedef struct airport_hash* AIRPORT_HASH;

// Getters para aceder aos campos
const char* get_airport_code(AIRPORT a);
const char* get_airport_name(AIRPORT a);
const char* get_airport_city(AIRPORT a);
const char* get_airport_country(AIRPORT a);
double get_airport_latitude(AIRPORT a);
double get_airport_longitude(AIRPORT a);
const char* get_airport_icao(AIRPORT a);
const char* get_airport_type(AIRPORT a);

// Funções principais
AIRPORT init_airport(char* line_m);
struct airport_hash* init_airport_hash();
void free_airport(AIRPORT a);
void free_airport_hash(struct airport_hash* airport_hash);

void insert_airport(struct airport_hash* airport_hash, AIRPORT airport);
AIRPORT_HASH load_airports(const char* directory);

AIRPORT find_airport_by_code(const char* code, struct airport_hash* airports);

#endif
