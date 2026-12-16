#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-or-later
# Apply VNPT iGate GW040-NS board overlay and seed config to an OpenWrt source tree.
# Usage: ./apply.sh /path/to/openwrt

set -e

OPENWRT_DIR="${1:-../openwrt}"
SCRIPT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"

if [ ! -d "$OPENWRT_DIR/target/linux" ]; then
    echo "[-] Invalid OpenWrt directory: $OPENWRT_DIR" >&2
    exit 1
fi

TARGET_DIR="$OPENWRT_DIR/target/linux/airoha"
if [ ! -d "$TARGET_DIR/en7523" ] && [ -d "$OPENWRT_DIR/target/linux/econet" ]; then
    TARGET_DIR="$OPENWRT_DIR/target/linux/econet"
fi

echo "[+] Applying GW040-NS overlay to $TARGET_DIR"
mkdir -p \
    "$TARGET_DIR/dts" \
    "$TARGET_DIR/image" \
    "$TARGET_DIR/base-files/etc/board.d" \
    "$TARGET_DIR/base-files/etc/hotplug.d/firmware" \
    "$TARGET_DIR/base-files/etc/uci-defaults" \
    "$TARGET_DIR/base-files/sbin"

cp "$SCRIPT_DIR/openwrt-target/dts/en7523-vnpt-gw040ns.dts" "$TARGET_DIR/dts/"
cp "$SCRIPT_DIR/openwrt-target/image/gw040ns.mk" "$TARGET_DIR/image/"

if [ -f "$TARGET_DIR/image/en7523.mk" ]; then
    grep -q "gw040ns.mk" "$TARGET_DIR/image/en7523.mk" || echo "include gw040ns.mk" >> "$TARGET_DIR/image/en7523.mk"
else
    grep -q "gw040ns.mk" "$TARGET_DIR/image/Makefile" || echo "include gw040ns.mk" >> "$TARGET_DIR/image/Makefile"
fi

cp "$SCRIPT_DIR/openwrt-target/base-files/etc/board.d/02_network" "$TARGET_DIR/base-files/etc/board.d/"
cp "$SCRIPT_DIR/openwrt-target/base-files/etc/hotplug.d/firmware/11-mt76-caldata" "$TARGET_DIR/base-files/etc/hotplug.d/firmware/"
cp "$SCRIPT_DIR/openwrt-target/base-files/etc/uci-defaults/99_gw040ns_defaults" "$TARGET_DIR/base-files/etc/uci-defaults/"
cp "$SCRIPT_DIR/openwrt-target/base-files/sbin/gw040ns-wanport" "$TARGET_DIR/base-files/sbin/"

chmod +x \
    "$TARGET_DIR/base-files/etc/board.d/02_network" \
    "$TARGET_DIR/base-files/etc/hotplug.d/firmware/11-mt76-caldata" \
    "$TARGET_DIR/base-files/etc/uci-defaults/99_gw040ns_defaults" \
    "$TARGET_DIR/base-files/sbin/gw040ns-wanport"

cp "$SCRIPT_DIR/seed/gw040ns.config" "$OPENWRT_DIR/.config"
echo "[+] Done. Run 'make defconfig && make -j\$(nproc)' in $OPENWRT_DIR"
