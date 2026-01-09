#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include <sys/stat.h>
#include <unistd.h>
#include "main_parser.h"
#include "parser.h"
#include "validation.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"
#include "passenger.h"
#include "reservation.h"
#include "query4.h"
#include "query5.h"
#include "query6.h"

// Variável global para controlar formato de output
static char output_separator = ';';

static void create_results_directory(void) {
    struct stat st = {0};
    if (stat("resultados", &st) == -1) {
#ifdef _WIN32
        mkdir("resultados");
#else
        mkdir("resultados", 0755);
#endif
    }
}

static char *write_filename(int command_index) {
    char filename[128];
    snprintf(filename, sizeof(filename), "resultados/command%d_output.txt", command_index);
    return strdup(filename);
}

// Função para substituir ';' por '=' no output se formato S
static void process_output_format(FILE *output_file) {
    if (output_separator == '=') {
        // Rewind e lê conteúdo
        fseek(output_file, 0, SEEK_END);
        long size = ftell(output_file);
        if (size <= 0) return;
        
        fseek(output_file, 0, SEEK_SET);
        char *content = malloc(size + 1);
        if (!content) return;
        
        fread(content, 1, size, output_file);
        content[size] = '\0';
        
        // Substitui ; por =
        for (long i = 0; i < size; i++) {
            if (content[i] == ';') {
                content[i] = '=';
            }
        }
        
        // Reescreve ficheiro
        fseek(output_file, 0, SEEK_SET);
        ftruncate(fileno(output_file), 0);
        fwrite(content, 1, size, output_file);
        
        free(content);
    }
}

AIRPORT_HASH *load_airports(const char *directory) {
    AIRPORT_HASH *airport_hash = create_airport_hash();
    if (!airport_hash) return NULL;

    char *filepath = g_build_path("/", directory, "airports.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "airports_errors.csv", NULL);
    FILE *file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Erro ao abrir airports.csv: %s\n", filepath);
        free(filepath);
        free(error_filepath);
        free_airport_hash(airport_hash);
        return NULL;
    }

    FILE *error_file = fopen(error_filepath, "w");

    char *line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, file);

    if (error_file && read != -1)
        fprintf(error_file, "%s", line);

    int loaded_count = 0, error_count = 0;
    while ((read = getline(&line, &len, file)) != -1) {
        char *line_copy = strdup(line);
        if (!line_copy) continue;

        char *fields[8];
        int field_count = parse_csv_line(line_copy, fields, 8);

        if (field_count == 8 && valida_airport_linha(fields, 8)) {
            AIRPORT *a = create_airport(fields, 8);
            if (a) {
                insert_airport(airport_hash, a);
                loaded_count++;
            }
        } else {
            if (error_file) fprintf(error_file, "%s", line);
            error_count++;
        }
        free(line_copy);
    }

    fclose(file);
    if (error_file) fclose(error_file);
    free(filepath);
    free(error_filepath);
    free(line);

    printf("Aeroportos carregados: %d válidos, %d inválidos\n", loaded_count, error_count);
    return airport_hash;
}

