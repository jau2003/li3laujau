#include "query_utils.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

bool extract_date_from_datetime(const char *datetime, char *date_output, size_t output_size) {
    if (!datetime || !date_output || output_size < 11)
        return false;

    if (strcmp(datetime, "N/A") == 0)
        return false;

    strncpy(date_output, datetime, 10);
    date_output[10] = '\0';

    return true;
}

bool is_date_in_range(const char *date, const char *start_date, const char *end_date) {
    if (!date || !start_date || !end_date)
        return false;

    if (strcmp(date, "N/A") == 0)
        return false;

    char date_only[11];
    if (!extract_date_from_datetime(date, date_only, sizeof(date_only)))
        return false;

    return strcmp(date_only, start_date) >= 0 && strcmp(date_only, end_date) <= 0;
}

bool datetime_to_time(const char *datetime, time_t *out) {
    if (!datetime || !out) return false;
    if (strcmp(datetime, "N/A") == 0) return false;
    struct tm tmv;
    memset(&tmv, 0, sizeof(tmv));
    char *r = strptime(datetime, "%Y-%m-%d %H:%M:%S", &tmv);
    if (!r) return false;
    tmv.tm_isdst = -1;
    *out = mktime(&tmv);
    return (*out != (time_t)-1);
}

bool date_to_time(const char *date, time_t *out) {
    if (!date || !out) return false;
    struct tm tmv;
    memset(&tmv, 0, sizeof(tmv));
    char *r = strptime(date, "%Y-%m-%d", &tmv);
    if (!r) return false;
    tmv.tm_isdst = -1;
    *out = mktime(&tmv);
    return (*out != (time_t)-1);
}

bool week_start_sunday(const char *date, char out_date[11]) {
    if (!date || !out_date) return false;
    time_t t;
    if (!date_to_time(date, &t)) return false;
    struct tm tmv;
    localtime_r(&t, &tmv);
    // tm_wday: 0 Sunday
    int delta = tmv.tm_wday; // days since Sunday
    t -= (time_t)delta * 86400;
    localtime_r(&t, &tmv);
    strftime(out_date, 11, "%Y-%m-%d", &tmv);
    return true;
}