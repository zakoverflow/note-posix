/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 *
 * note-add: Add a Note to the Notecard.
 *
 * Usage:
 *   ./note-add --serial /dev/ttyUSB0 --body '{"temperature":22.5}'
 *   ./note-add --i2c /dev/i2c-1 --file sensors.qo --body '{"voltage":3.3}' --sync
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
        "    --serial <port>     Serial port (e.g. /dev/ttyUSB0)\n"
        "    --i2c   <device>    I2C bus device (e.g. /dev/i2c-1)\n\n"
        "  Options:\n"
        "    --baud   <rate>     Baud rate for serial (default: 9600)\n"
        "    --addr   <addr>     I2C address in decimal (default: 23 = 0x17)\n"
        "    --file   <notefile> Target notefile (default: data.qo)\n"
        "    --body   <json>     JSON body (e.g. '{\"temp\":22.5}')\n"
        "    --sync              Request immediate sync to Notehub\n"
        "    --help              Show this message\n",
        prog);
}

int main(int argc, char *argv[])
{
    const char *serial_port = NULL;
    const char *i2c_device  = NULL;
    int         baud        = 9600;
    uint16_t    i2c_addr    = NOTE_I2C_ADDR_DEFAULT;
    const char *notefile    = "data.qo";
    const char *body_json   = NULL;
    bool        do_sync     = false;

    static struct option long_opts[] = {
        {"serial", required_argument, NULL, 's'},
        {"i2c",    required_argument, NULL, 'i'},
        {"baud",   required_argument, NULL, 'b'},
        {"addr",   required_argument, NULL, 'a'},
        {"file",   required_argument, NULL, 'f'},
        {"body",   required_argument, NULL, 'j'},
        {"sync",   no_argument,       NULL, 'y'},
        {"help",   no_argument,       NULL, 'h'},
        {NULL,     0,                 NULL,  0 },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "s:i:b:a:f:j:yh", long_opts, NULL)) != -1) {
        switch (opt) {
        case 's': serial_port = optarg;                  break;
        case 'i': i2c_device  = optarg;                  break;
        case 'b': baud        = atoi(optarg);            break;
        case 'a': i2c_addr    = (uint16_t)atoi(optarg); break;
        case 'f': notefile    = optarg;                  break;
        case 'j': body_json   = optarg;                  break;
        case 'y': do_sync     = true;                    break;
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
    } else {
        ok = notecard_open_i2c(i2c_device, i2c_addr);
        if (!ok) {
            fprintf(stderr, "Error: failed to open I2C device: %s\n", i2c_device);
            return 1;
        }
    }

    J *req = NoteNewRequest("note.add");
    if (!req) {
        fprintf(stderr, "Error: failed to allocate request\n");
        notecard_close();
        return 1;
    }

    JAddStringToObject(req, "file", notefile);

    if (do_sync) {
        JAddBoolToObject(req, "sync", true);
    }

    if (body_json) {
        J *parsed = JParse(body_json);
        if (parsed) {
            JAddItemToObject(req, "body", parsed);
        } else {
            fprintf(stderr, "Warning: failed to parse body JSON; sending empty body\n");
            JAddObjectToObject(req, "body");
        }
    } else {
        JAddObjectToObject(req, "body");
    }

    J *rsp = NoteRequestResponse(req);
    if (rsp) {
        if (NoteResponseError(rsp)) {
            fprintf(stderr, "Error: %s\n", JGetString(rsp, "err"));
            NoteDeleteResponse(rsp);
            notecard_close();
            return 1;
        }
        printf("Note added to %s%s\n", notefile, do_sync ? " (sync requested)" : "");
        NoteDeleteResponse(rsp);
    } else {
        fprintf(stderr, "Error: no response from Notecard\n");
        notecard_close();
        return 1;
    }

    notecard_close();
    return 0;
}
