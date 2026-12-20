# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld

PROJECT_ROOT := $(abspath ../..)

PYTHON ?= python3
ARCH := x86

DEPENDENCY := $(CURDIR)/dependency.toml
DEFCONFIG := $(CURDIR)/defconfig

VERSION := $(shell $(PYTHON) -c \
	'import tomllib; print(tomllib.load(open("dependency.toml", "rb"))["version"])')

SOURCE_DIR := $(PROJECT_ROOT)/external/sources/linux/$(VERSION)
BUILD_DIR := $(PROJECT_ROOT)/build/linux

KBUILD = $(MAKE) -C $(SOURCE_DIR) O=$(BUILD_DIR) ARCH=$(ARCH)

.DEFAULT_GOAL := all

.PHONY: all fetch configure menuconfig savedefconfig

all: configure
	$(KBUILD) bzImage
	test -x $(BUILD_DIR)/usr/gen_init_cpio

fetch:
	$(PYTHON) $(PROJECT_ROOT)/scripts/fetch.py $(DEPENDENCY)

configure: $(BUILD_DIR)/.config

$(BUILD_DIR)/.config: $(DEFCONFIG) $(DEPENDENCY) | fetch
	mkdir -p $(BUILD_DIR)
	cp $(DEFCONFIG) $@
	$(KBUILD) olddefconfig

menuconfig: configure
	$(KBUILD) menuconfig

savedefconfig: configure
	$(KBUILD) savedefconfig
	cp $(BUILD_DIR)/defconfig $(DEFCONFIG)