#ifndef QUERY_UTILS_H
#define QUERY_UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

bool is_date_in_range(const char *date, const char *start_date, const char *end_date);
bool extract_date_from_datetime(const char *datetime, char *date_output, size_t output_size);

// Datas/horas
bool datetime_to_time(const char *datetime, time_t *out);
bool date_to_time(const char *date, time_t *out);
bool week_start_sunday(const char *date, char out_date[11]);

#endif