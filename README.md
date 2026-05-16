# Linux Kernel Redzone Memory Corruption Detector

A Linux kernel project demonstrating:

- kernel module dependencies
- EXPORT_SYMBOL usage
- memory corruption detection
- redzone/canary protection
- kernel memory allocation
- debugging patterns
- module lifecycle management

---

# Project Overview

This project contains two Linux kernel modules:

| Module | Purpose |
|---|---|
| `redzone.ko` | base memory protection module |
| `tiny_redzone.ko` | dependent module using exported functions |

The project demonstrates how kernel modules communicate using:

```c
EXPORT_SYMBOL()

What This Project Demonstrates

Successfully implemented:

✔ Kernel module dependency chain

tiny_redzone
    ↓ depends on
redzone

✔ EXPORT_SYMBOL working

Cross-module function calls operate correctly.

✔ Memory corruption detection

Redzone corruption successfully detected.

✔ Proper unload ordering

Dependent module must unload first.

✔ Kernel debugging concepts

poison patterns
redzones
canaries
overflow detection

✔ Linux kernel lifecycle

module_init()
module_exit()
cleanup handling


Address   Content          Size    Description
──────────────────────────────────────────────────────
0x00-0x0F  front[16]       16 B    front redzone
0x10-0x4F  data[64]        64 B    main payload
0x50-0x5F  back[16]        16 B    back redzone

The front and back arrays act as guard regions around the payload buffer.

Common GFP Flags

| Flag         | Meaning            |
| ------------ | ------------------ |
| `GFP_KERNEL` | normal allocation  |
| `GFP_ATOMIC` | cannot sleep       |
| `GFP_NOWAIT` | immediate return   |
| `GFP_DMA`    | DMA-capable memory |


Common Debug Poison Patterns

| Value  | Usage                      |
| ------ | -------------------------- |
| `0xAA` | alternating bits           |
| `0x55` | alternating bits           |
| `0xDE` | debug marker               |
| `0xAD` | DEAD pattern               |
| `0xBE` | DEADBEEF                   |
| `0xEF` | DEADBEEF                   |
| `0xCC` | uninitialized debug memory |
| `0xCD` | debug heap                 |
| `0xFE` | freed memory               |
| `0xF1` | poison value               |
| `0x6B` | Linux slab poison          |
| `0x5A` | Linux poison               |


## Build Modules

```bash
make clean
make
```

---

## Check Secure Boot Status

```bash
mokutil --sb-state
```

---

## Sign Kernel Modules

### Sign `redzone.ko`

```bash
sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file \
sha256 \
~/kernel_keys/MOK.key \
~/kernel_keys/MOK.crt \
redzone.ko
```

### Sign `tiny_redzone.ko`

```bash
sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file \
sha256 \
~/kernel_keys/MOK.key \
~/kernel_keys/MOK.crt \
tiny_redzone.ko
```

---

## Load Kernel Modules

### Load Base Module

```bash
sudo insmod redzone.ko
```

### Load Dependent Module

```bash
sudo insmod tiny_redzone.ko
```

---

## Verify Module Loading

```bash
lsmod | grep redzone
```

---

## Check Kernel Logs

### Show Recent Logs

```bash
dmesg | tail
```

### Show Extended Logs

```bash
dmesg | tail -50
```

### Show Recent Redzone Logs

```bash
dmesg | tail -20
```

---

## Reload Test

```bash
sudo insmod tiny_redzone.ko
```

---

## Unload Kernel Modules

### Remove Dependent Module First

```bash
sudo rmmod tiny_redzone
```

### Remove Base Module

```bash
sudo rmmod redzone
```
