# Building OpenWrt for VNPT iGate GW040-NS (`econet,en7523`)

## Prerequisites

- Linux build host (Ubuntu 22.04/24.04 or WSL2) with standard OpenWrt build dependencies (`build-essential`, `clang`, `flex`, `bison`, `g++`, `gawk`, `gcc-multilib`, `gettext`, `git`, `libncurses5-dev`, `libssl-dev`, `python3-setuptools`, `rsync`, `swig`, `unzip`, `zlib1g-dev`, `file`, `wget`).
- OpenWrt source tree with **EcoNet / Airoha EN7523** (`airoha` or `econet`) target support.

## Integration Steps

1. Clone OpenWrt (or an EN7523-enabled fork) on your Linux build host:
   ```bash
   git clone https://github.com/openwrt/openwrt.git
   cd openwrt
   ./scripts/feeds update -a && ./scripts/feeds install -a
   ```
2. Apply the board overlay and seed config with `apply.sh`:
   ```bash
   ../GW040-NS_openwrt/apply.sh .
   ```
3. Configure and build `initramfs`:
   ```bash
   make menuconfig   # Select Target: Airoha/EcoNet EN7523 -> Profile: VNPT iGate GW040-NS
   make -j$(nproc)
   ```

## Safe Testing (Initramfs via UART / TFTP)

Do **not** overwrite `mtd4` (`tclinux`) or `mtd7` (`tclinux_slave`) until `initramfs-kernel.bin` boots cleanly over serial (`115200 8N1` on `ttyS0`) and Ethernet + MT7916 Wi-Fi are verified.
