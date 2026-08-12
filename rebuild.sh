#!/usr/bin/env bash

#
# Quick and dirty script to clean and rebuild with latest blobs for my develoopment setup
#
# After run: heimdall flash --BOOT boot.img
#

rm -v blob/Image
rm -v blob/dtb
rm -v blob/ramdisk
make ARCH=aarch64 CROSS_COMPILE=aarch64-linux-gnu- clean

cp /home/leah/hugedisk/mainline/universal9820/linux/out/arch/arm64/boot/Image.gz blob/Image
cp /home/leah/hugedisk/mainline/universal9820/linux/out/arch/arm64/boot/dts/exynos/exynos9820-beyond2lte.dtb blob/dtb
cp /home/leah/hugedisk/buildroot-jackpotlte/output/images/rootfs.cpio.lz4 blob/ramdisk
make ARCH=aarch64 CROSS_COMPILE=aarch64-linux-gnu- all

mkbootimg --kernel uniLoader --output boot.img
