#include "query3.h"

#include "airport.h"
#include "flight.h"
#include "query_utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

typedef struct {
    char *airport_code;
    int count;
} AirportCount;

static void free_airport_count(gpointer data) {
    AirportCount *ac = (AirportCount *)data;
    if (!ac) return;
    free(ac->airport_code);
    free(ac);
}

void query3_exec(const char *start_date, const char *end_date, AIRPORT_HASH *airports, FLIGHT_LIST *flights) {
    if (!start_date || !end_date || !airports || !flights) {
        printf("\n");
        return;
    }

    GHashTable *counts = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_airport_count);
    if (!counts) { printf("\n"); return; }

    int nf = flight_list_count(flights);
    for (int i = 0; i < nf; i++) {
        FLIGHT *f = flight_list_get_at(flights, i);
        if (!f) continue;
        if (is_flight_cancelled(f)) continue;

        char date[11] = {0};
        if (!extract_date_from_datetime(get_flight_departure(f), date, sizeof(date)))
            continue;

        if (!is_date_in_range(date, start_date, end_date))
            continue;

        const char *origin = get_flight_origin(f);
        if (!origin) continue;

        AirportCount *ac = (AirportCount *)g_hash_table_lookup(counts, origin);
        if (!ac) {
            ac = (AirportCount *)calloc(1, sizeof(AirportCount));
            if (!ac) continue;
            ac->airport_code = strdup(origin);
            ac->count = 0;
            if (!ac->airport_code) { free_airport_count(ac); continue; }
            g_hash_table_insert(counts, strdup(origin), ac);
        }
        ac->count++;
    }

    // find best
    AirportCount *best = NULL;
    GHashTableIter it;
    gpointer key, value;
    g_hash_table_iter_init(&it, counts);
    while (g_hash_table_iter_next(&it, &key, &value)) {
        AirportCount *ac = (AirportCount *)value;
        if (!best || ac->count > best->count ||
            (ac->count == best->count && strcmp(ac->airport_code, best->airport_code) < 0)) {
            best = ac;
        }
    }

    if (!best) {
        printf("\n");
        g_hash_table_destroy(counts);
        return;
    }

    AIRPORT *a = find_airport_by_code(best->airport_code, airports);
    if (!a) {
        printf("\n");
        g_hash_table_destroy(counts);
        return;
    }

    printf("%s;%s;%s;%s;%d\n",
           get_airport_code(a),
           get_airport_name(a),
           get_airport_city(a),
           get_airport_country(a),
           best->count);

    g_hash_table_destroy(counts);
}
