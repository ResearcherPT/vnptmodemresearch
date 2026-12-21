# A. Bằng chứng Phần cứng & Board Support — VNPT iGate GW040-NS (V1)

## 1. Cấu hình Phần cứng Chính (`VERIFIED-HW` / `VERIFIED-SRC`)

| Thành phần | Thông số đã xác minh | Ghi chú kỹ thuật |
|---|---|---|
| **SoC** | Airoha / EcoNet **EN7523** (Dual-Core ARMv7 Cortex-A53 32-bit) | `arm,gic-v3`, `arm,psci-0.2` |
| **RAM** | **512 MiB DDR3** (`0x80000000`) | DT stock có khai báo 1 GiB ở một số mẫu; GW040-NS V1 thực tế là 512 MiB |
| **Flash** | **128 MiB SPI-NAND** (`Winbond W25N01KV`) | `page = 2048 B`, `OOB = 96 B`, `erasesize = 128 KiB` (`0x20000`) |
| **UART console** | `uart1` (`0x1fbf0000`, `ttyS0,115200n8`) | 3.3V TTL |
| **Ethernet Switch** | **MT7530** DSA (`airoha,en7523-switch`, `mt7530-mmio`) | 4 cổng LAN `lan1..lan4` qua GDM1 (`eth0`); không có cổng RJ45 WAN rời |
| **Wi-Fi 6 DBDC** | MediaTek **MT7916** (AX3000) trên PCIe | Dùng driver `mt76` (`mt7915e`), RF EEPROM **4096 B** tại `reservearea + 0x04c000` (`chip_id = 0x7916` LE) |
| **Optical Front-End (BoB)** | **EN7571** LDD/LA trên `i2c@1fbf8000` (địa chỉ `0x70`) | Hiệu chuẩn **512 B** (`0x200`, magic `0x07050701` LE tại `+0x94`) ở `reservearea + 0x140477` |
| **WAN quang** | GDM2 (`eth1`, QDMA1) do `airoha-xpon` quản lý | Dữ liệu người dùng chạy trên VLAN cấp qua OMCI (VD: `eth1.226`) |
| **Cảm biến nhiệt SoC** | `airoha,en7523-thermal` (`402-08-thermal-airoha-add-en7523-support.patch`) | Đọc eFuse tại `0x1efbdf20..0x1efbdf28` & `Chip-SCU 0x2f0` (chỉ đọc, không đụng AVS/PTP); `thermal.ko` gốc có chuỗi `E1 IC Thermal sensor not work.` và hàm `get_ptp_pdid` (`VERIFIED-STOCK-RE`); điều kiện chính xác (giá trị `PDIDR`) chưa được đối chiếu với silicon (`INFERRED`) |

> **Cảnh báo hiệu chuẩn**: Tuyệt đối không sao chép dữ liệu `reservearea + 0x04c000` (MT7916 RF EEPROM) hay `reservearea + 0x140477` (EN7571 BoB) giữa các thiết bị khác nhau.

## 2. Bản đồ GPIO, LED & Nút bấm (`VERIFIED-HW` trên GW040-NS V1)

| Chức năng | GPIO (V1) | Cực tính | Ghi chú |
|---|---:|---|---|
| **Optical TX Disable** | `16` | `ACTIVE_HIGH` | Ngắt phát quang vật lý; độc lập với nhóm `pon_pins` |
| **LED Power** (`green:power`) | `27` | `ACTIVE_LOW` | Khớp `power_gpio=1B1B` trong U-Boot cmdline |
| **LED Internet** (`green:wan-online`) | `1` | `ACTIVE_LOW` | Khớp `internet_gpio=01` |
| **LED PON** (`green:pon`) | `10` | `ACTIVE_LOW` | Khớp `dsl_gpio=0a` |
| **LED LOS** (`red:los`) | `6` | `ACTIVE_LOW` | Cảnh báo mất tín hiệu quang / `tx_fault` |
| **Nút Reset** | `0` | `ACTIVE_LOW` | Nhấn nhả ở preinit để vào Failsafe (qua `lan1`) |
| **Nút WPS** | `11` | `ACTIVE_LOW` | — |
| **Nút Wi-Fi** | `26` | `ACTIVE_LOW` | — |
| **LED Wi-Fi 2.4G / 5G** | *(nội bộ MT7916)* | `led-active-low` | `mt76-phy0`, `mt76-phy1` |

