#!/bin/bash
set -eou pipefail

IMG=test.img
VBR_BIN=vbr.bin
MNT=/mnt/testboot

truncate $IMG -s 96M
sudo losetup -D
LOOPDEV=$(sudo losetup --find --nooverlap --show $IMG -P)
sudo parted -s "$LOOPDEV" mklabel msdos
sudo parted -s "$LOOPDEV" mkpart primary fat32 8MiB 56MiB
sudo partprobe "$LOOPDEV"

sudo mkfs.vfat -F 32 "${LOOPDEV}p1"
sudo dd if=$VBR_BIN of="${LOOPDEV}p1" bs=1 count=3 conv=notrunc
sudo dd if=$VBR_BIN of="${LOOPDEV}p1" bs=1 skip=90 seek=90 count=420 conv=notrunc

sudo mkdir -p $MNT
sudo mount "${LOOPDEV}p1" $MNT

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
qemu-system-x86_64 -drive file=test.img,format=raw,if=ide -m 256M -boot c
