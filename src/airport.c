#include "airport.h"

#include <stdlib.h>
#include <string.h>
#include <glib.h>

struct airport {
    char *code;
    char *name;
    char *city;
    char *country;
    double latitude;
    double longitude;
    char *icao;
    char *type;
};

struct airport_hash {
    GHashTable *hash; /* (char*) -> (AIRPORT*) */
};

/* Getters */
const char *get_airport_code(const AIRPORT *a) { return a ? a->code : NULL; }
const char *get_airport_name(const AIRPORT *a) { return a ? a->name : NULL; }
const char *get_airport_city(const AIRPORT *a) { return a ? a->city : NULL; }
const char *get_airport_country(const AIRPORT *a) { return a ? a->country : NULL; }
double get_airport_latitude(const AIRPORT *a) { return a ? a->latitude : 0.0; }
double get_airport_longitude(const AIRPORT *a) { return a ? a->longitude : 0.0; }
const char *get_airport_icao(const AIRPORT *a) { return a ? a->icao : NULL; }
const char *get_airport_type(const AIRPORT *a) { return a ? a->type : NULL; }

AIRPORT *create_airport(char **fields, int field_count) {
    if (!fields || field_count < 8) return NULL;

    AIRPORT *a = (AIRPORT *)calloc(1, sizeof(struct airport));
    if (!a) return NULL;

    a->code = strdup(fields[0]);
    a->name = strdup(fields[1]);
    a->city = strdup(fields[2]);
    a->country = strdup(fields[3]);
    a->latitude = atof(fields[4]);
    a->longitude = atof(fields[5]);
    a->icao = strdup(fields[6]);
    a->type = strdup(fields[7]);

    if (!a->code || !a->name || !a->city || !a->country || !a->icao || !a->type) {
        free_airport(a);
        return NULL;
    }
    return a;
}

void free_airport(AIRPORT *a) {
    if (!a) return;
    free(a->code);
    free(a->name);
    free(a->city);
    free(a->country);
    free(a->icao);
    free(a->type);
    free(a);
}

/* Coleção */
AIRPORT_HASH *create_airport_hash(void) {
    AIRPORT_HASH *h = (AIRPORT_HASH *)calloc(1, sizeof(struct airport_hash));
    if (!h) return NULL;
    h->hash = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, (GDestroyNotify)free_airport);
    if (!h->hash) { free(h); return NULL; }
    return h;
}

void free_airport_hash(AIRPORT_HASH *airport_hash) {
    if (!airport_hash) return;
    if (airport_hash->hash) g_hash_table_destroy(airport_hash->hash);
    free(airport_hash);
}

void insert_airport(AIRPORT_HASH *airport_hash, AIRPORT *airport) {
    if (!airport_hash || !airport) { free_airport(airport); return; }
    const char *code = get_airport_code(airport);
    if (!code) { free_airport(airport); return; }

    if (g_hash_table_lookup(airport_hash->hash, code)) {
        free_airport(airport);
        return;
    }

    g_hash_table_insert(airport_hash->hash, g_strdup(code), airport);
}

AIRPORT *find_airport_by_code(const char *code, AIRPORT_HASH *airports) {
    if (!code || !airports) return NULL;
    return (AIRPORT *)g_hash_table_lookup(airports->hash, code);
}

int airport_hash_size(const AIRPORT_HASH *airports) {
    if (!airports || !airports->hash) return 0;
    return (int)g_hash_table_size(airports->hash);
}

typedef struct {
    airport_iter_fn fn;
    void *user;
} _AirportForeachCtx;

static void _airport_foreach_cb(gpointer key, gpointer value, gpointer user_data) {
    (void)key;
    _AirportForeachCtx *ctx = (_AirportForeachCtx *)user_data;
    if (ctx && ctx->fn) ctx->fn((AIRPORT *)value, ctx->user);
}

void airport_hash_foreach(AIRPORT_HASH *airports, airport_iter_fn fn, void *user_data) {
    if (!airports || !airports->hash || !fn) return;
    _AirportForeachCtx ctx = { fn, user_data };
    g_hash_table_foreach(airports->hash, _airport_foreach_cb, &ctx);
}
