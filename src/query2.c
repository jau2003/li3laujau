#include "query2.h"
#include "aircraft.h"
#include "flight.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

// Estrutura para armazenar estatísticas de cada aeronave
typedef struct
{
    char *aircraft_id;
    char *manufacturer;
    char *model;
    int flight_count;
} AircraftStats;

// Função de comparação para ordenação
static gint compare_aircraft_stats(gconstpointer a, gconstpointer b)
{
    const AircraftStats **stats_a_ptr = (const AircraftStats **)a;
    const AircraftStats **stats_b_ptr = (const AircraftStats **)b;
    const AircraftStats *stats_a = *stats_a_ptr;
    const AircraftStats *stats_b = *stats_b_ptr;

    // Primeiro por número de voos (decrescente - maior primeiro)
    if (stats_a->flight_count != stats_b->flight_count)
    {
        return stats_b->flight_count - stats_a->flight_count;
    }

    // Em caso de empate, por identificador (crescente, lexicográfico)
    return strcmp(stats_a->aircraft_id, stats_b->aircraft_id);
}

// Liberta memória de AircraftStats
static void free_aircraft_stats(gpointer data)
{
    AircraftStats *stats = (AircraftStats *)data;
    if (stats)
    {
        free(stats->aircraft_id);
        free(stats->manufacturer);
        free(stats->model);
        free(stats);
    }
}

void query2_exec(int n, const char *manufacturer, AIRCRAFT_HASH aircrafts, FLIGHT_LIST flights)
{
    if (!aircrafts || !flights || n <= 0)
    {
        return;
    }

    // Hash table para contar voos por aeronave
    GHashTable *flight_counts = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        NULL,
        NULL);

    // Conta voos não cancelados por aeronave
    GPtrArray *flights_array = (GPtrArray *)get_flights_array(flights);
    for (guint i = 0; i < flights_array->len; i++)
    {
        FLIGHT flight = g_ptr_array_index(flights_array, i);

        // Ignora voos cancelados
        if (is_flight_cancelled(flight))
        {
            continue;
        }

        const char *aircraft_id = get_flight_aircraft(flight);
        if (!aircraft_id)
            continue;

        // Verifica se a aeronave existe
        AIRCRAFT aircraft = find_aircraft_by_identifier(aircraft_id, aircrafts);
        if (!aircraft)
            continue;

        // Aplica filtro de fabricante se especificado
        if (manufacturer && strlen(manufacturer) > 0)
        {
            const char *ac_manufacturer = get_aircraft_manufacturer(aircraft);
            if (!ac_manufacturer || strcmp(ac_manufacturer, manufacturer) != 0)
            {
                continue;
            }
        }

        // Incrementa contador
        gpointer count = g_hash_table_lookup(flight_counts, aircraft_id);
        int new_count = GPOINTER_TO_INT(count) + 1;
        g_hash_table_insert(flight_counts, (gpointer)aircraft_id, GINT_TO_POINTER(new_count));
    }

    // Cria array de estatísticas
    GPtrArray *stats_array = g_ptr_array_new_with_free_func(free_aircraft_stats);

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, flight_counts);

    while (g_hash_table_iter_next(&iter, &key, &value))
    {
        const char *aircraft_id = (const char *)key;
        int count = GPOINTER_TO_INT(value);

        AIRCRAFT aircraft = find_aircraft_by_identifier(aircraft_id, aircrafts);
        if (!aircraft)
            continue;

        AircraftStats *stats = malloc(sizeof(AircraftStats));
        if (!stats)
            continue;

        stats->aircraft_id = strdup(aircraft_id);
        stats->manufacturer = strdup(get_aircraft_manufacturer(aircraft));
        stats->model = strdup(get_aircraft_model(aircraft));
        stats->flight_count = count;

        g_ptr_array_add(stats_array, stats);
    }

    // Ordena o array
    g_ptr_array_sort(stats_array, compare_aircraft_stats);

    // Imprime os N primeiros resultados
    int limit = (n < (int)stats_array->len) ? n : (int)stats_array->len;
    for (int i = 0; i < limit; i++)
    {
        AircraftStats *stats = g_ptr_array_index(stats_array, i);
        printf("%s,%s,%s,%d\n",
               stats->aircraft_id,
               stats->manufacturer,
               stats->model,
               stats->flight_count);
    }

    // Limpeza
    g_ptr_array_free(stats_array, TRUE);
    g_hash_table_destroy(flight_counts);
}