/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#ifndef NOTE_POSIX_HOOKS_H
#define NOTE_POSIX_HOOKS_H

#include <stddef.h>
#include <stdint.h>

/* Memory hooks */
void    *note_malloc(size_t size);
void     note_free(void *ptr);

/* Time hooks */
uint32_t note_millis(void);
void     note_delay_ms(uint32_t ms);

/* Debug output hook */
size_t   note_debug_print(const char *text);

/* Notecard mutex hooks */
void     note_lock(void);
void     note_unlock(void);

/* Register all hooks with note-c */
void     notecard_hooks_init(void);

#endif /* NOTE_POSIX_HOOKS_H */
