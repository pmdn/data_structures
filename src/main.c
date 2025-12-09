/**
 * \file            main.c
 * \brief           Main entry point
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "data_structures.h"

int main(void) {
    printf("Hello world! This is data_structures project!\n");

    // Initialize the project core
    data_structures_init();

    printf("Initialization complete.\n");

    static_array_operations();
    return 0;
}
