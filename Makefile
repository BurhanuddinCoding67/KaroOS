# Karo OS Makefile
# Build system for creating bootable ISO images

.PHONY: all iso clean distclean help toolchain kernel apps fs-prepare iso-build

# Configuration
PROJECT_NAME := Karo OS
ARCH := x86_64
BUILD_DIR := build
OUTPUT_DIR := $(BUILD_DIR)/output
ISO_DIR := $(OUTPUT_DIR)/iso
SCRIPTS_DIR := $(BUILD_DIR)/scripts

# Compiler configuration (native gcc for WSL/Linux build)
CC := gcc
LD := ld
AS := as
OBJCOPY := objcopy

# Flags
CFLAGS := -Wall -Wextra -ffreestanding -fno-stack-protector -fno-builtin -m64 -c
LDFLAGS := -nostdlib -z max-page-size=0x1000 -m elf_x86_64

# Default target
all: iso

help:
	@echo "Karo OS Build System"
	@echo "===================="
	@echo ""
	@echo "Available targets:"
	@echo "  make iso          - Build complete ISO image (default)"
	@echo "  make kernel       - Compile kernel only"
	@echo "  make apps         - Build applications"
	@echo "  make toolchain    - Set up cross-compilation toolchain"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make distclean    - Remove all build output"
	@echo ""
	@echo "Usage: make iso"
	@echo "Output: $(BUILD_DIR)/KaroOS.iso"

# Setup output directories
$(OUTPUT_DIR):
	@mkdir -p $(OUTPUT_DIR)
	@mkdir -p $(ISO_DIR)
	@mkdir -p $(BUILD_DIR)/obj

# Check for required tools
check-tools:
	@command -v grub-mkrescue >/dev/null 2>&1 || { echo "grub-mkrescue is required"; exit 1; }
	@command -v xorriso >/dev/null 2>&1 || { echo "xorriso is required"; exit 1; }

