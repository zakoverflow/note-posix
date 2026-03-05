/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <stdio.h>

#include "hooks.h"

size_t note_debug_print(const char *text)
{
    if (!text) {
        return 0;
    }

    int ret = fputs(text, stderr);
    fflush(stderr);

    return (ret >= 0) ? 1 : 0;
}
