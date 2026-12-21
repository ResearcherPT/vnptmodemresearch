# C. GPON / OMCI, An toàn Quang học, PPPoE/VLAN & Tối ưu Dataplane

## 1. Kiến trúc Stack GPON / OMCI Thuần OpenWrt

- **BoB / Laser Frontend**: `optical_frontend.ko`, `airoha_lddla.ko` (EN7571 I2C `0x70`, nạp calibration 512 B từ `reservearea + 0x140477`, cảm biến DDMI/`hwmon`, khóa TX fail-closed).
- **xPON Digital PHY**: `phy-airoha-xpon.ko` (PMA/SCU/K-band EN7523, cổng runtime `en7523_allow_ext_preamble` mặc định `0`, quyền `0600`).
- **xPON MAC / GTC / OMCI**: `xpon.ko`, `airoha-xpon.ko`, `xpon-oam.ko`, `omci.ko` (G.984 O1–O7, PLOAM, AES/OMCC, T-CONT/GEM, giải mã Class 171/84, OLT profile `generic`).
- **WAN Data Plane**: `airoha_eth.ko` (`eth1` — GDM2 / QDMA1).
- **Userspace**: `omci-agent`, `omcictl`, `luci-app-omci`, `gw040ns-gpon` (`START=99` với crash-sentinel), `gw040ns-gpon-guard`, `gw040ns-validate`.

## 2. Cơ chế An toàn Quang học (R2 / R10)

- **Fail-closed O7 & cổng calibration BoB**: Từ chối phát quang nếu `calibrated != 1` hoặc chưa có GPON Serial hợp lệ.
- **Không giả lập thành công OMCI**: Không trả fake ACK cho các ME chưa hỗ trợ (`unsupported = 0`, `fake-responses = 0` trong phiên chạy ổn định thực tế).
- **Hạch toán rogue-ONU trung thực**: Chỉ đếm các lần rearm thực sự đi sau latch phần cứng `EN7571_ROGUE_ONU_STATUS_MASK` (tối đa 3 lần trước khi khóa cứng TX); các lần bring-up/LOS thông thường không làm cạn giới hạn bảo vệ.
- **Đồng bộ alarm latch**: Hai chu kỳ cảnh báo cao công suất TX / dòng bias liên tiếp sẽ khóa TX off (`en7571_quiesce()`), không phụ thuộc vào cờ `tx_enabled`.
- **Khởi động trễ an toàn (`START=99`)**: `en7523_allow_ext_preamble` mặc định tắt khi boot để LAN/Wi-Fi/SSH/LuCI luôn hoạt động độc lập; crash-sentinel (`/etc/gw040ns-gpon-pending`) tự đưa modem về GPON Safe Mode nếu lần kích hoạt trước bị treo/mất điện.

## 3. Giải mã OMCI Class 171 & Cấu hình VLAN/PPPoE (`VERIFIED-HW`)

Trên OLT VNPT Nokia ISAM đã kiểm chứng:
- Firmware gốc VNPT chạy bridge nội bộ nhận **VLAN khách hàng `11`**, sau đó dịch theo **OMCI ME Class 171** (`Extended VLAN tagging operation configuration data`, entity `0x0e01`) sang **PON VLAN `226`** đẩy vào `GEM 257 / T-CONT 0x8000` (cùng các dịch vụ phụ như VLAN `4006`/GEM `271`, VLAN `2515`/GEM `320`).
- Trên OpenWrt, `eth1` nối trực tiếp với bảng phân loại GEM/PON VLAN của `airoha-xpon` → khai báo PPPoE trực tiếp trên **`eth1.226`** (MTU `1500` → `pppoe-wan` đạt chuẩn `1492`).
- Cấu hình OLT profile **`generic`** giữ O5 ổn định và đồng bộ OMCI đầy đủ.