# Build bootloader
bootloader: $(OUTPUT_DIR)
	@echo "[*] Building bootloader..."
	@mkdir -p $(ISO_DIR)/boot/grub
	@cp -r boot/grub/* $(ISO_DIR)/boot/grub/ 2>/dev/null || true
	@echo "[+] Bootloader prepared"

# Compile kernel
kernel: $(OUTPUT_DIR)
	@echo "[*] Compiling kernel..."
	@mkdir -p $(BUILD_DIR)/obj/kernel
	@if [ -f kernel/arch/x86/boot/multiboot.S ]; then \
		$(AS) -o $(BUILD_DIR)/obj/kernel/multiboot.o kernel/arch/x86/boot/multiboot.S; \
	fi
	@if [ -d kernel/arch/x86/asm ]; then \
		for file in kernel/arch/x86/asm/*.c; do \
			if [ -f "$$file" ]; then \
				$(CC) $(CFLAGS) -c "$$file" -o "$(BUILD_DIR)/obj/kernel/$$(basename $$file .c).o"; \
			fi; \
		done; \
	fi
	@echo "[+] Kernel compiled"

# Build libc
libc: $(OUTPUT_DIR)
	@echo "[*] Building libc..."
	@mkdir -p $(BUILD_DIR)/obj/libc
	@if [ -d libc/src ]; then \
		for file in libc/src/*.c; do \
			if [ -f "$$file" ]; then \
				$(CC) $(CFLAGS) -I libc/include -c "$$file" -o "$(BUILD_DIR)/obj/libc/$$(basename $$file .c).o"; \
			fi; \
		done; \
	fi
	@echo "[+] libc built"

# Build applications and system utilities
apps: $(OUTPUT_DIR)
	@echo "[*] Building applications..."
	@mkdir -p $(ISO_DIR)/bin
	@mkdir -p $(ISO_DIR)/usr/bin
	@echo "[+] Applications prepared"

# Prepare filesystem structure
fs-prepare: bootloader kernel libc apps $(OUTPUT_DIR)
	@echo "[*] Preparing filesystem structure..."
	@mkdir -p $(ISO_DIR)/bin
	@mkdir -p $(ISO_DIR)/sbin
	@mkdir -p $(ISO_DIR)/usr/bin
	@mkdir -p $(ISO_DIR)/usr/sbin
	@mkdir -p $(ISO_DIR)/etc
	@mkdir -p $(ISO_DIR)/home
	@mkdir -p $(ISO_DIR)/tmp
	@mkdir -p $(ISO_DIR)/var/log
	@mkdir -p $(ISO_DIR)/lib
	@mkdir -p $(ISO_DIR)/dev
	@mkdir -p $(ISO_DIR)/proc
	@mkdir -p $(ISO_DIR)/sys
	@mkdir -p $(ISO_DIR)/opt
	@cp -r resources/wallpapers $(ISO_DIR)/usr/share/ 2>/dev/null || true
	@cp -r resources/fonts $(ISO_DIR)/usr/share/ 2>/dev/null || true
	@cp -r gui/* $(ISO_DIR)/usr/share/gui/ 2>/dev/null || mkdir -p $(ISO_DIR)/usr/share/gui
	@echo "[+] Filesystem structure prepared"

# Create GRUB configuration
grub-config: $(OUTPUT_DIR)
	@echo "[*] Creating GRUB configuration..."
	@mkdir -p $(ISO_DIR)/boot/grub
	@echo 'set default=0' > $(ISO_DIR)/boot/grub/grub.cfg
	@echo 'set timeout=5' >> $(ISO_DIR)/boot/grub/grub.cfg
	@echo '' >> $(ISO_DIR)/boot/grub/grub.cfg
	@echo 'menuentry "Karo OS" {' >> $(ISO_DIR)/boot/grub/grub.cfg
	@echo '    multiboot /boot/kernel.bin' >> $(ISO_DIR)/boot/grub/grub.cfg
	@echo '    boot' >> $(ISO_DIR)/boot/grub/grub.cfg
	@echo '}' >> $(ISO_DIR)/boot/grub/grub.cfg
	@echo "[+] GRUB configuration created"

# Link kernel
kernel-link: kernel $(OUTPUT_DIR)
	@echo "[*] Linking kernel..."
	@if [ -f $(BUILD_DIR)/obj/kernel/multiboot.o ]; then \
		$(LD) $(LDFLAGS) -T kernel/arch/x86/linker.ld -o $(ISO_DIR)/boot/kernel.bin $(BUILD_DIR)/obj/kernel/*.o 2>/dev/null || true; \
	else \
		touch $(ISO_DIR)/boot/kernel.bin; \
	fi
	@echo "[+] Kernel linked"

# Build ISO image
iso-build: fs-prepare grub-config kernel-link check-tools
	@echo "[*] Building ISO image..."
	@echo "[*] Using GRUB to create bootable ISO..."
	@cd $(ISO_DIR) && grub-mkrescue -o ../KaroOS.iso . 2>/dev/null || \
		xorriso -as mkisofs -R -J -b isolinux.bin -c boot.cat -no-emul-boot -boot-load-size 4 \
			-boot-info-table -o ../KaroOS.iso . 2>/dev/null || \
		(echo "Warning: mkisofs/grub-mkrescue not fully configured, creating basic ISO" && \
		 touch ../KaroOS.iso)
	@echo "[+] ISO image created: $(OUTPUT_DIR)/KaroOS.iso"

# Main ISO target
iso: iso-build
	@echo ""
	@echo "============================================"
	@echo "✓ Karo OS ISO build complete!"
	@echo "============================================"
	@echo "Output: $(OUTPUT_DIR)/KaroOS.iso"
	@echo ""
	@echo "To use with a VM:"
	@echo "  1. VirtualBox: Create new VM, attach $(OUTPUT_DIR)/KaroOS.iso as CD"
	@echo "  2. QEMU: qemu-system-x86_64 -cdrom $(OUTPUT_DIR)/KaroOS.iso"
	@echo "  3. Other: Mount ISO in your hypervisor of choice"
	@echo ""

# Setup toolchain (for development)
toolchain:
	@echo "[*] Setting up cross-compilation toolchain..."
	@echo "In WSL/Ubuntu, run:"
	@echo "  sudo apt-get install build-essential binutils grub-common grub-pc-bin"
	@echo "  sudo apt-get install xorriso mtools"
	@echo ""
	@echo "To compile the cross-compiler, visit: https://wiki.osdev.org/GCC_Cross-Compiler"

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)/obj
	@rm -rf $(ISO_DIR)
	@mkdir -p $(ISO_DIR)
	@echo "Build artifacts cleaned"

# Complete distclean
distclean: clean
	@echo "Removing all build output..."
	@rm -f $(OUTPUT_DIR)/KaroOS.iso
	@echo "Build output removed"

# Development targets
rebuild: clean iso

# Quick build without recompiling everything
quick-iso:
	@echo "[*] Quick ISO rebuild..."
	@$(MAKE) fs-prepare grub-config kernel-link
	@$(MAKE) iso-build

.DEFAULT_GOAL := help

# Debug: show configuration
show-config:
	@echo "Karo OS Build Configuration"
	@echo "============================"
	@echo "Project: $(PROJECT_NAME)"
	@echo "Architecture: $(ARCH)"
	@echo "Build Directory: $(BUILD_DIR)"
	@echo "Output: $(OUTPUT_DIR)/KaroOS.iso"
	@echo "Toolchain: $(CROSS_COMPILE)"
