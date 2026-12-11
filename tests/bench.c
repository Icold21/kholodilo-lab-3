#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/deque/deque.h"

#ifdef _WIN32
#include <direct.h>
#define MKDIR(dir) _mkdir(dir)
#else
#include <sys/stat.h>
#define MKDIR(dir) mkdir(dir, 0755)
#endif

static int generate_file(const char *filename, int count) {
    FILE *file;
    float value;

    file = fopen(filename, "w");
    if (!file) {
        return -1;
    }

    for (int i = 0; i < count; i++) {
        value = ((float)rand() / (float)RAND_MAX) * 2000.0f - 1000.0f;
        if (i > 0) {
            fprintf(file, " ");
        }
        fprintf(file, "%.2f", value);
    }
    fprintf(file, "\n");
    fclose(file);
    return 0;
}

static int load_deques(const char *filename, Deque *d1, Deque *d2) {
    FILE *file;
    float value;

    file = fopen(filename, "r");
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

int main(void) {
    int sizes[7];
    const char *names[7];
    Deque *d1;
    Deque *d2;
    FILE *out;
    clock_t start;
    clock_t end;
    double bubble_ms;
    double heap_ms;

    sizes[0] = 500;
    sizes[1] = 1000;
    sizes[2] = 2000;
    sizes[3] = 3500;
    sizes[4] = 5000;
    sizes[5] = 7500;
    sizes[6] = 10000;

    names[0] = "data/test_500.txt";
    names[1] = "data/test_1000.txt";
    names[2] = "data/test_2000.txt";
    names[3] = "data/test_3500.txt";
    names[4] = "data/test_5000.txt";
    names[5] = "data/test_7500.txt";
    names[6] = "data/test_10000.txt";

    MKDIR("data");
    srand((unsigned int)time(NULL));

    for (int i = 0; i < 7; i++) {
        if (generate_file(names[i], sizes[i]) < 0) {
            printf("Error creating %s\n", names[i]);
            return 1;
        }
    }

    out = fopen("results.csv", "w");
    if (!out) {
        printf("Error creating results.csv\n");
        return 1;
    }

    fprintf(out, "N;Bubble_ms;Heap_ms\n");
    printf("N;Bubble_ms;Heap_ms\n");

    for (int i = 0; i < 7; i++) {
        d1 = deque_create();
        d2 = deque_create();
        if (!d1 || !d2 || load_deques(names[i], d1, d2) < 0) {
            if (d1) {
                deque_destroy(d1);
            }
            if (d2) {
                deque_destroy(d2);
            }
            fclose(out);
            printf("Error reading %s\n", names[i]);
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
    return 0;
}