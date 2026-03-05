/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <pthread.h>

#include "hooks.h"

static pthread_mutex_t g_notecard_mutex = PTHREAD_MUTEX_INITIALIZER;

void note_lock(void)
{
    pthread_mutex_lock(&g_notecard_mutex);
}

void note_unlock(void)
{
    pthread_mutex_unlock(&g_notecard_mutex);
}
