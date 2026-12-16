# VNPT iGate GW040-NS — OpenWrt Port

OpenWrt board support, hardware documentation, and reverse-engineering tooling for the **VNPT iGate GW040-NS** (`airoha,en7523` / `econet,en7523`, dual-core Cortex-A53, 512 MB DDR3, 128 MB SPI NAND, `MT7530` switch, `MT7916` AX3000 DBDC Wi-Fi 6, `MT7570` GPON BOSA).

## Repository Structure

```text
GW040-NS_openwrt/
├── apply.sh                        # Overlay installer for OpenWrt buildroot
├── BUILD.md                        # Build & safe TFTP/UART test instructions
├── LICENSE                         # GPL-2.0-or-later
├── seed/
│   └── gw040ns.config              # OpenWrt .config seed (airoha/en7523)
├── openwrt-target/
│   ├── dts/en7523-vnpt-gw040ns.dts # Device Tree (upstream en7523.dtsi based)
│   ├── image/gw040ns.mk            # Image build definition
│   ├── include/ecnt_pon_ioctl.h    # Extracted /dev/pon UAPI ioctl header (133 ioctls)
│   ├── src/                        # ecnt_ponctl GPON diagnostic CLI
│   └── base-files/                 # 02_network, 11-mt76-caldata, uci-defaults, gw040ns-wanport
├── docs/
│   ├── stock-gw040ns.dts           # Decompiled stock FDT blob
│   ├── openwrt-driver-architecture.md
│   ├── gpon-register-and-ioctl-map.md
│   ├── omci-userspace-map.md
│   ├── gpon-kernel-strings.txt
│   └── GW040NS_MASTER_GUIDE.md
├── scripts/
│   ├── re/                         # Firmware/FIT/SquashFS/Ghidra extraction & RE scripts
│   └── device/                     # Live SSH/Telnet GPON probing scripts
└── dump/
    └── MD5SUMS.txt                 # Checksums for local SPI NAND backups (gitignored)
```

## Verified Hardware Summary

- **SoC:** `airoha,en7523` (Dual-core ARMv7 Cortex-A53, `arm,gic-v3`, `arm,psci-0.2`, 512 MB DDR3)
- **Serial Console:** `ttyS0,115200n8` (`uart1` @ `0x1fbf0000`)
- **Ethernet Switch:** `MT7530` GSW (`0xbfb5fffc`), 4x LAN (`eth0.1`–`eth0.4`), no physical RJ45 WAN
- **Wi-Fi 6 DBDC:** MediaTek `MT7916` on `pcie0`, calibration EEPROM in `reservearea` (`mtd11`) @ `0x4c000` (`4096` bytes)
- **GPON / BOSA:** `xpon@1fb64000`, `pon_phy@1faf0000`, `pon_hsgmii@1fa65000`, `MT7570` BOSA over `i2c@1fbf8000` (`SIF`), TX laser disable on `&gpio1 6` (GPIO `38`)
- **LEDs & Buttons (`led.conf` + `cmdline`):**
  - LEDs: Power (`GPIO 27`), Internet (`GPIO 1`), LOS (`GPIO 3`), PON (`GPIO 10`), LAN (`GPIO 12`)
  - Buttons (`gpio-keys`): Reset (`GPIO 0`), WPS (`GPIO 9`)
- **Sanitized Stock `/proc/cmdline`:**
  ```text
  sdram_conf=0x00108893 vendor_name=ECONET Technologies Corp. product_name=xPON ONU ethaddr=xx:xx:xx:xx:xx:xx snmp_sysobjid=1.2.3.4.5 country_code=ff ether_gpio=0c power_gpio=1B1B dsl_gpio=0a internet_gpio=01 multi_upgrade_gpio=0b0a03010604051b1a00000000000000 onu_type=2 qdma_init=33 root=/dev/mtdblock6 ro console=ttyS0,115200n8 earlycon bootflag=1 serdes_sel=0
  ```

## Quick Start

See [BUILD.md](BUILD.md) to apply `openwrt-target/` via `./apply.sh` and build `initramfs-kernel.bin` / `sysupgrade.bin`.
