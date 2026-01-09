#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "query1.h"
#include "airport.h"
#include "flight.h"
#include "reservation.h"

void query1_exec(const char *code, AIRPORT_HASH *airports, FLIGHT_LIST *flights, RESERVATION_LIST *reservations) {
    AIRPORT *a = find_airport_by_code(code, airports);
    if (!a) {
        printf("\n");
        return;
    }

    int arrival_count = 0;
    int departure_count = 0;

    if (reservations && flights) {
        int nres = reservation_list_count(reservations);
        for (int i = 0; i < nres; i++) {
            RESERVATION *r = reservation_list_get_at(reservations, i);
            if (!r) continue;

            int nf = reservation_flight_ids_count(r);
            for (int j = 0; j < nf; j++) {
                const char *fid = reservation_flight_id_at(r, j);
                if (!fid) continue;

                FLIGHT *f = find_flight_by_id(flights, fid);
                if (!f) continue;
                if (is_flight_cancelled(f)) continue;

                const char *orig = get_flight_origin(f);
                const char *dest = get_flight_destination(f);

                if (dest && strcmp(dest, code) == 0) arrival_count++;
                if (orig && strcmp(orig, code) == 0) departure_count++;
            }
        }
    }

    printf("%s;%s;%s;%s;%s;%d;%d\n",
           get_airport_code(a),
           get_airport_name(a),
           get_airport_city(a),
           get_airport_country(a),
           get_airport_type(a),
           arrival_count,
           departure_count);
}
