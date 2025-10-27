#ifndef PARSER_H
#define PARSER_H

char* get_next_csv_field(char** line_ptr);

int parse_csv_line(char* line, char** fields, int max_fields);

#endif