/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#ifndef NOTE_POSIX_TRANSPORT_H
#define NOTE_POSIX_TRANSPORT_H

#include <stdbool.h>
#include <stdint.h>

bool transport_open_serial(const char *port, int baud);
void transport_close_serial(void);

bool transport_open_i2c(const char *device, uint16_t addr);
void transport_close_i2c(void);

#endif /* NOTE_POSIX_TRANSPORT_H */