AIRCRAFT_HASH *load_aircrafts(const char *directory) {
    AIRCRAFT_HASH *aircraft_hash = create_aircraft_hash();
    if (!aircraft_hash) return NULL;

    char *filepath = g_build_path("/", directory, "aircrafts.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "aircrafts_errors.csv", NULL);

    FILE *file = fopen(filepath, "r");
    if (!file) {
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

    if (error_file && read != -1)
        fprintf(error_file, "%s", line);

    int loaded_count = 0, error_count = 0;

    while ((read = getline(&line, &len, file)) != -1) {
        char *line_copy = strdup(line);
        if (!line_copy) continue;

        char *fields[6];
        int field_count = parse_csv_line(line_copy, fields, 6);

        if (field_count == 6 && valida_aircraft_linha(fields, 6)) {
            AIRCRAFT *a = create_aircraft(fields, 6);
            if (a) {
                insert_aircraft(aircraft_hash, a);
                loaded_count++;
            } else {
                if (error_file) fprintf(error_file, "%s", line);
                error_count++;
            }
        } else {
            if (error_file) fprintf(error_file, "%s", line);
            error_count++;
        }
        free(line_copy);
    }

    fclose(file);
    if (error_file) fclose(error_file);
    free(filepath);
    free(error_filepath);
    free(line);

    printf("Aeronaves carregadas: %d válidas, %d inválidas\n", loaded_count, error_count);
    return aircraft_hash;
}

FLIGHT_LIST *load_flights(const char *directory, AIRCRAFT_HASH *aircrafts) {
    FLIGHT_LIST *flight_list = create_flight_list();
    if (!flight_list) return NULL;

    char *filepath = g_build_path("/", directory, "flights.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "flights_errors.csv", NULL);

    FILE *file = fopen(filepath, "r");
    if (!file) {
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

    if (error_file && read != -1)
        fprintf(error_file, "%s", line);

    int loaded_count = 0, error_count = 0;

    while ((read = getline(&line, &len, file)) != -1) {
        char *line_copy = strdup(line);
        if (!line_copy) continue;

        char *fields[12];
        int field_count = parse_csv_line(line_copy, fields, 12);

        if (field_count == 12 && valida_flight_linha(fields, 12, aircrafts)) {
            FLIGHT *f = create_flight(fields, 12);
            if (f) {
                add_flight(flight_list, f);
                loaded_count++;
            } else {
                if (error_file) fprintf(error_file, "%s", line);
                error_count++;
            }
        } else {
            if (error_file) fprintf(error_file, "%s", line);
            error_count++;
        }
        free(line_copy);
    }

    fclose(file);
    if (error_file) fclose(error_file);
    free(filepath);
    free(error_filepath);
    free(line);

    printf("Voos carregados: %d válidos, %d inválidos\n", loaded_count, error_count);
    return flight_list;
}

PASSENGER_HASH *load_passengers(const char *directory) {
    PASSENGER_HASH *passengers = create_passenger_hash();
    if (!passengers) return NULL;

    char *filepath = g_build_path("/", directory, "passengers.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "passengers_errors.csv", NULL);

    FILE *file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Erro ao abrir passengers.csv: %s\n", filepath);
        free(filepath);
        free(error_filepath);
        free_passenger_hash(passengers);
        return NULL;
    }

    FILE *error_file = fopen(error_filepath, "w");
    char *line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, file);
    if (error_file && read != -1) fprintf(error_file, "%s", line);

    int loaded_count = 0, error_count = 0;
    while ((read = getline(&line, &len, file)) != -1) {
        char *line_copy = strdup(line);
        if (!line_copy) continue;

        char *fields[10];
        int field_count = parse_csv_line(line_copy, fields, 10);

        if (field_count == 10 && valida_passenger_linha(fields, 10)) {
            PASSENGER *p = create_passenger(fields, 10);
            if (p) {
                insert_passenger(passengers, p);
                loaded_count++;
            } else {
                if (error_file) fprintf(error_file, "%s", line);
                error_count++;
            }
        } else {
            if (error_file) fprintf(error_file, "%s", line);
            error_count++;
        }
        free(line_copy);
    }

    fclose(file);
    if (error_file) fclose(error_file);
    free(filepath);
    free(error_filepath);
    free(line);

    printf("Passageiros carregados: %d válidos, %d inválidos\n", loaded_count, error_count);
    return passengers;
}

RESERVATION_LIST *load_reservations(const char *directory, FLIGHT_LIST *flights, PASSENGER_HASH *passengers) {
    RESERVATION_LIST *reservations = create_reservation_list();
    if (!reservations) return NULL;

    char *filepath = g_build_path("/", directory, "reservations.csv", NULL);
    char *error_filepath = g_build_path("/", "resultados", "reservations_errors.csv", NULL);

    FILE *file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Erro ao abrir reservations.csv: %s\n", filepath);
        free(filepath);
        free(error_filepath);
        free_reservation_list(reservations);
        return NULL;
    }

    FILE *error_file = fopen(error_filepath, "w");
    char *line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, file);
    if (error_file && read != -1) fprintf(error_file, "%s", line);

    int loaded_count = 0, error_count = 0;
    while ((read = getline(&line, &len, file)) != -1) {
        char *line_copy = strdup(line);
        if (!line_copy) continue;

        char *fields[8];
        int field_count = parse_csv_line(line_copy, fields, 8);

        if (field_count == 8 && valida_reservation_linha(fields, 8, flights, passengers)) {
            RESERVATION *r = create_reservation(fields, 8);
            if (r) {
                add_reservation(reservations, r);
                loaded_count++;
            } else {
                if (error_file) fprintf(error_file, "%s", line);
                error_count++;
            }
        } else {
            if (error_file) fprintf(error_file, "%s", line);
            error_count++;
        }
        free(line_copy);
    }

    fclose(file);
    if (error_file) fclose(error_file);
    free(filepath);
    free(error_filepath);
    free(line);

    printf("Reservas carregadas: %d válidas, %d inválidas\n", loaded_count, error_count);
    return reservations;
}

static void execute_query(int query_number, char *query_args,
                          AIRPORT_HASH *airports, AIRCRAFT_HASH *aircrafts,
                          FLIGHT_LIST *flights,
                          PASSENGER_HASH *passengers,
                          RESERVATION_LIST *reservations) {
    switch (query_number) {
    case 1: {
        char code[256];
        sscanf(query_args, "%255s", code);
        query1_exec(code, airports, flights, reservations);
        break;
    }
    case 2: {
        int n = 0;
        char manufacturer[256] = {0};
        int parsed = sscanf(query_args, "%d %255[^\n]", &n, manufacturer);
        if (parsed >= 1) {
            char *trimmed = manufacturer;
            while (*trimmed == ' ') trimmed++;
            if (parsed < 2 || strlen(trimmed) == 0)
                query2_exec(n, NULL, aircrafts, flights);
            else
                query2_exec(n, trimmed, aircrafts, flights);
        } else {
            fprintf(stderr, "Query 2: argumentos inválidos\n");
        }
        break;
    }
    case 3: {
        char start_date[11] = {0}, end_date[11] = {0};
        if (sscanf(query_args, "%10s %10s", start_date, end_date) == 2) {
            query3_exec(start_date, end_date, airports, flights);
        } else {
            fprintf(stderr, "Query 3: argumentos inválidos\n");
            printf("\n");
        }
        break;
    }
    case 4: {
        char start_date[11] = {0}, end_date[11] = {0};
        if (sscanf(query_args, "%10s %10s", start_date, end_date) == 2) {
            query4_exec(start_date, end_date, passengers, reservations, flights);
        } else {
            printf("\n");
        }
        break;
    }
    case 5: {
        int n = 0;
        if (sscanf(query_args, "%d", &n) == 1) {
            query5_exec(n, flights);
        } else {
            printf("\n");
        }
        break;
    }
    case 6: {
        char nat[256] = {0};
        if (sscanf(query_args, "%255s", nat) == 1) {
            query6_exec(nat, passengers, reservations, flights);
        } else {
            printf("\n");
        }
        break;
    }
    default:
        fprintf(stderr, "Query %d não implementada.\n", query_number);
        break;
    }
}

static void process_commands(const char *commands_file,
                             AIRPORT_HASH *airports,
                             AIRCRAFT_HASH *aircrafts,
                             FLIGHT_LIST *flights,
                             PASSENGER_HASH *passengers,
                             RESERVATION_LIST *reservations) {
    FILE *file = fopen(commands_file, "r");
    if (!file) {
        fprintf(stderr, "Erro ao abrir ficheiro de comandos: %s\n", commands_file);
        return;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int command_index = 1;

    while ((read = getline(&line, &len, file)) != -1) {
        if (read <= 1) continue;
        line[strcspn(line, "\n")] = 0;

        // Formato alternativo: o token da query pode ser "1S" (e não um S no fim da linha)
        bool format_s = false;
        char qtok[64] = {0};
        char query_args[512] = {0};
        if (sscanf(line, "%63s %[^\n]", qtok, query_args) < 1) {
            fprintf(stderr, "Comando inválido: %s\n", line);
            continue;
        }
        size_t qlen = strlen(qtok);
        if (qlen > 0 && qtok[qlen-1] == 'S') { format_s = true; qtok[qlen-1] = '\0'; }
        output_separator = format_s ? '=' : ';';
        int query_number = atoi(qtok);

        char *filename = write_filename(command_index);
        if (query_number >= 1 && query_number <= 6) {
            FILE *output_file = fopen(filename, "w");
            if (!output_file) {
                fprintf(stderr, "Erro ao criar ficheiro: %s\n", filename);
                free(filename);
                continue;
            }

            fflush(stdout);
            int stdout_backup = dup(fileno(stdout));
            dup2(fileno(output_file), fileno(stdout));

            execute_query(query_number, query_args, airports, aircrafts, flights, passengers, reservations);

            fflush(stdout);
            dup2(stdout_backup, fileno(stdout));
            close(stdout_backup);

            // Processa formato se necessário
            process_output_format(output_file);

            fclose(output_file);
            free(filename);
            command_index++;
        } else {
            fprintf(stderr, "Comando inválido: %s\n", line);
        }
    }

    free(line);
    fclose(file);
}

void load_data(const char *csv_directory, const char *commands_file) {
    create_results_directory();

    AIRPORT_HASH *airports = load_airports(csv_directory);
    if (!airports) {
        fprintf(stderr, "Erro ao carregar aeroportos\n");
        return;
    }

    AIRCRAFT_HASH *aircrafts = load_aircrafts(csv_directory);
    if (!aircrafts) {
        fprintf(stderr, "Erro ao carregar aeronaves\n");
        free_airport_hash(airports);
        return;
    }

    FLIGHT_LIST *flights = load_flights(csv_directory, aircrafts);
    if (!flights) {
        fprintf(stderr, "Erro ao carregar voos\n");
        free_airport_hash(airports);
        free_aircraft_hash(aircrafts);
        return;
    }

    PASSENGER_HASH *passengers = load_passengers(csv_directory);
    if (!passengers) {
        fprintf(stderr, "Erro ao carregar passageiros\n");
        free_airport_hash(airports);
        free_aircraft_hash(aircrafts);
        free_flight_list(flights);
        return;
    }

    RESERVATION_LIST *reservations = load_reservations(csv_directory, flights, passengers);
    if (!reservations) {
        fprintf(stderr, "Erro ao carregar reservas\n");
        free_airport_hash(airports);
        free_aircraft_hash(aircrafts);
        free_flight_list(flights);
        free_passenger_hash(passengers);
        return;
    }

    process_commands(commands_file, airports, aircrafts, flights, passengers, reservations);

    free_airport_hash(airports);
    free_aircraft_hash(aircrafts);
    free_flight_list(flights);
    free_passenger_hash(passengers);
    free_reservation_list(reservations);
}