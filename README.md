
# IronOS

🚀 **IronOS – My Open-Source Operating System**

IronOS is a personal project where I develop an **operating system from scratch**, using **C** and **Assembly**.
This repository contains the source code, build scripts, and documentation for the first prototype version (**v1**).

---

## 📌 Features (v1)

* GRUB-based **Multiboot2 compatible** bootloader
* Minimal **kernel** written in C and Assembly
* Framebuffer support for text rendering and pixel-based graphics
* Boot splash screen with **"IronOS Welcome"**
* A custom minimalist **main screen interface**

---

## 🛠️ Technologies & Tools

* **C (freestanding)** and **x86 Assembly**
* **GCC, NASM, LD** (compilation and linking)
* **GRUB2 & Multiboot** (boot mechanism)
* **QEMU** (virtualization and testing)
* **Makefile** (build automation)

---

## 📂 Project Structure

```
ironos/
 ├── boot/        # Bootloader & Multiboot setup
 ├── kernel/      # Kernel source code (C + Assembly)
 ├── graphics/    # Framebuffer drawing (text & UI)
 ├── build/       # Build output
 ├── Makefile     # Build automation
 └── README.md    # Documentation
```

---

## ▶️ How to Build & Run

### Requirements

Make sure the following tools are installed on your system:

* `gcc` (cross-compiler for i386, freestanding)
* `nasm`
* `ld`
* `grub-mkrescue`
* `qemu-system-i386`

### Build

```bash
make
```

### Create ISO

```bash
make iso
```

### Run in QEMU

```bash
make run
```

---

## 🔮 Roadmap

Future versions of IronOS may include:

* A simple **command-line interface (CLI)**
* **File system** support
* A more advanced **graphical user interface**
* Basic process management and multitasking

---

## 🤝 Contributing

IronOS is an **open-source project**. Contributions, ideas, and feedback are welcome.
Feel free to fork this repository, open issues, or submit pull requests.

---
