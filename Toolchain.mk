# TOOLCHAIN_BIN can point directly at the bin directory. Otherwise use the
# layout in section 2.2 (ECO_TOOLCHAIN) or resolve aarch64-none-elf-* via PATH.
ifeq ($(OS),Windows_NT)
    ECO_TOOLCHAIN_PLATFORM := windows-x86_64
else ifeq ($(shell uname -s),Darwin)
    ECO_TOOLCHAIN_PLATFORM := macos-$(shell uname -m)
else
    ECO_TOOLCHAIN_PLATFORM := linux-$(shell uname -m)
endif

ifneq ($(strip $(ECO_TOOLCHAIN)),)
    TOOLCHAIN_BIN ?= $(subst \,/,$(ECO_TOOLCHAIN))/eco-aarch64-none-elf-gcc-13.2.0-$(ECO_TOOLCHAIN_PLATFORM)/bin
endif

TOOLCHAIN_BIN := $(subst \,/,$(TOOLCHAIN_BIN))
CROSS := $(if $(TOOLCHAIN_BIN),$(TOOLCHAIN_BIN)/)aarch64-none-elf-
CC := "$(CROSS)gcc"
AR := "$(CROSS)gcc-ar"
OBJCOPY := "$(CROSS)objcopy"

ECO_FRAMEWORK ?= $(abspath ../../../../Eco.Framework)
ECO_FRAMEWORK := $(subst \,/,$(ECO_FRAMEWORK))
CPPFLAGS += -DECO_OS -DECO_BCM283X -DECO_AARCH64 -DECO_LIB -DUGUID_UTILITY
CFLAGS += -std=gnu89 -Wall -Wextra -Wno-unused-parameter -Wno-missing-braces -O2 -g \
          -mcpu=cortex-a53 -mstrict-align -mno-outline-atomics -ffreestanding -fno-builtin \
          -fno-stack-protector -fno-asynchronous-unwind-tables
