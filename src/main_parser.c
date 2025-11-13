#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include <sys/stat.h>
#include <unistd.h>
#include "main_parser.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"

// ===============================================
// Cria diretório "resultados/" se não existir
// ===============================================
static void create_results_directory()
{
    struct stat st = {0};
    if (stat("resultados", &st) == -1)
    {
#ifdef _WIN32
        mkdir("resultados");
#else
        mkdir("resultados", 0755);
#endif
    }
}

// ===============================================
// Gera o nome do ficheiro de saída
// ===============================================
static char *write_filename(int command_index)
{
    char filename[128];
    snprintf(filename, sizeof(filename), "resultados/command%d_output.txt", command_index);
    return strdup(filename);
}

// ===============================================
// Executa a query correta
// ===============================================
static void execute_query(int query_number, char *query_args,
                          AIRPORT_HASH airports, AIRCRAFT_HASH aircrafts,
                          FLIGHT_LIST flights)
{
    switch (query_number)
    {
    case 1:
    {
        char code[256];
        sscanf(query_args, "%255s", code);
        query1_exec(code, airports);
        break;
    }
    case 2:
    {
        int n = 0;
        char manufacturer[256] = {0};

        // Tenta ler N e o fabricante opcional
        int parsed = sscanf(query_args, "%d %255[^\n]", &n, manufacturer);

        if (parsed >= 1)
        {
            // Remove espaços em branco do início do manufacturer
            char *trimmed_manufacturer = manufacturer;
            while (*trimmed_manufacturer == ' ')
            {
                trimmed_manufacturer++;
            }

            // Se não foi lido manufacturer ou está vazio, passa NULL
            if (parsed < 2 || strlen(trimmed_manufacturer) == 0)
            {
                query2_exec(n, NULL, aircrafts, flights);
            }
            else
            {
                query2_exec(n, trimmed_manufacturer, aircrafts, flights);
            }
        }
        else
        {
            fprintf(stderr, "Query 2: argumentos inválidos\n");
        }
        break;
    }
    case 3:
    {
        char start_date[11] = {0};
        char end_date[11] = {0};

        if (sscanf(query_args, "%10s %10s", start_date, end_date) == 2)
        {
            query3_exec(start_date, end_date, airports, flights);
        }
        else
        {
            fprintf(stderr, "Query 3: argumentos inválidos\n");
            printf("\n");
        }
        break;
    }
    default:
        fprintf(stderr, "Query %d não implementada.\n", query_number);
        break;
    }
}

// ===============================================
// Processa o ficheiro de comandos linha a linha
// ===============================================
static void process_commands(const char *commands_file,
                             AIRPORT_HASH airports,
                             AIRCRAFT_HASH aircrafts,
                             FLIGHT_LIST flights)
{
    FILE *file = fopen(commands_file, "r");
    if (!file)
    {
        fprintf(stderr, "Erro ao abrir ficheiro de comandos: %s\n", commands_file);
        return;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int command_index = 1;

    while ((read = getline(&line, &len, file)) != -1)
    {
        if (read <= 1)
            continue;
        line[strcspn(line, "\n")] = 0; // remover newline

        int query_number;
        char query_args[512] = {0};

        if (sscanf(line, "%d %[^\n]", &query_number, query_args) >= 1)
        {
            // Gera o nome do ficheiro
            char *filename = write_filename(command_index);

            // Abre o ficheiro
            FILE *output_file = fopen(filename, "w");
            if (!output_file)
            {
                fprintf(stderr, "Erro ao criar ficheiro: %s\n", filename);
                free(filename);
                continue;
            }

            // Redireciona stdout
            fflush(stdout);
            int stdout_backup = dup(fileno(stdout));
            dup2(fileno(output_file), fileno(stdout));

            // Executa a query
            execute_query(query_number, query_args, airports, aircrafts, flights);

            // Restaura stdout
            fflush(stdout);
            dup2(stdout_backup, fileno(stdout));
            close(stdout_backup);

            fclose(output_file);
            free(filename);
            command_index++;
        }
        else
        {
            fprintf(stderr, "Comando inválido: %s\n", line);
        }
    }

    free(line);
    fclose(file);
}

// ===============================================
// Função principal: carrega dados e processa comandos
// ===============================================
void load_data(const char *csv_directory, const char *commands_file)
{
    create_results_directory();

    // Carrega todos os dados
    AIRPORT_HASH airports = load_airports(csv_directory);
    if (!airports)
    {
        fprintf(stderr, "Erro ao carregar aeroportos\n");
        return;
    }

    AIRCRAFT_HASH aircrafts = load_aircrafts(csv_directory);
    if (!aircrafts)
    {
        fprintf(stderr, "Erro ao carregar aeronaves\n");
        free_airport_hash(airports);
        return;
    }

    FLIGHT_LIST flights = load_flights(csv_directory, aircrafts);
    if (!flights)
    {
        fprintf(stderr, "Erro ao carregar voos\n");
        free_airport_hash(airports);
        free_aircraft_hash(aircrafts);
        return;
    }

    // Processa comandos
    process_commands(commands_file, airports, aircrafts, flights);

    // Liberta memória
    free_airport_hash(airports);
    free_aircraft_hash(aircrafts);
    free_flight_list(flights);
}