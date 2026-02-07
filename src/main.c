#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "mergesort.h"

int int_comparator(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    if (ia < ib) {
        return -1;
    }
    if (ia > ib) {
        return 1;
    }
    return 0;
}

int char_comparator(const void *a, const void *b) {
    char ca = *(const char *)a;
    char cb = *(const char *)b;
    if (ca < cb) {
        return -1;
    }
    if (ca > cb) {
        return 1;
    }
    return 0;
}

int str_comparator(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        return 1;
    }

    const char *type = argv[1];
    int n = argc - 2;
    if (n == 0) {
        printf("\n");
        return 0;
    }

    if (strcmp(type, "int") == 0) {
        int *array = malloc(n * sizeof(int));
        assert(array != NULL);
        for (int i = 0; i < n; ++i) {
            array[i] = atoi(argv[2 + i]);
        }
        mergesort(array, n, sizeof(int), int_comparator);
        for (int i = 0; i < n; ++i) {
            if (i > 0) printf(" ");
            printf("%d", array[i]);
        }
        printf("\n");
        free(array);
    }
    else if (strcmp(type, "char") == 0) {
        char *array = malloc(n * sizeof(char));
        assert(array != NULL);
        for (int i = 0; i < n; ++i) {
            array[i] = argv[2 + i][0];
        }
        mergesort(array, n, sizeof(char), char_comparator);
        for (int i = 0; i < n; ++i) {
            if (i > 0) printf(" ");
            printf("%c", array[i]);
        }
        printf("\n");
        free(array);
    }
    else if (strcmp(type, "str") == 0) {
        char **array = malloc(n * sizeof(char *));
        assert(array != NULL);
        for (int i = 0; i < n; ++i) {
            array[i] = argv[2 + i];
        }
        mergesort(array, n, sizeof(char *), str_comparator);
        for (int i = 0; i < n; ++i) {
            if (i > 0) printf(" ");
            printf("%s", array[i]);
        }
        printf("\n");
        free(array);
    }

    return 0;
}
