#!/bin/bash
set -euo pipefail

IMG=/tmp/testimg.img
VBR_BIN=vbr.bin
MNT=/mnt/testboot
BPBMAKE=tools/bpbmake
KERNEL_ETCH=tools/kernel_etch
SECSIZE=512
BTRFS_SIZE=4096
KERNEL_IMG=/tmp/kernel.bin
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

# FIXME: BIOS REQUIRES KERNEL > 64KiB otherwise bad vars TODO fix
truncate "$KERNEL_IMG" -s $((8192 * 16))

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

# Now the fun stuffs
truncate "$IMG" -s 192M
LOOPDEV=$(sudo losetup --find --nooverlap --sector-size $SECSIZE --show "$IMG" -P)
sudo parted -s "$LOOPDEV" mklabel gpt
sudo parted -s "$LOOPDEV" mkpart bios_boot 1MiB 8MiB
sudo parted -s "$LOOPDEV" set 1 bios_grub on
sudo parted -s "$LOOPDEV" mkpart primary btrfs 8MiB 136MiB
sudo parted -s "$LOOPDEV" name 2 MainSYS
sudo partprobe "$LOOPDEV"

sudo mkfs.btrfs -f -M -L MainSYS -s $BTRFS_SIZE -n $BTRFS_SIZE "${LOOPDEV}p2" 
sudo dd if="$VBR_BIN" of="${LOOPDEV}p2" bs=512 count=16 conv=notrunc
sudo "$BPBMAKE"     "$IMG" --entry gpt2 --sector-size $SECSIZE
sudo "$KERNEL_ETCH" "${LOOPDEV}p2" "$KERNEL_IMG" --kernel-offset $(($KERNEL_OFFSET * 1024 / $SECSIZE))

sudo mkdir -p "$MNT"
sudo mount "${LOOPDEV}p2" "$MNT"

sudo mkdir -p "$MNT/boot/grub"
sudo grub-install --target=i386-pc --boot-directory="$MNT/boot" --modules="part_gpt btrfs chain biosdisk" "$LOOPDEV"
sudo tee "$MNT/boot/grub/grub.cfg" > /dev/null <<EOF
set timeout=5
set default=0

menuentry "Test" {
    insmod part_gpt
    insmod chain
    set root=(hd0,gpt2)
    chainloader +1
}
EOF

sudo umount "$MNT"
qemu-system-x86_64 -drive file="$IMG",format=raw,if=ide -m 256M -boot c -s

# qemu-system-x86_64 \
#   -drive file="$IMG",format=raw,if=none,id=disk \
#   -device virtio-scsi-pci,id=scsi0 \
#   -device scsi-hd,drive=disk,bus=scsi0.0,\
# logical_block_size=4096,physical_block_size=4096 \
#   -m 256M
