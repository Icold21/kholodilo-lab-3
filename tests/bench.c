#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../src/deque/deque.h"
#include "../src/deque/utilities.h"

#ifdef _WIN32
#include <direct.h>
#define MKDIR(dir) _mkdir(dir)
#else
#include <sys/stat.h>
#define MKDIR(dir) mkdir(dir, 0755)
#endif

#define MAX_INT_DIGITS 11
#define FILENAME_MAX_LEN (sizeof("data/test_.txt") + MAX_INT_DIGITS)

int parse_int_arg(int argc, char *argv[], const char *long_opt, const char *short_opt, int *out_val) {
    int i = 0;
    long val = 0;
    char *endptr = NULL;

    for (i = 1; i < argc; i++) {
        if ((long_opt && strcmp(argv[i], long_opt) == 0) ||
            (short_opt && strcmp(argv[i], short_opt) == 0)) {
            
            if (i + 1 >= argc) {
                printf("Ошибка: для флага '%s' не указано значение.\n", argv[i]);
                return -1;
            }

            if (argv[i + 1][0] == '-') {
                printf("Ошибка синтаксиса: после флага '%s' ожидается число, а передан флаг '%s'.\n",
                       argv[i], argv[i + 1]);
                return -1;
            }

            val = strtol(argv[i + 1], &endptr, 10);

            if (endptr == argv[i + 1] || *endptr != '\0' || val <= 0) {
                printf("Ошибка: некорректное числовое значение '%s' для флага '%s'.\n",
                       argv[i + 1], argv[i]);
                return -1;
            }

            *out_val = (int)val;
            return 1;
        }
    }

    return 0;
}

int generate_file(const char *filename, int count) {
    FILE *file = fopen(filename, "w");
    float value;

    if (!file) {
        return -1;
    }

    for (int i = 0; i < count; i++) {
        value = ((float)rand() / (float)RAND_MAX) * 2000.0f - 1000.0f;
        if (i > 0) {
            fprintf(file, " ");
        }
        fprintf(file, "%g", value);
    }
    fprintf(file, "\n");
    fclose(file);
    return 0;
}

int load_deques(const char *filename, Deque *d1, Deque *d2) {
    FILE *file = fopen(filename, "r");
    float value;

    if (!file) {
        return -1;
    }

    while (fscanf(file, "%f", &value) == 1) {
        deque_push_back(d1, value);
        deque_push_back(d2, value);
    }

    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    int points_count = 7;
    int start_size = 500;
    int end_size = 10000;
    int *sizes = NULL;

    unsigned int time_seed = (unsigned int)time(NULL);
    time_seed = time_seed + time_seed % 67;

    double bubble_ms = 0;
    double heap_ms = 0;

    char filename[FILENAME_MAX_LEN];
    Deque *d1 = NULL;
    Deque *d2 = NULL;
    FILE *out = NULL;

    clock_t start;
    clock_t end;

    if (parse_int_arg(argc, argv, "--points", "-p", &points_count) < 0) return 1;
    if (parse_int_arg(argc, argv, "--start", "-s", &start_size) < 0) return 1;
    if (parse_int_arg(argc, argv, "--end", "-e", &end_size) < 0) return 1;

    if (start_size > end_size && points_count > 1) {
        printf("Ошибка: начальный размер (%d) не может быть больше конечного (%d).\n", start_size, end_size);
        return 1;
    }

    sizes = calloc((size_t)points_count, sizeof(int));
    if (!sizes) {
        printf("Ошибка выделения памяти под размеры.\n");
        return 1;
    }

    if (points_count == 1) {
        sizes[0] = start_size;
    } else {
        for (int i = 0; i < points_count; i++) {
            sizes[i] = start_size + (int)((double)i * (end_size - start_size) / (double)(points_count - 1) + 0.5);
        }
    }

    MKDIR("data");
    srand(time_seed);

    out = fopen("results.csv", "w");
    if (!out) {
        printf("Ошибка создания results.csv\n");
        free(sizes);
        return 1;
    }

    fprintf(out, "N;Bubble_ms;Heap_ms\n");
    printf("N;Bubble_ms;Heap_ms\n");

    for (int i = 0; i < points_count; i++) {
        snprintf(filename, sizeof(filename), "data/test_%d.txt", sizes[i]);

        if (generate_file(filename, sizes[i]) < 0) {
            printf("Ошибка генерации %s\n", filename);
            free(sizes);
            fclose(out);
            return 1;
        }

        d1 = deque_create();
        d2 = deque_create();
        if (!d1 || !d2 || load_deques(filename, d1, d2) < 0) {
            if (d1) deque_destroy(d1);
            if (d2) deque_destroy(d2);
            free(sizes);
            fclose(out);
            printf("Ошибка загрузки %s\n", filename);
            return 1;
        }

        start = clock();
        bubble_sort(d1);
        end = clock();
        bubble_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

        start = clock();
        heap_sort(d2);
        end = clock();
        heap_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

        fprintf(out, "%d;%.2f;%.2f\n", sizes[i], bubble_ms, heap_ms);
        printf("%d;%.2f;%.2f\n", sizes[i], bubble_ms, heap_ms);

        deque_destroy(d1);
        deque_destroy(d2);
    }

    fclose(out);
    free(sizes);

#ifdef _WIN32
    system("python tests/graph.py results.csv tests/bubble_vs_heap.png");
#else
    system("python3 tests/graph.py results.csv tests/bubble_vs_heap.png");
#endif


    return 0;
}

// .\bench.exe --points 7 --start 500 --end 10000