/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <note.h>

#include "hooks.h"

void notecard_hooks_init(void)
{
    NoteSetFnDefault(note_malloc, note_free, note_delay_ms, note_millis);
    NoteSetFnDebugOutput(note_debug_print);
    NoteSetFnNoteMutex(note_lock, note_unlock);
}