### Lưu ý Pinctrl Upstream (`202-29`)
- Bản patch `202-27` (EN7523 pinctrl base) đã được upstream chấp nhận nhưng vẫn liệt kê **pin 28** trong `pon_pins`.
- Cần áp dụng thêm `202-29` (nguồn: `realldz/econet-42x6-openwrt`) để loại trừ pin 28 (= `GPIO 16`, `TX_DISABLE`; `pin = GPIO + 12`) khỏi `pon_pins` khi driver xPON chiếm quyền điều khiển pin. Trong cây `gw040ns-openwrt`, `pon_pins = {29..33}` nên GPIO 16 không xung đột (`VERIFIED-SRC`).

## 3. Khác biệt Revision Có thể có so với PR #25 (`@Ming2k8-Coder`)

Các sai khác dưới đây có thể xuất phát từ **phiên bản bo mạch (hardware revision)** khác nhau — chưa kết luận là lỗi tuyệt đối khi chưa kiểm tra nhãn bo mạch vật lý của từng mẫu:

| Mục | PR #25 (`Ming2k8-Coder`) | Mẫu GW040-NS V1 (`gianguyen14`) | Trạng thái |
|---|---|---|---|
| **Optical Front-End (BoB)** | `MT7570` | **`EN7571`** (I2C `0x70`, magic `0x07050701`) | `VERIFIED-HW` trên V1 |
| **TX Disable GPIO** | `GPIO 38` (`&gpio1 6`) | **`GPIO 16`** (`ACTIVE_HIGH`) | `VERIFIED-HW` trên V1 |
| **LED LOS** | `GPIO 3` | **`GPIO 6`** (`ACTIVE_LOW`) | `VERIFIED-HW` trên V1 |
| **Nút WPS** | `GPIO 9` | **`GPIO 11`** (`ACTIVE_LOW`) | `VERIFIED-HW` trên V1 |
| **LED LAN** | `GPIO 12` | Không có trong `7529_62led.conf` dùng cho mẫu V1 | Cần đối chiếu rev bo mạch |
| **Power / Internet / PON / Reset** | `27` / `1` / `10` / `0` | `27` / `1` / `10` / `0` | Trùng khớp 100% |

## 4. Cổng Switch MT7530 (DSA) & Chế độ Hoạt động

| Cổng vật lý | Giao diện OpenWrt | Ghi chú |
|---|---|---|
| **LAN 1** | `lan1` | Cổng duy nhất lắng nghe **OpenWrt Failsafe**; có helper chuyển WAN2 (`/sbin/gw040ns-wanport wan`) |
| **LAN 2–4** | `lan2`, `lan3`, `lan4` | Mặc định trong `br-lan` (offload chuyển mạch L2 trên silicon MT7530) |
| **CPU conduit** | `eth0` | GDM1 ↔ MT7530 |
| **PON WAN** | `eth1` (VD: `eth1.226`) | GDM2 do `airoha-xpon` quản lý |

## 5. Phạm vi Kiểm chứng

> Bố cục RAM 512 MiB, địa chỉ GPIO, EEPROM `+0x04c000` và các offset phân vùng trong tài liệu này đã được đối chiếu lại với DTS `en7523-vnpt-gw040ns.dts` (`VERIFIED-SRC`); nhãn `VERIFIED-HW` chỉ áp dụng cho những gì đã đo trên modem thật (xem từng bảng).

- **`VERIFIED-HW`**: `v1.2.0-gw040ns` (Linux `6.18.54`, commit `a97b29a`) đã chạy `gw040ns-validate`: `PASS=9, WARN=0, FAIL=0` (O5, OMCI `generic`, 0 cảnh báo quang, BQL 8/8 `32768 B`, SMP IRQ affinity CPU1, bộ nhớ ổn định, sơ đồ MTD dual-slot nguyên vẹn).
- **Chưa kiểm chứng trên phần cứng thật**: Chuỗi patch board-support mới hơn trên Linux `6.18.68` (mới chỉ build-verified ở `gw040ns-openwrt/upstream/`).
