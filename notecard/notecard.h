/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#ifndef NOTE_POSIX_NOTECARD_H
#define NOTE_POSIX_NOTECARD_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the POSIX platform hooks for the Notecard.
 *
 * Must be called once before any other Notecard operations. Registers
 * memory allocation, time, debug output, and mutex hooks with note-c.
 */
void notecard_posix_init(void);

/**
 * Open a serial (UART) connection to the Notecard.
 *
 * @param port Path to the serial device (e.g. "/dev/ttyUSB0", "/dev/ttyAMA0").
 * @param baud Baud rate. Use 9600 for the LP UART or 115200 for the AUX UART.
 * @return true on success, false on error.
 */
bool notecard_open_serial(const char *port, int baud);

/**
 * Open an I2C connection to the Notecard (Linux only).
 *
 * Uses the Linux kernel's i2c-dev interface. On Raspberry Pi, the default
 * I2C bus is typically at "/dev/i2c-1".
 *
 * @param device Path to the I2C bus device (e.g. "/dev/i2c-1").
 * @param addr   I2C address of the Notecard. Use NOTE_I2C_ADDR_DEFAULT (0x17)
 *               unless the address has been changed.
 * @return true on success, false on error.
 */
bool notecard_open_i2c(const char *device, uint16_t addr);

/**
 * Close the active transport connection and release associated resources.
 *
 * Safe to call even if no transport is currently open.
 */
void notecard_close(void);

#ifdef __cplusplus
}
#endif

#endif /* NOTE_POSIX_NOTECARD_H */
