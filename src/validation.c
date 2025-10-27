#include "validation.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <regex.h>

// ======================================================
// Validações para Aeroportos
// ======================================================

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

// ======================================================
// Validações específicas para aeronaves
// ======================================================

bool verificaAnoAeronave(int year) {
    return (year >= 1900 && year <= 2025);
}

bool verificaIdentificadorVoo(const char* id) {
    if (!id || strlen(id) != 7) return false;

    // Estrutura esperada: ccddddd (2 letras + 5 dígitos)
    for (int i = 0; i < 2; i++) {
        if (!isupper((unsigned char)id[i])) return false;
    }
    for (int i = 2; i < 7; i++) {
        if (!isdigit((unsigned char)id[i])) return false;
    }

    return true;
}

bool verificaIdentificadorAeronave(const char* id) {
    // Formato semelhante a "DE-HIN3R" ou "VU-HTSOH"
    if (!id || strlen(id) < 5 || strlen(id) > 10) return false;

    // Deve começar com duas letras maiúsculas
    if (!isupper(id[0]) || !isupper(id[1])) return false;

    // Ter um hífen depois (posição 2)
    if (id[2] != '-') return false;

    // O resto pode ser letras maiúsculas e dígitos
    for (int i = 3; i < (int)strlen(id); i++) {
        if (!isalnum((unsigned char)id[i])) return false;
    }

    return true;
}

// ======================================================
// Funções Auxiliares de Validação
// ======================================================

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