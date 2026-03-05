/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

#include <note.h>

#include "transport.h"

static int g_fd = -1;

static speed_t baud_to_speed(int baud)
{
    switch (baud) {
    case 1200:   return B1200;
    case 2400:   return B2400;
    case 4800:   return B4800;
    case 9600:   return B9600;
    case 19200:  return B19200;
    case 38400:  return B38400;
    case 57600:  return B57600;
    case 115200: return B115200;
    default:     return B9600;
    }
}

static bool serial_reset(void)
{
    if (g_fd < 0) {
        return false;
    }

    tcflush(g_fd, TCIFLUSH);

    return true;
}

static void serial_transmit(uint8_t *buf, size_t size, bool flush)
{
    (void)flush;

    if (g_fd < 0) {
        return;
    }

    write(g_fd, buf, size);
}

static bool serial_available(void)
{
    if (g_fd < 0) {
        return false;
    }

    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(g_fd, &fds);

    struct timeval tv = {0, 0};

    return (select(g_fd + 1, &fds, NULL, NULL, &tv) > 0);
}

static char serial_receive(void)
{
    if (g_fd < 0) {
        return 0;
    }

    char c = 0;
    read(g_fd, &c, 1);

    return c;
}

bool transport_open_serial(const char *port, int baud)
{
    g_fd = open(port, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (g_fd < 0) {
        return false;
    }

    struct termios tty;
    memset(&tty, 0, sizeof(tty));

    if (tcgetattr(g_fd, &tty) != 0) {
        close(g_fd);
        g_fd = -1;
        return false;
    }

    speed_t speed = baud_to_speed(baud);
    cfsetispeed(&tty, speed);
    cfsetospeed(&tty, speed);

    /* 8N1, raw mode, no flow control */
    tty.c_cflag &= ~(PARENB | CSTOPB | CSIZE | CRTSCTS);
    tty.c_cflag |= CS8 | CREAD | CLOCAL;
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_iflag &= ~(IXON | IXOFF | IXANY | ICRNL);
    tty.c_oflag &= ~OPOST;
    tty.c_cc[VMIN]  = 0;
    tty.c_cc[VTIME] = 0;

    if (tcsetattr(g_fd, TCSANOW, &tty) != 0) {
        close(g_fd);
        g_fd = -1;
        return false;
    }

    NoteSetFnSerial(serial_reset, serial_transmit, serial_available, serial_receive);

    return true;
}

void transport_close_serial(void)
{
    if (g_fd >= 0) {
        close(g_fd);
        g_fd = -1;
    }
}
