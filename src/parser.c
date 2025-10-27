#include "parser.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <regex.h>

/**
 * Parser CSV simplificado que lida com campos entre aspas
 * 
 * Funcionalidade:
 * - Remove aspas automaticamente de campos delimitados por aspas
 * - Lida com campos sem aspas
 * - Ignora espaços iniciais
 * - Suporta vírgula como delimitador
 * 
 * A função modifica a string original e avança o ponteiro line_ptr
 * para o próximo campo.
 */
char* get_next_csv_field(char** line_ptr) {
    if (!line_ptr || !*line_ptr) return NULL;
    
    char* start = *line_ptr;
    char* p = start;
    
    // Ignorar espaços iniciais
    while (*p == ' ') p++;
    
    // Se começa com aspas
    if (*p == '"') {
        p++; // pular a aspa inicial
        start = p;
        
        // Procurar a aspa de fechamento
        while (*p && *p != '"') p++;
        
        if (*p == '"') {
            *p = '\0'; // terminar a string
            p++; // pular a aspa final
            
            // Pular a vírgula após o campo
            if (*p == ',') p++;
            
            *line_ptr = p;
            return start;
        }
    } else {
        // Campo sem aspas - procurar a vírgula ou fim de linha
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

/**
 * Parseia uma linha CSV completa e retorna um array de campos
 */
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
