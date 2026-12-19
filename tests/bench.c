#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../src/deque/deque.h"
#include "../src/deque/utilities.h"

#ifdef _WIN32
#include <windows.h>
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
    float value = 0.0f;
    int i = 0;

    if (!file) {
        return -1;
    }

    for (i = 0; i < count; i++) {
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
    float value = 0.0f;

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
    int custom_repeats = 0;
    int has_custom_repeats = 0;
    int *sizes = NULL;

    unsigned int time_seed = (unsigned int)time(NULL);
    double bubble_ms = 0.0;
    double heap_ms = 0.0;
    double total_bubble_ms = 0.0;
    double total_heap_ms = 0.0;
    float tmp_val = 0.0f;

    char filename[FILENAME_MAX_LEN];
    Deque *d1 = NULL;
    Deque *d2 = NULL;
    FILE *out = NULL;
    int i = 0;
    int j = 0;
    int r = 0;
    int repeats = 1;

#ifdef _WIN32
    LARGE_INTEGER freq;
    LARGE_INTEGER t_start;
    LARGE_INTEGER t_end;
    QueryPerformanceFrequency(&freq);
#else
    struct timespec t_start;
    struct timespec t_end;
#endif

    time_seed = time_seed + time_seed % 67;

    if (parse_int_arg(argc, argv, "--points", "-p", &points_count) < 0) return 1;
    if (parse_int_arg(argc, argv, "--start", "-s", &start_size) < 0) return 1;
    if (parse_int_arg(argc, argv, "--end", "-e", &end_size) < 0) return 1;
    has_custom_repeats = parse_int_arg(argc, argv, "--repeats", "-r", &custom_repeats);
    if (has_custom_repeats < 0) return 1;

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
        for (i = 0; i < points_count; i++) {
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

    for (i = 0; i < points_count; i++) {
        snprintf(filename, sizeof(filename), "data/test_%d.txt", sizes[i]);

        if (generate_file(filename, sizes[i]) < 0) {
            printf("Ошибка генерации %s\n", filename);
            free(sizes);
            fclose(out);
            return 1;
        }

        if (has_custom_repeats == 1) {
            repeats = custom_repeats;
        } else if (sizes[i] <= 300) {
            repeats = 20;
        } else if (sizes[i] <= 1000) {
            repeats = 5;
        } else {
            repeats = 1;
        }

        total_bubble_ms = 0.0;
        total_heap_ms = 0.0;

        for (r = 0; r < repeats; r++) {
            d1 = deque_create();
            d2 = deque_create();
            if (!d1 || !d2) {
                if (d1) deque_destroy(d1);
                if (d2) deque_destroy(d2);
                free(sizes);
                fclose(out);
                printf("Ошибка выделения памяти\n");
                return 1;
            }

            if (r == 0) {
                if (load_deques(filename, d1, d2) < 0) {
                    deque_destroy(d1);
                    deque_destroy(d2);
                    free(sizes);
                    fclose(out);
                    printf("Ошибка загрузки %s\n", filename);
                    return 1;
                }
            } else {
                for (j = 0; j < sizes[i]; j++) {
                    tmp_val = ((float)rand() / (float)RAND_MAX) * 2000.0f - 1000.0f;
                    deque_push_back(d1, tmp_val);
                    deque_push_back(d2, tmp_val);
                }
            }

#ifdef _WIN32
            QueryPerformanceCounter(&t_start);
            bubble_sort(d1);
            QueryPerformanceCounter(&t_end);
            total_bubble_ms += ((double)(t_end.QuadPart - t_start.QuadPart) * 1000.0) / (double)freq.QuadPart;

            QueryPerformanceCounter(&t_start);
            heap_sort(d2);
            QueryPerformanceCounter(&t_end);
            total_heap_ms += ((double)(t_end.QuadPart - t_start.QuadPart) * 1000.0) / (double)freq.QuadPart;
#else
            clock_gettime(CLOCK_MONOTONIC, &t_start);
            bubble_sort(d1);
            clock_gettime(CLOCK_MONOTONIC, &t_end);
            total_bubble_ms += ((double)(t_end.tv_sec - t_start.tv_sec) * 1000.0) +
                               ((double)(t_end.tv_nsec - t_start.tv_nsec) / 1000000.0);

            clock_gettime(CLOCK_MONOTONIC, &t_start);
            heap_sort(d2);
            clock_gettime(CLOCK_MONOTONIC, &t_end);
            total_heap_ms += ((double)(t_end.tv_sec - t_start.tv_sec) * 1000.0) +
                             ((double)(t_end.tv_nsec - t_start.tv_nsec) / 1000000.0);
#endif

            deque_destroy(d1);
            deque_destroy(d2);
        }

        bubble_ms = total_bubble_ms / (double)repeats;
        heap_ms = total_heap_ms / (double)repeats;

        fprintf(out, "%d;%.4f;%.4f\n", sizes[i], bubble_ms, heap_ms);
        printf("%d;%.4f;%.4f\n", sizes[i], bubble_ms, heap_ms);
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