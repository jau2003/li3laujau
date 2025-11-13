#include "aircraft.h"
#include "parser.h"
#include "validation.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <glib.h>
#include <stdbool.h>

struct aircraft
{
    char *identifier;
    char *manufacturer;
    char *model;
    int year;
    int capacity;
    int range;
};

struct aircraft_hash
{
    GHashTable *hash;
};

// Getters
const char *get_aircraft_identifier(AIRCRAFT a)
{
    return a ? a->identifier : NULL;
}

const char *get_aircraft_manufacturer(AIRCRAFT a)
{
    return a ? a->manufacturer : NULL;
}

const char *get_aircraft_model(AIRCRAFT a)
{
    return a ? a->model : NULL;
}

int get_aircraft_year(AIRCRAFT a)
{
    return a ? a->year : 0;
}

int get_aircraft_capacity(AIRCRAFT a)
{
    return a ? a->capacity : 0;
}

int get_aircraft_range(AIRCRAFT a)
{
    return a ? a->range : 0;
}

// Inicialização com validações
AIRCRAFT init_aircraft(char *line_m, FILE *error_file)
{
    if (!line_m)
        return NULL;

    char *line = strdup(line_m);
    if (!line)
        return NULL;

    char *fields[6];
    int field_count = parse_csv_line(line, fields, 6);

    if (field_count != 6)
    {
        if (error_file)
        {
            fprintf(error_file, "%s", line_m);
        }
        free(line);
        return NULL;
    }

    // Validações sintáticas
    if (!verificaIdentificadorAeronave(fields[0]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    if (is_empty_field(fields[1]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    if (is_empty_field(fields[2]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    if (!verificaAno(fields[3]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    if (!verificaCapacidade(fields[4]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    if (!verificaRange(fields[5]))
    {
        if (error_file)
            fprintf(error_file, "%s", line_m);
        free(line);
        return NULL;
    }

    // Alocar
    struct aircraft *a = malloc(sizeof(struct aircraft));
    if (!a)
    {
        free(line);
        return NULL;
    }

    a->identifier = NULL;
    a->manufacturer = NULL;
    a->model = NULL;
    a->year = 0;
    a->capacity = 0;
    a->range = 0;

    a->identifier = strdup(fields[0]);
    if (!a->identifier)
    {
        free(line);
        free_aircraft(a);
        return NULL;
    }

    a->manufacturer = strdup(fields[1]);
    if (!a->manufacturer)
    {
        free(line);
        free_aircraft(a);
        return NULL;
    }

    a->model = strdup(fields[2]);
    if (!a->model)
    {
        free(line);
        free_aircraft(a);
        return NULL;
    }

    a->year = atoi(fields[3]);
    a->capacity = atoi(fields[4]);
    a->range = atoi(fields[5]);

    free(line);
    return a;
}

struct aircraft_hash *init_aircraft_hash()
{
    struct aircraft_hash *aircraft_hash = malloc(sizeof(struct aircraft_hash));
    if (!aircraft_hash)
        return NULL;

    GHashTable *hash = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        NULL,
        (GDestroyNotify)free_aircraft);

    aircraft_hash->hash = hash;
    return aircraft_hash;
}

void free_aircraft(AIRCRAFT a)
{
    if (!a)
        return;
    free(a->identifier);
    free(a->manufacturer);
    free(a->model);
    free(a);
}

void free_aircraft_hash(struct aircraft_hash *aircraft_hash)
{
    if (!aircraft_hash)
        return;
    g_hash_table_destroy(aircraft_hash->hash);
    free(aircraft_hash);
}

void insert_aircraft(struct aircraft_hash *aircraft_hash, AIRCRAFT aircraft)
{
    if (!aircraft_hash || !aircraft)
        return;

    const char *identifier = get_aircraft_identifier(aircraft);
    if (!identifier)
    {
        free_aircraft(aircraft);
        return;
    }

    AIRCRAFT existing = g_hash_table_lookup(aircraft_hash->hash, identifier);
    if (existing)
    {
        free_aircraft(aircraft);
        return;
    }

    g_hash_table_insert(aircraft_hash->hash, (gpointer)identifier, aircraft);
}

AIRCRAFT_HASH load_aircrafts(const char *directory)
{

    AIRCRAFT_HASH aircraft_hash = init_aircraft_hash();
    if (!aircraft_hash)
        return NULL;

    char *filepath = g_build_path("/", directory, "aircrafts.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "aircrafts_errors.csv", NULL);

    FILE *file = fopen(filepath, "r");
    if (!file)
    {
        fprintf(stderr, "Erro ao abrir aircrafts.csv: %s\n", filepath);
        free(filepath);
        free(error_filepath);
        free_aircraft_hash(aircraft_hash);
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
        AIRCRAFT a = init_aircraft(line, error_file);
        if (a)
        {
            insert_aircraft(aircraft_hash, a);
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

    printf("Aeronaves carregadas: %d válidas, %d inválidas\n",
           loaded_count, error_count);

    return aircraft_hash;
}

AIRCRAFT find_aircraft_by_identifier(const char *identifier, AIRCRAFT_HASH aircrafts)
{
    if (!identifier || !aircrafts)
        return NULL;
    return (AIRCRAFT)g_hash_table_lookup(aircrafts->hash, identifier);
}