# Karo OS

A custom graphical operating system designed to run in Oracle VirtualBox on any PC (Windows/Linux).

## Overview
- **Name:** Karo OS
- **Target:** x86_64 architecture
- **Platform:** Oracle VirtualBox (.iso / .vmdk)
- **Type:** GUI-based Desktop OS

## Tech Stack
- Assembly (x86 / x86_64) — Bootloader, low-level hardware
- C — Kernel, HAL, drivers, libc
- C++ — GUI, apps, shell
- XML — UI layouts, config files
- JSON — App manifests, settings
- YAML — Build configs, service definitions
- Git — Version control

## Applications
- Terminal
- Web Browser (KaroBrowser)
- Settings
- Text Editor (KaroEdit)
- App Store (KaroStore)

## Build
See `build/scripts/` and `docs/arch/` for build instructions.
