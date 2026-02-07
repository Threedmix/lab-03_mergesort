#include "mergesort.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static void merge(
    void *array,
    void *temp,
    size_t left,
    size_t mid,
    size_t right,
    size_t element_size,
    int (*comparator)(const void *, const void *)
) {
    char *arr = (char *)array;
    char *tmp = (char *)temp;

    size_t i = left;
    size_t j = mid;
    size_t k = 0;
    while (i < mid && j < right) {
        if (comparator(arr + i * element_size, arr + j * element_size) <= 0) {
            memcpy(tmp + k * element_size, arr + i * element_size, element_size);
            i++;
        } else {
            memcpy(tmp + k * element_size, arr + j * element_size, element_size);
            j++;
        }
        k++;
    }

    while (i < mid) {
        memcpy(tmp + k * element_size, arr + i * element_size, element_size);
        i++;
        k++;
    }

    while (j < right) {
        memcpy(tmp + k * element_size, arr + j * element_size, element_size);
        j++;
        k++;
    }

    memcpy(arr + left * element_size, tmp, (right - left) * element_size);
}

static void mergesort_recursive(
    void *array,
    void *temp,
    size_t left,
    size_t right,
    size_t element_size,
    int (*comparator)(const void *, const void *)
) {
    if (left + 1 >= right) {
        return;
    }
    size_t mid = left + (right - left) / 2;

    mergesort_recursive(array, temp, left, mid, element_size, comparator);
    mergesort_recursive(array, temp, mid, right, element_size, comparator);
    merge(array, temp, left, mid, right, element_size, comparator);
}

void mergesort(
    void *array,
    size_t elements,
    size_t element_size,
    int (*comparator)(const void *, const void *)
) {
    if (elements == 0 || array == NULL || comparator == NULL) {
        return;
    }

    void *temp = malloc(elements * element_size);
    assert(temp != NULL);

    mergesort_recursive(array, temp, 0, elements, element_size, comparator);
    free(temp);
}
