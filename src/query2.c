#include "query2.h"

#include "aircraft.h"
#include "flight.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

typedef struct {
    char *aircraft_id;
    char *manufacturer;
    char *model;
    int flight_count;
} AircraftStats;

static gint compare_aircraft_stats(gconstpointer a, gconstpointer b) {
    const AircraftStats *sa = *(const AircraftStats * const *)a;
    const AircraftStats *sb = *(const AircraftStats * const *)b;

    if (sa->flight_count != sb->flight_count)
        return sb->flight_count - sa->flight_count;

    return strcmp(sa->aircraft_id, sb->aircraft_id);
}

static void free_aircraft_stats(gpointer data) {
    AircraftStats *s = (AircraftStats *)data;
    if (!s) return;
    free(s->aircraft_id);
    free(s->manufacturer);
    free(s->model);
    free(s);
}

void query2_exec(int N, const char *manufacturer_filter, AIRCRAFT_HASH *aircrafts, FLIGHT_LIST *flights) {
    if (N <= 0 || !aircrafts || !flights) {
        printf("\n");
        return;
    }

    // Map aircraft_id -> AircraftStats*
    GHashTable *stats = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_aircraft_stats);
    if (!stats) { printf("\n"); return; }

    int nf = flight_list_count(flights);
    for (int i = 0; i < nf; i++) {
        FLIGHT *flight = flight_list_get_at(flights, i);
        if (!flight) continue;
        if (is_flight_cancelled(flight)) continue;

        const char *aircraft_id = get_flight_aircraft(flight);
        if (!aircraft_id) continue;

        AIRCRAFT *ac = find_aircraft_by_id(aircraft_id, aircrafts);
        if (!ac) continue;

        if (manufacturer_filter && *manufacturer_filter) {
            const char *m = get_aircraft_manufacturer(ac);
            if (!m || strcmp(m, manufacturer_filter) != 0) continue;
        }

        AircraftStats *s = (AircraftStats *)g_hash_table_lookup(stats, aircraft_id);
        if (!s) {
            s = (AircraftStats *)calloc(1, sizeof(AircraftStats));
            if (!s) continue;

            s->aircraft_id = strdup(aircraft_id);
            s->manufacturer = strdup(get_aircraft_manufacturer(ac) ? get_aircraft_manufacturer(ac) : "");
            s->model = strdup(get_aircraft_model(ac) ? get_aircraft_model(ac) : "");
            s->flight_count = 0;

            if (!s->aircraft_id || !s->manufacturer || !s->model) {
                free_aircraft_stats(s);
                continue;
            }
            g_hash_table_insert(stats, strdup(aircraft_id), s);
        }
        s->flight_count++;
    }

    // Move to array for sorting/printing
    GPtrArray *rows = g_ptr_array_new();
    if (!rows) { g_hash_table_destroy(stats); printf("\n"); return; }

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, stats);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        g_ptr_array_add(rows, value);
    }

    g_ptr_array_sort(rows, compare_aircraft_stats);

    int limit = N;
    if (limit > (int)rows->len) limit = (int)rows->len;

    for (int i = 0; i < limit; i++) {
        AircraftStats *s = (AircraftStats *)g_ptr_array_index(rows, (guint)i);
        printf("%s;%s;%s;%d\n", s->aircraft_id, s->manufacturer, s->model, s->flight_count);
    }

    g_ptr_array_free(rows, TRUE);
    g_hash_table_destroy(stats);
}
