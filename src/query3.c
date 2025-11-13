#include "query3.h"
#include "airport.h"
#include "flight.h"
#include "validation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include <time.h>

// Estrutura para armazenar estatísticas de cada aeroporto
typedef struct
{
    char *code;
    int departure_count;
} AirportStats;

// Liberta memória de AirportStats
static void free_airport_stats(gpointer data)
{
    AirportStats *stats = (AirportStats *)data;
    if (stats)
    {
        free(stats->code);
        free(stats);
    }
}

// Verifica se uma data está no intervalo [start_date, end_date]
static bool is_date_in_range(const char *date, const char *start_date, const char *end_date)
{
    if (!date || !start_date || !end_date)
        return false;
    if (strcmp(date, "N/A") == 0)
        return false;

    // Extrai apenas a parte da data (YYYY-MM-DD) ignorando a hora
    char date_only[11];
    strncpy(date_only, date, 10);
    date_only[10] = '\0';

    // Compara lexicograficamente (funciona porque o formato é YYYY-MM-DD)
    return strcmp(date_only, start_date) >= 0 && strcmp(date_only, end_date) <= 0;
}

void query3_exec(const char *start_date, const char *end_date, AIRPORT_HASH airports, FLIGHT_LIST flights)
{
    if (!airports || !flights || !start_date || !end_date)
    {
        printf("\n");
        return;
    }

    // Hash table para contar partidas por aeroporto
    GHashTable *departure_counts = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        NULL,
        NULL);

    // Conta partidas por aeroporto no intervalo de datas
    GPtrArray *flights_array = (GPtrArray *)get_flights_array(flights);
    for (guint i = 0; i < flights_array->len; i++)
    {
        FLIGHT flight = g_ptr_array_index(flights_array, i);

        // Ignora voos cancelados
        if (is_flight_cancelled(flight))
        {
            continue;
        }

        const char *actual_departure = get_flight_actual_departure(flight);
        if (!actual_departure || strcmp(actual_departure, "N/A") == 0)
        {
            continue;
        }

        // Verifica se a data está no intervalo
        if (!is_date_in_range(actual_departure, start_date, end_date))
        {
            continue;
        }

        const char *origin = get_flight_origin(flight);
        if (!origin)
            continue;

        // Incrementa contador
        gpointer count = g_hash_table_lookup(departure_counts, origin);
        int new_count = GPOINTER_TO_INT(count) + 1;
        g_hash_table_insert(departure_counts, (gpointer)origin, GINT_TO_POINTER(new_count));
    }

    // Se não há partidas no intervalo, retorna linha vazia
    if (g_hash_table_size(departure_counts) == 0)
    {
        printf("\n");
        g_hash_table_destroy(departure_counts);
        return;
    }

    // Encontra o aeroporto com mais partidas
    const char *best_airport_code = NULL;
    int max_departures = 0;

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, departure_counts);

    while (g_hash_table_iter_next(&iter, &key, &value))
    {
        const char *airport_code = (const char *)key;
        int count = GPOINTER_TO_INT(value);

        // Atualiza se tem mais partidas, ou em caso de empate se o código é menor
        if (count > max_departures ||
            (count == max_departures && best_airport_code && strcmp(airport_code, best_airport_code) < 0))
        {
            max_departures = count;
            best_airport_code = airport_code;
        }
    }

    // Se encontrou um aeroporto, imprime os dados
    if (best_airport_code)
    {
        AIRPORT airport = find_airport_by_code(best_airport_code, airports);
        if (airport)
        {
            printf("%s,%s,%s,%s,%d\n",
                   get_airport_code(airport),
                   get_airport_name(airport),
                   get_airport_city(airport),
                   get_airport_country(airport),
                   max_departures);
        }
        else
        {
            // Aeroporto não encontrado no hash
            printf("\n");
        }
    }
    else
    {
        printf("\n");
    }

    g_hash_table_destroy(departure_counts);
}