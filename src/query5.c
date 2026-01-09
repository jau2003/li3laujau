#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "query5.h"
#include "query_utils.h"

typedef struct {
    long count;
    long sum_minutes;
} AirlineAgg;

static void free_agg(gpointer p) { free(p); }

typedef struct {
    char *airline;
    long count;
    double avg;
} Row;

static int cmp_row(const void *a, const void *b) {
    const Row *ra = a;
    const Row *rb = b;
    if (ra->avg < rb->avg) return 1;
    if (ra->avg > rb->avg) return -1;
    return strcmp(ra->airline, rb->airline);
}

void query5_exec(int n, FLIGHT_LIST *flights) {
    if (n <= 0 || !flights) { printf("\n"); return; }

    GHashTable *agg = g_hash_table_new_full(g_str_hash, g_str_equal, free, free_agg);

    int nf = flight_list_count(flights);
    for (int i = 0; i < nf; i++) {
        FLIGHT *f = flight_list_get_at(flights, i);
        const char *status = get_flight_status(f);
        if (!status || strcmp(status, "Delayed") != 0) continue;

        time_t t_dep, t_act;
        if (!datetime_to_time(get_flight_departure(f), &t_dep)) continue;
        if (!datetime_to_time(get_flight_actual_departure(f), &t_act)) continue;
        long diff = (long)difftime(t_act, t_dep);
        if (diff < 0) diff = 0;
        long minutes = diff / 60;

        const char *airline = get_flight_airline(f);
        if (!airline) airline = "";

        AirlineAgg *a = g_hash_table_lookup(agg, airline);
        if (!a) {
            a = calloc(1, sizeof(AirlineAgg));
            g_hash_table_insert(agg, strdup(airline), a);
        }
        a->count++;
        a->sum_minutes += minutes;
    }

    // build rows
    GPtrArray *rows = g_ptr_array_new_with_free_func(free);
    GHashTableIter it;
    gpointer k, v;
    g_hash_table_iter_init(&it, agg);
    while (g_hash_table_iter_next(&it, &k, &v)) {
        const char *airline = (const char *)k;
        AirlineAgg *a = (AirlineAgg *)v;
        if (a->count == 0) continue;
        Row *r = calloc(1, sizeof(Row));
        r->airline = strdup(airline);
        r->count = a->count;
        r->avg = (double)a->sum_minutes / (double)a->count;
        g_ptr_array_add(rows, r);
    }

    // sort
    if (rows->len > 0) {
        qsort(rows->pdata, rows->len, sizeof(void*),
              (int(*)(const void*, const void*))
              [](const void*pa,const void*pb){
                  const Row*ra=*(Row**)pa; const Row*rb=*(Row**)pb;
                  if(ra->avg<rb->avg) return 1;
                  if(ra->avg>rb->avg) return -1;
                  return strcmp(ra->airline,rb->airline);
              });
    }

    guint limit = (guint)n;
    if (limit > rows->len) limit = rows->len;
    for (guint i = 0; i < limit; i++) {
        Row *r = g_ptr_array_index(rows, i);
        printf("%s;%ld;%.3f\n", r->airline, r->count, r->avg);
    }
    if (limit == 0) printf("\n");

    for (guint i = 0; i < rows->len; i++) {
        Row *r = g_ptr_array_index(rows, i);
        free(r->airline);
    }
    g_ptr_array_free(rows, TRUE);
    g_hash_table_destroy(agg);
}
