#include "reservation.h"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

struct reservation {
    char *reservation_id;
    char *flight_ids[2];
    int flight_count;
    char *document_number;
    char *seat;
    double price;
    bool extra_luggage;
    bool priority_boarding;
    char *qr_code;
};

struct reservation_list {
    GPtrArray *items; /* (RESERVATION*) free_reservation */
};

static bool parse_bool(const char *s) {
    return s && (strcmp(s, "true") == 0 || strcmp(s, "TRUE") == 0 || strcmp(s, "1") == 0);
}

static void trim_inplace(char *s) {
    if (!s) return;
    char *p = s;
    while (*p && isspace((unsigned char)*p)) p++;
    if (p != s) memmove(s, p, strlen(p) + 1);

    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n-1])) s[--n] = '\0';
}

/* Parse "[ID]" or "[ID1,ID2]" into up to 2 strdup'd ids. Returns count, -1 on error. */
static int parse_flight_ids(const char *s, char **out0, char **out1) {
    if (!s || !out0 || !out1) return -1;
    *out0 = NULL; *out1 = NULL;

    size_t n = strlen(s);
    if (n < 2 || s[0] != '[' || s[n-1] != ']') return -1;

    char *tmp = strndup(s + 1, n - 2);
    if (!tmp) return -1;
    trim_inplace(tmp);
    if (tmp[0] == '\0') { free(tmp); return -1; }

    int count = 0;
    char *saveptr = NULL;
    char *tok = strtok_r(tmp, ",", &saveptr);
    while (tok && count < 2) {
        trim_inplace(tok);
        if (*tok == '\0') { free(tmp); return -1; }
        if (count == 0) *out0 = strdup(tok);
        else *out1 = strdup(tok);
        if ((count == 0 && !*out0) || (count == 1 && !*out1)) { free(tmp); return -1; }
        count++;
        tok = strtok_r(NULL, ",", &saveptr);
    }

    // if there's a third token, error (max 2)
    if (tok != NULL) { free(tmp); return -1; }

    free(tmp);
    return count;
}

/* Getters */
const char *get_reservation_id(const RESERVATION *r) { return r ? r->reservation_id : NULL; }
const char *get_reservation_document_number(const RESERVATION *r) { return r ? r->document_number : NULL; }
const char *get_reservation_seat(const RESERVATION *r) { return r ? r->seat : NULL; }
double get_reservation_price(const RESERVATION *r) { return r ? r->price : 0.0; }
bool get_reservation_extra_luggage(const RESERVATION *r) { return r ? r->extra_luggage : false; }
bool get_reservation_priority_boarding(const RESERVATION *r) { return r ? r->priority_boarding : false; }
const char *get_reservation_qr_code(const RESERVATION *r) { return r ? r->qr_code : NULL; }

int reservation_flight_ids_count(const RESERVATION *r) { return r ? r->flight_count : 0; }
const char *reservation_flight_id_at(const RESERVATION *r, int idx) {
    if (!r) return NULL;
    if (idx < 0 || idx >= r->flight_count) return NULL;
    return r->flight_ids[idx];
}

RESERVATION *create_reservation(char **fields, int field_count) {
    if (!fields || field_count < 8) return NULL;

    RESERVATION *r = (RESERVATION *)calloc(1, sizeof(struct reservation));
    if (!r) return NULL;

    r->reservation_id = strdup(fields[0]);
    r->document_number = strdup(fields[2]);
    r->seat = strdup(fields[3]);
    r->price = atof(fields[4]);
    r->extra_luggage = parse_bool(fields[5]);
    r->priority_boarding = parse_bool(fields[6]);
    r->qr_code = strdup(fields[7]);

    int cnt = parse_flight_ids(fields[1], &r->flight_ids[0], &r->flight_ids[1]);
    r->flight_count = cnt;

    if (!r->reservation_id || !r->document_number || !r->seat || !r->qr_code || cnt <= 0) {
        free_reservation(r);
        return NULL;
    }
    return r;
}

void free_reservation(RESERVATION *r) {
    if (!r) return;
    free(r->reservation_id);
    free(r->flight_ids[0]);
    free(r->flight_ids[1]);
    free(r->document_number);
    free(r->seat);
    free(r->qr_code);
    free(r);
}

/* Coleção */
RESERVATION_LIST *create_reservation_list(void) {
    RESERVATION_LIST *l = (RESERVATION_LIST *)calloc(1, sizeof(struct reservation_list));
    if (!l) return NULL;
    l->items = g_ptr_array_new_with_free_func((GDestroyNotify)free_reservation);
    if (!l->items) { free(l); return NULL; }
    return l;
}

void free_reservation_list(RESERVATION_LIST *l) {
    if (!l) return;
    if (l->items) g_ptr_array_free(l->items, TRUE);
    free(l);
}

void add_reservation(RESERVATION_LIST *l, RESERVATION *r) {
    if (!l || !r) { free_reservation(r); return; }
    g_ptr_array_add(l->items, r);
}

int reservation_list_count(const RESERVATION_LIST *l) {
    if (!l || !l->items) return 0;
    return (int)l->items->len;
}

RESERVATION *reservation_list_get_at(RESERVATION_LIST *l, int index) {
    if (!l || !l->items) return NULL;
    if (index < 0 || (guint)index >= l->items->len) return NULL;
    return (RESERVATION *)g_ptr_array_index(l->items, (guint)index);
}
