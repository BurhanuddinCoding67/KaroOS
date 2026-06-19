# Karo OS Build Guide

## Overview

Karo OS is a custom operating system with a graphical interface, designed to run in virtual machines. This guide explains how to build the ISO image from the source code.

## Prerequisites

### System Requirements
- **Host OS**: Windows 10/11 with WSL 2 or native Linux
- **WSL 2 Ubuntu**: Recommended for Windows users
- **Disk Space**: At least 5GB free space for build artifacts
- **RAM**: Minimum 2GB, recommended 4GB+

### Required Tools

Install these tools in your WSL/Linux environment:

```bash
# Update package manager
sudo apt-get update

# Install build essentials
sudo apt-get install -y build-essential binutils gcc g++ make

# Install bootloader/ISO creation tools
sudo apt-get install -y grub-common grub-pc-bin xorriso mtools

# Optional but recommended
sudo apt-get install -y git curl wget nano
```

## Quick Start

### Build the ISO

The simplest way to build the ISO is:

```bash
# Option 1: Using make (from WSL/Linux)
make iso

# Option 2: Using the build script
bash build/scripts/build.sh
```

This will create: `build/output/KaroOS.iso`

### Available Make Targets

```bash
make iso              # Build complete ISO image (default)
make kernel          # Compile kernel only
make apps            # Build applications
make toolchain       # Display toolchain setup instructions
make clean           # Remove build artifacts
make distclean       # Remove all build output including ISO
make rebuild         # Clean and rebuild everything
make quick-iso       # Quick rebuild without recompilation
make show-config     # Display build configuration
make help            # Show this help message
```

## Build Process

### Step-by-Step Build Process

1. **Environment Check**: Verifies required tools are installed
2. **Directory Setup**: Creates build directories
3. **Kernel Compilation**: Compiles kernel and architecture-specific code
4. **libc Build**: Compiles the C standard library
5. **Applications**: Builds system applications
6. **Filesystem Preparation**: Sets up the root filesystem structure
7. **Bootloader Configuration**: Creates GRUB configuration
8. **Kernel Linking**: Links the kernel binary
9. **ISO Creation**: Generates the final bootable ISO image

### Output Files

After successful build:
- **ISO Image**: `build/output/KaroOS.iso` (Main bootable image)
- **Object Files**: `build/obj/` (Compiled binaries)
- **Filesystem**: `build/output/iso/` (Root filesystem structure)

## Using the ISO with Virtual Machines

### VirtualBox

1. Open VirtualBox
2. Create a new Virtual Machine:
   - Type: Other/Linux
   - Memory: 1024 MB minimum (2GB+ recommended)
   - Storage: Create virtual hard disk (8GB minimum)
3. Go to Settings → Storage
4. Click "Empty" under Controller: IDE
5. Click the disk icon → "Choose a disk file"
6. Select `build/output/KaroOS.iso`
7. Click OK and start the VM

### QEMU

```bash
# Basic boot
qemu-system-x86_64 -cdrom build/output/KaroOS.iso

# With more options
qemu-system-x86_64 \
    -cdrom build/output/KaroOS.iso \
    -m 2G \
    -smp 2 \
    -enable-kvm \
    -display gtk
```

### VMware

1. Create a new custom VM
2. Guest OS: Linux → Other 64-bit
3. Allocate memory and disk space
4. Under CD/DVD settings, mount the `KaroOS.iso`
5. Boot the VM

## Cross-Compilation Toolchain

For advanced development, you may need a cross-compilation toolchain. Instructions:

```bash
make toolchain
```

This displays instructions for building a cross-compiler targeting x86-64.

## Troubleshooting

### Issue: "grub-mkrescue not found"
**Solution**: Install GRUB tools:
```bash
sudo apt-get install grub-common grub-pc-bin
```

### Issue: "xorriso not found"
**Solution**: Install xorriso:
```bash
sudo apt-get install xorriso mtools
```

### Issue: Permission denied on build.sh
**Solution**: Make the script executable:
```bash
chmod +x build/scripts/build.sh
```

### Issue: Build fails with "command not found"
**Solution**: Ensure you're running in WSL or Linux, not Windows CMD/PowerShell.
In Windows, use:
```bash
wsl
cd /mnt/c/Data/Projects/KaroOS
make iso
```

### Issue: ISO is too large
**Solution**: The ISO size depends on included resources. Reduce:
- Remove unnecessary wallpapers/fonts from `resources/`
- Clean object files: `make clean`

## Development Workflow

### Modify Source Code

1. Edit source files in `kernel/`, `drivers/`, `apps/`, etc.
2. Run `make iso` to rebuild
3. Test in VM

### Quick Rebuild

For faster iteration during development:

```bash
make quick-iso
```

This skips recompilation of unchanged source files.

### Clean Build

For a complete rebuild from scratch:

```bash
make rebuild
```

## Project Structure

```
KaroOS/
├── boot/              # Bootloader (GRUB, splash)
├── kernel/            # OS kernel
│   ├── arch/x86/     # x86 architecture-specific code
│   ├── drivers/      # Kernel drivers
│   ├── mm/           # Memory management
│   └── process/      # Process management
├── drivers/           # Device drivers
├── gui/              # GUI components
│   ├── compositor/   # Window compositor
│   ├── renderer/     # Graphics renderer
│   ├── widgets/      # UI widgets
│   └── window_manager/ # Window manager
├── apps/             # System applications
├── libc/             # C standard library
├── fs/               # Filesystem implementation
├── hal/              # Hardware abstraction layer
├── security/         # Security subsystems
├── build/            # Build system
│   ├── scripts/      # Build scripts
│   ├── iso/          # ISO directory (generated)
│   └── output/       # Build output (generated)
└── resources/        # Wallpapers, fonts, sounds
```

## Environment Variables

You can customize the build with environment variables:

```bash
# Override output directory
OUTPUT_DIR=/tmp/karaos make iso

# Use alternative cross-compiler
CROSS_COMPILE=x86_64-linux-gnu- make kernel
```

## Advanced Building

### Build Specific Components

```bash
# Build only the kernel
make kernel

# Build only libc
make -f Makefile libc

# Prepare filesystem without ISO
make fs-prepare
```

### Build Verbosity

For detailed build output:

```bash
V=1 make iso
```

## Getting Help

- View build configuration: `make show-config`
- Display help: `make help`
- Check Makefile: See `Makefile` in project root
- Build script: See `build/scripts/build.sh`

## Contributing to Build System

To improve the build system:

1. Edit `Makefile` for main targets
2. Edit `build/scripts/build.sh` for detailed build steps
3. Update this `BUILD.md` with changes
4. Test with `make clean` followed by `make rebuild`

## Support and Debugging

### Enable Debug Output

Edit `Makefile` and add `-g` flag to `CFLAGS`:
```makefile
CFLAGS := -Wall -Wextra -ffreestanding -fno-stack-protector -fno-builtin -m64 -g
```

### Build Log

Save build output:
```bash
make iso 2>&1 | tee build.log
```

Then analyze `build.log` for errors.

## License

Karo OS build system is part of the Karo OS project.

---

**Last Updated**: 2026
**Version**: 1.0
