# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld

PROJECT_ROOT := $(abspath ../..)

PYTHON ?= python3

DEPENDENCY := $(CURDIR)/dependency.toml

VERSION := $(shell $(PYTHON) -c \
	'import tomllib; print(tomllib.load(open("dependency.toml", "rb"))["version"])')

SOURCE_DIR := $(PROJECT_ROOT)/external/sources/bash/$(VERSION)
BUILD_DIR := $(PROJECT_ROOT)/build/bash

.DEFAULT_GOAL := all

.PHONY: all fetch configure

all: configure
	$(MAKE) -C $(BUILD_DIR)

fetch:
	$(PYTHON) $(PROJECT_ROOT)/scripts/fetch.py $(DEPENDENCY)

configure: $(BUILD_DIR)/Makefile

$(BUILD_DIR)/Makefile: $(DEPENDENCY) Makefile | fetch
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && $(SOURCE_DIR)/configure \
		--prefix=/usr \
		--bindir=/bin \
		--enable-static-link \
		--without-bash-malloc \
		--without-installed-readline \
		--without-curses \
		--disable-nls