# D. Hạng mục Đang Nghiên cứu, Chưa Xác minh & Digital Twin

> Tài liệu này tách biệt rõ các **vấn đề mở / giả thuyết / mô phỏng** khỏi các sự thật đã kiểm chứng trên phần cứng ở mục A–C.

## 1. Lỗi NAND / JFFS2 `-EBADMSG (-74)` sau Mất điện Đột ngột

| Phát hiện | Nhãn bằng chứng | Chi tiết |
|---|---|---|
| Triệu chứng thực tế trên GW040-NS V1 | `VERIFIED-HW` | `jffs2: cannot read OOB for EB at 00ac0000, requested 8 bytes, read 8 bytes, error -74` khi mount `mtd6` (`rootfs_data`) sau mất điện đột ngột |
| Patch `029-13` (pre-fill `0xff`) | `VERIFIED-SRC` | **Đã có sẵn** trong `linux-6.18.54/drivers/spi/spi-airoha-snfi.c:779-783` — không phải nguyên nhân thiếu patch |
| Ghi DMA vượt 32 B | `VERIFIED-SRC` | `spi-airoha-snfi.c` lập trình `round_up(offs + len, 64) = 2176 B` vào cả `REG_SPI_NFI_SECCUS_SIZE` và `REG_SPI_NFI_SNF_MISC_CTL2` (vượt `2048 + 96 = 2144 B` của W25N01KV) |
| Hành vi thực của silicon W25N01KV ở 32 xung thừa | `INFERRED` | Cần logic analyzer hoặc đọc thanh ghi trạng thái `0xC0` trên modem thật |
| Tái hiện không inject ECC trên QEMU (`ecc-mode=ud1-partial`) | `MODEL-TESTED` | Cold reboot tái hiện lỗi `-74` (tại EB `00f00000`); A/B đối chứng `ecc-mode=none` lưu dữ liệu bền vững |
| Stress test 1.000 chu kỳ (`nand_stress_1000.py`) | `MODEL-TESTED` | Đã thử nghiệm 6 giả thuyết (`ud1-partial`, `power-cut-torn`, `bad-block-no-bmt`, `bad-block-with-bmt`, `atomic-single-pass`, `ubifs-leb-sim`) |

**Nguyên tắc an toàn hiện tại**:
- Không bỏ qua `-EBADMSG`, không tự động format `rootfs_data`.
- Chưa chuyển sang UBI/UBIFS trên firmware production cho tới khi xác minh đầy đủ tương thích bootloader, `HDR2`/FIT, dual-slot và sysupgrade.
- Bảo vệ hiện hành: `/lib/preinit/81_gw040ns_overlay_guard` chuyển sang `ramoverlay` tạm để không mất dữ liệu.

## 2. Tăng tốc Phần cứng PPE / HW NAT (`v1.3.0` — thử nghiệm, nhánh riêng)

- **Chưa gộp vào `v1.2.0` stable.** Bản thử nghiệm `v1.3.0-exp3-gw040ns` (prerelease) luôn **TẮT sau mỗi lần khởi động**, chỉ hỗ trợ chiều LAN→GPON và **chưa được kiểm chứng trên phần cứng thật**.
- `VERIFIED-STOCK-RE` (`hw_nat.ko` của GW040-NS, nạp bằng `SRAM_FOE_NUM=7`, `PPE_FOE_LEN` mặc định 64): `gPpeFoeSize = 64`, `TB_CFG BIT(3) = 0`, 512 entry SRAM. Chế độ 80 B chỉ xuất hiện ở hàm in debug của IPv6. Firmware gốc chỉ ghi `PPE_GLO_CFG.EN` lúc khởi tạo/gỡ module, không bao giờ đọc bit BUSY, và xóa entry tại chỗ khi đang chạy.
- `VERIFIED-SRC`: `364d5a16f`, `b04cf6cb8`, `58c59825c` có trong `airoha_all`.
  - `b04cf6cb8` (layout IPv6 80 B) **không áp dụng** cho GW040-NS vì firmware gốc dùng 64 B (`VERIFIED-STOCK-RE`).
  - `58c59825c` (QDMA back-pressure) mới chỉ được nghiên cứu: đường GPON dùng queue theo từng T-CONT nên ánh xạ queue 0 chưa phù hợp (`INFERRED`), chưa A/B trên phần cứng.
- `MODEL-TESTED`: cổng dừng PPE fail-closed được kiểm bằng model checker trạng thái và mô hình tham chiếu mức thanh ghi, dưới nhiều "hồ sơ hành vi phần cứng" (BUSY có bao trọn write-back hay không, write-back một phần hay cả entry, cổng SRAM khi PPE dừng). Còn một trường hợp **chưa thể chặn bằng phần mềm** (write-back cả entry muộn, không giới hạn thời gian). **Kết quả mô hình không phải bằng chứng silicon.**
- Trên `v1.2.0`, `eth1` chủ động trả `-EOPNOTSUPP` cho `TC_SETUP_BLOCK`/`TC_SETUP_FT` để chặn deadlock `nft` ở trạng thái D-state.
- Chi tiết: <https://github.com/gianguyen14/gw040ns-openwrt/blob/main/docs/en7523-hw-acceleration.md> (mục 10–11).

