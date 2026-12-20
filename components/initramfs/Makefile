# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld

PROJECT_ROOT := $(abspath ../..)

BUILD_DIR := $(PROJECT_ROOT)/build/initramfs
GEN_INIT_CPIO := $(PROJECT_ROOT)/build/linux/usr/gen_init_cpio

BASH := $(PROJECT_ROOT)/build/bash/bash

MANIFEST := $(CURDIR)/manifest
INIT := $(PROJECT_ROOT)/build/init/init

ARCHIVE := $(BUILD_DIR)/initramfs.cpio
TARGET := $(ARCHIVE).gz

SOURCE_DATE_EPOCH ?= 0

.DEFAULT_GOAL := all

.PHONY: all

all: $(TARGET)

$(ARCHIVE): $(MANIFEST) $(INIT) $(BASH) $(GEN_INIT_CPIO) Makefile
	mkdir -p $(BUILD_DIR)
	cd $(PROJECT_ROOT) && \
		$(GEN_INIT_CPIO) -t $(SOURCE_DATE_EPOCH) \
		$(MANIFEST) > $(ARCHIVE).tmp
	mv $(ARCHIVE).tmp $(ARCHIVE)

$(TARGET): $(ARCHIVE)
	gzip -n -9 -c $(ARCHIVE) > $(TARGET).tmp
	mv $(TARGET).tmp $(TARGET)