 1. Giới thiệu
Chương trình sử dụng cấu trúc dữ liệu B-Tree để lưu trữ và tìm kiếm số điện thoại gồm 12 chữ số.

2. Chức năng
- Nhập danh sách số điện thoại.
- Kiểm tra số điện thoại hợp lệ.
- Chèn số điện thoại vào cây B-Tree.
- Tự động tách nút khi đầy.
- Tìm kiếm số điện thoại và đếm số bước tìm kiếm.
- Giải phóng bộ nhớ sau khi chạy.

3. Cấu trúc dữ liệu
Sử dụng struct `NutBTree` để lưu khóa và các nút con.

Mỗi nút có tối đa 20 khóa và 21 nút con.

4. Thuật toán
- Chèn: Đưa số điện thoại vào cây theo thứ tự tăng dần.
- Tách nút: Khi nút đầy, chọn khóa ở vị trí 9 đưa lên nút cha.
- Tìm kiếm: So sánh số điện thoại và di chuyển qua các nút con phù hợp.

5. Thư viện
- `iostream`: Nhập xuất dữ liệu.
- `cstring`: Xử lý chuỗi.
6. Kết quả
- Số dương: Tìm thấy số điện thoại.
- Số âm: Không tìm thấy số điện thoại.
- `INVALID`: Dữ liệu không hợp lệ.