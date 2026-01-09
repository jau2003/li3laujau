#include "validation.h"
#include "parser.h"
#include "aircraft.h"
#include "airport.h"
#include "flight.h"
#include "passenger.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <regex.h>
#include <time.h>

// ===== VALIDAÇÕES AEROPORTOS =====

bool verificaCodigoAeroporto(const char *code) {
    if (!code || strlen(code) != AIRPORT_CODE_LENGTH)
        return false;
    for (int i = 0; i < AIRPORT_CODE_LENGTH; i++)
        if (!isupper((unsigned char)code[i]))
            return false;
    return true;
}

bool verificaLatitude(const char *latitude) {
    if (!latitude || !valida_formato_decimal(latitude))
        return false;
    double val = atof(latitude);
    return (val >= -90.0 && val <= 90.0);
}

bool verificaLongitude(const char *longitude) {
    if (!longitude || !valida_formato_decimal(longitude))
        return false;
    double val = atof(longitude);
    return (val >= -180.0 && val <= 180.0);
}

bool verificaTipoAeroporto(const char *type) {
    if (!type) return false;
    const char *tipos_validos[] = {
        "small_airport", "medium_airport", "large_airport",
        "heliport", "seaplane_base", NULL
    };
    for (int i = 0; tipos_validos[i] != NULL; i++)
        if (strcmp(type, tipos_validos[i]) == 0)
            return true;
    return false;
}

// ===== VALIDAÇÕES VOOS =====

bool verificaFlightId(const char *flight_id) {
    if (!flight_id || strlen(flight_id) != FLIGHT_ID_LENGTH)
        return false;
    if (!isupper((unsigned char)flight_id[0]) || !isupper((unsigned char)flight_id[1]))
        return false;
    for (int i = 2; i < FLIGHT_ID_LENGTH; i++)
        if (!isdigit((unsigned char)flight_id[i]))
            return false;
    return true;
}

bool verificaData(const char *date) {
    if (!date) return false;
    regex_t regex;
    int ret = regcomp(&regex, "^[0-9]{4}-[0-9]{2}-[0-9]{2}$", REG_EXTENDED);
    if (ret != 0) return false;
    ret = regexec(&regex, date, 0, NULL, 0);
    regfree(&regex);
    if (ret != 0) return false;

    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3)
        return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;
    if (year < MIN_YEAR || year > MAX_YEAR) return false;
    return true;
}

bool verificaDataHora(const char *datetime) {
    if (!datetime) return false;
    regex_t regex;
    int ret = regcomp(&regex, "^[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}$", REG_EXTENDED);
    if (ret != 0) return false;
    ret = regexec(&regex, datetime, 0, NULL, 0);
    regfree(&regex);
    if (ret != 0) return false;

    int year, month, day, hour, minute;
    if (sscanf(datetime, "%d-%d-%d %d:%d", &year, &month, &day, &hour, &minute) != 5)
        return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;
    if (year < MIN_YEAR || year > MAX_YEAR) return false;
    if (hour < 0 || hour > 23) return false;
    if (minute < 0 || minute > 59) return false;
    return true;
}

bool verificaAno(const char *year) {
    if (!year || strlen(year) != 4) return false;
    for (int i = 0; i < 4; i++)
        if (!isdigit((unsigned char)year[i]))
            return false;
    int y = atoi(year);
    return (y >= MIN_YEAR && y <= MAX_YEAR);
}

bool verificaStatus(const char *status) {
    if (!status) return false;
    return (strcmp(status, "On Time") == 0 ||
            strcmp(status, "Delayed") == 0 ||
            strcmp(status, "Cancelled") == 0);
}

bool verificaNAouDataHora(const char *field) {
    if (!field) return false;
    if (strcmp(field, "N/A") == 0) return true;
    return verificaDataHora(field);
}

// ===== VALIDAÇÕES LÓGICAS =====

bool verificaOrigemDestinoDiferentes(const char *origin, const char *destination) {
    if (!origin || !destination) return false;
    return strcmp(origin, destination) != 0;
}

time_t datetime_to_time_t(const char *datetime) {
    if (!datetime || strcmp(datetime, "N/A") == 0) return 0;
    struct tm tm = {0};
    if (sscanf(datetime, "%d-%d-%d %d:%d",
               &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
               &tm.tm_hour, &tm.tm_min) != 5)
        return 0;
    tm.tm_year -= 1900;
    tm.tm_mon -= 1;
    return mktime(&tm);
}

bool verificaDataHoraAnterior(const char *datetime1, const char *datetime2) {
    if (!datetime1 || !datetime2) return false;
    if (strcmp(datetime1, "N/A") == 0 || strcmp(datetime2, "N/A") == 0)
        return true;
    time_t t1 = datetime_to_time_t(datetime1);
    time_t t2 = datetime_to_time_t(datetime2);
    if (t1 == 0 || t2 == 0) return true;
    return t2 >= t1;
}

