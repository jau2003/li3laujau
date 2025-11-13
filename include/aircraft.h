#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <stdbool.h>
#include <stdio.h>

typedef struct aircraft *AIRCRAFT;
typedef struct aircraft_hash *AIRCRAFT_HASH;

// Getters
const char *get_aircraft_identifier(AIRCRAFT a);
const char *get_aircraft_manufacturer(AIRCRAFT a);
const char *get_aircraft_model(AIRCRAFT a);
int get_aircraft_year(AIRCRAFT a);
int get_aircraft_capacity(AIRCRAFT a);
int get_aircraft_range(AIRCRAFT a);

// Funções principais
AIRCRAFT init_aircraft(char *line_m, FILE *error_file);
struct aircraft_hash *init_aircraft_hash();
void free_aircraft(AIRCRAFT a);
void free_aircraft_hash(struct aircraft_hash *aircraft_hash);

void insert_aircraft(struct aircraft_hash *aircraft_hash, AIRCRAFT aircraft);
AIRCRAFT_HASH load_aircrafts(const char *directory);
AIRCRAFT find_aircraft_by_identifier(const char *identifier, struct aircraft_hash *aircrafts);

#endif