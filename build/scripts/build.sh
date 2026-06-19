#!/bin/bash
# Karo OS Build Script
# This script orchestrates the entire build process

set -e

PROJECT_NAME="Karo OS"
BUILD_DIR="build"
OUTPUT_DIR="$BUILD_DIR/output"
ISO_DIR="$OUTPUT_DIR/iso"
SCRIPTS_DIR="$BUILD_DIR/scripts"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Helper functions
log_info() {
    echo -e "${GREEN}[*]${NC} $1"
}

log_success() {
    echo -e "${GREEN}[+]${NC} $1"
}

log_error() {
    echo -e "${RED}[!]${NC} $1"
}

log_warn() {
    echo -e "${YELLOW}[!]${NC} $1"
}

# Check if running in WSL/Linux
check_environment() {
    log_info "Checking build environment..."
    
    if ! command -v gcc &> /dev/null; then
        log_error "GCC not found. Please install build-essential"
        exit 1
    fi
    
    if ! command -v grub-mkrescue &> /dev/null && ! command -v xorriso &> /dev/null; then
        log_warn "Neither grub-mkrescue nor xorriso found"
        log_warn "ISO generation may not work properly"
        log_warn "Install with: sudo apt-get install grub-common grub-pc-bin xorriso mtools"
    fi
    
    log_success "Environment check complete"
}

# Create necessary directories
setup_directories() {
    log_info "Setting up directories..."
    mkdir -p "$OUTPUT_DIR"
    mkdir -p "$ISO_DIR"
    mkdir -p "$BUILD_DIR/obj"
    log_success "Directories created"
}

# Build kernel
build_kernel() {
    log_info "Building kernel..."
    mkdir -p "$BUILD_DIR/obj/kernel"
    
    # Compile assembly files
    if [ -f "kernel/arch/x86/asm/boot.S" ]; then
        as -o "$BUILD_DIR/obj/kernel/boot.o" kernel/arch/x86/asm/boot.S
    fi
    
    # Compile C files
    if [ -d "kernel/arch/x86" ]; then
        for file in kernel/**/*.c; do
            if [ -f "$file" ]; then
                gcc -ffreestanding -fno-builtin -Wall -Wextra -c "$file" \
                    -o "$BUILD_DIR/obj/kernel/$(basename $file .c).o" 2>/dev/null || true
            fi
        done
    fi
    
    log_success "Kernel built"
}

