#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
#include <stdbool.h>

char* get_next_csv_field(char** line_ptr);
int parse_csv_line(char* line, char** fields, int max_fields);
bool is_numeric(const char* str);
bool is_alpha(const char* str);

#endif