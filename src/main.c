#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "windows.h"
#include "deque/deque.h"

void setup_console_1251(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

char *read_line(FILE *stream) {
    size_t capacity;
    size_t length;
    int ch;
    char *buffer;
    char *temp;

    capacity = 128;
    length = 0;
    buffer = malloc(capacity);
    if (!buffer) {
        return NULL;
    }

    while ((ch = fgetc(stream)) != EOF && ch != '\n') {
        if (ch == '\r') {
            continue;
        }
        if (length + 1 >= capacity) {
            capacity *= 2;
            temp = realloc(buffer, capacity);
            if (!temp) {
                free(buffer);
                return NULL;
            }
            buffer = temp;
        }
        buffer[length] = (char)ch;
        length++;
    }

    if (length == 0 && ch == EOF) {
        free(buffer);
        return NULL;
    }

    buffer[length] = '\0';
    return buffer;
}

int parse_filenames(char ***filenames, int argc, char *argv[]) {
    int files_count;
    int file_locked;
    char **temp;

    files_count = 0;
    file_locked = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (((*filenames) == NULL) && (i < (argc - 1))) {
                temp = realloc(*filenames, (size_t)(files_count + 1) * sizeof(char*));
                if (temp == NULL) {
                    free(*filenames);
                    *filenames = NULL;
                    return -1;
                }
                *filenames = temp;

                (*filenames)[0] = argv[i + 1];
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
                    temp = realloc(*filenames, (size_t)(files_count + 1) * sizeof(char*));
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
            } else {
                break;
            }
        }
    }

    return files_count;
}

int main(int argc, char *argv[]) {
    char **filenames;
    int files_count;
    FILE *file;
    char *line;
    char *choice_line;
    char *ptr;
    char *end;
    char *orig_str;
    char *sorted_str;
    float val;
    int ok;
    int repeat;
    Deque *deque;

    setup_console_1251();
    filenames = NULL;
    files_count = 0;

    if (argc > 1) {
        files_count = parse_filenames(&filenames, argc, argv);
        if (files_count <= 0) {
            printf("[LOG] Ошибка при считывании аргументов программы.\n");
            free(filenames);
            return 1;
        }

        file = fopen(filenames[0], "r");
        if (!file) {
            printf("[LOG] Не удалось открыть файл: %s\n", filenames[0]);
            free(filenames);
            return 1;
        }

        orig_str = read_line(file);
        sorted_str = read_line(file);
        fclose(file);

        if (orig_str && sorted_str) {
            printf("Предыдущий введенный ряд: %s\n", orig_str);
            printf("Отсортированный ряд: %s\n", sorted_str);
        } else if (orig_str && !sorted_str) {
            deque = deque_create();
            ptr = orig_str;
            while (*ptr == ' ' || *ptr == '\t') {
                ptr++;
            }
            while (*ptr != '\0') {
                val = strtof(ptr, &end);
                if (end == ptr) {
                    break;
                }
                deque_push_back(deque, val);
                ptr = end;
                while (*ptr == ' ' || *ptr == '\t') {
                    ptr++;
                }
            }
            bubble_sort(deque);
            sorted_str = deque_to_str(deque);

            printf("Предыдущий введенный ряд: %s\n", orig_str);
            printf("Отсортированный ряд: %s\n", sorted_str);

            file = fopen("history.txt", "w");
            if (file) {
                fprintf(file, "%s\n%s\n", orig_str, sorted_str);
                fclose(file);
                printf("[LOG] Сохранено в history.txt\n");
            } else {
                printf("[LOG] Ошибка записи в файл.\n");
            }

            deque_destroy(deque);
        } else {
            printf("[LOG] Файл пуст или имеет неверный формат.\n");
        }

        free(orig_str);
        free(sorted_str);
        free(filenames);
        return 0;
    }

    do {
        repeat = 0;
        orig_str = NULL;
        sorted_str = NULL;

        printf("Введите последовательность чисел через пробел:\n");
        line = read_line(stdin);
        if (!line) {
            break;
        }

        deque = deque_create();
        if (!deque) {
            printf("[LOG] Ошибка выделения памяти.\n");
            free(line);
            break;
        }

        ptr = line;
        while (*ptr == ' ' || *ptr == '\t') {
            ptr++;
        }
        ok = (*ptr != '\0');

        while (*ptr != '\0') {
            val = strtof(ptr, &end);
            if (end == ptr || (*end != '\0' && *end != ' ' && *end != '\t')) {
                ok = 0;
                break;
            }
            deque_push_back(deque, val);
            ptr = end;
            while (*ptr == ' ' || *ptr == '\t') {
                ptr++;
            }
        }

        if (!ok) {
            printf("[LOG] Некорректный ввод.\n");
        } else {
            orig_str = deque_to_str(deque);

            printf("Метод сортировки (1 - Пузырёк, 2 - Пирамидальная): ");
            choice_line = read_line(stdin);
            if (!choice_line) {
                free(orig_str);
                deque_destroy(deque);
                free(line);
                break;
            }

            if (choice_line[0] == '2') {
                heap_sort(deque);
            } else {
                bubble_sort(deque);
            }
            free(choice_line);

            sorted_str = deque_to_str(deque);
            if (orig_str && sorted_str) {
                printf("Исходный ряд: %s\n", orig_str);
                printf("Отсортированный ряд: %s\n", sorted_str);

                file = fopen("history.txt", "w");
                if (file) {
                    fprintf(file, "%s\n%s\n", orig_str, sorted_str);
                    fclose(file);
                    printf("[LOG] Сохранено в history.txt\n");
                } else {
                    printf("[LOG] Ошибка записи в файл.\n");
                }
            }
        }

        free(orig_str);
        free(sorted_str);
        deque_destroy(deque);
        free(line);

        printf("Повторить работу? (y/n): ");
        choice_line = read_line(stdin);
        if (!choice_line) {
            break;
        }
        repeat = (choice_line[0] == 'y' || choice_line[0] == 'Y');
        free(choice_line);
    } while (repeat);

    return 0;
}