/**
 * \file            static_array.c
 * \brief           static_array module source
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "static_array.h"


void array_create(static_array_t *arr) {
    arr->capacity = ARRAY_MAX_SIZE;
    arr->size = 0;
    for (size_t i = 0; i < ARRAY_MAX_SIZE; i++) {
        arr->data[i] = 0;
    }
}

int array_append(static_array_t *arr, int value) {
    if (arr->size >= arr->capacity) {
        return -1;
    }
    arr->data[arr->size] = value;
    arr->size++;
    return 0;
}


// Insert element at index

// Delete element at index

// Search for element (index)

// Search for element (value)

// Print array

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
