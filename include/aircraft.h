#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <glib.h>
#include <stdbool.h>

// Tipos opacos
typedef struct aircraft* AIRCRAFT;
typedef struct aircraft_hash* AIRCRAFT_HASH;

// ===========================
// Funções principais
// ===========================

// Inicialização e libertação
AIRCRAFT_HASH load_aircrafts(const char* directory);
void free_aircraft_hash(AIRCRAFT_HASH aircrafts);

// Acesso e pesquisa
AIRCRAFT find_aircraft_by_code(const char* code, AIRCRAFT_HASH aircrafts);

// Iteração segura (callback GHFunc do GLib)
void foreach_aircraft(AIRCRAFT_HASH aircrafts, GHFunc func, gpointer user_data);

// ===========================
// Getters
// ===========================
const char* get_aircraft_code(AIRCRAFT a);
const char* get_aircraft_model(AIRCRAFT a);
const char* get_aircraft_manufacturer(AIRCRAFT a);
int get_aircraft_year(AIRCRAFT a);

#endif
