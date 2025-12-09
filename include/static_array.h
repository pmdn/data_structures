/**
 * \file            static_array.h
 * \brief           static_array module header
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#ifndef STATIC_ARRAY_H
#define STATIC_ARRAY_H

#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdint.h>

#define ARRAY_MAX_SIZE 10


typedef struct {
    int data[ARRAY_MAX_SIZE];
    size_t capacity;
    size_t size;
} static_array_t;


static_array_t array_create();

int array_is_empty(static_array_t arr);

int array_is_full(static_array_t arr);

int array_append(static_array_t *arr, int value);

int array_insert_at(static_array_t *arr, int value, size_t index);

int array_delete_at(static_array_t *arr, size_t index);

int array_display(static_array_t *arr);


#ifdef __cplusplus
}
#endif

#endif // STATIC_ARRAY_H
