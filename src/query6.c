#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "query6.h"

typedef struct {
    long count;
    char *top_flight;
    long top_flight_count;
    GHashTable *flight_counts; // (char*) flight_id -> long*
} DestAgg;

static void free_long(gpointer p) { free(p); }
static void free_destagg(gpointer p) {
    DestAgg *d = p;
    if (!d) return;
    if (d->flight_counts) g_hash_table_destroy(d->flight_counts);
    free(d->top_flight);
    free(d);
}

void query6_exec(const char *nationality,
                PASSENGER_HASH *passengers,
                RESERVATION_LIST *reservations,
                FLIGHT_LIST *flights) {
    if (!nationality || !passengers || !reservations || !flights) {
        printf("\n");
        return;
    }

    GHashTable *dest_map = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_destagg);

    int nres = reservation_list_count(reservations);
    for (int i = 0; i < nres; i++) {
        RESERVATION *r = reservation_list_get_at(reservations, i);
        const char *doc = get_reservation_doc(r);
        PASSENGER *p = find_passenger_by_doc(doc, passengers);
        if (!p) continue;
        const char *nat = get_passenger_nationality(p);
        if (!nat || strcmp(nat, nationality) != 0) continue;

        int fcnt = reservation_flight_ids_count(r);
        for (guint j = 0; /*fids_removed*/ && j < fcnt; j++) {
            const char *fid = g_ptr_array_index(/*fids_removed*/, j);
            FLIGHT *f = find_flight_by_id(flights, fid);
            if (!f || is_flight_cancelled(f)) continue;
            const char *dest = get_flight_destination(f);
            if (!dest) continue;

            DestAgg *agg = g_hash_table_lookup(dest_map, dest);
            if (!agg) {
                agg = calloc(1, sizeof(DestAgg));
                if (!agg) continue;
                agg->flight_counts = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_long);
                g_hash_table_insert(dest_map, strdup(dest), agg);
            }
            agg->count++;
            // count flight occurrences for this destination
            long *c = g_hash_table_lookup(agg->flight_counts, fid);
            if (!c) {
                c = malloc(sizeof(long));
                if (!c) continue;
                *c = 0;
                g_hash_table_insert(agg->flight_counts, strdup(fid), c);
            }
            (*c)++;
            if (*c > agg->top_flight_count || (*c == agg->top_flight_count && agg->top_flight && strcmp(fid, agg->top_flight) < 0)) {
                agg->top_flight_count = *c;
                free(agg->top_flight);
                agg->top_flight = strdup(fid);
            } else if (*c == agg->top_flight_count && !agg->top_flight) {
                agg->top_flight = strdup(fid);
            }
        }
    }

    // choose destination with max count, tie lexicographically
    GHashTableIter iter;
    gpointer k, v;
    const char *best_dest = NULL;
    DestAgg *best = NULL;
    g_hash_table_iter_init(&iter, dest_map);
    while (g_hash_table_iter_next(&iter, &k, &v)) {
        const char *dest = (const char *)k;
        DestAgg *agg = (DestAgg *)v;
        if (!best || agg->count > best->count || (agg->count == best->count && strcmp(dest, best_dest) < 0)) {
            best_dest = dest;
            best = agg;
        }
    }

    if (!best) {
        printf("\n");
    } else {
        // output: destination;count;most_common_flight
        printf("%s;%ld;%s\n", best_dest, best->count, best->top_flight ? best->top_flight : "");
    }

    g_hash_table_destroy(dest_map);
}
