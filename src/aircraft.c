#include "aircraft.h"
#include "parser.h"
#include "validation.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// ===========================
// Estruturas
// ===========================

struct aircraft {
    char* code;
    char* model;
    char* manufacturer;
    int year;
};

struct aircraft_hash {
    GHashTable* hash;
};

// ===========================
// Getters
// ===========================

const char* get_aircraft_code(AIRCRAFT a) { return a ? a->code : NULL; }
const char* get_aircraft_model(AIRCRAFT a) { return a ? a->model : NULL; }
const char* get_aircraft_manufacturer(AIRCRAFT a) { return a ? a->manufacturer : NULL; }
int get_aircraft_year(AIRCRAFT a) { return a ? a->year : 0; }

// ===========================
// Funções internas
// ===========================

static void free_aircraft(AIRCRAFT a) {
    if (!a) return;
    free(a->code);
    free(a->model);
    free(a->manufacturer);
    free(a);
}

// ===========================
// Inicialização de um aircraft
// ===========================

static AIRCRAFT init_aircraft(char* line_m) {
    if (!line_m) return NULL;
    char* line = strdup(line_m);
    if (!line) return NULL;

    char* fields[4];
    int n = parse_csv_line(line, fields, 4);
    if (n != 4) {
        free(line);
        return NULL;
    }

    // Validação
    /*if (!verificaCodigoAeronave(fields[0]) ||
        is_empty_field(fields[1]) ||
        is_empty_field(fields[2]) ||
        !is_numeric(fields[3]) ||
        !verificaAnoAeronave(atoi(fields[3]))) {
        free(line);
        return NULL;
    }*/

    AIRCRAFT a = malloc(sizeof(struct aircraft));
    if (!a) {
        free(line);
        return NULL;
    }

    a->code = strdup(fields[0]);
    a->model = strdup(fields[1]);
    a->manufacturer = strdup(fields[2]);
    a->year = atoi(fields[3]);

    free(line);
    return a;
}

// ===========================
// Hash management
// ===========================

static AIRCRAFT_HASH init_aircraft_hash() {
    AIRCRAFT_HASH ah = malloc(sizeof(struct aircraft_hash));
    if (!ah) return NULL;

    ah->hash = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)free_aircraft);
    return ah;
}

void free_aircraft_hash(AIRCRAFT_HASH aircrafts) {
    if (!aircrafts) return;
    g_hash_table_destroy(aircrafts->hash);
    free(aircrafts);
}

// ===========================
// Inserção e pesquisa
// ===========================

static void insert_aircraft(AIRCRAFT_HASH ah, AIRCRAFT a) {
    if (!ah || !a) return;

    const char* code = get_aircraft_code(a);
    if (!code) {
        free_aircraft(a);
        return;
    }

    AIRCRAFT existing = g_hash_table_lookup(ah->hash, code);
    if (existing) {
        free_aircraft(a);
        return;
    }

    g_hash_table_insert(ah->hash, (gpointer)code, a);
}

AIRCRAFT find_aircraft_by_code(const char* code, AIRCRAFT_HASH aircrafts) {
    if (!code || !aircrafts) return NULL;
    return (AIRCRAFT)g_hash_table_lookup(aircrafts->hash, code);
}

// ===========================
// Iteração segura
// ===========================

void foreach_aircraft(AIRCRAFT_HASH aircrafts, GHFunc func, gpointer user_data) {
    if (!aircrafts || !aircrafts->hash) return;
    g_hash_table_foreach(aircrafts->hash, func, user_data);
}

// ===========================
// Carregamento de CSV
// ===========================

AIRCRAFT_HASH load_aircrafts(const char* directory) {
    AIRCRAFT_HASH ah = init_aircraft_hash();
    if (!ah) return NULL;

    char* filepath = g_build_path("/", directory, "aircrafts.csv", NULL);
    FILE* file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Erro ao abrir aircrafts.csv: %s\n", filepath);
        free(filepath);
        free_aircraft_hash(ah);
        return NULL;
    }

    char* line = NULL;
    size_t len = 0;

    // Ignorar cabeçalho
    getline(&line, &len, file);

    int loaded = 0, invalid = 0;
    ssize_t read;
    while ((read = getline(&line, &len, file)) != -1) {
        AIRCRAFT a = init_aircraft(line);
        if (a) {
            insert_aircraft(ah, a);
            loaded++;
        } else invalid++;
    }

    fclose(file);
    free(filepath);
    free(line);

    printf("Aeronaves carregadas: %d válidas, %d inválidas\n", loaded, invalid);
    return ah;
}
