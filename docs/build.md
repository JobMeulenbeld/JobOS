# Building JobOS

This document describes how to prepare a development environment, build JobOS from source, and boot the resulting system using QEMU.

## Development environment

JobOS currently targets the x86-64 architecture and uses a native Linux host toolchain during its initial bootstrap phase.

Fedora is the reference development environment. Other Linux distributions may work but have not yet been validated.

### Tested environment

| Component | Version |
|---|---|
| Host distribution | Fedora 44 |
| Architecture | x86_64 |
| GCC | 16.2.1 |
| GNU Make | 4.4.1 |
| GNU Binutils | 2.46.1 |
| Python | 3.14.10 |
| GNU C Library | 2.43 |
| QEMU | 10.2.2 |

These versions describe the tested development environment and are not strict minimum requirements.

## Host dependencies

### Build dependencies

Install the development tools and libraries on Fedora:

```bash
sudo dnf install \
    git \
    gcc \
    make \
    binutils \
    python3 \
    flex \
    bison \
    bc \
    perl-interpreter \
    openssl-devel \
    elfutils-libelf-devel \
    glibc-devel \
    glibc-static \
    gzip \
    xz \
    coreutils \
    findutils \
    diffutils \
    bash \
    sed \
    grep \
    gawk
```

This package list is based on the working reference environment. Its completeness on a minimal Fedora installation has not yet been independently verified.

### Kernel configuration

Interactive kernel configuration requires the ncurses development library:

```bash
sudo dnf install ncurses-devel
```

### Virtualization

Install QEMU to boot and test JobOS:

```bash
sudo dnf install qemu-system-x86-core
```

Hardware-assisted virtualization through KVM is recommended.

### Optional tools

The following packages are useful during development but are not mandatory build dependencies:

```bash
sudo dnf install ccache cpio
```

- `ccache` accelerates repeated compilation.
- `cpio` allows inspection of generated initramfs archives.

## Obtaining the source code

Clone the JobOS repository:

```bash
git clone https://github.com/JobMeulenbeld/JobOS.git
cd JobOS
```

For development, switch to the integration branch:

```bash
git switch develop
```

## Building JobOS

From the repository root, execute:

```bash
make -j"$(nproc)"
```

The build system automatically:

1. Downloads the pinned upstream dependencies.
2. Verifies their SHA-256 checksums.
3. Extracts the upstream source archives.
4. Configures and builds the Linux kernel.
5. Compiles JobOS Init.
6. Constructs the initial RAM filesystem.

An internet connection is required when the upstream dependencies are not already cached.

## Running JobOS

Boot JobOS using QEMU:

```bash
make run
```

The default virtual machine configuration uses KVM acceleration, 1024 MiB of memory, and two virtual CPUs.

These settings can be overridden:

```bash
make run QEMU_MEMORY=4096 QEMU_CPUS=4
```

Software emulation can be selected using:

```bash
make run QEMU_ACCEL=tcg
```

TCG currently has known stability issues in the tested environment. KVM is the recommended accelerator.

To exit QEMU, press `Ctrl+A`, followed by `X`.

## Kernel configuration

The JobOS kernel configuration is maintained in:

```text
components/linux/defconfig
```

To modify the configuration interactively:

```bash
make menuconfig
```

To save the resulting configuration back into the repository:

```bash
make savedefconfig
```

Review configuration changes before committing them:

```bash
git diff -- components/linux/defconfig
```

## Build targets

| Target | Description |
|---|---|
| `make` | Build the complete system |
| `make fetch` | Acquire upstream dependencies |
| `make kernel` | Build the Linux kernel |
| `make configure` | Configure the Linux kernel |
| `make menuconfig` | Edit the kernel configuration |
| `make savedefconfig` | Save the kernel configuration |
| `make init` | Build JobOS Init |
| `make initramfs` | Build the initial RAM filesystem |
| `make run` | Build and boot JobOS |
| `make clean` | Remove generated build artifacts |
| `make help` | Display available build targets |

## Directory layout

Upstream dependencies and generated artifacts are stored separately from tracked project files.

```text
external/
├── cache/
└── sources/

build/
├── linux/
├── init/
└── initramfs/
```

Downloaded archives are stored in `external/cache/`, while extracted upstream sources are stored in `external/sources/`.

Generated build artifacts are stored in `build/`.

These directories are excluded from version control.

## Build artifacts

The primary generated artifacts are:

| Artifact | Location |
|---|---|
| Linux kernel image | `build/linux/arch/x86/boot/bzImage` |
| JobOS Init | `build/init/init` |
| Compressed initramfs | `build/initramfs/initramfs.cpio.gz` |

## Cleaning and rebuilding

To remove generated build artifacts:

```bash
make clean
```

This removes the `build/` directory but preserves downloaded dependencies and extracted upstream sources.

To rebuild the system:

```bash
make -j"$(nproc)"
```

### Compiler caching

When ccache is installed and configured on the host, repeated builds may be significantly faster.

The JobOS build system does not require ccache.

To perform a clean build without compiler caching:

```bash
make clean
CCACHE_DISABLE=1 make -j"$(nproc)"
```

This temporarily disables compiler caching without deleting cached compilation results.

## Dependency integrity

Upstream dependencies are defined using component-local dependency manifests.

Each manifest specifies the dependency name, version, upstream download URL, and expected SHA-256 checksum.

Downloaded and cached archives are verified before use. Archives with incorrect checksums are rejected.

Previously extracted source directories are reused and are not independently reverified.

## Current limitations

JobOS is currently in its initial bootstrap phase.

- The development environment has only been validated on Fedora x86-64.
- Physical hardware support has not yet been validated.
- JobOS Init is temporarily linked against the host's static C library.
- The system does not yet provide an interactive shell or general-purpose userspace.
- KVM is recommended because timing and stability issues have been observed with TCG.
- Bit-for-bit reproducible builds have not yet been established.

These limitations describe the current implementation rather than the intended capabilities of the finished operating system.