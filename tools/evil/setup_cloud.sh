#!/usr/bin/env bash
# Installs the GBA toolchain. Same packages as .github/workflows/build.yml, plus libelf for `make check`.
# Cloud sessions: paste the two apt-get lines into the environment's setup script so that they are cached.
set -e
sudo=$([ "$(id -u)" = 0 ] || echo sudo)
$sudo apt-get update -qq
$sudo apt-get install -y -qq --no-install-recommends build-essential binutils-arm-none-eabi gcc-arm-none-eabi \
    libnewlib-arm-none-eabi libpng-dev libelf-dev python3
