# BT2 - Quản lý nhập xuất kho FIFO

## Ý tưởng
- Quản lý hàng hóa theo nguyên tắc FIFO.
- Lô nhập trước được xuất trước.

## Cấu trúc dữ liệu
- Queue lưu các lô hàng.
- unordered_map tra cứu SKU.
- unordered_set kiểm tra trùng mã lô.

## Độ phức tạp
- IMPORT: O(1)
- STOCK: O(1)
- EXPORT: O(số lô được lấy)

## Hạn chế
- Dữ liệu chỉ tồn tại trong RAM.
- Chưa quản lý hạn sử dụng.
