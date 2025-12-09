/**
 * \file            data_structures.c
 * \brief           Demo entry point
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "data_structures.h"
#include "static_array.h"
#include <stdio.h>

static_array_t my_array;

void data_structures_init(void) {
    // Initialize project modules here
    printf("data_structures_init() called.\n");
    my_array = array_create();
}

void static_array_operations(void) {
    array_display(&my_array);
    printf("Append 1, 2 and 3:\n");
    array_append(&my_array, 1);
    array_append(&my_array, 2);
    array_append(&my_array, 3);
    array_display(&my_array);
    printf("Insert 23 at index 1:\n");
    array_insert_at(&my_array, 23, 1);
    array_display(&my_array);
    printf("Try to insert 32 at index 4:\n");
    if (array_insert_at(&my_array, 32, 4) == -1) {
        printf("Index too high!\n");
    } else {
        array_display(&my_array);
    }
    printf("Try to insert 32 at index 3:\n");
    if (array_insert_at(&my_array, 32, 3) == -1) {
        printf("Index too high!\n");
    } else {
        array_display(&my_array);
    }
    printf("Delete at index 3:\n");
    if (array_delete_at(&my_array, 3) == -1) {
        printf("Index too high!\n");
    } else {
        array_display(&my_array);
    }
    printf("Try to delete at index 4:\n");
    if (array_delete_at(&my_array, 4) == -1) {
        printf("Index too high!\n");
    } else {
        array_display(&my_array);
    }
    if (array_is_full(my_array)) {
        printf("The array is full!\n");
    } else {
        printf("The array is still not full\n");
    }
}

