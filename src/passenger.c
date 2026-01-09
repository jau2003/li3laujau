#include "passenger.h"

#include <stdlib.h>
#include <string.h>
#include <glib.h>

struct passenger {
    char *document_number;
    char *first_name;
    char *last_name;
    char *dob;
    char *nationality;
    char *gender;
    char *email;
    char *phone;
    char *address;
    char *photo;
};

struct passenger_hash {
    GHashTable *by_doc; /* (char*) -> (PASSENGER*) */
};

/* Getters */
const char *get_passenger_document_number(const PASSENGER *p) { return p ? p->document_number : NULL; }
const char *get_passenger_first_name(const PASSENGER *p) { return p ? p->first_name : NULL; }
const char *get_passenger_last_name(const PASSENGER *p) { return p ? p->last_name : NULL; }
const char *get_passenger_dob(const PASSENGER *p) { return p ? p->dob : NULL; }
const char *get_passenger_nationality(const PASSENGER *p) { return p ? p->nationality : NULL; }
const char *get_passenger_gender(const PASSENGER *p) { return p ? p->gender : NULL; }
const char *get_passenger_email(const PASSENGER *p) { return p ? p->email : NULL; }
const char *get_passenger_phone(const PASSENGER *p) { return p ? p->phone : NULL; }
const char *get_passenger_address(const PASSENGER *p) { return p ? p->address : NULL; }
const char *get_passenger_photo(const PASSENGER *p) { return p ? p->photo : NULL; }

PASSENGER *create_passenger(char **fields, int field_count) {
    if (!fields || field_count < 10) return NULL;

    PASSENGER *p = (PASSENGER *)calloc(1, sizeof(struct passenger));
    if (!p) return NULL;

    p->document_number = strdup(fields[0]);
    p->first_name = strdup(fields[1]);
    p->last_name = strdup(fields[2]);
    p->dob = strdup(fields[3]);
    p->nationality = strdup(fields[4]);
    p->gender = strdup(fields[5]);
    p->email = strdup(fields[6]);
    p->phone = strdup(fields[7]);
    p->address = strdup(fields[8]);
    p->photo = strdup(fields[9]);

    if (!p->document_number || !p->first_name || !p->last_name || !p->dob || !p->nationality ||
        !p->gender || !p->email || !p->phone || !p->address || !p->photo) {
        free_passenger(p);
        return NULL;
    }
    return p;
}

void free_passenger(PASSENGER *p) {
    if (!p) return;
    free(p->document_number);
    free(p->first_name);
    free(p->last_name);
    free(p->dob);
    free(p->nationality);
    free(p->gender);
    free(p->email);
    free(p->phone);
    free(p->address);
    free(p->photo);
    free(p);
}

/* Coleção */
PASSENGER_HASH *create_passenger_hash(void) {
    PASSENGER_HASH *h = (PASSENGER_HASH *)calloc(1, sizeof(struct passenger_hash));
    if (!h) return NULL;
    h->by_doc = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, (GDestroyNotify)free_passenger);
    if (!h->by_doc) { free(h); return NULL; }
    return h;
}

void free_passenger_hash(PASSENGER_HASH *passengers) {
    if (!passengers) return;
    if (passengers->by_doc) g_hash_table_destroy(passengers->by_doc);
    free(passengers);
}

void insert_passenger(PASSENGER_HASH *passengers, PASSENGER *p) {
    if (!passengers || !p) { free_passenger(p); return; }
    const char *doc = get_passenger_document_number(p);
    if (!doc) { free_passenger(p); return; }

    if (g_hash_table_lookup(passengers->by_doc, doc)) {
        free_passenger(p);
        return;
    }
    g_hash_table_insert(passengers->by_doc, g_strdup(doc), p);
}

PASSENGER *find_passenger_by_doc(const char *doc, PASSENGER_HASH *passengers) {
    if (!doc || !passengers) return NULL;
    return (PASSENGER *)g_hash_table_lookup(passengers->by_doc, doc);
}

int passenger_hash_size(const PASSENGER_HASH *passengers) {
    if (!passengers || !passengers->by_doc) return 0;
    return (int)g_hash_table_size(passengers->by_doc);
}

typedef struct {
    passenger_iter_fn fn;
    void *user;
} _PassengerForeachCtx;

static void _passenger_foreach_cb(gpointer key, gpointer value, gpointer user_data) {
    (void)key;
    _PassengerForeachCtx *ctx = (_PassengerForeachCtx *)user_data;
    if (ctx && ctx->fn) ctx->fn((PASSENGER *)value, ctx->user);
}

void passenger_hash_foreach(PASSENGER_HASH *passengers, passenger_iter_fn fn, void *user_data) {
    if (!passengers || !passengers->by_doc || !fn) return;
    _PassengerForeachCtx ctx = { fn, user_data };
    g_hash_table_foreach(passengers->by_doc, _passenger_foreach_cb, &ctx);
}
