#!/bin/bash
# Assemble Karo OS bootable ISO
set -e
ISO_DIR="build/iso_root"
OUTPUT="build/KaroOS.iso"
mkdir -p "$ISO_DIR/boot/grub"
cp build/output/karokernel "$ISO_DIR/boot/"
cp boot/grub/grub.cfg "$ISO_DIR/boot/grub/"
grub-mkrescue -o "$OUTPUT" "$ISO_DIR"
echo "ISO created: $OUTPUT"
