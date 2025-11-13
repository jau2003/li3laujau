#include "validation.h"
#include "parser.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <regex.h>
#include <time.h>

// ============= VALIDAÇÕES AEROPORTOS =============

bool verificaCodigoAeroporto(const char *code)
{
    if (!code || strlen(code) != 3)
    {
        return false;
    }
    for (int i = 0; i < 3; i++)
    {
        if (!isupper((unsigned char)code[i]))
        {
            return false;
        }
    }
    return true;
}

bool verificaLatitude(const char *latitude)
{
    if (!latitude || !valida_formato_decimal(latitude))
    {
        return false;
    }
    double val = atof(latitude);
    return (val >= -90.0 && val <= 90.0);
}

bool verificaLongitude(const char *longitude)
{
    if (!longitude || !valida_formato_decimal(longitude))
    {
        return false;
    }
    double val = atof(longitude);
    return (val >= -180.0 && val <= 180.0);
}

bool verificaTipoAeroporto(const char *type)
{
    if (!type)
        return false;
    const char *tipos_validos[] = {
        "small_airport",
        "medium_airport",
        "large_airport",
        "heliport",
        "seaplane_base",
        NULL};
    for (int i = 0; tipos_validos[i] != NULL; i++)
    {
        if (strcmp(type, tipos_validos[i]) == 0)
        {
            return true;
        }
    }
    return false;
}

// ============= VALIDAÇÕES VOOS =============

bool verificaFlightId(const char *flight_id)
{
    if (!flight_id || strlen(flight_id) != 7)
    {
        return false;
    }

    // Primeiros 2 caracteres devem ser letras maiúsculas
    if (!isupper((unsigned char)flight_id[0]) || !isupper((unsigned char)flight_id[1]))
    {
        return false;
    }

    // Últimos 5 caracteres devem ser dígitos
    for (int i = 2; i < 7; i++)
    {
        if (!isdigit((unsigned char)flight_id[i]))
        {
            return false;
        }
    }

    return true;
}

bool verificaData(const char *date)
{
    if (!date)
        return false;

    regex_t regex;
    int ret = regcomp(&regex, "^[0-9]{4}-[0-9]{2}-[0-9]{2}$", REG_EXTENDED);
    if (ret != 0)
        return false;

    ret = regexec(&regex, date, 0, NULL, 0);
    regfree(&regex);

    if (ret != 0)
        return false;

    // Validar valores de mês e dia
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3)
    {
        return false;
    }

    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    if (year < 1900 || year > 9999)
        return false;

    return true;
}

bool verificaDataHora(const char *datetime)
{
    if (!datetime)
        return false;

    regex_t regex;
    int ret = regcomp(&regex, "^[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}$", REG_EXTENDED);
    if (ret != 0)
        return false;

    ret = regexec(&regex, datetime, 0, NULL, 0);
    regfree(&regex);

    if (ret != 0)
        return false;

    // Validar valores
    int year, month, day, hour, minute;
    if (sscanf(datetime, "%d-%d-%d %d:%d", &year, &month, &day, &hour, &minute) != 5)
    {
        return false;
    }

    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    if (year < 1900 || year > 9999)
        return false;
    if (hour < 0 || hour > 23)
        return false;
    if (minute < 0 || minute > 59)
        return false;

    return true;
}

bool verificaAno(const char *year)
{
    if (!year || strlen(year) != 4)
        return false;

    for (int i = 0; i < 4; i++)
    {
        if (!isdigit((unsigned char)year[i]))
        {
            return false;
        }
    }

    int y = atoi(year);
    return (y >= 1900 && y <= 9999);
}

bool verificaStatus(const char *status)
{
    if (!status)
        return false;
    return (strcmp(status, "On Time") == 0 ||
            strcmp(status, "Delayed") == 0 ||
            strcmp(status, "Cancelled") == 0);
}

bool verificaNAouDataHora(const char *field)
{
    if (!field)
        return false;
    if (strcmp(field, "N/A") == 0)
        return true;
    return verificaDataHora(field);
}

// ============= VALIDAÇÕES LÓGICAS VOOS =============

bool verificaOrigemDestinoDiferentes(const char *origin, const char *destination)
{
    if (!origin || !destination)
        return false;
    return strcmp(origin, destination) != 0;
}

