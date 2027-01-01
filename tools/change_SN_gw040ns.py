#!/usr/bin/env python
# hello, it's me, it's Krusionie

notice ="""
Như cái tên, đổi SN của modem VNPT.
!!! CHỈ MỚI TEST TRÊN GW040-NS VÀ CHỈ CHẠY TRÊN GW040-NS !!!
!!! SAI MODEL CÓ THỂ BRICK CẢ HARDWARE !!!
Workaround: modem VNPT không cho phép đổi SN trực tiếp, 
nhưng có thể đổi SN bằng cách patch reservearea partition trong mtd11 hoắc mtd10 (w/o safegate) với SN mong muốn...
vì modem đọc ở đó, nên patch qua rootfs như không thôi.
Và chắc chắn rồi, có backup trước khi patch, xD.
(CHỈ SỬA SN (VÀ PLOAM PASSWORD NẾU CẦN), DO CÓ FACTORY CALIBRATION CỦA DRIVER WIFI, VÀ MỖI MODEM 1 CÁI KHÁC NHAU).
"""

import argparse
def run(input_path, output_path, sn):
    print(f"{notice}\n\n")
    with open(input_path, 'rb') as f:
        data = f.read()
    sn_offset = 0x0014029c # confirmed on GW040-NS
    sn_length = 12
    if len(data) < sn_offset + sn_length:
        print(f"[-] Lỗi: file quá nhỏ so với offset {sn_offset} cần tìm.")
        return False
    current_sn = data[sn_offset:sn_offset + sn_length]
    print(f"[INFO] SN hiện tại: {current_sn}")
    if len(sn) != 12:
        print("[-] Lỗi: Bậy. SN phải có 12 ký tự (không chắc nó là hex do \"VNPT\" đâu phải hex?).")
        return False
    modified_data = bytearray(data)
    modified_data[sn_offset:sn_offset + sn_length] = sn.encode()
    with open(output_path, 'wb') as f:
        f.write(modified_data)
    with open(output_path, 'rb') as f:
        verify_sn = f.read()[sn_offset:sn_offset + sn_length]
    if verify_sn != sn.encode():
        print(f"[-] Lỗi: SN không được ghi đúng. Đã ghi {verify_sn}, mong muốn {sn.encode()}.")
        return False
    print(f"[INFO] SN đã được đổi thành: {verify_sn}")
    print(f"[INFO] Xong! Đã lưu vào {output_path}\n[INFO] Kiểm tra lại cho chắc nhá, sai ráng chịu xD.")
    return True

parser = argparse.ArgumentParser(description="Đổi SN của modem VNPT (GW040-NS) dựa trên resservearea dump. Return 0 nếu thành công, 1 khi thất bại.")
parser.add_argument("-i", "--input", help="Path file gốc", required=True)
parser.add_argument("-o", "--output", help="Path file kết quả", required=True)
parser.add_argument("--sn", help="SN mới", required=True)
args = parser.parse_args()
__import__("sys").exit(0 if run(args.input, args.output, args.sn) else 1)