#include "flight.h"

#include <stdlib.h>
#include <string.h>
#include <glib.h>

struct flight {
    char *flight_id;
    char *departure;
    char *actual_departure;
    char *arrival;
    char *actual_arrival;
    char *gate;
    char *status;
    char *origin;
    char *destination;
    char *aircraft;
    char *airline;
    char *tracking_url;
};

struct flight_list {
    GPtrArray *flights;   /* (FLIGHT*) free_flight */
    GHashTable *by_id;    /* (char*) -> (FLIGHT*)  (keys freed) */
};

/* Getters */
const char *get_flight_id(const FLIGHT *f) { return f ? f->flight_id : NULL; }
const char *get_flight_departure(const FLIGHT *f) { return f ? f->departure : NULL; }
const char *get_flight_actual_departure(const FLIGHT *f) { return f ? f->actual_departure : NULL; }
const char *get_flight_arrival(const FLIGHT *f) { return f ? f->arrival : NULL; }
const char *get_flight_actual_arrival(const FLIGHT *f) { return f ? f->actual_arrival : NULL; }
const char *get_flight_gate(const FLIGHT *f) { return f ? f->gate : NULL; }
const char *get_flight_status(const FLIGHT *f) { return f ? f->status : NULL; }
const char *get_flight_origin(const FLIGHT *f) { return f ? f->origin : NULL; }
const char *get_flight_destination(const FLIGHT *f) { return f ? f->destination : NULL; }
const char *get_flight_aircraft(const FLIGHT *f) { return f ? f->aircraft : NULL; }
const char *get_flight_airline(const FLIGHT *f) { return f ? f->airline : NULL; }
const char *get_flight_tracking_url(const FLIGHT *f) { return f ? f->tracking_url : NULL; }

bool is_flight_cancelled(const FLIGHT *f) {
    const char *st = get_flight_status(f);
    return st && strcmp(st, "Cancelled") == 0;
}

FLIGHT *create_flight(char **fields, int field_count) {
    if (!fields || field_count < 12) return NULL;

    FLIGHT *f = (FLIGHT *)calloc(1, sizeof(struct flight));
    if (!f) return NULL;

    f->flight_id = strdup(fields[0]);
    f->departure = strdup(fields[1]);
    f->actual_departure = strdup(fields[2]);
    f->arrival = strdup(fields[3]);
    f->actual_arrival = strdup(fields[4]);
    f->gate = strdup(fields[5]);
    f->status = strdup(fields[6]);
    f->origin = strdup(fields[7]);
    f->destination = strdup(fields[8]);
    f->aircraft = strdup(fields[9]);
    f->airline = strdup(fields[10]);
    f->tracking_url = strdup(fields[11]);

    if (!f->flight_id || !f->departure || !f->actual_departure || !f->arrival || !f->actual_arrival ||
        !f->gate || !f->status || !f->origin || !f->destination || !f->aircraft || !f->airline || !f->tracking_url) {
        free_flight(f);
        return NULL;
    }
    return f;
}

void free_flight(FLIGHT *f) {
    if (!f) return;
    free(f->flight_id);
    free(f->departure);
    free(f->actual_departure);
    free(f->arrival);
    free(f->actual_arrival);
    free(f->gate);
    free(f->status);
    free(f->origin);
    free(f->destination);
    free(f->aircraft);
    free(f->airline);
    free(f->tracking_url);
    free(f);
}

/* Coleção */
FLIGHT_LIST *create_flight_list(void) {
    FLIGHT_LIST *l = (FLIGHT_LIST *)calloc(1, sizeof(struct flight_list));
    if (!l) return NULL;

    l->flights = g_ptr_array_new_with_free_func((GDestroyNotify)free_flight);
    l->by_id = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);

    if (!l->flights || !l->by_id) {
        free_flight_list(l);
        return NULL;
    }
    return l;
}

void free_flight_list(FLIGHT_LIST *flights) {
    if (!flights) return;
    if (flights->by_id) g_hash_table_destroy(flights->by_id);
    if (flights->flights) g_ptr_array_free(flights->flights, TRUE);
    free(flights);
}

void add_flight(FLIGHT_LIST *flights, FLIGHT *flight) {
    if (!flights || !flight) { free_flight(flight); return; }
    const char *id = get_flight_id(flight);
    if (!id) { free_flight(flight); return; }

    if (g_hash_table_lookup(flights->by_id, id)) {
        free_flight(flight);
        return;
    }

    g_ptr_array_add(flights->flights, flight);
    g_hash_table_insert(flights->by_id, g_strdup(id), flight);
}

FLIGHT *find_flight_by_id(FLIGHT_LIST *flights, const char *flight_id) {
    if (!flights || !flight_id) return NULL;
    return (FLIGHT *)g_hash_table_lookup(flights->by_id, flight_id);
}

int flight_list_count(const FLIGHT_LIST *flights) {
    if (!flights || !flights->flights) return 0;
    return (int)flights->flights->len;
}

FLIGHT *flight_list_get_at(FLIGHT_LIST *flights, int index) {
    if (!flights || !flights->flights) return NULL;
    if (index < 0 || (guint)index >= flights->flights->len) return NULL;
    return (FLIGHT *)g_ptr_array_index(flights->flights, (guint)index);
}

typedef struct {
    flight_iter_fn fn;
    void *user;
} _FlightForeachCtx;

void flight_list_foreach(FLIGHT_LIST *flights, flight_iter_fn fn, void *user_data) {
    if (!flights || !flights->flights || !fn) return;
    for (guint i = 0; i < flights->flights->len; i++) {
        fn((FLIGHT *)g_ptr_array_index(flights->flights, i), user_data);
    }
}
