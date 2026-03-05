/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 *
 * hub-status: Connect to the Notecard and print card and hub status.
 *
 * Usage:
 *   ./hub-status --serial /dev/ttyUSB0 [--baud 9600]
 *   ./hub-status --i2c /dev/i2c-1 [--addr 17]
 */

#include <getopt.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <note.h>
#include <notecard.h>

static void print_usage(const char *prog)
{
    fprintf(stderr,
        "Usage: %s [options]\n\n"
        "  Transport (one required):\n"
        "    --serial <port>   Serial port (e.g. /dev/ttyUSB0)\n"
        "    --i2c   <device>  I2C bus device (e.g. /dev/i2c-1)\n\n"
        "  Options:\n"
        "    --baud  <rate>    Baud rate for serial (default: 9600)\n"
        "    --addr  <addr>    I2C address in decimal (default: 23 = 0x17)\n"
        "    --uid   <uid>     Notehub product UID to configure (optional)\n"
        "    --help            Show this message\n",
        prog);
}

int main(int argc, char *argv[])
{
    const char *serial_port = NULL;
    const char *i2c_device  = NULL;
    int         baud        = 9600;
    uint16_t    i2c_addr    = NOTE_I2C_ADDR_DEFAULT;
    const char *product_uid = NULL;

    static struct option long_opts[] = {
        {"serial", required_argument, NULL, 's'},
        {"i2c",    required_argument, NULL, 'i'},
        {"baud",   required_argument, NULL, 'b'},
        {"addr",   required_argument, NULL, 'a'},
        {"uid",    required_argument, NULL, 'u'},
        {"help",   no_argument,       NULL, 'h'},
        {NULL,     0,                 NULL,  0 },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "s:i:b:a:u:h", long_opts, NULL)) != -1) {
        switch (opt) {
        case 's': serial_port = optarg;                              break;
        case 'i': i2c_device  = optarg;                             break;
        case 'b': baud        = atoi(optarg);                       break;
        case 'a': i2c_addr    = (uint16_t)atoi(optarg);            break;
        case 'u': product_uid = optarg;                             break;
        case 'h': print_usage(argv[0]); return 0;
        default:  print_usage(argv[0]); return 1;
        }
    }

    if (!serial_port && !i2c_device) {
        fprintf(stderr, "Error: specify --serial <port> or --i2c <device>\n\n");
        print_usage(argv[0]);
        return 1;
    }

    notecard_posix_init();

    bool ok;
    if (serial_port) {
        ok = notecard_open_serial(serial_port, baud);
        if (!ok) {
            fprintf(stderr, "Error: failed to open serial port: %s\n", serial_port);
            return 1;
        }
        printf("Connected via serial: %s @ %d baud\n", serial_port, baud);
    } else {
        ok = notecard_open_i2c(i2c_device, i2c_addr);
        if (!ok) {
            fprintf(stderr, "Error: failed to open I2C device: %s\n", i2c_device);
            return 1;
        }
        printf("Connected via I2C: %s @ 0x%02X\n", i2c_device, i2c_addr);
    }

    /* Optionally configure a Notehub product UID */
    if (product_uid) {
        J *req = NoteNewRequest("hub.set");
        if (req) {
            JAddStringToObject(req, "product", product_uid);
            JAddStringToObject(req, "mode", "minimum");
            if (!NoteRequest(req)) {
                fprintf(stderr, "Warning: hub.set failed\n");
            } else {
                printf("Product UID set: %s\n", product_uid);
            }
        }
    }

    /* Get card status */
    J *req = NoteNewRequest("card.status");
    J *rsp = NoteRequestResponse(req);
    if (rsp) {
        printf("\n--- card.status ---\n");
        char *status    = JGetString(rsp, "status");
        bool  usb       = JGetBool(rsp, "usb");
        bool  connected = JGetBool(rsp, "connected");
        bool  cell      = JGetBool(rsp, "cell");
        bool  sync      = JGetBool(rsp, "sync");
        int   storage   = JGetInt(rsp, "storage");
        int   time_val  = JGetInt(rsp, "time");
        int   inbound   = JGetInt(rsp, "inbound");
        int   outbound  = JGetInt(rsp, "outbound");

        printf("  status    : %s\n",  status ? status : "(none)");
        printf("  usb       : %s\n",  usb       ? "true" : "false");
        printf("  connected : %s\n",  connected ? "true" : "false");
        printf("  cell      : %s\n",  cell      ? "true" : "false");
        printf("  sync      : %s\n",  sync      ? "true" : "false");
        printf("  storage   : %d%%\n", storage);
        printf("  time      : %d\n",  time_val);
        printf("  inbound   : %d\n",  inbound);
        printf("  outbound  : %d\n",  outbound);
        NoteDeleteResponse(rsp);
    } else {
        fprintf(stderr, "Error: failed to get card.status\n");
        notecard_close();
        return 1;
    }

    /* Get hub status */
    J *hub_req = NoteNewRequest("hub.status");
    J *hub_rsp = NoteRequestResponse(hub_req);
    if (hub_rsp) {
        printf("\n--- hub.status ---\n");
        char *hub_status = JGetString(hub_rsp, "status");
        bool  connected  = JGetBool(hub_rsp, "connected");
        printf("  status    : %s\n", hub_status ? hub_status : "(none)");
        printf("  connected : %s\n", connected ? "true" : "false");
        NoteDeleteResponse(hub_rsp);
    }

    notecard_close();
    return 0;
}
