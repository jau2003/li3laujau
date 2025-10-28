#include "validation.h"
#include "parser.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <regex.h>

bool verificaCodigoAeroporto(const char* code) {
    if (!code || strlen(code) != 3) {
        return false;
    }
    
    for (int i = 0; i < 3; i++) {
        if (!isupper((unsigned char)code[i])) {
            return false;
        }
    }
    
    return true;
}

bool verificaLatitude(const char* latitude) {
    if (!latitude || !valida_formato_decimal(latitude)) {
        return false;
    }
    
    double val = atof(latitude);
    return (val >= -90.0 && val <= 90.0);
}

bool verificaLongitude(const char* longitude) {
    if (!longitude || !valida_formato_decimal(longitude)) {
        return false;
    }
    
    double val = atof(longitude);
    return (val >= -180.0 && val <= 180.0);
}

bool verificaTipoAeroporto(const char* type) {
    if (!type) return false;
    
    const char* tipos_validos[] = {
        "small_airport",
        "medium_airport",
        "large_airport",
        "heliport",
        "seaplane_base",
        NULL
    };
    
    for (int i = 0; tipos_validos[i] != NULL; i++) {
        if (strcmp(type, tipos_validos[i]) == 0) {
            return true;
        }
    }
    
    return false;
}

bool valida_formato_decimal(const char* valor) {
    if (!valor || strlen(valor) == 0) return false;
    
    regex_t regex;
    int ret;
    
    ret = regcomp(&regex, "^-?[0-9]{1,3}(\\.[0-9]{1,8})?$", REG_EXTENDED);
    if (ret != 0) return false;

    ret = regexec(&regex, valor, 0, NULL, 0);
    regfree(&regex);
    
    return (ret == 0);
}

bool is_empty_field(const char* str) {
    if (!str) return true;
    
    while (*str) {
        if (!isspace((unsigned char)*str)) {
            return false;
        }
        str++;
    }
    
    return true;
}