# Karo OS

A custom operating system with a graphical user interface, designed to run in virtual machines.

## Overview

**Karo OS** is a modern operating system featuring:
- Full GUI with compositor and window manager
- Protected-mode x86-64 kernel
- POSIX-like libc implementation
- Multiple system applications
- Bootable ISO for VM deployment
- Modular architecture

## Quick Build (Windows with WSL)

### Prerequisites

1. **Windows 10/11** with **WSL 2** enabled
2. **Ubuntu** installed in WSL (optional but recommended)
3. **Make** utility (optional, can use build scripts)

### Step 1: Open WSL Terminal

```powershell
# In Windows PowerShell, open WSL
wsl
```

Or install WSL if you don't have it:

```powershell
wsl --install
```

### Step 2: Setup Build Environment (First Time Only)

```bash
cd /mnt/c/Data/Projects/KaroOS
sudo bash build/scripts/setup.sh
exit
```

This installs:
- GCC and build tools
- GRUB bootloader utilities
- xorriso (ISO generation)
- Other dependencies

### Step 3: Build the ISO

```bash
wsl
cd /mnt/c/Data/Projects/KaroOS
make iso
```

**Output:** `build/output/KaroOS.iso`

## Installation Guide

### On Windows (WSL)

1. **Enable WSL 2:**
   ```powershell
   # In PowerShell as Admin
   wsl --install
   # Restart your computer
   ```

2. **Install Ubuntu:**
   ```powershell
   wsl --install -d Ubuntu
   ```

3. **Setup Build Environment:**
   ```bash
   wsl
   cd /mnt/c/Data/Projects/KaroOS
   sudo bash build/scripts/setup.sh
   exit
   ```

4. **Build ISO:**
   ```bash
   wsl
   cd /mnt/c/Data/Projects/KaroOS
   make iso
   ```

### On Linux (Native)

```bash
cd ~/KaroOS
sudo bash build/scripts/setup.sh
exit
make iso
```

### On macOS

```bash
cd ~/KaroOS
# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install tools
brew install binutils grub xorriso mtools

# Build ISO
make iso
```

## Usage: Booting in Virtual Machines

### VirtualBox (Recommended for Windows Users)

