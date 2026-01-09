#ifndef RESERVATION_H
#define RESERVATION_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file reservation.h
 * @brief Interface do módulo Reserva (entidade + coleção).
 *
 * Encapsulamento:
 *  - RESERVATION e RESERVATION_LIST são opacos.
 *  - IDs de voo são expostos por API (máx. 2 voos por reserva).
 */

typedef struct reservation RESERVATION;
typedef struct reservation_list RESERVATION_LIST;

/* Entidade */
RESERVATION *create_reservation(char **fields, int field_count);
void free_reservation(RESERVATION *r);

/* Coleção */
RESERVATION_LIST *create_reservation_list(void);
void free_reservation_list(RESERVATION_LIST *l);
void add_reservation(RESERVATION_LIST *l, RESERVATION *r);

int reservation_list_count(const RESERVATION_LIST *l);
RESERVATION *reservation_list_get_at(RESERVATION_LIST *l, int index);

/* Getters */
const char *get_reservation_id(const RESERVATION *r);
const char *get_reservation_document_number(const RESERVATION *r);
const char *get_reservation_seat(const RESERVATION *r);
double get_reservation_price(const RESERVATION *r);
bool get_reservation_extra_luggage(const RESERVATION *r);
bool get_reservation_priority_boarding(const RESERVATION *r);
const char *get_reservation_qr_code(const RESERVATION *r);

int reservation_flight_ids_count(const RESERVATION *r);
const char *reservation_flight_id_at(const RESERVATION *r, int idx_attach_0_or_1);

#ifdef __cplusplus
}
#endif

#endif