bool verificaStatusCancelado(const char *status, const char *actual_departure, const char *actual_arrival) {
    if (!status) return false;
    if (strcmp(status, "Cancelled") == 0)
        return (actual_departure && strcmp(actual_departure, "N/A") == 0 &&
                actual_arrival && strcmp(actual_arrival, "N/A") == 0);
    return true;
}

bool verificaStatusDelayed(const char *status, const char *departure, const char *actual_departure,
                           const char *arrival, const char *actual_arrival) {
    if (!status) return false;
    if (strcmp(status, "Delayed") == 0) {
        if (!actual_departure || !actual_arrival ||
            strcmp(actual_departure, "N/A") == 0 ||
            strcmp(actual_arrival, "N/A") == 0)
            return false;
        if (!verificaDataHoraAnterior(departure, actual_departure))
            return false;
        if (!verificaDataHoraAnterior(arrival, actual_arrival))
            return false;
    }
    return true;
}

bool is_future_date(const char *datetime) {
    if (!datetime || !verificaDataHora(datetime)) return false;
    time_t input_time = datetime_to_time_t(datetime);
    time_t current_time = time(NULL);
    return input_time > current_time;
}

// ===== VALIDAÇÕES AERONAVES =====

bool verificaIdentificadorAeronave(const char *identifier) {
    if (!identifier) return false;
    size_t len = strlen(identifier);
    if (len < AIRCRAFT_ID_MIN_LENGTH) return false;
    const char *hyphen = strchr(identifier, '-');
    if (!hyphen) return false;
    return true;
}

bool verificaCapacidade(const char *capacity) {
    if (!capacity || is_empty_field(capacity)) return false;
    for (size_t i = 0; i < strlen(capacity); i++)
        if (!isdigit((unsigned char)capacity[i]))
            return false;
    int cap = atoi(capacity);
    return cap > 0 && cap <= AIRCRAFT_CAPACITY_MAX;
}

bool verificaRange(const char *range) {
    if (!range || is_empty_field(range)) return false;
    for (size_t i = 0; i < strlen(range); i++)
        if (!isdigit((unsigned char)range[i]))
            return false;
    int r = atoi(range);
    return r > 0 && r <= AIRCRAFT_RANGE_MAX;
}

// ===== VALIDAÇÕES DE LINHA COMPLETA =====

bool valida_aircraft_linha(char **fields, int field_count) {
    if (field_count != 6) return false;
    if (!verificaIdentificadorAeronave(fields[0])) return false;
    if (is_empty_field(fields[1])) return false;
    if (is_empty_field(fields[2])) return false;
    if (!verificaAno(fields[3])) return false;
    if (!verificaCapacidade(fields[4])) return false;
    if (!verificaRange(fields[5])) return false;
    return true;
}

bool valida_airport_linha(char **fields, int field_count) {
    if (field_count != 8) return false;
    if (!verificaCodigoAeroporto(fields[0])) return false;
    if (is_empty_field(fields[1])) return false;
    if (is_empty_field(fields[2])) return false;
    if (is_empty_field(fields[3])) return false;
    if (!verificaLatitude(fields[4])) return false;
    if (!verificaLongitude(fields[5])) return false;
    if (is_empty_field(fields[6])) return false;
    if (!verificaTipoAeroporto(fields[7])) return false;
    return true;
}

bool valida_flight_linha(char **fields, int field_count, AIRCRAFT_HASH *aircrafts) {
    if (field_count != 12) return false;
    
    // Validações sintáticas
    if (!verificaFlightId(fields[0])) return false;
    if (!verificaDataHora(fields[1])) return false;
    if (is_future_date(fields[1])) return false;
    if (!verificaNAouDataHora(fields[2])) return false;
    if (!verificaDataHora(fields[3])) return false;
    if (!verificaNAouDataHora(fields[4])) return false;
    if (is_empty_field(fields[5])) return false;
    if (!verificaStatus(fields[6])) return false;
    if (!verificaCodigoAeroporto(fields[7])) return false;
    if (!verificaCodigoAeroporto(fields[8])) return false;
    if (is_empty_field(fields[9])) return false;
    if (is_empty_field(fields[10])) return false;
    
    // Validações lógicas
    if (!verificaOrigemDestinoDiferentes(fields[7], fields[8])) return false;
    if (!verificaDataHoraAnterior(fields[1], fields[3])) return false;
    if (strcmp(fields[2], "N/A") != 0 && strcmp(fields[4], "N/A") != 0)
        if (!verificaDataHoraAnterior(fields[2], fields[4]))
            return false;
    if (!verificaStatusCancelado(fields[6], fields[2], fields[4])) return false;
    if (!verificaStatusDelayed(fields[6], fields[1], fields[2], fields[3], fields[4])) return false;
    
    // Verifica se aeronave existe
    if (aircrafts) {
        AIRCRAFT *aircraft = find_aircraft_by_id(fields[9], aircrafts);
        if (!aircraft) return false;
    }
    
    return true;
}

