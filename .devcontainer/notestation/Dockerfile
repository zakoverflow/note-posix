# Copyright 2025 Blues Inc.  All rights reserved.
# Use of this source code is governed by licenses granted by the
# copyright holder including that found in the LICENSE file.

# Notestation Development Environment for note-posix
# Extends the note-arduino CI image (which ships with notestation, pipenv, gcc, tio)
# and adds the CMake build toolchain needed for POSIX C development.

# Define global arguments
ARG USER="blues"

# Use the note-arduino CI image as base — it already includes:
#   - gcc / g++, gdb, tio
#   - pipenv + notestation client
#   - dialout / plugdev / gpio groups for serial access
FROM ghcr.io/blues/note_arduino_ci:latest

# Import global arguments
ARG USER="blues"

# Install CMake build tools (not present in the base CI image)
USER root
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        cmake \
        make \
        ninja-build \
 && rm -rf /var/lib/apt/lists/*

USER ${USER}
