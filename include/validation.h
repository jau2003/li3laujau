#ifndef VALIDATION_H
#define VALIDATION_H

#include <stdbool.h>

// ======================================================
// Validações para Aeroportos
// ======================================================

bool verificaCodigoAeroporto(const char* code);
bool verificaLatitude(const char* latitude);
bool verificaLongitude(const char* longitude);
bool verificaTipoAeroporto(const char* type);

// ======================================================
// Validações para Aeronaves
// ======================================================
bool verificaAnoAeronave(int year);
bool verificaIdentificadorVoo(const char* id);
bool verificaIdentificadorAeronave(const char* id);

// ======================================================
// Funções Auxiliares de Validação
// ======================================================

bool valida_formato_decimal(const char* valor);
bool is_empty_field(const char* str);
bool is_numeric(const char* str);


#endif