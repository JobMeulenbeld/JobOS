# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld

CC ?= gcc

BUILD_DIR ?= ../../build/init
TARGET := $(BUILD_DIR)/init
SOURCE := src/main.c

CFLAGS := -std=c17 -O2 -Wall -Wextra -Wpedantic
LDFLAGS := -static

.PHONY: all

all: $(TARGET)

$(TARGET): $(SOURCE) Makefile
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SOURCE) $(LDFLAGS) -o $@