/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <stdlib.h>

#include "hooks.h"

void *note_malloc(size_t size)
{
    return malloc(size);
}

void note_free(void *ptr)
{
    free(ptr);
}
