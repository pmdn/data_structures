/**
 * \file            data_structures.h
 * \brief           Master include header
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdint.h>

// [MODULE_INCLUDES] Each new module added with --add <module> will automatically include here.
#include "static_array.h"


// Project-level API
void data_structures_init(void);
void static_array_operations(void);

#ifdef __cplusplus
}
#endif

#endif // DATA_STRUCTURES_H
