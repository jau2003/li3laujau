#ifndef VALIDATION_H
#define VALIDATION_H

#include <stdbool.h>
#include <time.h>

// Forward declaration
typedef struct aircraft_hash AIRCRAFT_HASH;
typedef struct passenger_hash PASSENGER_HASH;
typedef struct flight_list FLIGHT_LIST;

// Constantes
#define MIN_YEAR 1900
#define MAX_YEAR 9999

// Validações Aeroportos
bool verificaCodigoAeroporto(const char *code);
bool verificaLatitude(const char *latitude);
bool verificaLongitude(const char *longitude);
bool verificaTipoAeroporto(const char *type);

// Validações Voos
bool verificaFlightId(const char *flight_id);
bool verificaDataHora(const char *datetime);
bool verificaData(const char *date);
bool verificaAno(const char *year);
bool verificaStatus(const char *status);
bool verificaNAouDataHora(const char *field);

// Validações Aeronaves
bool verificaIdentificadorAeronave(const char *identifier);
bool verificaCapacidade(const char *capacity);
bool verificaRange(const char *range);

// Validações Lógicas
bool verificaOrigemDestinoDiferentes(const char *origin, const char *destination);
bool verificaDataHoraAnterior(const char *datetime1, const char *datetime2);
bool verificaStatusCancelado(const char *status, const char *actual_departure, const char *actual_arrival);
bool verificaStatusDelayed(const char *status, const char *departure, const char *actual_departure,
                           const char *arrival, const char *actual_arrival);

// Validações de Linha Completa
bool valida_aircraft_linha(char **fields, int field_count);
bool valida_airport_linha(char **fields, int field_count);
bool valida_flight_linha(char **fields, int field_count, AIRCRAFT_HASH *aircrafts);
bool valida_passenger_linha(char **fields, int field_count);
bool valida_reservation_linha(char **fields, int field_count, FLIGHT_LIST *flights, PASSENGER_HASH *passengers);

// Validações Passageiros/Reservas (sintáticas)
bool verificaDocumentNumber(const char *doc);
bool verificaReservationId(const char *rid);
bool verificaGender(const char *gender);
bool verificaEmail(const char *email);
bool verificaBooleanTF(const char *b);
bool verificaListaCSV(const char *list_field);

// Auxiliares
bool valida_formato_decimal(const char *valor);
bool is_empty_field(const char *str);
time_t datetime_to_time_t(const char *datetime);
bool is_future_date(const char *datetime);

#endif