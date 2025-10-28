#ifndef VALIDATION_H
#define VALIDATION_H

#include <stdbool.h>

// Validações para Aeroportos
bool verificaCodigoAeroporto(const char* code);
bool verificaLatitude(const char* latitude);
bool verificaLongitude(const char* longitude);
bool verificaTipoAeroporto(const char* type);

// Funções Auxiliares
bool valida_formato_decimal(const char* valor);
bool is_empty_field(const char* str);

#endif