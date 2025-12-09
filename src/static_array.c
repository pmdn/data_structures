/**
 * \file            static_array.c
 * \brief           static_array module source
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "static_array.h"
#include <stddef.h>
#include <stdio.h>


static_array_t array_create() {
    static_array_t arr;
    arr.capacity = ARRAY_MAX_SIZE;
    arr.size = 0;
    for (size_t i = 0; i < ARRAY_MAX_SIZE; i++) {
        arr.data[i] = 0;
    }
    return arr;
}

int array_is_empty(static_array_t arr) {
    return ((arr.size == 0) ? 1 : 0);
}

int array_is_full(static_array_t arr) {
    return ((arr.size == arr.capacity) ? 1 : 0);
}

int array_append(static_array_t *arr, int value) {
    if (arr->size >= arr->capacity) {
        return -1;
    }
    arr->data[arr->size] = value;
    arr->size++;
    return 0;
}

int array_insert_at(static_array_t *arr, int value, size_t index) {
    if ((index > (arr->size - 1)) || (arr->size == arr->capacity)) {
        return -1;
    }
    for (size_t i = arr->size; i > index; i--) {
        arr->data[i] = arr->data[i-1];
    }
    arr->data[index] = value;
    arr->size++;
    return 0;
};

int array_delete_at(static_array_t *arr, size_t index) {
    if ((index > (arr->size - 1)) || (arr->size == 0)) {
        return -1;
    }
    for (size_t i = index; i < arr->size; i++) {
        if (i == arr->capacity) {
            arr->data[i] = 0;
        }
        else {
            arr->data[i] = arr->data[i+1];
        }
    }
    arr->size--;
    return 0;
};

int array_display(static_array_t *arr) {
    printf("The capacity of the array is: %zu\n", arr->capacity);
    printf("The size of the array is: %zu\n", arr->size);
    if (!array_is_empty(*arr)) {
        printf("The values of the array are:\n");
        for (size_t i = 0; i < arr->size; ++i) {
            printf("Index %zu: %d\n", i, arr->data[i]);
        }
    } else {
        printf("The array is empty!\n");
    }
    return 0;
}


// Search for element (index)

// Search for element (value)

// Check size and status (empty/full)

// Delete or destroy array

/* Error Handling and Return Codes
- Use return codes (`0` for success, `-1` for failure) to indicate operation
status.
- Check for edge cases like:
  - Array full (`size >= capacity`).
  - Invalid indices (`index < 0` or `index >= size` for deletion, `index > size`
for insertion).
  - Empty array (implicitly handled in most operations via `size`). */

/* Testing Strategy
- Test normal cases: Insert elements, delete elements, search for existing
values.
- Test edge cases: Insert into full array, delete from empty array, invalid
indices.
- Test boundary cases: Insert/delete at index 0 or `size - 1`. */
