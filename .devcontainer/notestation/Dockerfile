# Copyright 2025 Blues Inc.  All rights reserved.
# Use of this source code is governed by licenses granted by the
# copyright holder including that found in the LICENSE file.

# Notestation Development Environment for note-posix
# Builds on the purpose-built notestation-client image (gcc, gdb, tio, pipenv,
# notestation client, blues user with dialout/plugdev/gpio) and adds only the
# CMake build toolchain needed for POSIX C/C++ development.

# Define global arguments
ARG USER="blues"

# Use the dedicated notestation-client image as base — it includes:
#   - gcc, gdb, tio
#   - pipenv + notestation client (2.3.0)
#   - blues user (uid=1000) with dialout / plugdev / gpio groups
FROM ghcr.io/blues/notestation-client:latest

# Import global arguments
ARG USER="blues"

# Install build tools needed for note-posix (not present in the base image).
# Runs as root (the default user in this image); switches back to blues after.
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        g++ \
        cmake \
        make \
        ninja-build \
 && rm -rf /var/lib/apt/lists/*

USER ${USER}