> Lưu ý upstream: `Sirherobrine23/airoha_kernel` (`airoha_all`) đã xử lý vấn đề rò rỉ VLAN chéo giữa các GEM port bằng commit `70750c7a0` (giao nhau ME 84/ME 171 theo G.988, `omci_stage_path_rules()`). Nhãn: `VERIFIED-SRC` (đọc mã nguồn). Chưa có test hành vi với MIB của Nokia ISAM trên mã upstream, nên **không** gửi lại bản vá `950-30` của nhánh OpenWrt này lên upstream (`INFERRED` rằng hai cách tiếp cận cho kết quả tương đương).

## 4. Tối ưu Hiệu năng Upload & Dataplane (`v1.1.3-exp1` → `v1.2.0`)

| Cơ chế | Tóm tắt kỹ thuật | Bằng chứng |
|---|---|---|
| **WAN BQL Minimum `32 KiB`** (`950-35`) | Khắc phục DQL hội tụ về `3036 B` (2 frame) làm nghẽn upload Wi-Fi ở `~130–147 Mbps`; giữ nguyên dynamic scaling phía trên `min_limit` | `VERIFIED-HW` (nâng từ `130–147` lên `264 Mbps` khi thử riêng, `>300 Mbps` ở `v1.1.3-exp1`) |
| **Cô lập OMCI OAM (`skip_bql`) & wake all subqueues** (`950-35`) | Ngăn frame OMCI OAM nội bộ làm nhiễu BQL `tx-7` hoặc gây dừng hàng đợi; wake đủ subqueues trên netdev xPON khi ring dùng chung xả | `VERIFIED-HW` |
| **Per-Subqueue TX Completion Batching** (`950-36`) | Gom `netdev_tx_completed_queue()` theo từng subqueue mỗi NAPI poll & giải phóng `skb` ngoài `q->lock` | `VERIFIED-HW` (TB `5.64` gói/batch, max `64`) |
| **RCU O(1) Service Classifier** (`950-37`) | Bảng RCU bất biến `vid_map[0..4095]` thay khóa + quét tuyến tính 256 slot mỗi gói TX | `VERIFIED-HW` (`v1.2.0`) |
| **Per-CPU Lockless Stats** (`950-38`) | Giảm tranh chấp `atomic64_t` trên ARMv7 32-bit | `VERIFIED-HW` (`v1.2.0`) |
| **Exact-Length RX DMA Sync** (`950-39`) | Đã có sẵn trong `airoha_all` (`2071918b4`, tác giả Benjamin Larsson) | `VERIFIED-HW` (`v1.2.0`) |
| **SMP IRQ Affinity động + `flow_offloading=1`** | Ghim `airoha_eth.0` / `airoha_eth.4` sang CPU1 tách khỏi Wi-Fi `mt7915e` trên CPU0; giữ `flow_offloading_hw=0` | `VERIFIED-HW` |

## 5. Bằng chứng Thực tế Đã Ẩn danh (`VERIFIED-HW`)

Trích số liệu kiểm chứng thực tế trên GW040-NS V1 (gói cước danh định `300 Mbps`, đã lược bỏ IP công cộng, MAC, serial và tài khoản):

```text
# v1.1.3-exp1 / v1.2.0 runtime health
state: 5 (O5-operation)
olt-profile-effective-name: generic
rx-packets: 399 / tx-packets: 399
unsupported: 0, fake-responses: 0
bosa-alarms: 0
xpon_tx_qdma_enq: 281323 (+ 399 OAM = 281722)
xpon_tx_qdma_done: 281722
xpon_tx_qdma_drop: 0, xpon_tx_dma_err: 0, xpon_tx_busy: 0
bql limit_min: 32768 (8/8 TX subqueues)
gw040ns-validate (v1.2.0): PASS=9, WARN=0, FAIL=0
```

- **Tốc độ Internet qua Wi-Fi** (1 phép thử thực tế trên `v1.1.3-exp1`): download `439 Mbps`, upload `349 Mbps` (gói `300 Mbps`). *Lưu ý: đây là kết quả đơn điểm; chưa thực hiện bài stress-test dài hạn nhiều giờ.*
