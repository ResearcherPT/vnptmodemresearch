# VNPT iGate GW040-NS (V1) — Tài liệu Phần cứng, Dual-Slot NAND, GPON/OMCI & OpenWrt

> **Thay thế PR #25** (theo đề nghị của [@Ming2k8-Coder](https://github.com/Ming2k8-Coder) tại [#25 comment](https://github.com/ResearcherPT/vnptmodemresearch/pull/25#issuecomment-7909133479)).
> Toàn bộ tài liệu dưới đây **đã ẩn danh** (không chứa flash dump, calibration blob, MAC, serial, mật khẩu hay thông tin thuê bao GPON).

## 1. Phạm vi & Bảng Ghi nhãn Bằng chứng

Mọi kết luận kỹ thuật trong thư mục này được phân loại rõ theo 6 mức:

| Nhãn | Ý nghĩa |
|---|---|
| `VERIFIED-HW` | Đã kiểm chứng trực tiếp trên modem VNPT iGate GW040-NS V1 vật lý |
| `VERIFIED-STOCK-RE` | Đã xác nhận từ dịch ngược firmware/module gốc (`mtd0`/`mtd3`) |
| `VERIFIED-SRC` | Đã xác nhận trực tiếp từ mã nguồn Linux / OpenWrt |
| `MODEL-TESTED` | Đã kiểm chứng trên mô hình mô phỏng / QEMU Digital Twin (chưa phải bằng chứng silicon) |
| `INFERRED` | Giả thuyết có cơ sở, cần kiểm tra thêm trên phần cứng thật |
| `UNIMPLEMENTED` | Chưa triển khai hoặc đang nghiên cứu riêng |

## 2. Cấu trúc Tài liệu

| Tệp | Nội dung |
|---|---|
| [`01-hardware-and-board-support.md`](01-hardware-and-board-support.md) | **A.** Thông số EN7523, MT7530 DSA, MT7916 Wi-Fi 6, EN7571 BoB, bảng GPIO/LED & **khác biệt revision có thể có so với PR #25 của Ming2k8-Coder** |
| [`02-nand-bootloader-and-recovery.md`](02-nand-bootloader-and-recovery.md) | **B.** Phân vùng SPI-NAND Dual-Slot, EcoNet BMT v1/`RAWB`, ECC strap, `HDR2`/FIT, `CONFIG_CMDLINE_EXTEND`, cứu hộ thực tế & liên kết `firmware-utils#104` |
| [`03-gpon-omci-and-dataplane.md`](03-gpon-omci-and-dataplane.md) | **C.** Stack GPON/OMCI thuần OpenWrt, an toàn quang học R10, giải mã OMCI Class 171 (`eth1.226`), tối ưu `v1.2.0` & bằng chứng phần cứng ẩn danh |
| [`04-open-research-and-digital-twin.md`](04-open-research-and-digital-twin.md) | **D.** Hạng mục đang nghiên cứu: lỗi JFFS2 `-EBADMSG (-74)`, W25N01KV partial-page/DMA `2176 B`, HW NAT/PPE `v1.3.0`, Digital Twin QEMU & trạng thái upstream |

## 3. Liên kết Chính

- Mã nguồn & hướng dẫn build đầy đủ: https://github.com/gianguyen14/gw040ns-openwrt
- Bản phát hành ổn định hiện tại (`v1.2.0-gw040ns`, Linux `6.18.54`, kiểm chứng phần cứng `PASS=9, WARN=0, FAIL=0`): https://github.com/gianguyen14/gw040ns-openwrt/releases/tag/v1.2.0-gw040ns
- Upstream `mkvnpt-hdr2` (`openwrt/firmware-utils`): https://github.com/openwrt/firmware-utils/pull/104
- Trao đổi upstream kernel (`Sirherobrine23/airoha_kernel`): https://github.com/Sirherobrine23/airoha_kernel/issues/11
- Nghiên cứu nền tảng trước đó (PR #25, đã đóng): https://github.com/ResearcherPT/vnptmodemresearch/pull/25 và https://github.com/Ming2k8-Coder/GW040-NS_openwrt

## 4. Ghi công & Ranh giới Bản quyền

- **Ghi công**:
  - **Expl01tHunt3r / ResearcherPT** (`ResearcherPT/vnptmodemresearch`, `openwrt-gw040ns`) — nền tảng nghiên cứu modem VNPT & `reservearea`.
  - **Ming2k8-Coder** (`Ming2k8-Coder/GW040-NS_openwrt`, PR #25) — tài liệu `/proc/mtd`, PCIe BDF, `led.conf` và dịch ngược ban đầu cho GW040-NS.
  - **Long Ngo Tien (`realldz`)** (`realldz/econet-42x6-openwrt`) — nền tảng OpenWrt EN7523 Linux 6.18, `202-29` pinctrl, `omci-agent`/`luci-app-omci`.
  - **Benjamin Larsson (`banan`)** & **Matheus Sampaio Queiroga (`Sirherobrine23`)** (`airoha_kernel`) — kiến trúc `airoha_eth`, PCS SerDes, xPON/BoB subsystem.
  - **idiazraz** (`alphawrt-gn630e`) & **Cris7015** (`xr500v-openwrt`) — tham chiếu fail-closed O7, EN7571 latch-off & S1 sleep window.
- **Bản quyền**:
  - Các tài liệu Markdown gốc trong `openwrt-gw040-ns/` đóng góp theo giấy phép **`CC BY-NC-SA 4.0`** của `vnptmodemresearch` (ghi công `Expl01tHunt3r`).
  - Mọi đoạn mã kernel/DTS/patch/script được tham chiếu từ `gw040ns-openwrt` hoặc Linux/OpenWrt giữ nguyên giấy phép gốc (`GPL-2.0-only`, `(GPL-2.0-only OR BSD-2-Clause)`, hoặc `GPL-2.0-or-later`) — **không đổi giấy phép mã GPL sang `CC BY-NC-SA 4.0`**.
