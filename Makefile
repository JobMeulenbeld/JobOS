# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld

.DEFAULT_GOAL := all

QEMU ?= qemu-system-x86_64
QEMU_ACCEL ?= kvm
QEMU_MEMORY ?= 4096
QEMU_CPUS ?= 4

KERNEL := build/linux/arch/x86/boot/bzImage
INITRAMFS := build/initramfs/initramfs.cpio.gz

KERNEL_CMDLINE ?= console=ttyS0 rdinit=/init

ifeq ($(QEMU_ACCEL),kvm)
QEMU_CPU ?= host
else
QEMU_CPU ?= qemu64
endif

.PHONY: all fetch kernel configure menuconfig savedefconfig \
	init initramfs run clean help

all: kernel initramfs

fetch:
	$(MAKE) -C components/linux fetch
	$(MAKE) -C components/bash fetch

kernel:
	$(MAKE) -C components/linux

bash:
	$(MAKE) -C components/bash

configure:
	$(MAKE) -C components/linux configure

menuconfig:
	$(MAKE) -C components/linux menuconfig

savedefconfig:
	$(MAKE) -C components/linux savedefconfig

init:
	$(MAKE) -C components/init

initramfs: kernel init bash
	$(MAKE) -C components/initramfs

run: all
	$(QEMU) \
		-accel $(QEMU_ACCEL) \
		-cpu $(QEMU_CPU) \
		-kernel $(KERNEL) \
		-initrd $(INITRAMFS) \
		-m $(QEMU_MEMORY) \
		-smp $(QEMU_CPUS) \
		-append "$(KERNEL_CMDLINE)" \
		-nographic \
		-no-reboot

clean:
	rm -rf -- build/

help:
	@echo "JobOS build system"
	@echo ""
	@echo "Available targets:"
	@echo "  all            Build the complete system"
	@echo "  fetch          Acquire upstream dependencies"
	@echo "  kernel         Build the Linux kernel"
	@echo "  configure      Configure the Linux kernel"
	@echo "  menuconfig     Edit the kernel configuration"
	@echo "  savedefconfig  Save the kernel configuration"
	@echo "  init           Build JobOS Init"
	@echo "  initramfs      Build the initial root filesystem"
	@echo "  bash           Build GNU Bash"
	@echo "  run            Build and boot JobOS in QEMU"
	@echo "  clean          Remove generated build artifacts"
	@echo "  help           Display this help message"