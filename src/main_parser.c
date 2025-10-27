#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

#include "airport.h"
#include "aircraft.h"
#include "query1.h"
#include "query2.h"
#include "query_aux.h"
#include "parser.h"

// ===============================================
// Cria diretório "Resultados/" se não existir
// ===============================================
static void create_results_directory() {
    system("mkdir -p Resultados");
}

// ===============================================
// Função para obter o nome do ficheiro de saída
// (ex: Resultados/command1_output.txt)
// ===============================================
static char* write_filename(int query_number) {
    char filename[64];
    snprintf(filename, sizeof(filename), "Resultados/command%d_output.txt", query_number);
    return strdup(filename);
}

// ===============================================
// Função que executa uma query com base no nº
// ===============================================
static void execute_query(int query_number, char** args, AIRPORT_HASH airports, AIRCRAFT_HASH aircrafts) {
    switch (query_number) {
        case 1:
            if (args[1] == NULL) {
                fprintf(stderr, "Erro: Query 1 requer um argumento (código de aeroporto)\n");
                return;
            }
            query1(args[1], airports, 1); // grava ficheiro
            break;

        case 2:
            query2_exec(aircrafts);
            break;

        default:
            fprintf(stderr, "Query %d não implementada.\n", query_number);
            break;
    }
}

// ===============================================
// Processa o ficheiro de comandos
// ===============================================
static void process_commands(const char* commands_file, AIRPORT_HASH airports, AIRCRAFT_HASH aircrafts) {
    FILE* file = fopen(commands_file, "r");
    if (!file) {
        fprintf(stderr, "Erro: não foi possível abrir o ficheiro de comandos %s\n", commands_file);
        return;
    }

    char* line = NULL;
    size_t len = 0;
    ssize_t read;
    int command_num = 1;

    while ((read = getline(&line, &len, file)) != -1) {
        if (read <= 1) continue; // ignora linhas vazias

        // Remove newline
        line[strcspn(line, "\r\n")] = '\0';

        // Divide comando e argumentos
        char* args[10];
        int argc = parse_csv_line(line, args, 10);
        if (argc == 0) continue;

        int query_number = atoi(args[0]);
        execute_query(query_number, args, airports, aircrafts);

        command_num++;
    }

    free(line);
    fclose(file);
}

// ===============================================
// Carrega todos os dados CSV
// ===============================================
void load_data(const char* csv_directory, const char* commands_file) {
    create_results_directory();

    printf("A carregar aeroportos...\n");
    AIRPORT_HASH airports = load_airports(csv_directory);

    printf("A carregar aeronaves...\n");
    AIRCRAFT_HASH aircrafts = load_aircrafts(csv_directory);

    if (!airports || !aircrafts) {
        fprintf(stderr, "Erro ao carregar aeroportos ou aeronaves.\n");
        free_airport_hash(airports);
        free_aircraft_hash(aircrafts);
        return;
    }

    printf("A processar comandos...\n");
    process_commands(commands_file, airports, aircrafts);

    // Libertar memória
    free_airport_hash(airports);
    free_aircraft_hash(aircrafts);
}

// ===============================================
// main() para testes manuais
// ===============================================
#ifdef TEST_MAIN_PARSER
int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <diretoria_csv> <ficheiro_comandos>\n", argv[0]);
        return 1;
    }

    load_data(argv[1], argv[2]);
    return 0;
}
#endif