1. **Download and install** [VirtualBox](https://www.virtualbox.org/)
2. **Create new VM:**
   - Click "New"
   - Name: "Karo OS"
   - Type: Linux
   - Version: Other (64-bit)
   - Memory: 2048 MB (minimum)
   - Create virtual hard disk: 8GB (VMDK format)

3. **Mount ISO:**
   - Go to Settings → Storage
   - Click "Empty" under Controller: IDE
   - Click the disk icon → Browse
   - Select `build/output/KaroOS.iso`
   - Click OK

4. **Boot VM:**
   - Click Start
   - Karo OS will boot from the ISO

### QEMU (Linux/WSL)

```bash
# Basic boot
qemu-system-x86_64 -cdrom build/output/KaroOS.iso

# With more resources
qemu-system-x86_64 \
    -cdrom build/output/KaroOS.iso \
    -m 2G \
    -smp 2 \
    -enable-kvm \
    -display gtk
```

### Hyper-V (Windows Pro/Enterprise)

1. Open Hyper-V Manager
2. Create new VM
3. Configure settings for Linux
4. Attach `KaroOS.iso` as IDE DVD drive
5. Start VM

### VMware

1. Create new custom VM
2. Guest OS: Linux → Other (64-bit)
3. Allocate 2GB+ RAM, 8GB+ disk
4. Mount `KaroOS.iso` as CD/DVD
5. Boot VM

## Build Commands

| Command | Description |
|---------|-------------|
| `make iso` | Build complete ISO (default) |
| `make kernel` | Build kernel only |
| `make apps` | Build applications |
| `make clean` | Remove build artifacts |
| `make distclean` | Remove all build output |
| `make rebuild` | Clean build everything |
| `make help` | Show all targets |

## Project Structure

```
KaroOS/
├── kernel/              # OS kernel (x86-64)
│   ├── arch/x86/       # x86 architecture code
│   ├── drivers/        # Kernel drivers
│   ├── mm/             # Memory management
│   └── process/        # Process management
├── drivers/             # System drivers
├── gui/                 # Graphical interface
│   ├── compositor/      # Window compositor
│   ├── renderer/        # Graphics rendering
│   ├── window_manager/  # Window manager
│   └── widgets/         # UI components
├── apps/                # System applications
│   ├── appstore/        # App store
│   ├── browser/         # Web browser
│   ├── settings/        # Settings application
│   ├── terminal/        # Terminal emulator
│   └── texteditor/      # Text editor
├── libc/                # C standard library
├── boot/                # Bootloader (GRUB)
├── build/               # Build system
│   ├── scripts/         # Build scripts
│   ├── build.conf       # Build configuration
│   └── output/          # Build output (ISO)
├── resources/           # Fonts, wallpapers, themes
├── Makefile             # Main build file
├── BUILD.md             # Detailed build guide
├── QUICKSTART.md        # Quick reference
└── README.md            # This file
```

## Features

### Kernel
- Protected mode (x86-64)
- Memory management with paging
- Process/thread management
- Interrupt handling

### Drivers
- Display/graphics drivers
- USB device drivers
- PCI device drivers
- Virtio (VM) drivers

### GUI
- Full graphical interface
- Window manager
- Compositor with alpha blending
- Theme system
- Widget library

### Applications
- Web browser
- Text editor
- Terminal emulator
- File manager
- Settings application
- App store

### Filesystem
- VFS (Virtual File System)
- ext4-like filesystem
- Mount points
- Device mounting

### Security
- User/group management
- ACL (Access Control Lists)
- Cryptographic primitives
- Secure boot preparation

## Troubleshooting

### Build Fails in WSL

**Problem:** "command not found"
```bash
# Make sure you're in WSL
wsl

# Navigate to WSL path
cd /mnt/c/Data/Projects/KaroOS

# Run build
make iso
```

### ISO Won't Boot

**Problem:** Black screen when booting
1. Check ISO was created: `ls -lh build/output/KaroOS.iso`
2. Verify VM has enough RAM (2GB minimum)
3. Check CD/DVD is set as boot device
4. Try in different VM software

### Out of Disk Space

**Problem:** "No space left on device"
```bash
# Clean build artifacts
make clean

# Remove ISO
make distclean

# Free up space on Windows host
# Delete old ISOs or unused files
```

### Slow Build in WSL

**Problem:** Build takes very long
1. Place project on WSL filesystem: `cp -r /mnt/c/... ~/KaroOS`
2. Build from there: `cd ~/KaroOS && make iso`
3. Copy back to Windows: `cp build/output/KaroOS.iso /mnt/c/...`

## Documentation

- **[BUILD.md](BUILD.md)** - Detailed build system documentation
- **[QUICKSTART.md](QUICKSTART.md)** - Quick reference guide
- **[docs/arch/](docs/arch/)** - Architecture documentation
- **[docs/api/](docs/api/)** - API documentation

## Development

### Modifying Source Code

1. Edit source files in `kernel/`, `drivers/`, `apps/`, etc.
2. Run `make iso` to rebuild
3. Test in VM

### Fast Iteration

For quick development cycles:

```bash
# Only rebuild changed components
make quick-iso

# Faster than full rebuild
# Skips unchanged sources
```

### Debug Build

For debugging:

```bash
# Build with debug symbols
CFLAGS=-g make iso

# Use GDB with QEMU
qemu-system-x86_64 -cdrom build/output/KaroOS.iso -s -S
```

## System Requirements

### Host Machine
- **Windows**: Windows 10 22H2+ or Windows 11
- **Linux**: Any modern distribution
- **macOS**: macOS 10.15+
- **RAM**: 4GB minimum (8GB recommended)
- **Disk**: 5GB free for build artifacts
- **VM Hypervisor**: VirtualBox, QEMU, Hyper-V, or VMware

### Guest System (Karo OS)
- **CPU**: x86-64 compatible
- **RAM**: 512MB minimum, 2GB recommended
- **Disk**: 8GB virtual hard drive
- **Display**: 1024x768 minimum

## Contributing

To contribute to Karo OS:

1. Fork the repository
2. Create a feature branch
3. Make changes
4. Test with `make rebuild`
5. Submit a pull request

## License

Karo OS is released under the MIT License.

## Support

- **Issues**: Create an issue on GitHub
- **Documentation**: See [docs/](docs/) directory
- **Build Help**: See [BUILD.md](BUILD.md)
- **Quick Reference**: See [QUICKSTART.md](QUICKSTART.md)

## Quick Links

- **Build ISO**: `make iso`
- **Setup Environment**: `sudo bash build/scripts/setup.sh`
- **View Help**: `make help`
- **Full Documentation**: [BUILD.md](BUILD.md)

---

**Status**: Active Development  
**Version**: 1.0.0  
**Last Updated**: 2026-06-19  
**Architecture**: x86-64 (64-bit)
