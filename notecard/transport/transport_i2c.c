/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

/**
 * Linux i2c-dev transport for the Blues Notecard.
 *
 * Communicates with the Notecard over I2C using the Linux kernel's
 * i2c-dev interface (/dev/i2c-N). This transport is Linux-specific;
 * for other POSIX platforms, use the serial transport instead.
 *
 * Typical usage on a Raspberry Pi:
 *   notecard_open_i2c("/dev/i2c-1", NOTE_I2C_ADDR_DEFAULT);
 */

#ifdef __linux__

#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#include <linux/i2c-dev.h>

#include <note.h>

#include "transport.h"

static int     g_fd   = -1;
static uint8_t g_addr = 0;

static bool i2c_reset(uint16_t addr)
{
    (void)addr;

    return (g_fd >= 0);
}

static const char *i2c_transmit(uint16_t addr, uint8_t *buf, uint16_t size)
{
    (void)addr;

    if (g_fd < 0) {
        return "i2c: not open";
    }

    if (size > NOTE_I2C_MAX_DEFAULT) {
        return "i2c: transfer size exceeds maximum";
    }

    /* Notecard I2C write format: [size_byte][data...] */
    uint8_t write_buf[NOTE_I2C_MAX_DEFAULT + 1];
    write_buf[0] = (uint8_t)size;
    memcpy(write_buf + 1, buf, size);

    if (write(g_fd, write_buf, (size_t)(size + 1)) != (ssize_t)(size + 1)) {
        return "i2c: transmit failed";
    }

    return NULL;
}

static const char *i2c_receive(uint16_t addr, uint8_t *buf, uint16_t size,
                                uint32_t *available)
{
    (void)addr;

    if (g_fd < 0) {
        return "i2c: not open";
    }

    /* Write a 2-byte request to tell the Notecard how many bytes to send */
    uint8_t req[2] = {0, (uint8_t)size};
    if (write(g_fd, req, 2) != 2) {
        return "i2c: receive request failed";
    }

    /* Give the Notecard a moment to prepare the response */
    struct timespec ts = {0, 5000000L}; /* 5 ms */
    nanosleep(&ts, NULL);

    /* Read header (2 bytes) + data */
    uint8_t read_buf[NOTE_I2C_MAX_DEFAULT + NOTE_I2C_HEADER_SIZE];
    ssize_t expected = (ssize_t)(size + NOTE_I2C_HEADER_SIZE);

    if (read(g_fd, read_buf, (size_t)expected) != expected) {
        return "i2c: receive failed";
    }

    *available = read_buf[0];

    uint8_t bytes_recv = read_buf[1];
    if (bytes_recv > size) {
        return "i2c: received more bytes than requested";
    }

    memcpy(buf, read_buf + NOTE_I2C_HEADER_SIZE, bytes_recv);

    return NULL;
}

bool transport_open_i2c(const char *device, uint16_t addr)
{
    g_fd = open(device, O_RDWR);
    if (g_fd < 0) {
        return false;
    }

    if (ioctl(g_fd, I2C_SLAVE, addr) < 0) {
        close(g_fd);
        g_fd = -1;
        return false;
    }

    g_addr = (uint8_t)addr;

    NoteSetFnI2C((uint32_t)addr, NOTE_I2C_MAX_DEFAULT,
                 i2c_reset, i2c_transmit, i2c_receive);

    return true;
}

void transport_close_i2c(void)
{
    if (g_fd >= 0) {
        close(g_fd);
        g_fd = -1;
    }
}

#else /* !__linux__ */

#include <stdbool.h>
#include <stdint.h>

#include "transport.h"

bool transport_open_i2c(const char *device, uint16_t addr)
{
    (void)device;
    (void)addr;

    return false; /* I2C via i2c-dev is Linux-specific */
}

void transport_close_i2c(void) {}

#endif /* __linux__ */
