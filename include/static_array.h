/**
 * \file            static_array.h
 * \brief           static_array module header
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#ifndef STATIC_ARRAY_H
#define STATIC_ARRAY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdint.h>

#define ARRAY_MAX_SIZE 10

/**
 * \brief           This is the static array struct
 */
typedef struct {
    int data[ARRAY_MAX_SIZE];
    size_t capacity;
    size_t size;
} static_array_t;


/**
 * \brief           Create the static array
 * \param[in]       *array: pointer to the static array
 * \return          result: static array is initialized
 */
void array_create(static_array_t *arr);

#ifdef __cplusplus
}
#endif

#endif // STATIC_ARRAY_H
