# Karo OS Build System - Quick Reference

## Quick Start (30 seconds)

In WSL Ubuntu terminal:

```bash
# First time: Setup build environment
sudo bash build/scripts/setup.sh
exit

# Build the ISO
make iso

# Output: build/output/KaroOS.iso
```

## Common Commands

| Command | Purpose |
|---------|---------|
| `make iso` | Build complete ISO image |
| `make clean` | Remove build artifacts (keep ISO) |
| `make distclean` | Remove all build output |
| `make rebuild` | Clean and rebuild everything |
| `make quick-iso` | Fast rebuild (skip recompilation) |
| `make kernel` | Build kernel only |
| `make help` | Show all targets |

## Using the ISO

### VirtualBox
```
1. Create new VM → Type: Linux/Other 64-bit
2. Memory: 2GB, Storage: 8GB
3. Settings → Storage → Add `build/output/KaroOS.iso`
4. Boot VM
```

### QEMU
```bash
qemu-system-x86_64 -cdrom build/output/KaroOS.iso -m 2G
```

### VMware
```
1. New VM → Guest: Linux/Other 64-bit
2. Allocate memory and disk
3. Mount `KaroOS.iso` in CD/DVD settings
4. Boot
```

## Troubleshooting

| Problem | Solution |
|---------|----------|
| "grub-mkrescue not found" | `sudo apt-get install grub-common grub-pc-bin` |
| "xorriso not found" | `sudo apt-get install xorriso mtools` |
| "Permission denied" | `chmod +x build/scripts/*.sh` |
| "Command not found" (from Windows) | Use WSL: `wsl make iso` |

## Directory Structure

```
build/
  ├── output/          ← ISO file goes here
  │   └── KaroOS.iso
  ├── obj/             ← Compiled objects (temporary)
  ├── scripts/         ← Build scripts
  │   ├── build.sh     ← Main build script
  │   └── setup.sh     ← Environment setup
  └── iso/             ← Filesystem (temporary)
```

## Project Structure

- `kernel/` - OS kernel and architecture-specific code
- `drivers/` - Device drivers
- `gui/` - Graphical interface components
- `apps/` - System applications
- `libc/` - C standard library
- `boot/` - Bootloader configuration
- `resources/` - Wallpapers, fonts, themes

## Build Process Summary

1. **Check** environment for required tools
2. **Setup** build directories
3. **Compile** kernel and libc
4. **Build** applications
5. **Prepare** root filesystem structure
6. **Configure** GRUB bootloader
7. **Link** kernel binary
8. **Generate** bootable ISO image

## Full Documentation

See [BUILD.md](BUILD.md) for:
- Detailed prerequisites and installation
- Advanced build configuration
- Troubleshooting guide
- Development workflow
- Environment variables
- Cross-compilation setup

## Build Targets

```
ISO Image: build/output/KaroOS.iso
Size: Typically 50MB - 200MB (depending on resources)
Format: GRUB 2 bootable ISO
Architecture: x86-64 (64-bit)
```

## Development Tips

```bash
# Edit source, then quickly rebuild
make quick-iso

# Full clean rebuild
make rebuild

# View all configuration
make show-config

# Build specific component
make kernel

# Clean only build artifacts (keep ISO)
make clean
```

## Integration with VMs

After ISO is created:

1. **VirtualBox**: Settings → Storage → Add ISO
2. **QEMU**: Use `-cdrom KaroOS.iso` flag
3. **Hyper-V**: Attach as DVD drive
4. **VMware**: Configure CD/DVD to use ISO

## Performance Tips

- Use `make quick-iso` for iterative development
- Clean only what you changed: don't always `make distclean`
- Mount ISO in RAM disk for faster VM testing
- Use hardware virtualization (KVM/VT-x) for better VM performance

## Environment Setup

Run once (requires sudo):
```bash
sudo bash build/scripts/setup.sh
```

This installs:
- Build tools (gcc, make, binutils)
- Bootloader tools (GRUB, xorriso)
- Optional tools (git, nano, gdb)

## Customization

Edit `Makefile` to:
- Change output directory: `OUTPUT_DIR := custom/path`
- Modify compiler flags: `CFLAGS := ...`
- Adjust build options: `CROSS_COMPILE := ...`

## Contributing

To improve the build system:
1. Edit `Makefile` (main targets)
2. Edit `build/scripts/build.sh` (build steps)
3. Update this file with new commands
4. Test with `make rebuild`

---

**For detailed information:** See [BUILD.md](BUILD.md)  
**Issues?** Check Troubleshooting section above
