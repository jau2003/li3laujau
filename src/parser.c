#include "parser.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char* get_next_csv_field(char** line_ptr) {
    if (!line_ptr || !*line_ptr) return NULL;
    
    char* start = *line_ptr;
    char* p = start;
    
    while (*p == ' ') p++;
    
    if (*p == '"') {
        p++;
        start = p;
        while (*p && *p != '"') p++;
        if (*p == '"') {
            *p = '\0';
            p++;
            if (*p == ',') p++;
            *line_ptr = p;
            return start;
        }
    } else {
        start = p;
        while (*p && *p != ',' && *p != '\n' && *p != '\r') p++;
        if (*p) {
            char sep = *p;
            *p = '\0';
            *line_ptr = (sep == ',') ? p + 1 : NULL;
        } else {
            *line_ptr = NULL;
        }
        return start;
    }
    return NULL;
}

int parse_csv_line(char* line, char** fields, int max_fields) {
    if (!line || !fields || max_fields <= 0) return 0;
    char* line_ptr = line;
    int count = 0;
    while (count < max_fields) {
        char* field = get_next_csv_field(&line_ptr);
        if (!field) break;
        fields[count++] = field;
    }
    return count;
}

bool is_numeric(const char* str) {
    if (!str || *str == '\0') return false;
    while (*str) {
        if (!isdigit((unsigned char)*str)) return false;
        str++;
    }
    return true;
}

bool is_alpha(const char* str) {
    if (!str || *str == '\0') return false;
    while (*str) {
        if (!isalpha((unsigned char)*str)) return false;
        str++;
    }
    return true;
}