time_t datetime_to_time_t(const char *datetime)
{
    if (!datetime || strcmp(datetime, "N/A") == 0)
        return 0;

    struct tm tm = {0};
    if (sscanf(datetime, "%d-%d-%d %d:%d",
               &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
               &tm.tm_hour, &tm.tm_min) != 5)
    {
        return 0;
    }

    tm.tm_year -= 1900;
    tm.tm_mon -= 1;

    return mktime(&tm);
}

bool verificaDataHoraAnterior(const char *datetime1, const char *datetime2)
{
    if (!datetime1 || !datetime2)
        return false;
    if (strcmp(datetime1, "N/A") == 0 || strcmp(datetime2, "N/A") == 0)
    {
        return true; // Se algum é N/A, não podemos validar
    }

    time_t t1 = datetime_to_time_t(datetime1);
    time_t t2 = datetime_to_time_t(datetime2);

    if (t1 == 0 || t2 == 0)
        return true;

    return t2 >= t1; // datetime2 deve ser >= datetime1
}

bool verificaStatusCancelado(const char *status, const char *actual_departure, const char *actual_arrival)
{
    if (!status)
        return false;

    if (strcmp(status, "Cancelled") == 0)
    {
        return (actual_departure && strcmp(actual_departure, "N/A") == 0 &&
                actual_arrival && strcmp(actual_arrival, "N/A") == 0);
    }

    return true;
}

bool verificaStatusDelayed(const char *status, const char *departure, const char *actual_departure,
                           const char *arrival, const char *actual_arrival)
{
    if (!status)
        return false;

    if (strcmp(status, "Delayed") == 0)
    {
        if (!actual_departure || !actual_arrival ||
            strcmp(actual_departure, "N/A") == 0 ||
            strcmp(actual_arrival, "N/A") == 0)
        {
            return false;
        }

        // actual_departure não pode ser anterior a departure
        if (!verificaDataHoraAnterior(departure, actual_departure))
        {
            return false;
        }

        // actual_arrival não pode ser anterior a arrival
        if (!verificaDataHoraAnterior(arrival, actual_arrival))
        {
            return false;
        }
    }

    return true;
}

bool is_future_date(const char *datetime)
{
    if (!datetime || !verificaDataHora(datetime))
        return false;

    time_t input_time = datetime_to_time_t(datetime);
    time_t current_time = time(NULL);

    return input_time > current_time;
}

// ============= VALIDAÇÕES AERONAVES =============

bool verificaIdentificadorAeronave(const char *identifier)
{
    if (!identifier)
        return false;

    // Formato esperado: XX-XXXXX (2 letras, hífen, 5 caracteres alfanuméricos)
    // Baseado nos exemplos: "EI-6OVK3", "CA-3WDOZ"

    size_t len = strlen(identifier);
    if (len < 3)
        return false;

    // Verifica se tem pelo menos um hífen
    const char *hyphen = strchr(identifier, '-');
    if (!hyphen)
        return false;

    return true;
}

bool verificaCapacidade(const char *capacity)
{
    if (!capacity || is_empty_field(capacity))
        return false;

    // Verifica se é um número positivo
    for (size_t i = 0; i < strlen(capacity); i++)
    {
        if (!isdigit((unsigned char)capacity[i]))
        {
            return false;
        }
    }

    int cap = atoi(capacity);
    return cap > 0 && cap <= 1000; // Limite razoável
}

bool verificaRange(const char *range)
{
    if (!range || is_empty_field(range))
        return false;

    // Verifica se é um número positivo
    for (size_t i = 0; i < strlen(range); i++)
    {
        if (!isdigit((unsigned char)range[i]))
        {
            return false;
        }
    }

    int r = atoi(range);
    return r > 0 && r <= 20000; // Limite razoável para alcance em km
}

// ============= FUNÇÕES AUXILIARES =============

bool valida_formato_decimal(const char *valor)
{
    if (!valor || strlen(valor) == 0)
        return false;

    regex_t regex;
    int ret;

    ret = regcomp(&regex, "^-?[0-9]{1,3}(\\.[0-9]{1,8})?$", REG_EXTENDED);
    if (ret != 0)
        return false;

    ret = regexec(&regex, valor, 0, NULL, 0);
    regfree(&regex);

    return (ret == 0);
}

bool is_empty_field(const char *str)
{
    if (!str)
        return true;

    while (*str)
    {
        if (!isspace((unsigned char)*str))
        {
            return false;
        }
        str++;
    }

    return true;
}