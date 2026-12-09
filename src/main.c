#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "windows.h"

void setup_console_1251(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

int parse_filenames(char ***filenames, int argc, char *argv[]) {
    int files_count = 0;
    int file_locked = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (((*filenames) == NULL) && (i < (argc - 1))) {

                char **temp = realloc(*filenames, (files_count + 1) * sizeof(char*));
                if (temp == NULL) {
                    free(*filenames);
                    *filenames = NULL;
                    return -1; 
                }
                *filenames = temp;

                (*filenames)[0] = argv[i+1];
                file_locked = 1;
                files_count += 1;
                i += 1;
            } else {
                free(*filenames);
                *filenames = NULL;
                return -1;
            }

        } else {
            if (file_locked) {
                if (argv[i][0] != '-') {
                    char **temp = realloc(*filenames, (files_count + 1) * sizeof(char*));
                    if (temp == NULL) {
                        free(*filenames);
                        *filenames = NULL;
                        return -1; 
                    }
                    *filenames = temp;

                    (*filenames)[files_count] = argv[i];
                    files_count += 1;
                } else {
                    file_locked = 0;
                    break;
                }
            } else break;
        }
    }

    return files_count;
}

int main(int argc, char *argv[]) {
    setup_console_1251();
    char **filenames = NULL;
    int files_count = 0;

    if (argc > 1) {
        files_count = parse_filenames(&filenames, argc, argv);
        if (files_count == -1) {
            printf("[LOG] Ошибка при считывании аргументов программы.\n");
        } else {
            printf("[LOG] Получен %d файл:\n", files_count);
            for (int i = 0; i < files_count; i++) {
                printf("\t%s\n", filenames[i]);
            }
        }
    }

    free(filenames);
    return 0;
}