#include "flight.h"
#include "parser.h"
#include "validation.h"
#include "aircraft.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <glib.h>
#include <stdbool.h>

struct flight
{
    char *flight_id;
    char *departure;
    char *actual_departure;
    char *arrival;
    char *actual_arrival;
    char *gate;
    char *status;
    char *origin;
    char *destination;
    char *aircraft;
    char *airline;
    char *tracking_url;
};

struct flight_list
{
    GPtrArray *flights;
};

// Getters
const char *get_flight_id(FLIGHT f)
{
    return f ? f->flight_id : NULL;
}

const char *get_flight_departure(FLIGHT f)
{
    return f ? f->departure : NULL;
}

const char *get_flight_actual_departure(FLIGHT f)
{
    return f ? f->actual_departure : NULL;
}

const char *get_flight_arrival(FLIGHT f)
{
    return f ? f->arrival : NULL;
}

const char *get_flight_actual_arrival(FLIGHT f)
{
    return f ? f->actual_arrival : NULL;
}

const char *get_flight_gate(FLIGHT f)
{
    return f ? f->gate : NULL;
}

const char *get_flight_status(FLIGHT f)
{
    return f ? f->status : NULL;
}

const char *get_flight_origin(FLIGHT f)
{
    return f ? f->origin : NULL;
}

const char *get_flight_destination(FLIGHT f)
{
    return f ? f->destination : NULL;
}

const char *get_flight_aircraft(FLIGHT f)
{
    return f ? f->aircraft : NULL;
}

const char *get_flight_airline(FLIGHT f)
{
    return f ? f->airline : NULL;
}

const char *get_flight_tracking_url(FLIGHT f)
{
    return f ? f->tracking_url : NULL;
}

bool is_flight_cancelled(FLIGHT f)
{
    if (!f || !f->status)
        return false;
    return strcmp(f->status, "Cancelled") == 0;
}

