#!/bin/bash
set -eou pipefail

TMPDIR="$(mktemp -d)"
IMG="${TMPDIR}/testimg.img"
VBR_BIN=vbr.bin
MNT=/mnt/testboot
BPBMAKE=tools/bpbmake
KERNEL_ETCH=tools/kernel_etch
SECSIZE=512
BTRFS_SIZE=4096
KERNEL_IMG="${TMPDIR}/kernel.bin"
KERNEL_OFFSET=80  # unit is KiB

# FIXME: PATH ASSUMPTION MADE...
KERNEL_IMG=build/src/kernel/kernel.bin
VBR_BIN=build/src/boot/boot.bin

if [[ ! -f "$KERNEL_IMG" ]]; then
    echo "Kernel binary \`${KERNEL_IMG}\` doesnt exist lmao build it first cro"
    exit 1
fi

if (( $(stat -c%s "$KERNEL_IMG") > $((700 * 1024 * 1024)) )); then
    echo "Kernel is bigger than 700 MiB! WRITE A BOOTSTRAPPER PLEASE"
    exit 1
fi

# Chores:
cleanup() {
    if mountpoint -q "$MNT"; then
        sudo umount "$MNT"
    fi

    if [[ -n "${LOOPDEV:-}" ]]; then
        sudo losetup -d "$LOOPDEV" 2>/dev/null || true
    fi
}

trap cleanup EXIT

truncate "$IMG" -s 192M
LOOPDEV=$(sudo losetup --find --nooverlap --sector-size $SECSIZE --show "$IMG" -P)
sudo parted -s "$LOOPDEV" mklabel msdos
sudo parted -s "$LOOPDEV" mkpart primary fat32 8MiB 136MiB
sudo partprobe "$LOOPDEV"

sudo mkfs.btrfs -f -M -L MainSYS -s $BTRFS_SIZE -n $BTRFS_SIZE "${LOOPDEV}p1" 
sudo dd if="$VBR_BIN" of="${LOOPDEV}p1" bs=512 count=16 conv=notrunc
sudo "$BPBMAKE"     "$IMG" --entry mbr1 --sector-size $SECSIZE
sudo "$KERNEL_ETCH" "${LOOPDEV}p1" "$KERNEL_IMG" --kernel-offset $(($KERNEL_OFFSET * 1024 / $SECSIZE))

sudo mkdir -p "$MNT"
sudo mount "${LOOPDEV}p1" "$MNT"

sudo mkdir -p "$MNT/boot/grub"
sudo grub-install --target=i386-pc --boot-directory="$MNT/boot" --modules="part_msdos fat biosdisk" "$LOOPDEV"
sudo tee "$MNT/boot/grub/grub.cfg" > /dev/null <<EOF
set timeout=5
set default=0

menuentry "Test" {
    insmod part_msdos
    insmod chain
    set root=(hd0,1)
    chainloader +1
}
EOF

sudo umount "${LOOPDEV}p1"
qemu-system-x86_64 -drive file="$IMG",format=raw,if=ide -m 256M -boot c -s -enable-kvm
