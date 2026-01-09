#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/resource.h>
#include <time.h>

#include "main_parser.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"
#include "query4.h"
#include "query5.h"
#include "query6.h"

#define MAX_Q 6
#define LINE_MAX 4096

typedef struct {
    long total;
    long ok;
    double time_sum;   // seconds
} QStat;

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static int ensure_dir(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return S_ISDIR(st.st_mode) ? 0 : -1;
    }
    return mkdir(path, 0755);
}

static void join_path(char *out, size_t outsz, const char *a, const char *b) {
    size_t la = strlen(a);
    if (la > 0 && a[la - 1] == '/')
        snprintf(out, outsz, "%s%s", a, b);
    else
        snprintf(out, outsz, "%s/%s", a, b);
}

static void normalize_eol(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

static int compare_files_first_diff(const char *got_path, const char *exp_path, long *diff_line) {
    FILE *fg = fopen(got_path, "r");
    FILE *fe = fopen(exp_path, "r");
    if (!fe) return 2; // expected missing
    if (!fg) { fclose(fe); return 1; }

    char lg[LINE_MAX], le[LINE_MAX];
    long line_no = 1;
    for (;;) {
        char *rg = fgets(lg, sizeof(lg), fg);
        char *re = fgets(le, sizeof(le), fe);
        if (!rg && !re) { fclose(fg); fclose(fe); return 0; }
        if (!rg || !re) { *diff_line = line_no; fclose(fg); fclose(fe); return 1; }
        normalize_eol(lg);
        normalize_eol(le);
        if (strcmp(lg, le) != 0) {
            *diff_line = line_no;
            fclose(fg);
            fclose(fe);
            return 1;
        }
        line_no++;
    }
}

static int is_blank_line(const char *s) {
    while (*s) {
        if (!isspace((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

static int parse_command(const char *line_in, int *q_out, int *format_s_out, char *args_out, size_t args_sz) {
    // Supports: "1 ..." or "1S ..." (S colado ao número), com espaços extra.
    while (*line_in && isspace((unsigned char)*line_in)) line_in++;
    if (!*line_in) return 0;

    char qtok[64] = {0};
    int nread = 0;
    if (sscanf(line_in, "%63s %n", qtok, &nread) < 1) return 0;

    int format_s = 0;
    size_t qlen = strlen(qtok);
    if (qlen > 0 && qtok[qlen - 1] == 'S') {
        format_s = 1;
        qtok[qlen - 1] = '\0';
    }

    if (!isdigit((unsigned char)qtok[0])) return 0;
    int q = atoi(qtok);
    if (q < 1 || q > MAX_Q) return 0;

    const char *rest = line_in + nread;
    while (*rest && isspace((unsigned char)*rest)) rest++;
    snprintf(args_out, args_sz, "%s", rest);

    *q_out = q;
    *format_s_out = format_s;
    return 1;
}

static void replace_semicolons_with_equals_in_file(FILE *f) {
    // Converte ';' -> '=' (formato S). Fazemos isto diretamente no ficheiro output.
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    if (size <= 0) return;
    fseek(f, 0, SEEK_SET);

    char *buf = (char *)malloc((size_t)size + 1);
    if (!buf) return;
    if (fread(buf, 1, (size_t)size, f) != (size_t)size) { free(buf); return; }
    buf[size] = '\0';

    for (long i = 0; i < size; i++) if (buf[i] == ';') buf[i] = '=';

    fseek(f, 0, SEEK_SET);
    ftruncate(fileno(f), 0);
    fwrite(buf, 1, (size_t)size, f);
    fflush(f);
    free(buf);
}

static void exec_query_internal(int q, const char *args,
                               AIRPORT_HASH *airports,
                               AIRCRAFT_HASH *aircrafts,
                               FLIGHT_LIST *flights,
                               PASSENGER_HASH *passengers,
                               RESERVATION_LIST *reservations) {
    switch (q) {
        case 1: {
            char code[256] = {0};
            if (sscanf(args, "%255s", code) == 1)
                query1_exec(code, airports, flights, reservations);
            else
                printf("\n");
            break;
        }
        case 2: {
            int n = 0;
            char manufacturer[256] = {0};
            int parsed = sscanf(args, "%d %255[^\n]", &n, manufacturer);
            if (parsed >= 1) {
                char *trim = manufacturer;
                while (*trim == ' ') trim++;
                if (parsed < 2 || *trim == '\0')
                    query2_exec(n, NULL, aircrafts, flights);
                else
                    query2_exec(n, trim, aircrafts, flights);
            } else {
                printf("\n");
            }
            break;
        }
        case 3: {
            char start[11] = {0}, end[11] = {0};
            if (sscanf(args, "%10s %10s", start, end) == 2)
                query3_exec(start, end, airports, flights);
            else
                printf("\n");
            break;
        }
        case 4: {
            char start[11] = {0}, end[11] = {0};
            if (sscanf(args, "%10s %10s", start, end) == 2)
                query4_exec(start, end, passengers, reservations, flights);
            else
                printf("\n");
            break;
        }
        case 5: {
            int n = 0;
            if (sscanf(args, "%d", &n) == 1)
                query5_exec(n, flights);
            else
                printf("\n");
            break;
        }
        case 6: {
            char nat[256] = {0};
            if (sscanf(args, "%255s", nat) == 1)
                query6_exec(nat, passengers, reservations, flights);
            else
                printf("\n");
            break;
        }
        default:
            printf("\n");
            break;
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Uso: %s <dataset_dir> <input.txt> <resultados-esperados_dir>\n", argv[0]);
        return 1;
    }

    const char *dataset_dir = argv[1];
    const char *input_path = argv[2];
    const char *expected_dir = argv[3];

    if (ensure_dir("resultados") != 0) {
        perror("mkdir resultados");
        return 1;
    }

    // Carregar dados 1x (evita overhead por teste)
    AIRPORT_HASH *airports = load_airports(dataset_dir);
    if (!airports) { fprintf(stderr, "Erro: load_airports falhou\n"); return 1; }
    AIRCRAFT_HASH *aircrafts = load_aircrafts(dataset_dir);
    if (!aircrafts) { fprintf(stderr, "Erro: load_aircrafts falhou\n"); free_airport_hash(airports); return 1; }
    FLIGHT_LIST *flights = load_flights(dataset_dir, aircrafts);
    if (!flights) {
        fprintf(stderr, "Erro: load_flights falhou\n");
        free_airport_hash(airports); free_aircraft_hash(aircrafts);
        return 1;
    }
    PASSENGER_HASH *passengers = load_passengers(dataset_dir);
    if (!passengers) {
        fprintf(stderr, "Erro: load_passengers falhou\n");
        free_airport_hash(airports); free_aircraft_hash(aircrafts); free_flight_list(flights);
        return 1;
    }
    RESERVATION_LIST *reservations = load_reservations(dataset_dir, flights, passengers);
    if (!reservations) {
        fprintf(stderr, "Erro: load_reservations falhou\n");
        free_airport_hash(airports); free_aircraft_hash(aircrafts); free_flight_list(flights); free_passenger_hash(passengers);
        return 1;
    }

    FILE *fin = fopen(input_path, "r");
    if (!fin) {
        perror("fopen input");
        free_airport_hash(airports); free_aircraft_hash(aircrafts); free_flight_list(flights);
        free_passenger_hash(passengers); free_reservation_list(reservations);
        return 1;
    }

    QStat stats[MAX_Q + 1];
    memset(stats, 0, sizeof(stats));

    char line[LINE_MAX];
    long cmd_index = 0;

    double t_program0 = now_sec();
    double time_sum_all = 0.0;

    while (fgets(line, sizeof(line), fin)) {
        if (is_blank_line(line)) continue;
        cmd_index++;

        int q = 0, format_s = 0;
        char args[LINE_MAX] = {0};
        if (!parse_command(line, &q, &format_s, args, sizeof(args))) {
            fprintf(stderr, "Aviso: comando inválido na linha %ld: %s", cmd_index, line);
            continue;
        }

        stats[q].total++;

        char out_name[256];
        snprintf(out_name, sizeof(out_name), "command%ld_output.txt", cmd_index);
        char out_path[1024];
        join_path(out_path, sizeof(out_path), "resultados", out_name);

        FILE *fout = fopen(out_path, "w+");
        if (!fout) {
            perror("fopen output");
            continue;
        }

        fflush(stdout);
        int stdout_backup = dup(fileno(stdout));
        dup2(fileno(fout), fileno(stdout));

        double t0 = now_sec();
        exec_query_internal(q, args, airports, aircrafts, flights, passengers, reservations);
        double t1 = now_sec();

        fflush(stdout);
        dup2(stdout_backup, fileno(stdout));
        close(stdout_backup);

        double elapsed = t1 - t0;
        stats[q].time_sum += elapsed;
        time_sum_all += elapsed;

        if (format_s) {
            replace_semicolons_with_equals_in_file(fout);
        }
        fclose(fout);

        char exp_path[1024];
        join_path(exp_path, sizeof(exp_path), expected_dir, out_name);

        long diff_line = -1;
        int cmp = compare_files_first_diff(out_path, exp_path, &diff_line);
        if (cmp == 0) {
            stats[q].ok++;
        } else if (cmp == 2) {
            fprintf(stderr, "Q%d: teste %ld: esperado em falta: %s\n", q, cmd_index, exp_path);
        } else {
            fprintf(stderr, "Q%d: discrepância na query %ld: linha %ld (%s)\n", q, cmd_index, diff_line, out_name);
        }
    }

    fclose(fin);

    double t_program1 = now_sec();
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);

    long total_ok = 0, total_tests = 0;
    printf("=== Resultados do programa-testes ===\n");
    for (int q = 1; q <= MAX_Q; q++) {
        if (stats[q].total == 0) continue;
        total_ok += stats[q].ok;
        total_tests += stats[q].total;
        double avg_ms = (stats[q].time_sum / (double)stats[q].total) * 1000.0;
        printf("Q%d: %ld de %ld testes ok | tempo médio: %.3f ms\n",
               q, stats[q].ok, stats[q].total, avg_ms);
    }
    printf("\nTotal: %ld de %ld testes ok\n", total_ok, total_tests);
    printf("Memória utilizada (ru_maxrss): %ld KB\n", (long)ru.ru_maxrss);
    printf("Tempo total (somatório execuções de queries): %.3f s\n", time_sum_all);
    printf("Tempo geral do programa: %.3f s\n", (t_program1 - t_program0));

    free_airport_hash(airports);
    free_aircraft_hash(aircrafts);
    free_flight_list(flights);
    free_passenger_hash(passengers);
    free_reservation_list(reservations);

    return 0;
}