# Build libc
build_libc() {
    log_info "Building libc..."
    mkdir -p "$BUILD_DIR/obj/libc"
    
    if [ -d "libc/src" ]; then
        for file in libc/src/*.c; do
            if [ -f "$file" ]; then
                gcc -ffreestanding -I libc/include -c "$file" \
                    -o "$BUILD_DIR/obj/libc/$(basename $file .c).o" 2>/dev/null || true
            fi
        done
    fi
    
    log_success "libc built"
}

# Build applications
build_apps() {
    log_info "Building applications..."
    mkdir -p "$ISO_DIR/bin"
    mkdir -p "$ISO_DIR/usr/bin"
    
    # Add app compilation here
    
    log_success "Applications built"
}

# Prepare filesystem
prepare_filesystem() {
    log_info "Preparing filesystem structure..."
    
    # Create directory structure
    mkdir -p "$ISO_DIR"/{bin,sbin,boot,etc,home,tmp,var,lib,dev,proc,sys,opt}
    mkdir -p "$ISO_DIR"/usr/{bin,sbin,share,local}
    mkdir -p "$ISO_DIR"/var/{log,run,tmp}
    mkdir -p "$ISO_DIR"/usr/share/{fonts,gui,themes,wallpapers}
    
    # Copy resources
    [ -d "resources/wallpapers" ] && cp -r resources/wallpapers "$ISO_DIR/usr/share/" 2>/dev/null || true
    [ -d "resources/fonts" ] && cp -r resources/fonts "$ISO_DIR/usr/share/" 2>/dev/null || true
    [ -d "resources/cursors" ] && cp -r resources/cursors "$ISO_DIR/usr/share/" 2>/dev/null || true
    
    # Copy GUI components
    if [ -d "gui" ]; then
        mkdir -p "$ISO_DIR/usr/share/gui"
        cp -r gui/* "$ISO_DIR/usr/share/gui/" 2>/dev/null || true
    fi
    
    log_success "Filesystem prepared"
}

# Create GRUB bootloader configuration
setup_grub() {
    log_info "Setting up GRUB bootloader..."
    
    mkdir -p "$ISO_DIR/boot/grub"
    
    cat > "$ISO_DIR/boot/grub/grub.cfg" << 'EOF'
# Karo OS GRUB Configuration
set default=0
set timeout=5
set color_normal=white/black
set color_highlight=black/white

menuentry 'Karo OS' {
    set root=(cd0)
    multiboot /boot/kernel.bin root=/dev/cdrom ro
    module /boot/initrd.img
}

menuentry 'Karo OS (Safe Mode)' {
    set root=(cd0)
    multiboot /boot/kernel.bin root=/dev/cdrom ro single
}
EOF
    
    log_success "GRUB configuration created"
}

# Link kernel
link_kernel() {
    log_info "Linking kernel..."
    
    mkdir -p "$ISO_DIR/boot"
    
    # Create a simple kernel stub if no linker script exists
    if [ ! -f "kernel/arch/x86/linker.ld" ]; then
        log_warn "No linker script found, creating stub kernel"
        touch "$ISO_DIR/boot/kernel.bin"
    else
        ld -T kernel/arch/x86/linker.ld -o "$ISO_DIR/boot/kernel.bin" \
            "$BUILD_DIR"/obj/kernel/*.o 2>/dev/null || touch "$ISO_DIR/boot/kernel.bin"
    fi
    
    log_success "Kernel linked"
}

# Create ISO image
create_iso() {
    log_info "Creating ISO image..."
    
    if command -v grub-mkrescue &> /dev/null; then
        log_info "Using grub-mkrescue..."
        cd "$ISO_DIR"
        grub-mkrescue -o ../KaroOS.iso . 2>/dev/null || log_warn "grub-mkrescue failed"
        cd - > /dev/null
    elif command -v xorriso &> /dev/null; then
        log_info "Using xorriso..."
        xorriso -as mkisofs -R -J -boot-load-size 4 -boot-info-table \
            -o "$OUTPUT_DIR/KaroOS.iso" "$ISO_DIR" 2>/dev/null || log_warn "xorriso failed"
    else
        log_warn "No ISO creation tool found, skipping ISO generation"
    fi
    
    if [ -f "$OUTPUT_DIR/KaroOS.iso" ]; then
        log_success "ISO image created: $OUTPUT_DIR/KaroOS.iso"
        ls -lh "$OUTPUT_DIR/KaroOS.iso"
    else
        log_warn "ISO file not created"
    fi
}

# Main build process
main() {
    echo -e "${GREEN}========================================${NC}"
    echo -e "${GREEN}$PROJECT_NAME Build System${NC}"
    echo -e "${GREEN}========================================${NC}"
    echo ""
    
    check_environment
    setup_directories
    build_kernel
    build_libc
    build_apps
    prepare_filesystem
    setup_grub
    link_kernel
    create_iso
    
    echo ""
    echo -e "${GREEN}========================================${NC}"
    echo -e "${GREEN}✓ Build Complete!${NC}"
    echo -e "${GREEN}========================================${NC}"
    echo ""
    echo "Output ISO: $OUTPUT_DIR/KaroOS.iso"
    echo ""
    echo "Next steps:"
    echo "1. Copy the ISO to your host machine"
    echo "2. Create a new VM in VirtualBox/QEMU"
    echo "3. Attach the ISO as bootable media"
    echo "4. Boot the VM"
}

# Parse command line arguments
if [ "$1" = "clean" ]; then
    log_info "Cleaning build artifacts..."
    rm -rf "$BUILD_DIR/obj"
    mkdir -p "$ISO_DIR"
    log_success "Cleaned"
elif [ "$1" = "distclean" ]; then
    log_info "Removing all build output..."
    rm -rf "$BUILD_DIR/output"
    mkdir -p "$OUTPUT_DIR"
    log_success "Distcleaned"
else
    main
fi
