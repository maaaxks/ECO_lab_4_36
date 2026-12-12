#!/bin/sh
set -eu
exec "${QEMU:-qemu-system-aarch64}" -M raspi3b -kernel "$(dirname "$0")/kernel8.img" -serial stdio "$@"
