# Apois Kernel

A minimal, multi-architecture hobby kernel written from scratch in C and Assembly. It features a clean structural design that natively compiles for both Intel x86 and ARM64 platforms.

## 🚀 Current Features
* **Multi-Arch Framework:** Clean codebase separation between `x86` and `arm64` execution environments.
* **Boot Compliance:** Supports standard Multiboot specification for seamless QEMU debugging.
* **Symmetric Logging:** Unified boot status output sequence for both architectures.
* **Low-Level VGA Driver:** Independent display clearing and text printing interface with newline (`\n`) support.

## 🛠️ Project Structure
* `arch/x86/`: Contains the 32-bit Assembly boot sector and linker configuration for Intel/AMD emulation.
* `arch/arm64/`: Contains the AArch64 setup and linker scripts designed for ARM64/Nvidia Tegra platforms.
* `kernel.c`: The core kernel logic shared across architectures.
