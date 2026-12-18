#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "windows.h"
#include "deque/deque.h"
#include "deque/utilities.h"

void setup_console_1251(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

int parse_file_argument(int argc, char *argv[], char **out_filename, char **out_err_flag) {
    int file_flag_idx = -1;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            file_flag_idx = i;
            break;
        }
    }

    if (file_flag_idx == -1) {
        return -1;
    }

    if (file_flag_idx + 1 >= argc) {
        return -2;
    }

    if (argv[file_flag_idx + 1][0] == '-') {
        if (out_err_flag) {
            *out_err_flag = argv[file_flag_idx + 1];
        }
        return -3;
    }

    *out_filename = argv[file_flag_idx + 1];
    return 0;
}

void print_deque(FILE *stream, Deque *deque) {
    Deque *temp = NULL;
    float val = 0.0f;

    if (stream == NULL || deque == NULL) {
        return;
    }

    temp = deque_create();
    if (temp == NULL) {
        return;
    }

    while (deque_pop_front(deque, &val) == 0) {
        fprintf(stream, "%g ", val);
        deque_push_back(temp, val);
    }
    fprintf(stream, "\n");

    while (deque_pop_front(temp, &val) == 0) {
        deque_push_back(deque, val);
    }

    deque_destroy(temp);
}

int print_file_line(FILE *file) {
    int ch = fgetc(file);
    if (ch == EOF) {
        return 0;
    }
    while (ch != EOF && ch != '\n') {
        if (ch != '\r') {
            putchar(ch);
        }
        ch = fgetc(file);
    }
    putchar('\n');
    return 1;
}

int ask_repeat(void) {
    int repeat = 0;
    int seen = 0;
    int ch;

    printf("Повторить работу? (y/n): ");

    while ((ch = getchar()) != '\n') {
        if (!seen) {
            if (ch == 'y' || ch == 'Y') {
                repeat = 1;
                seen = 1;
            } else if (ch == 'n' || ch == 'N') {
                repeat = 0;
                seen = 1;
            }
        }
    }

    return (seen && repeat);
}

int main(int argc, char *argv[]) {
    char *filename = NULL;
    char *err_flag = NULL;

    int status = 0;

    int repeat = 0;
    double num_val = 0.0;
    double frac = 0.1;
    int sign = 1;
    int in_fraction = 0;
    int has_digits = 0;
    int in_number = 0;
    int has_error = 0;
    int count = 0;
    int ch;

    int method = 0;

    setup_console_1251();

    if (argc > 1) {
        status = parse_file_argument(argc, argv, &filename, &err_flag);

        if (status == -1) {
            printf("[LOG] Ошибка при считывании аргументов программы.\n");
            return 1;
        } else if (status == -2) {
            printf("[LOG] Ошибка: для флага --file не указано имя файла.\n");
            return 1;
        } else if (status == -3) {
            printf("[LOG] Ошибка синтаксиса: после флага --file ожидается имя файла, а передан другой флаг '%s'.\n", err_flag);
            return 1;
        }

        FILE *file = fopen(filename, "r");
        if (!file) {
            printf("[LOG] Не удалось открыть файл: %s\n", filename);
            return 1;
        }

        printf("Предыдущий введенный ряд: ");
        if (!print_file_line(file)) {
            printf("[LOG] Файл пуст.\n");
            fclose(file);
            return 1;
        }

        printf("\n");

        printf("Отсортированный ряд: ");
        if (!print_file_line(file)) {
            printf("[LOG] Нет отсортированного ряда.\n");
        }
        fclose(file);

        return 0;
    }

    do {
        printf("Введите последовательность чисел через пробел:\n");

        Deque *deque = deque_create();
        if (!deque) {
            printf("[LOG] Ошибка выделения памяти.\n");
            break;
        }

        num_val = 0.0;
        frac = 0.1;
        sign = 1;
        in_fraction = 0;
        has_digits = 0;
        in_number = 0;
        has_error = 0;
        count = 0;

        while ((ch = getchar()) != '\n') {
            if (ch == ' ' || ch == '\t') {
                if (in_number) {
                    if (!has_digits) {
                        has_error = 1;
                    } else {
                        deque_push_back(deque, (float)(sign * num_val));
                        count++;
                    }
                    num_val = 0.0;
                    frac = 0.1;
                    sign = 1;
                    in_fraction = 0;
                    has_digits = 0;
                    in_number = 0;
                }
            } else if (isdigit(ch)) {
                in_number = 1;
                has_digits = 1;
                if (!in_fraction) {
                    num_val = num_val * 10.0 + (double)(ch - '0');
                } else {
                    num_val += (double)(ch - '0') * frac;
                    frac *= 0.1;
                }
            } else if (ch == '.') {
                if (!in_number) in_number = 1;
                if (in_fraction) {
                    has_error = 1;
                }
                in_fraction = 1;
            } else if (ch == '-' || ch == '+') {
                if (in_number) {
                    has_error = 1;
                }
                in_number = 1;
                if (ch == '-') {
                    sign = -1;
                }
            } else {
                has_error = 1;
            }
        }

        if (in_number) {
            if (!has_digits) {
                has_error = 1;
            } else {
                deque_push_back(deque, (float)(sign * num_val));
                count++;
            }
        }

        if (count == 0 || has_error) {
            printf("[LOG] Некорректный ввод.\n");
            deque_destroy(deque);
        } else {
            FILE *f = fopen("history.txt", "w");

            printf("Исходный ряд: ");
            print_deque(stdout, deque);
            if (f) {
                print_deque(f, deque);
            }

            printf("Метод сортировки (1 - Пузырёк, 2 - Пирамидальная): ");
            method = 0;
            while ((ch = getchar()) != '\n') {
                if (method == 0 && (ch == '1' || ch == '2')) {
                    method = ch;
                }
            }

            if (method == '2') {
                heap_sort(deque);
            } else {
                bubble_sort(deque);
            }

            printf("Отсортированный ряд: ");
            print_deque(stdout, deque);
            if (f) {
                print_deque(f, deque);
                fclose(f);
                printf("[LOG] Сохранено в history.txt\n");
            } else {
                printf("[LOG] Ошибка записи в файл.\n");
            }

            deque_destroy(deque);
        }

        repeat = ask_repeat();
    } while (repeat);

    return 0;
}