## 3. Các Hạng mục Tối ưu Chưa Xác minh Độc lập

| Hạng mục | Trạng thái | Ghi chú |
|---|---|---|
| **EN7523 egress trTCM bucket shift** (`950-33`) | `VERIFIED-STOCK-RE` + `build-tested` | `qdma_wan.ko` mã hóa `(1024 << shift)` (CBS=5, PBS=6) thay vì `1 << shift` (15); chưa chạy A/B tốc độ độc lập trên phần cứng |
| **GPON S1 Sleep Window** (`950-32`) | `VERIFIED-STOCK-RE` + `RFC` | `xpon.ko` ghi `0x43a8 = 0xffffffff` & `0x43a4 |= BIT(30)` (tham chiếu `Cris7015/xr500v-openwrt`); chưa chạy A/B tốc độ độc lập trên phần cứng |
| **TX CSUM / SG / TSO trên GDM2 GPON** | Bảo vệ tắt | `airoha_eth.c` ghi nhận nguy cơ stall sau vài MiB; FW gốc dùng engine `tso2.ko` riêng |
| **MT7916 WED (`mtk_wed`)** | Không hỗ trợ | EN7523 dùng NPU độc quyền + `mt_whnat.ko`, không có khối WED/WDMA mainline |
| **QDMA1 HW GRO (LRO)** | Tắt bảo vệ (`950-29`) | Xung đột chia sẻ QDMA1 với kênh điều khiển xPON (`-EBUSY`); software GRO vẫn bật |
| **QDMA1 TX IRQ moderation** | Giữ `TX_IRQ_THR=1` | `qdma_dev_init()` gốc không gọi `qdma_set_tx_delay()` và ngữ nghĩa timer `0x0060` chưa xác minh |

## 4. EN7523 Digital Twin (QEMU)

Một dự án nội bộ (chưa công khai) mô phỏng EN7523 để debug offline không cần modem vật lý. Phần công khai gồm đặc tả thanh ghi PPE, layout FOE và vector kiểm thử trong `gw040ns-openwrt` (`docs/en7523-ppe-twin-spec.md`, `tests/twin/`). Mọi kết quả từ mô phỏng mang nhãn `MODEL-TESTED`:
- Boot được OpenWrt `v1.2.0` (`6.18.54`, SMP 2 nhân) trong QEMU tới prompt đăng nhập; `mt7530-mmio` gắn `lan1..lan4`, `airoha_eth` khởi tạo `QDMA0/1` + `PPE` SRAM 512 entry.
- Kernel gốc `4.4.115` boot tới `mount_block_root()` (chưa mount xong rootfs vì mô hình SNFI/BMT stock chưa hoàn tất).
- **Chưa mô phỏng**: PCIe/MT7916, WED/NPU, cầu nối xPON tới OLT giả/PPPoE.
- **Thận trọng:** việc QEMU tái hiện được lỗi `-74` chỉ cho biết mô hình của chúng tôi **có thể** gây lỗi đó; nó **không** chứng minh nguyên nhân trên silicon W25N01KV (mục 1: `INFERRED`).

## 5. Trạng thái Đóng góp Upstream

- **`openwrt/firmware-utils#104`**: `mkvnpt-hdr2` (đã mở PR, build/host-verified).
- **`Sirherobrine23/airoha_kernel#11`** (`airoha_all`, Linux `6.18.64`): đã chuẩn bị 4 nhánh PR độc lập (build lại riêng từng nhánh trên `airoha_all` @ `264e02997`: `checkpatch.pl --strict` sạch, ARM cross-compile `W=1` với `BQL=y` và `BQL=n`; trạng thái từng PR được cập nhật tại issue #11):
  - PR1 (`950-33`): EN7523 egress trTCM byte-mode bucket shift.
  - PR2 (`950-35` core): wake all xPON TX subqueues, cô lập `skip_bql` cho OMCI OAM, EN7523 GPON WAN `limit_min = 32768`.
  - PR4 (`950-15`/`950-18`): tách lớp generic `airoha_lddla` (optional `.tx_enable`) & bảo vệ an toàn TX/rogue trên EN7571.
  - PR5 (`950-32`, RFC): GPON S1 sleep window trên EN7523.
  - *(Đã bỏ qua `950-30` vì upstream đã có commit `70750c7a0` (`VERIFIED-SRC`), `950-39` vì đã có commit `2071918b4`, và phần lớn `950-36` vì đã có `airoha_tx_bql_flush()`.)*