// Inicialização com validações
FLIGHT init_flight(char *line_m, FILE *error_file, AIRCRAFT_HASH aircrafts)
{
    if (!line_m)
        return NULL;

    char *line = strdup(line_m);
    if (!line)
        return NULL;

    char *fields[12];
    int field_count = parse_csv_line(line, fields, 12);

    if (field_count != 12)
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // ========== VALIDAÇÕES SINTÁTICAS ==========

    // flight_id
    if (!verificaFlightId(fields[0]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // departure
    if (!verificaDataHora(fields[1]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // Verifica se não é data futura
    if (is_future_date(fields[1]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // actual_departure (pode ser N/A ou datetime)
    if (!verificaNAouDataHora(fields[2]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // arrival
    if (!verificaDataHora(fields[3]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // actual_arrival (pode ser N/A ou datetime)
    if (!verificaNAouDataHora(fields[4]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // gate
    if (is_empty_field(fields[5]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // status
    if (!verificaStatus(fields[6]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // origin
    if (!verificaCodigoAeroporto(fields[7]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // destination
    if (!verificaCodigoAeroporto(fields[8]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // aircraft
    if (is_empty_field(fields[9]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // airline
    if (is_empty_field(fields[10]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // ========== VALIDAÇÕES LÓGICAS ==========

    // Origem diferente de destino
    if (!verificaOrigemDestinoDiferentes(fields[7], fields[8]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // Arrival não pode ser anterior a departure
    if (!verificaDataHoraAnterior(fields[1], fields[3]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // Actual arrival não pode ser anterior a actual departure (se ambos não forem N/A)
    if (strcmp(fields[2], "N/A") != 0 && strcmp(fields[4], "N/A") != 0)
    {
        if (!verificaDataHoraAnterior(fields[2], fields[4]))
        {
            if (error_file)
                fprintf(error_file, "%s", line_m);
            free(line);
            return NULL;
        }
    }

    // Verifica status Cancelled
    if (!verificaStatusCancelado(fields[6], fields[2], fields[4]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // Verifica status Delayed
    if (!verificaStatusDelayed(fields[6], fields[1], fields[2], fields[3], fields[4]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // Verifica se a aeronave existe
    if (aircrafts)
    {
        AIRCRAFT aircraft = find_aircraft_by_identifier(fields[9], aircrafts);
        if (!aircraft)
        {
            if (error_file)
                fprintf(error_file, "%s", line_m);
            free(line);
            return NULL;
        }
    }

    // ========== ALOCAÇÃO ==========

    struct flight *f = malloc(sizeof(struct flight));
    if (!f)
    {
        free(line);
        return NULL;
    }

    f->flight_id = NULL;
    f->departure = NULL;
    f->actual_departure = NULL;
    f->arrival = NULL;
    f->actual_arrival = NULL;
    f->gate = NULL;
    f->status = NULL;
    f->origin = NULL;
    f->destination = NULL;
    f->aircraft = NULL;
    f->airline = NULL;
    f->tracking_url = NULL;

    f->flight_id = strdup(fields[0]);
    if (!f->flight_id)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->departure = strdup(fields[1]);
    if (!f->departure)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->actual_departure = strdup(fields[2]);
    if (!f->actual_departure)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->arrival = strdup(fields[3]);
    if (!f->arrival)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->actual_arrival = strdup(fields[4]);
    if (!f->actual_arrival)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->gate = strdup(fields[5]);
    if (!f->gate)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->status = strdup(fields[6]);
    if (!f->status)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->origin = strdup(fields[7]);
    if (!f->origin)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->destination = strdup(fields[8]);
    if (!f->destination)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->aircraft = strdup(fields[9]);
    if (!f->aircraft)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->airline = strdup(fields[10]);
    if (!f->airline)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    f->tracking_url = strdup(fields[11]);
    if (!f->tracking_url)
    {
        free(line);
        free_flight(f);
        return NULL;
    }

    free(line);
    return f;
}

FLIGHT_LIST init_flight_list()
{
    FLIGHT_LIST flight_list = malloc(sizeof(struct flight_list));
    if (!flight_list)
        return NULL;

    flight_list->flights = g_ptr_array_new_with_free_func((GDestroyNotify)free_flight);
    return flight_list;
}

void free_flight(FLIGHT f)
{
    if (!f)
        return;
    free(f->flight_id);
    free(f->departure);
    free(f->actual_departure);
    free(f->arrival);
    free(f->actual_arrival);
    free(f->gate);
    free(f->status);
    free(f->origin);
    free(f->destination);
    free(f->aircraft);
    free(f->airline);
    free(f->tracking_url);
    free(f);
}

void free_flight_list(FLIGHT_LIST flights)
{
    if (!flights)
        return;
    g_ptr_array_free(flights->flights, TRUE);
    free(flights);
}

void add_flight(FLIGHT_LIST flights, FLIGHT flight)
{
    if (!flights || !flight)
        return;
    g_ptr_array_add(flights->flights, flight);
}

FLIGHT_LIST load_flights(const char *directory, AIRCRAFT_HASH aircrafts)
{

    FLIGHT_LIST flight_list = init_flight_list();
    if (!flight_list)
        return NULL;

    char *filepath = g_build_path("/", directory, "flights.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "flights_errors.csv", NULL);

    FILE *file = fopen(filepath, "r");
    if (!file)
    {
        fprintf(stderr, "Erro ao abrir flights.csv: %s\n", filepath);
        free(filepath);
        free(error_filepath);
        free_flight_list(flight_list);
        return NULL;
    }

    FILE *error_file = fopen(error_filepath, "w");

    char *line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, file);

    // Escreve o header no ficheiro de erros
    if (error_file && read != -1)
    {
        fprintf(error_file, "%s", line);
    }

    int loaded_count = 0;
    int error_count = 0;

    while ((read = getline(&line, &len, file)) != -1)
    {
        FLIGHT f = init_flight(line, error_file, aircrafts);
        if (f)
        {
            add_flight(flight_list, f);
            loaded_count++;
        }
        else
        {
            error_count++;
        }
    }

    fclose(file);
    if (error_file)
        fclose(error_file);
    free(filepath);
    free(error_filepath);
    free(line);

    printf("Voos carregados: %d válidos, %d inválidos\n",
           loaded_count, error_count);

    return flight_list;
}

void *get_flights_array(FLIGHT_LIST flights)
{
    return flights ? flights->flights : NULL;
}

int get_flights_count(FLIGHT_LIST flights)
{
    return flights ? flights->flights->len : 0;
}