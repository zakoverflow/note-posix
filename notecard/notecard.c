/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include "notecard.h"
#include "hooks/hooks.h"
#include "transport/transport.h"

typedef enum {
    TRANSPORT_NONE,
    TRANSPORT_SERIAL,
    TRANSPORT_I2C,
} transport_type_t;

static transport_type_t g_active_transport = TRANSPORT_NONE;

void notecard_posix_init(void)
{
    notecard_hooks_init();
}

bool notecard_open_serial(const char *port, int baud)
{
    if (!transport_open_serial(port, baud)) {
        return false;
    }

    g_active_transport = TRANSPORT_SERIAL;

    return true;
}

bool notecard_open_i2c(const char *device, uint16_t addr)
{
    if (!transport_open_i2c(device, addr)) {
        return false;
    }

    g_active_transport = TRANSPORT_I2C;

    return true;
}

void notecard_close(void)
{
    switch (g_active_transport) {
    case TRANSPORT_SERIAL:
        transport_close_serial();
        break;
    case TRANSPORT_I2C:
        transport_close_i2c();
        break;
    default:
        break;
    }

    g_active_transport = TRANSPORT_NONE;
}
