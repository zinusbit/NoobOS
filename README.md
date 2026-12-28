# NoobOS++

A simple OS template for developers to get started with OS dev (but with upgrades)

## What does this do?

This is a simple and minimalistic implementation of a bootloader and a kernel to boot the OS from the disk, load the kernel, and indicate the same by printing a message on the screen.

## Purpose

If you want to learn more about OS dev but can't find any simple source on the same, then you can use this repository as a reference. Modern operating systems are much more complex compared to this implementation, so it is advisable to refer to other sources such as [OSdev Wiki](https://wiki.osdev.org/Main_Page) once you have a better understanding of OS dev

## Building the project

```bash
make all
```

See **dependencies** for more info on required libraries and software installed

## Working Screenshot

<img src="screenshot/image.png" alt="NoobOS++" />

<img src="screenshot/grubmenu.png" alt="NoobOS++" />

## Dependencies

- QEMU
- gcc
- NASM
- Make
- Grub
- Xorisso
- Mtools
- Binutils
- Linux Host Machine (Optional, but recommended)

## Pre-requisites

- Knowledge of C programming
- Basics of Assembly x86
- Basics of operating systems
- Registers and flags (x86 architecture)

## Credits

- [Vineeth B V](https://github.com/vinsdragonis/NoobOS.git)
