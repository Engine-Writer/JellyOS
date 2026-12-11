#!/bin/bash
set -euo pipefail

TMPDIR="$(mktemp -d)"
IMG="${TMPDIR}/testimg.img"
VBR_BIN=vbr.bin
BPBMAKE=tools/bpbmake
KERNEL_ETCH=tools/kernel_etch
SECSIZE=512
KERNEL_IMG="${TMPDIR}/kernel.bin"
KERNEL_OFFSET=80  # unit is KiB

# FIXME: PATH ASSUMPTION MADE...
KERNEL_IMG=build/src/kernel/kernel.bin
VBR_BIN=build/src/boot/boot.bin

truncate "$IMG" -s 32M
sudo dd if="$VBR_BIN" of="$IMG" bs=512 count=16 conv=notrunc
sudo "$BPBMAKE"  -o "$IMG" --img-offset 0 --fs-start 0 --sector-size $SECSIZE
sudo "$KERNEL_ETCH" "$IMG" "$KERNEL_IMG" --kernel-offset $(($KERNEL_OFFSET * 1024 / $SECSIZE))

qemu-system-x86_64 -drive file="$IMG",format=raw,if=ide -m 256M -boot c -s -enable-kvm

