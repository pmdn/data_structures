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

/**
 * \brief This is the static array struct
 */
typedef struct {
    int data[ARRAY_MAX_SIZE];
    size_t capacity;
    size_t size;
} static_array_t;


/**
 * \brief Create the static array
 * \param[in] arr Pointer to the static array
 * \return Static array is initialized
 */
void array_create(static_array_t *arr);

/**
 * \brief Append element to end of array
 * \param[in] arr Pointer to the static array
 * \param[in] value Value to add to the end of array
 * \return -1 if full and 0 if appended correctly
 */
int array_append(static_array_t *arr, int value);

/**
 * \brief Insert element at index
 * \param[in] arr Pointer to the static array
 * \param[in] value Value to add at index
 * \param[in] index Index where value chould be inserted
 * \return -1 if full and 0 if insertion correct
 */
int array_insert_at(static_array_t *arr, int value, size_t index);

/**
 * \brief Delete element at index
 * \param[in] arr Pointer to the static array
 * \param[in] index Index where value chould be deleted
 * \return -1 if full and 0 if deletion correct
 */
int array_delete_at(static_array_t *arr, size_t index);

#ifdef __cplusplus
}
#endif

#endif // STATIC_ARRAY_H
