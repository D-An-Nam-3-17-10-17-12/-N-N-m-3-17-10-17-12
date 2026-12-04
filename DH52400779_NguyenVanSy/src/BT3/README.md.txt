# Bài 3 – Xử lý đơn hàng theo mức ưu tiên

## Ý tưởng
- Dùng Priority Queue (Heap): `priority_queue` với quy tắc so sánh riêng.
- Đơn có `priority` lớn hơn được lấy trước. Hai đơn cùng `priority` thì đơn đến trước được lấy trước,
  nên mỗi đơn lưu thêm **số thứ tự đến** (tăng mỗi lần `ORDER` thành công) để phân xử.
- Dùng `unordered_set` lưu mọi mã đơn đã từng được thêm. Mã đơn vẫn tính là đã dùng dù đơn đã được `NEXT`
  lấy ra, nên `ORDER` mã đó lần nữa sẽ in `DUPLICATE`.

## Cách chạy
Visual Studio: mở `solution.cpp` trong project C++, nhấn Ctrl + F5, dán dữ liệu vào cửa sổ.

Dòng lệnh:

    g++ -O2 -std=c++17 -o solution solution.cpp
    ./solution < tests/test_example.in

## Kiểm tra với các test
Mỗi test có file `.in` (đầu vào) và `.out` (kết quả đúng):

    ./solution < tests/test_example.in | diff - tests/test_example.out

| Test | Nội dung |
|---|---|
| test_example | Ví dụ trong đề |
| test_tiebreak | Nhiều đơn cùng mức ưu tiên (đến trước ra trước), NEXT/PEEK/SIZE khi rỗng |
| test_invalid | priority = 0, quá 10^9, có chữ, số âm, mã quá 20 ký tự, thiếu/thừa tham số, sai tên lệnh |

## Độ phức tạp
ORDER và NEXT: O(log n). PEEK, SIZE: O(1). Tổng cho Q lệnh: O(Q log Q).
