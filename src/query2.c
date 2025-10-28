#include "query2.h"
#include "aircraft.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Callback para imprimir informações de cada aeronave
static void print_aircraft_callback(gpointer key, gpointer value, gpointer user_data) {
    AIRCRAFT a = (AIRCRAFT)value;
    printf("%s;%s;%s;%d\n",
        get_aircraft_code(a),
        get_aircraft_model(a),
        get_aircraft_manufacturer(a),
        get_aircraft_year(a));
}

// Implementação da Query 2 — listar aeronaves (exemplo)
void query2_exec(AIRCRAFT_HASH aircrafts) {
    if (!aircrafts) {
        printf("Nenhuma aeronave carregada.\n");
        return;
    }

    foreach_aircraft(aircrafts, print_aircraft_callback, NULL);
}
