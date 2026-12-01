#include <stdio.h>
#include <string.h>
#include "windows.h"

void setup_console_1251(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

int parse_filenames(char **filenames, int argc, char *argv[]) {
    int files_count = 0;
    int file_locked = 0;

    for (int i = 1; i < (argc - 1); i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (filenames[0] == NULL) {
                filenames[0] = argv[i+1];
                file_locked = 1;
                i += 1;
            } else {
                return -1;
            }
        } else {
            if (file_locked) {
                realloc(filenames, (files_count + 1) * sizeof(char*));
                filenames[files_count] = argv[i+1];
            }
        }
        if (file_locked) {
            files_count += 1;
        }
    }

    return files_count;
}

int main(int argc, char *argv[]) {
    setup_console_1251();
    char **filenames = (char**)calloc(1, sizeof(char*));
    int files_count = 0;

    if (filenames != NULL) { 
        if (argc > 1) {
            files_count = parse_filenames(filenames, argc, argv);
            printf("%d\n", files_count);
            for (int i = 0; i < files_count; i++) {
                printf("%s\n", filenames[i]);
            }
        }
    } else {
        printf("Ошибка выделения памяти.");
    }
}