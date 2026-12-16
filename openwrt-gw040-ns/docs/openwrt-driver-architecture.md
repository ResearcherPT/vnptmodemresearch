# GW040-NS OpenWrt Driver & Hardware Architecture Reference

Dựa trên mã giả C dịch ngược từ `eth_ko.c`, `eth_ephy_ko.c`, `xpon_ko.c`, `phy_ko.c`, `fe_core_ko.c`, và `libxpon.so.1`.

## 1. Ethernet Switch (`MT7530` GSW trong `eth_ko.c`)

- **Chip ID Register:** `0xbfb5fffc` (`(val & 0xffff0000) == 0x75300000` -> `MT7530`, `swicVendor = 10`).
- **Port Mapping (`init_ethernet_port_map` trên EN7523):**
  - `lan_port_map[0..3]` = `{ 1, 2, 3, 4 }` -> 4 cổng LAN vật lý nối vào switch port `1`, `2`, `3`, `4` (`eth0.1`–`eth0.4`).
  - `wan_port_id` = `0xffffffff` (không có cổng Ethernet WAN vật lý; uplink đi qua `pon` / `xpon`).

## 2. `/dev/pon` IOCTL Architecture (`pon_mci_ioctl` trong `xpon_ko.c`)

`pon_mci_ioctl` phân nhánh theo magic byte `(cmd >> 8) & 0xff`:

| Magic | Handler | Chức năng |
|---|---|---|
| `0xd7` | `phy_cmd_proc` | Điều khiển PON PHY (`phy.ko`, `0x1faf*`) |
| `0xd8` | `epon_cmd_proc` | EPON MAC |
| `0xd9` | `gpon_cmd_proc` | GPON MAC (PLOAM, ONU ID, SN/Passwd, GEM, T-CONT) |
| `0xda` | `if_cmd_proc` | Cấu hình netdev interface (`pon`, `omci`) |
| `0xdb` | `fdet_cmd_proc` | Frame detection |

## 3. Trình tự nạp GPON từ Userspace (`/usr/script/lib_xpon`)

1. `insmod phy.ko` (`pon_phy@1faf0000`)
2. `insmod xpon.ko` (`xpon@1fb64000`, `pon_hsgmii@1fa65000`)
3. `taskset 2 insmod xpon_int.ko` (đăng ký `xpon_isr` -> `__ECNT_HOOK(0x19, 0)`)
4. `ifconfig pon up` & `ifconfig omci up`
5. `insmod xponmap.ko` & `insmod gpon_flow.ko`
6. Khởi chạy `/userfs/bin/omci` (`dlopen libapi_omci_adpt.so` -> `libxpon.so.1` -> `/dev/pon`, `/dev/gpon_flow`, `/dev/xponmap`, `/dev/ponvlan`).

## 4. Các cờ phần cứng cốt lõi từ `/userfs/profile.cfg` (`248` cờ `=y`)

- **SoC & Flash:** `TCSUPPORT_CPU_EN7523=y`, `TCSUPPORT_NAND_FLASH=y`, `TCSUPPORT_NAND_BMT=y`, `TCSUPPORT_GPON_DUAL_IMAGE=y`, `TCSUPPORT_CT_UPG_PINGPONG=y`.
- **Wi-Fi & Offload:** `TCSUPPORT_FIRST_IF_MT7916D=y`, `TCSUPPORT_WLAN_MT7916D=y`, `TCSUPPORT_NPU=y`, `TCSUPPORT_NPU_WIFI_OFFLOAD=y`, `TCSUPPORT_WLAN_MT7916_TXOFFLOAD=y`.
- **GPON & OMCI:** `TCSUPPORT_WAN_GPON=y`, `TCSUPPORT_OMCI=y`, `TCSUPPORT_OMCI_EXTENDED_MSG=y`, `TCSUPPORT_OMCI_CTC=y`, `TCSUPPORT_OMCI_DOT1AG=y`, `TCSUPPORT_HGU_OMCI_MIB_UPLOAD_PPTP_ETH_UNI=y`, `TCSUPPORT_GPON_MAPPING=y`, `TCSUPPORT_GPON_DOWNSTREAM_MAPPING=y`.

## 5. Optical BOSA / Laser Driver (`MT7570` qua I2C `SIF` trong `phy_ko.c` + `sif_ko.c`)

- **Chip điều khiển quang (BOB / BOSA):** **MediaTek `MT7570`** (`mt7570_init`, `mt7570_sw_reset`, `mt7570_APD_initialization`, `mt7570_RSSI_calibration`, `mt7570_TxSD_level_calibration`).
- **Giao tiếp I2C:** Qua `i2c@1fbf8000` (`sif.ko`: `SIF_X_Read` / `SIF_X_Write` bọc bởi `phy_I2C_read` / `phy_I2C_write`).
- **DDMI / SFF-8472 Telemetry:** `mt7570_temperature_get_8472`, `mt7570_supply_voltage_get_8472`, `mt7570_bias_current_get_8472`, `mt7570_RSSI_current`, `mt7570_MPD_current`.
- **Laser TX Enable/Disable:** `GPIO 38` (`&gpio1 6`, `LED_PHY_TX_POWER_DISABLE`).
