# B. SPI-NAND Dual-Slot, Bootloader `HDR2`-FIT & Cứu hộ

## 1. Sơ đồ Phân vùng 128 MiB SPI-NAND (`VERIFIED-HW` / `VERIFIED-STOCK-RE`)

Thiết kế OpenWrt giữ nguyên vẹn Slot A (firmware gốc VNPT) và khóa `read-only` toàn bộ phân vùng nhạy cảm/hiệu chuẩn:

| Phân vùng | Địa chỉ bắt đầu | Kích thước | Quyền DTS | Chức năng |
|---|---|---|---|---|
| `bootloader` | `0x00000000` | `512 KiB` (`0x80000`) | `read-only` | ATF BL2/BL32 + U-Boot gốc (`G040E500000003`, load `0x81e00000`) |
| `romfile` | `0x00080000` | `256 KiB` (`0x40000`) | `read-only` | Cấu hình mặc định VNPT |
| `tclinux` | `0x000c0000` | `30 MiB` (`0x1e00000`) | `read-only` | **Slot A — Firmware gốc VNPT** (giữ nguyên để rollback) |
| `tclinux_slave` | `0x01ec0000` | `30 MiB` (`0x1e00000`) | **RW (`denx,fit`)** *(RO ở ảnh RAM)* | **Slot B — OpenWrt** (`openwrt,fit-offset = <0x100>` tự cắt `kernel`, `rootfs`, `rootfs_data`) |
| `config` | `0x03cc0000` | `1 MiB` (`0x100000`) | `read-only` | JFFS2 runtime FW gốc |
| `userdata` | `0x03dc0000` | `10 MiB` (`0xa00000`) | `read-only` | Dữ liệu ứng dụng FW gốc |
| `safedata` | `0x047c0000` | `10 MiB` (`0xa00000`) | `read-only` | SafeGate FW gốc |
| `reservearea` | `0x06dc0000` | `2 MiB` (`0x200000`) | `read-only` | **MT7916 EEPROM (`+0x04c000`) + backup romfile (`+0x080000`) + EN7571 BoB (`+0x140477`)** |
| `bootflag` | `0x06fc0000` | **`128 KiB` (`0x20000`)** | **RW** *(RO ở ảnh RAM)* | Đúng **1 eraseblock cô lập** chứa byte `bootflag` (`'0'` Slot A / `'1'` Slot B) tại `+0x0` |
| `bmt_pool` *(chỉ map RO ở ảnh RAM-boot)* | `0x07000000` | `16 MiB` (`0x1000000`) | **`read-only`** *(ẩn ở sysupgrade)* | Vùng **EcoNet BMT v1 (`"BMT"`) + BBT (`"RAWB"`)** |

## 2. Cảnh báo BMT & SPI-NAND ECC Strap (`VERIFIED-STOCK-RE`)

- **EcoNet BMT v1 + `RAWB` hai tầng** nằm trong `0x07000000..0x08000000`:
  - **Không bật `mediatek,bmt-v2`**: không tương thích BMT v1 của EcoNet và có thể ghi đè bảng ánh xạ.
  - **Không bật `900-airoha-bmt-support.patch` (`airoha_bmt.c`)**: bỏ sót tầng 1 (`RAWB` shift) và tự gọi `reconstruct_from_oob()` ghi đè NAND nếu parse lệch.
- **ECC Strap (`SCU[0x1fb00284]` BIT(8))**: `0` = Flash On-Die ECC (khớp Linux `spi-airoha-snfi.c`); `1` = SNFI HW BCH ECC. Phải xác nhận `BIT(8) == 0` và SHA-256 của 4 phân vùng gốc (`bootloader`, `romfile`, `reservearea`, `bootflag`) trước khi ghi Flash lần đầu.
- **Bảo vệ `bootflag`**: helper `gw040ns-bootflag` kiểm tra đồng thời **tên (`bootflag`), offset tuyệt đối (`0x06fc0000`), size (`128 KiB`), erasesize (`128 KiB`), giá trị byte 0 (`0x30`/`0x31`/`0xff`)**, đọc-sửa-ghi trọn block 128 KiB và `cmp` đối chiếu sau khi ghi.

## 3. Header `HDR2` (256 B), FIT & Giới hạn Bộ nhớ RAM

U-Boot gốc (`flash imgread 2048; bootm`) bỏ qua **256 B đầu (`+0x100`)** trước magic FIT `0xd00dfeed`:

| Offset | Kích thước | Giá trị |
|---|---|---|
| `0x00` | 4 B | `"HDR2"` |
| `0x04` | 4 B | `hdr_len = 0x00000100` (LE) |
| `0x08` | 4 B | `img_len` (từ `0x00` tới hết SquashFS, trước trailer `fwtool`) |
| `0x0C` | 4 B | `crc32 = (~zlib.crc32(data[0x100 : img_len])) & 0xffffffff` |
| `0x10` | 32 B | Model/version ASCII (VD: `G040E5VN0T0203\n\0...`) |
| `0x30` | 32 B | Version ASCII (`000_010_000_000\n\0...`) |

- **Công cụ upstream**: Đã gửi `mkvnpt-hdr2` lên `openwrt/firmware-utils` tại [PR #104](https://github.com/openwrt/firmware-utils/pull/104) *(trạng thái: build/host-verified; chưa kiểm thử TFTP recovery trên phần cứng thật)*.
- **Yêu cầu node FIT**: `/images/fdt@1`, `/images/kernel@1` (`load = entry = 0x80208000`, LZMA), `/images/filesystem@1`, `/configurations/conf@1`. `verify_image` ở U-Boot gốc trả về `0` (không kiểm tra chữ ký RSA trên FIT).
- **Giới hạn giải nén RAM**: U-Boot nạp FIT tại `loadaddr = 0x81800000` và giải nén `kernel@1` tại `0x80208000` → dung lượng `Image` sau giải nén tối đa **`21.97 MiB` (`0x015F8000`)**. Vượt quá sẽ bị lỗi `ERROR: new format image overwritten`.
  - Ảnh `sysupgrade` (`v1.2.0`): `~12.55 MiB` (dư `+9.42 MiB`).
  - Ảnh `initramfs` chẩn đoán (nén XZ, không kèm `.ko` GPON/Wi-Fi, khóa RO toàn bộ NAND): `17.55 MiB` (dư `+4.42 MiB`).

## 4. `CONFIG_CMDLINE_EXTEND=y` (Bắt buộc cho Slot B)

Khi `bootflag == 1`, U-Boot gốc chèn cứng `root=/dev/mtdblock6 ro ... bootflag=1 ethaddr=...`. Trên OpenWrt + `mtdsplit_fit`:
- `mtd5` = `rootfs` (SquashFS)
- `mtd6` = `rootfs_data` (JFFS2)

Nếu dùng `CONFIG_CMDLINE_FROM_BOOTLOADER=y`, kernel sẽ panic khi mount `mtd6` làm rootfs. Giải pháp chuẩn:
```text
CONFIG_CMDLINE_EXTEND=y
CONFIG_CMDLINE="root= rootfstype=squashfs,jffs2"
```
Tham số `root=` ở cuối xóa `saved_root_name` để `CONFIG_MTD_ROOTFS_ROOT_DEV` chọn đúng `mtd5`, đồng thời **giữ nguyên `ethaddr=` và `bootflag=`** từ U-Boot.

## 5. Đánh giá Trung thực về Cứu hộ & Rollback

1. **Ở tầng U-Boot (`VERIFIED-STOCK-RE`)**:
   - Auto-rollback `bootflag swap (1→0)` chỉ chạy nếu `flash imgread`/`bootm` thất bại *trước* khi nhảy vào Linux — **không có boot counter / watchdog rollback** nếu Linux đã chạy rồi mới treo.
   - `mtd0.bin` **không có HTTP recovery hay đọc nút bấm Reset/WPS**.
   - Vòng đếm `bootdelay=3` không kiểm tra cờ TFTP; gửi `TCBulkFW` thử nghiệm có rủi ro ghi trực tiếp Flash. **Luôn ưu tiên sao lưu đầy đủ và chuẩn bị USB-to-TTL 3.3V (UART)** trước khi can thiệp bootloader/slot trên modem chính.
2. **Ở tầng OpenWrt (`VERIFIED-HW`)**:
   - **Failsafe qua cổng `LAN 1`**: đặt IP tĩnh `192.168.1.2/24`, nhấn nhả nút Reset khi LED nhấp nháy ở `preinit`, `ssh root@192.168.1.1`. Từ đây có thể quay về FW gốc bằng `gw040ns-bootflag set 0 && reboot`.
   - **`/lib/preinit/81_gw040ns_overlay_guard`**: nếu `mtd6` (`rootfs_data`) báo lỗi I/O sau mất điện đột ngột, **tuyệt đối không tự động format `/overlay`**; tự chuyển sang `ramoverlay` tạm và đưa GPON vào Safe Mode để vẫn truy cập được LAN/SSH/LuCI cứu hộ.
