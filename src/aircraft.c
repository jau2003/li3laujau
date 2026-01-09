#include "aircraft.h"

#include <stdlib.h>
#include <string.h>
#include <glib.h>

struct aircraft {
    char *identifier;
    char *manufacturer;
    char *model;
    int year;
    int capacity;
    int range;
};

struct aircraft_hash {
    GHashTable *hash; /* (char*) -> (AIRCRAFT*) */
};

/* Getters */
const char *get_aircraft_identifier(const AIRCRAFT *a) { return a ? a->identifier : NULL; }
const char *get_aircraft_manufacturer(const AIRCRAFT *a) { return a ? a->manufacturer : NULL; }
const char *get_aircraft_model(const AIRCRAFT *a) { return a ? a->model : NULL; }
int get_aircraft_year(const AIRCRAFT *a) { return a ? a->year : 0; }
int get_aircraft_capacity(const AIRCRAFT *a) { return a ? a->capacity : 0; }
int get_aircraft_range(const AIRCRAFT *a) { return a ? a->range : 0; }

AIRCRAFT *create_aircraft(char **fields, int field_count) {
    if (!fields || field_count < 6) return NULL;

    AIRCRAFT *a = (AIRCRAFT *)calloc(1, sizeof(struct aircraft));
    if (!a) return NULL;

    a->identifier = strdup(fields[0]);
    a->manufacturer = strdup(fields[1]);
    a->model = strdup(fields[2]);
    a->year = atoi(fields[3]);
    a->capacity = atoi(fields[4]);
    a->range = atoi(fields[5]);

    if (!a->identifier || !a->manufacturer || !a->model) {
        free_aircraft(a);
        return NULL;
    }
    return a;
}

void free_aircraft(AIRCRAFT *a) {
    if (!a) return;
    free(a->identifier);
    free(a->manufacturer);
    free(a->model);
    free(a);
}

/* Coleção */
AIRCRAFT_HASH *create_aircraft_hash(void) {
    AIRCRAFT_HASH *h = (AIRCRAFT_HASH *)calloc(1, sizeof(struct aircraft_hash));
    if (!h) return NULL;
    h->hash = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, (GDestroyNotify)free_aircraft);
    if (!h->hash) { free(h); return NULL; }
    return h;
}

void free_aircraft_hash(AIRCRAFT_HASH *aircrafts) {
    if (!aircrafts) return;
    if (aircrafts->hash) g_hash_table_destroy(aircrafts->hash);
    free(aircrafts);
}

void insert_aircraft(AIRCRAFT_HASH *aircrafts, AIRCRAFT *aircraft) {
    if (!aircrafts || !aircraft) { free_aircraft(aircraft); return; }
    const char *id = get_aircraft_identifier(aircraft);
    if (!id) { free_aircraft(aircraft); return; }

    if (g_hash_table_lookup(aircrafts->hash, id)) {
        free_aircraft(aircraft);
        return;
    }
    g_hash_table_insert(aircrafts->hash, g_strdup(id), aircraft);
}

AIRCRAFT *find_aircraft_by_id(const char *identifier, AIRCRAFT_HASH *aircrafts) {
    if (!identifier || !aircrafts) return NULL;
    return (AIRCRAFT *)g_hash_table_lookup(aircrafts->hash, identifier);
}

int aircraft_hash_size(const AIRCRAFT_HASH *aircrafts) {
    if (!aircrafts || !aircrafts->hash) return 0;
    return (int)g_hash_table_size(aircrafts->hash);
}

typedef struct {
    aircraft_iter_fn fn;
    void *user;
} _AircraftForeachCtx;

static void _aircraft_foreach_cb(gpointer key, gpointer value, gpointer user_data) {
    (void)key;
    _AircraftForeachCtx *ctx = (_AircraftForeachCtx *)user_data;
    if (ctx && ctx->fn) ctx->fn((AIRCRAFT *)value, ctx->user);
}

void aircraft_hash_foreach(AIRCRAFT_HASH *aircrafts, aircraft_iter_fn fn, void *user_data) {
    if (!aircrafts || !aircrafts->hash || !fn) return;
    _AircraftForeachCtx ctx = { fn, user_data };
    g_hash_table_foreach(aircrafts->hash, _aircraft_foreach_cb, &ctx);
}
