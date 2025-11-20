/**
 * \file            data_structures.c
 * \brief           Demo entry point
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "data_structures.h"
#include "static_array.h"

static_array_t my_array;

void data_structures_init(void) {
    // Initialize project modules here
    printf("data_structures_init() called.\n");
    array_create(&my_array);
}


