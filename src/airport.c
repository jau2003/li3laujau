#include "airport.h"
#include "parser.h"
#include "validation.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <glib.h>
#include <stdbool.h>

struct airport
{
    char* code;       // código IATA
    char* name;       // nome do aeroporto
    char* city;       // cidade
    char* country;    // país
    double latitude;  // latitude
    double longitude; // longitude
    char* icao;       // código ICAO
    char* type;       // tipo do aeroporto
};

struct airport_hash
{
    GHashTable* hash;
};

// ======================================================
// Getters
// ======================================================

const char* get_airport_code(AIRPORT a) {
    return a ? a->code : NULL;
}

const char* get_airport_name(AIRPORT a) {
    return a ? a->name : NULL;
}

const char* get_airport_city(AIRPORT a) {
    return a ? a->city : NULL;
}

const char* get_airport_country(AIRPORT a) {
    return a ? a->country : NULL;
}

double get_airport_latitude(AIRPORT a) {
    return a ? a->latitude : 0.0;
}

double get_airport_longitude(AIRPORT a) {
    return a ? a->longitude : 0.0;
}

const char* get_airport_icao(AIRPORT a) {
    return a ? a->icao : NULL;
}

const char* get_airport_type(AIRPORT a) {
    return a ? a->type : NULL;
}

// ======================================================
// Inicializa uma struct airport
// ======================================================

AIRPORT init_airport(char* line_m)
{
    if (!line_m) return NULL;

    // Duplicar a linha para parsing
    char* line = strdup(line_m);
    if (!line) return NULL;

    // Parsear os campos
    char* fields[8];
    int field_count = parse_csv_line(line, fields, 8);
    
    if (field_count != 8) {
        free(line);
        return NULL;
    }

    // ===== VALIDAÇÃO DE TODOS OS CAMPOS ANTES DE ALOCAR =====
    
    // Validar code (campo 0)
    if (!verificaCodigoAeroporto(fields[0])) {
        free(line);
        return NULL;
    }
    
    // Validar name (campo 1)
    if (is_empty_field(fields[1])) {
        free(line);
        return NULL;
    }

    // Validar city (campo 2)
    if (is_empty_field(fields[2])) {
        free(line);
        return NULL;
    }

    // Validar country (campo 3)
    if (is_empty_field(fields[3])) {
        free(line);
        return NULL;
    }

    // Validar latitude (campo 4)
    if (!verificaLatitude(fields[4])) {
        free(line);
        return NULL;
    }

    // Validar longitude (campo 5)
    if (!verificaLongitude(fields[5])) {
        free(line);
        return NULL;
    }

    // Validar icao (campo 6)
    if (is_empty_field(fields[6])) {
        free(line);
        return NULL;
    }

    // Validar type (campo 7)
    if (!verificaTipoAeroporto(fields[7])) {
        free(line);
        return NULL;
    }

    // ===== TODOS OS CAMPOS SÃO VÁLIDOS - ALOCAR ESTRUTURA =====

    struct airport* a = malloc(sizeof(struct airport));
    if (!a) {
        free(line);
        return NULL;
    }

    // Inicializar todos os ponteiros como NULL
    a->code = NULL;
    a->name = NULL;
    a->city = NULL;
    a->country = NULL;
    a->icao = NULL;
    a->type = NULL;
    a->latitude = 0.0;
    a->longitude = 0.0;

    // Copiar code
    a->code = strdup(fields[0]);
    if (!a->code) {
        free(line);
        free_airport(a);
        return NULL;
    }
    
    // Copiar name
    a->name = strdup(fields[1]);
    if (!a->name) {
        free(line);
        free_airport(a);
        return NULL;
    }

    // Copiar city
    a->city = strdup(fields[2]);
    if (!a->city) {
        free(line);
        free_airport(a);
        return NULL;
    }

    // Copiar country
    a->country = strdup(fields[3]);
    if (!a->country) {
        free(line);
        free_airport(a);
        return NULL;
    }

    // Copiar latitude
    a->latitude = atof(fields[4]);

    // Copiar longitude
    a->longitude = atof(fields[5]);

    // Copiar icao
    a->icao = strdup(fields[6]);
    if (!a->icao) {
        free(line);
        free_airport(a);
        return NULL;
    }

    // Copiar type
    a->type = strdup(fields[7]);
    if (!a->type) {
        free(line);
        free_airport(a);
        return NULL;
    }

    free(line);
    return a;
}

struct airport_hash* init_airport_hash()
{
    struct airport_hash* airport_hash = malloc(sizeof(struct airport_hash));
    if (!airport_hash) return NULL;
    
    // Usar g_str_hash e g_str_equal para comparar as chaves
    // A chave será o próprio airport->code, não uma cópia
    GHashTable* hash = g_hash_table_new_full(
        g_str_hash, 
        g_str_equal, 
        NULL,  // não precisamos de free para a chave (ela faz parte do airport)
        (GDestroyNotify)free_airport
    );
    
    airport_hash->hash = hash;
    return airport_hash;
}

// ======================================================
// Liberta memória da struct airport
// ======================================================

void free_airport(AIRPORT a)
{
    if (!a) return;
    free(a->code);
    free(a->name);
    free(a->city);
    free(a->country);
    free(a->icao);
    free(a->type);
    free(a);
}

void free_airport_hash(struct airport_hash* airport_hash)
{
    if (!airport_hash) return;
    g_hash_table_destroy(airport_hash->hash);
    free(airport_hash);
}

// ======================================================
// Inserção e carregamento
// ======================================================

void insert_airport(struct airport_hash* airport_hash, AIRPORT airport) {
    if (!airport_hash || !airport) return;
    
    const char* code = get_airport_code(airport);
    if (!code) {
        free_airport(airport);
        return;
    }

    // Verificar se já existe um aeroporto com este código
    AIRPORT existing = g_hash_table_lookup(airport_hash->hash, code);
    if (existing) {
        // Aeroporto duplicado - liberar o novo e manter o existente
        free_airport(airport);
        return;
    }
    
    // Usar airport->code diretamente como chave
    g_hash_table_insert(airport_hash->hash, (gpointer)code, airport);
}

AIRPORT_HASH load_airports(const char* directory) {
    
    // Initialize hash table
    AIRPORT_HASH airport_hash = init_airport_hash();
    if (!airport_hash) return NULL;

    // Build file path
    char* filepath = g_build_path("/", directory, "airports.csv", NULL);

    // Open file
    FILE* file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Erro ao abrir airports.csv: %s\n", filepath);
        free(filepath);
        free_airport_hash(airport_hash);
        return NULL;
    }
    
    // Skip header line
    char* line = NULL;
    size_t len = 0;
    getline(&line, &len, file);
    
    // Process each line
    int loaded_count = 0;
    int error_count = 0;
    
    ssize_t read;
    while ((read = getline(&line, &len, file)) != -1) {
        AIRPORT a = init_airport(line);
        if (a) {
            insert_airport(airport_hash, a);
            loaded_count++;
        } else {
            error_count++;
        }
    }
    
    // Cleanup
    fclose(file);
    free(filepath);
    free(line);
    
    printf("Aeroportos carregados: %d válidos, %d inválidos\n", 
           loaded_count, error_count);
    
    return airport_hash;
}

AIRPORT find_airport_by_code(const char* code, AIRPORT_HASH airports) {
    if (!code || !airports) return NULL;
    return (AIRPORT)g_hash_table_lookup(airports->hash, code);
}