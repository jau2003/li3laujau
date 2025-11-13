#ifndef VALIDATION_H
#define VALIDATION_H

#include <stdbool.h>
#include <time.h>

// Validações para Aeroportos
bool verificaCodigoAeroporto(const char *code);
bool verificaLatitude(const char *latitude);
bool verificaLongitude(const char *longitude);
bool verificaTipoAeroporto(const char *type);

// Validações para Voos
bool verificaFlightId(const char *flight_id);
bool verificaDataHora(const char *datetime);
bool verificaData(const char *date);
bool verificaAno(const char *year);
bool verificaStatus(const char *status);
bool verificaNAouDataHora(const char *field);

// Validações lógicas para Voos
bool verificaOrigemDestinoDiferentes(const char *origin, const char *destination);
bool verificaDataHoraAnterior(const char *datetime1, const char *datetime2);
bool verificaStatusCancelado(const char *status, const char *actual_departure, const char *actual_arrival);
bool verificaStatusDelayed(const char *status, const char *departure, const char *actual_departure,
                           const char *arrival, const char *actual_arrival);

// Validações para Aeronaves
bool verificaIdentificadorAeronave(const char *identifier);
bool verificaCapacidade(const char *capacity);
bool verificaRange(const char *range);

// Funções Auxiliares
bool valida_formato_decimal(const char *valor);
bool is_empty_field(const char *str);
time_t datetime_to_time_t(const char *datetime);
bool is_future_date(const char *datetime);

#endif