// ===== AUXILIARES =====

bool valida_formato_decimal(const char *valor) {
    if (!valor || strlen(valor) == 0) return false;
    regex_t regex;
    int ret = regcomp(&regex, "^-?[0-9]{1,3}(\\.[0-9]{1,8})?$", REG_EXTENDED);
    if (ret != 0) return false;
    ret = regexec(&regex, valor, 0, NULL, 0);
    regfree(&regex);
    return (ret == 0);
}

// ===========================
// Passageiros e Reservas (Fase 2)
// ===========================

static bool verificaDocumentNumber(const char *doc) {
    if (!doc || strlen(doc) != 9) return false;
    for (int i = 0; i < 9; i++) if (!isdigit((unsigned char)doc[i])) return false;
    return true;
}

static bool verificaReservationId(const char *id) {
    if (!id || strlen(id) != 10) return false;
    if (id[0] != 'R') return false;
    for (int i = 1; i < 10; i++) if (!isdigit((unsigned char)id[i])) return false;
    return true;
}

static bool verificaGender(const char *g) {
    return g && (strcmp(g, "M") == 0 || strcmp(g, "F") == 0 || strcmp(g, "O") == 0);
}

static bool verificaBoolField(const char *b) {
    return b && (strcmp(b, "true") == 0 || strcmp(b, "false") == 0);
}

// Email conforme enunciado: [a-z0-9.]+@[a-z]+\.[a-z]{2,3}
static bool verificaEmailFase2(const char *email) {
    if (!email) return false;
    regex_t regex;
    const char *pattern = "^[a-z0-9.]+@[a-z]+\\.[a-z]{2,3}$";
    if (regcomp(&regex, pattern, REG_EXTENDED | REG_NOSUB) != 0) return false;
    int ok = (regexec(&regex, email, 0, NULL, 0) == 0);
    regfree(&regex);
    return ok;
}

static bool verificaListaCSV(const char *s) {
    if (!s) return false;
    size_t n = strlen(s);
    return (n >= 2 && s[0] == '[' && s[n - 1] == ']');
}

bool valida_passenger_linha(char **fields, int field_count) {
    if (!fields || field_count != 10) return false;
    if (!verificaDocumentNumber(fields[0])) return false;
    if (!verificaData(fields[3])) return false;
    if (!verificaGender(fields[5])) return false;
    if (!verificaEmailFase2(fields[6])) return false;
    return true;
}

// Validação lógica/sintática de reservas: 1 ou 2 voos existentes; passageiro existente; ligação se 2 voos.
bool valida_reservation_linha(char **fields, int field_count, FLIGHT_LIST *flights, PASSENGER_HASH *passengers) {
    if (!fields || field_count != 8) return false;
    if (!verificaReservationId(fields[0])) return false;
    if (!verificaListaCSV(fields[1])) return false;
    if (!verificaDocumentNumber(fields[2])) return false;
    if (!verificaBoolField(fields[5]) || !verificaBoolField(fields[6])) return false;

    // price: aceita strtod (não vazio)
    if (!fields[4] || is_empty_field(fields[4])) return false;
    char *endptr = NULL;
    strtod(fields[4], &endptr);
    if (!endptr || (*endptr != '\0' && *endptr != '\n')) return false;

    if (!passengers || !find_passenger_by_doc(fields[2], passengers)) return false;

    // parse ids
    const char *s = fields[1];
    size_t n = strlen(s);
    char *inner = strndup(s + 1, n - 2);
    if (!inner) return false;

    char *ids[2] = {0};
    int count = 0;
    char *saveptr = NULL;
    for (char *tok = strtok_r(inner, ",", &saveptr); tok && count < 2; tok = strtok_r(NULL, ",", &saveptr)) {
        while (*tok && isspace((unsigned char)*tok)) tok++;
        char *end = tok + strlen(tok);
        while (end > tok && isspace((unsigned char)end[-1])) end--;
        *end = '\0';
        if (*tok) ids[count++] = tok;
    }

    bool ok = true;
    if (count < 1 || count > 2) ok = false;
    else {
        FLIGHT *f1 = find_flight_by_id(flights, ids[0]);
        if (!f1) ok = false;
        if (ok && count == 2) {
            FLIGHT *f2 = find_flight_by_id(flights, ids[1]);
            if (!f2) ok = false;
            else {
                const char *d1 = get_flight_destination(f1);
                const char *o2 = get_flight_origin(f2);
                if (!d1 || !o2 || strcmp(d1, o2) != 0) ok = false;
            }
        }
    }

    free(inner);
    return ok;
}

bool is_empty_field(const char *str) {
    if (!str) return true;
    while (*str) {
        if (!isspace((unsigned char)*str))
            return false;
        str++;
    }
    return true;
}