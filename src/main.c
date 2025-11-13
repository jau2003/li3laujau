#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "sys/stat.h"
#include "unistd.h"
#include "main.h"
#include "main_parser.h"

int main(int argc, char* argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <diretório_dos_csv> <ficheiro_de_comandos>\n", argv[0]);
        return 1;
    }

    const char* csv_directory = argv[1];
    const char* commands_file = argv[2];

    load_data(csv_directory, commands_file);

    return 0;
}