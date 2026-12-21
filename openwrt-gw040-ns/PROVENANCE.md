# Nguồn gốc & Ghi công (PROVENANCE) — `openwrt-gw040-ns/`

Thư mục này thay thế [PR #25](https://github.com/ResearcherPT/vnptmodemresearch/pull/25) của [@Ming2k8-Coder](https://github.com/Ming2k8-Coder) theo đề nghị của bạn ấy tại [bình luận trong PR #25](https://github.com/ResearcherPT/vnptmodemresearch/pull/25#issuecomment-7909133479).

## Nội dung gốc / tái sử dụng

| Thành phần | Nguồn | Cách dùng |
|---|---|---|
| Văn bản các tệp `01`–`04` | Viết mới bởi @gianguyen14 từ kết quả đo trên GW040-NS V1 và từ mã nguồn `gianguyen14/gw040ns-openwrt` | Giấy phép của kho (`CC BY-NC-SA 4.0`, ghi công `Expl01tHunt3r`) |
| Ý tưởng/phát hiện về `/proc/mtd`, PCIe BDF, `led.conf`, dịch ngược ban đầu | `Ming2k8-Coder/GW040-NS_openwrt` (PR #25) | **Chỉ tham chiếu và đối chiếu**; không sao chép nguyên văn mã hay tài liệu. Các khác biệt (EN7571 so với MT7570, GPIO 16/6/11) được ghi ở `01-hardware-and-board-support.md` mục 3 và nêu rõ là có thể do khác revision bo mạch |
| Nền tảng nghiên cứu modem VNPT | `ResearcherPT/vnptmodemresearch`, `openwrt-gw040ns` | Tham chiếu |
| OpenWrt EN7523 Linux 6.18, `202-29`, `omci-agent` | `realldz/econet-42x6-openwrt` | Tham chiếu; mã giữ giấy phép gốc |
| `airoha_eth`, xPON/BoB | `Sirherobrine23/airoha_kernel`, Benjamin Larsson | Tham chiếu; mã giữ `GPL-2.0-only` |

## Không có trong thư mục này

Không có flash dump, firmware gốc của VNPT, `hw_nat.ko`/`fe_core.ko`/`npu_rv32.bin` hay bất kỳ binary độc quyền nào, không có dữ liệu hiệu chuẩn (EEPROM MT7916, BoB EN7571), MAC, số serial, thông tin đăng nhập GPON hay mật khẩu. Các con số đo thực tế đã được lược bỏ định danh.

## Thang nhãn bằng chứng

`VERIFIED-HW` · `VERIFIED-STOCK-RE` · `VERIFIED-SRC` · `MODEL-TESTED` · `INFERRED` · `UNIMPLEMENTED` (định nghĩa ở `README.md`). Kết quả của mô phỏng (`MODEL-TESTED`) không phải bằng chứng trên silicon.
