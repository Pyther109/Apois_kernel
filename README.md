# Apois OS

A minimal, multi-architecture hobby kernel written from scratch in C and Assembly. It features a clean structural design that natively compiles for both Intel x86 and ARM64 platforms.

## 🚀 Current Features (v1.1 Update)
* **Dynamic Memory Keymap (Linux Style):** Implements an active system RAM map framework based on Linus Torvalds' design.
* **Multiboot Module Parsing:** Scans and parses `layout.txt` config variables (`LAYOUT=it`) loaded via RAM at boot time.
* **Hardware Cursor Tracking:** Low-level VGA ports (`0x3D4`/`0x3D5`) driver to sync the hardware blinking cursor.
* **Input Boundaries:** Secure text deletion (`\n` and `\b`) protecting the shell prompt limit.
* **Symmetric Logging:** Unified boot status sequence for both x86 and ARM64 execution environments.
