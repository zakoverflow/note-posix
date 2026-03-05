/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 *
 * note-repl: Interactive JSON REPL for the Notecard.
 *
 * Reads JSON request objects from stdin (one per line), sends each to the
 * Notecard, and prints the response. Useful for interactive exploration and
 * scripting.
 *
 * Usage:
 *   ./note-repl --serial /dev/ttyUSB0
 *   ./note-repl --i2c /dev/i2c-1
 *
 * Example session:
 *   > {"req":"card.version"}
 *   {"body":{"org":"Blues Inc.","product":"Notecard",...},"version":"notecard-9.x.x"}
 */

#include <getopt.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <note.h>
#include <notecard.h>

#define REPL_LINE_MAX 4096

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
        "    --help            Show this message\n\n"
        "  Send JSON requests via stdin, one per line. Press Ctrl-D to quit.\n"
        "  Example: {\"req\":\"card.version\"}\n",
        prog);
}

int main(int argc, char *argv[])
{
    const char *serial_port = NULL;
    const char *i2c_device  = NULL;
    int         baud        = 9600;
    uint16_t    i2c_addr    = NOTE_I2C_ADDR_DEFAULT;

    static struct option long_opts[] = {
        {"serial", required_argument, NULL, 's'},
        {"i2c",    required_argument, NULL, 'i'},
        {"baud",   required_argument, NULL, 'b'},
        {"addr",   required_argument, NULL, 'a'},
        {"help",   no_argument,       NULL, 'h'},
        {NULL,     0,                 NULL,  0 },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "s:i:b:a:h", long_opts, NULL)) != -1) {
        switch (opt) {
        case 's': serial_port = optarg;                  break;
        case 'i': i2c_device  = optarg;                  break;
        case 'b': baud        = atoi(optarg);            break;
        case 'a': i2c_addr    = (uint16_t)atoi(optarg); break;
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
        fprintf(stderr, "Connected via serial: %s @ %d baud\n", serial_port, baud);
    } else {
        ok = notecard_open_i2c(i2c_device, i2c_addr);
        if (!ok) {
            fprintf(stderr, "Error: failed to open I2C device: %s\n", i2c_device);
            return 1;
        }
        fprintf(stderr, "Connected via I2C: %s @ 0x%02X\n", i2c_device, i2c_addr);
    }

    fprintf(stderr, "note-repl ready. Type JSON requests, one per line (Ctrl-D to quit).\n\n");

    char line[REPL_LINE_MAX];
    while (fputs("> ", stdout), fflush(stdout), fgets(line, sizeof(line), stdin)) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }
        if (len == 0) {
            continue;
        }

        J *req = JParse(line);
        if (!req) {
            fprintf(stderr, "Error: invalid JSON\n");
            continue;
        }

        J *rsp = NoteRequestResponse(req);
        if (rsp) {
            char *rsp_str = JPrintUnformatted(rsp);
            if (rsp_str) {
                printf("%s\n", rsp_str);
                NoteFree(rsp_str);
            }
            NoteDeleteResponse(rsp);
        } else {
            fprintf(stderr, "Error: no response from Notecard\n");
        }
    }

    printf("\n");
    notecard_close();
    return 0;
}
