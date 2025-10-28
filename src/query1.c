#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "query1.h"
#include "airport.h"

void query1_exec(const char* code, AIRPORT_HASH airports) {
    AIRPORT a = find_airport_by_code(code, airports);
    if (a) {
        printf("%s;%s;%s;%s;%s\n", 
            get_airport_code(a),
            get_airport_name(a),
            get_airport_city(a),
            get_airport_country(a),
            get_airport_type(a));
    } else {
        printf("\n");
    }
}