#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "query4.h"
#include "query_utils.h"

typedef struct {
    char *doc;
    double spend;
} Pair;

static int cmp_pair(const void *a, const void *b) {
    const Pair *pa = a;
    const Pair *pb = b;
    if (pa->spend < pb->spend) return 1;
    if (pa->spend > pb->spend) return -1;
    return strcmp(pa->doc, pb->doc);
}

static void free_double(gpointer p) { free(p); }

void query4_exec(const char *start_date, const char *end_date,
                PASSENGER_HASH *passengers,
                RESERVATION_LIST *reservations,
                FLIGHT_LIST *flights) {
    if (!start_date || !end_date || !passengers || !reservations || !flights) {
        printf("\n");
        return;
    }

    // week_start(YYYY-MM-DD) -> (doc -> double*)
    GHashTable *week_map = g_hash_table_new_full(g_str_hash, g_str_equal, free, (GDestroyNotify)g_hash_table_destroy);

    int nres = reservation_list_count(reservations);
    for (int i = 0; i < nres; i++) {
        RESERVATION *r = reservation_list_get_at(reservations, i);
        int fcnt = reservation_flight_ids_count(r);
        if (fcnt <= 0 || fcnt == 0) continue;
        const char *fid0 = reservation_flight_id_at(r, 0);
        FLIGHT *f0 = find_flight_by_id(flights, fid0);
        if (!f0 || is_flight_cancelled(f0)) continue;

        const char *dep = get_flight_departure(f0);
        char dep_date[11];
        if (!extract_date_from_datetime(dep, dep_date, sizeof(dep_date))) continue;
        if (strcmp(dep_date, start_date) < 0 || strcmp(dep_date, end_date) > 0) continue;

        char week_key[11];
        if (!week_start_sunday(dep_date, week_key)) continue;

        GHashTable *inner = g_hash_table_lookup(week_map, week_key);
        if (!inner) {
            inner = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_double);
            g_hash_table_insert(week_map, strdup(week_key), inner);
        }

        const char *doc = get_reservation_doc(r);
        if (!doc) continue;
        double *sum = g_hash_table_lookup(inner, doc);
        if (!sum) {
            sum = calloc(1, sizeof(double));
            if (!sum) continue;
            g_hash_table_insert(inner, strdup(doc), sum);
        }
        *sum += get_reservation_price(r);
    }

    // doc -> long* weeks_in_top10
    GHashTable *weeks_count = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_double);

    GHashTableIter it;
    gpointer k, v;
    g_hash_table_iter_init(&it, week_map);
    while (g_hash_table_iter_next(&it, &k, &v)) {
        const char *week = (const char *)k;
        (void)week;
        GHashTable *inner = (GHashTable *)v;

        int m = g_hash_table_size(inner);
        if (m == 0) continue;

        Pair *pairs = malloc(sizeof(Pair) * (size_t)m);
        if (!pairs) continue;

        int idx = 0;
        GHashTableIter it2;
        gpointer k2, v2;
        g_hash_table_iter_init(&it2, inner);
        while (g_hash_table_iter_next(&it2, &k2, &v2)) {
            pairs[idx].doc = (char *)k2;
            pairs[idx].spend = *(double *)v2;
            idx++;
        }

        qsort(pairs, (size_t)idx, sizeof(Pair), cmp_pair);
        int top = idx < 10 ? idx : 10;
        for (int i2 = 0; i2 < top; i2++) {
            const char *doc = pairs[i2].doc;
            double *c = g_hash_table_lookup(weeks_count, doc);
            if (!c) {
                c = calloc(1, sizeof(double));
                if (!c) continue;
                g_hash_table_insert(weeks_count, strdup(doc), c);
            }
            *c += 1.0;
        }
        free(pairs);
    }

    // find best passenger
    char *best_doc = NULL;
    long best_weeks = -1;
    g_hash_table_iter_init(&it, weeks_count);
    while (g_hash_table_iter_next(&it, &k, &v)) {
        const char *doc = (const char *)k;
        long weeks = (long)(*(double *)v);
        if (weeks > best_weeks || (weeks == best_weeks && best_doc && strcmp(doc, best_doc) < 0) || (weeks == best_weeks && !best_doc)) {
            best_weeks = weeks;
            best_doc = (char *)doc;
        }
    }

    if (!best_doc) {
        printf("\n");
    } else {
        PASSENGER *p = find_passenger_by_doc(best_doc, passengers);
        if (!p) {
            printf("\n");
        } else {
            printf("%s;%s;%s;%ld\n",
                   get_passenger_doc(p),
                   get_passenger_first_name(p),
                   get_passenger_last_name(p),
                   best_weeks);
        }
    }

    g_hash_table_destroy(weeks_count);
    g_hash_table_destroy(week_map);
}
