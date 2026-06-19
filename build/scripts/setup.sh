#!/bin/bash
# Karo OS Build Environment Setup Script
# Run this in WSL/Ubuntu to set up the complete build environment

set -e

PROJECT_NAME="Karo OS"
TOOLS_REQUIRED=()
TOOLS_MISSING=()

echo "================================================"
echo "$PROJECT_NAME Build Environment Setup"
echo "================================================"
echo ""

# Check OS
if [[ "$OSTYPE" != "linux-gnu"* ]]; then
    echo "ERROR: This script must run on Linux (WSL or native Linux)"
    echo "On Windows, use: wsl bash build/scripts/setup.sh"
    exit 1
fi

# Define required packages
REQUIRED_PACKAGES=(
    "build-essential"
    "binutils"
    "gcc"
    "g++"
    "make"
    "grub-common"
    "grub-pc-bin"
    "xorriso"
    "mtools"
)

OPTIONAL_PACKAGES=(
    "git"
    "curl"
    "wget"
    "gdb"
    "vim"
    "nano"
)

# Color codes
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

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

# Check if running as root
check_sudo() {
    if [ "$EUID" -ne 0 ]; then
        log_error "This script requires sudo privileges"
        log_info "Run with: sudo bash build/scripts/setup.sh"
        exit 1
    fi
}

# Update package manager
update_packages() {
    log_info "Updating package manager..."
    apt-get update -qq
    log_success "Package manager updated"
}

# Install required packages
install_required() {
    log_info "Installing required packages..."
    
    for package in "${REQUIRED_PACKAGES[@]}"; do
        if ! command -v "${package%%-*}" &> /dev/null; then
            apt-get install -y -qq "$package"
        fi
    done
    
    log_success "Required packages installed"
}

# Install optional packages
install_optional() {
    log_info "Installing optional packages..."
    
    for package in "${OPTIONAL_PACKAGES[@]}"; do
        apt-get install -y -qq "$package" 2>/dev/null || true
    done
    
    log_success "Optional packages installed"
}

# Verify installation
verify_tools() {
    log_info "Verifying build tools..."
    
    local tools=("gcc" "make" "grub-mkrescue" "xorriso")
    
    for tool in "${tools[@]}"; do
        if command -v "$tool" &> /dev/null; then
            echo "  ✓ $tool"
        else
            echo "  ✗ $tool (missing)"
        fi
    done
    
    log_success "Verification complete"
}

# Create build directories
create_directories() {
    log_info "Creating build directories..."
    mkdir -p build/output/iso
    mkdir -p build/obj
    log_success "Directories created"
}

# Make scripts executable
make_scripts_executable() {
    log_info "Making scripts executable..."
    chmod +x build/scripts/build.sh 2>/dev/null || true
    log_success "Scripts made executable"
}

# Main setup
main() {
    check_sudo
    update_packages
    install_required
    install_optional
    verify_tools
    create_directories
    make_scripts_executable
    
    echo ""
    echo -e "${GREEN}================================================${NC}"
    echo -e "${GREEN}✓ Setup Complete!${NC}"
    echo -e "${GREEN}================================================${NC}"
    echo ""
    echo "Next steps:"
    echo "1. Exit sudo: exit"
    echo "2. Build ISO: make iso"
    echo "3. Check output: ls -lh build/output/KaroOS.iso"
    echo ""
    echo "For more information, see BUILD.md"
}

main
