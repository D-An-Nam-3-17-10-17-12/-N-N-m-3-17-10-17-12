# Bài 3 – Xử lý đơn hàng theo mức ưu tiên

1.Cách làm

Em dùng `priority_queue` (Heap) để quản lý các đơn hàng đang chờ.

Mỗi đơn hàng có mã `id`, mức `priority` và số thứ tự `arrival`.
Đơn có priority lớn hơn được xử lý trước. Nếu hai đơn có cùng priority
thì đơn đến trước được xử lý trước.

Em dùng thêm `unordered_set` để lưu mã đơn đã từng được thêm, nên mã đơn
vẫn bị xem là trùng kể cả khi đã được lấy ra bằng lệnh `NEXT`.

2.Các lệnh

- `ORDER id priority`: thêm đơn hàng.
- `NEXT`: lấy đơn ưu tiên cao nhất ra.
- `PEEK`: xem đơn ưu tiên cao nhất nhưng không xóa.
- `SIZE`: xem số đơn đang chờ.

3.Cấu trúc thư mục

```text
BT3/
├── solution.cpp
├── README.md
└── tests/
    ├── input1.txt
    └── expected1.txt
```

4.Chạy bằng Visual Studio

1. Tạo project Console App bằng C++.
2. Đưa code trong `solution.cpp` vào file `.cpp` của project.
3. Chọn chuẩn C++17 trong Project Properties nếu cần.
4. Nhấn `Ctrl + F5` để chạy.
5. Dán nội dung `tests/input1.txt` vào cửa sổ Console rồi nhấn Enter.

Chương trình đọc từ stdin và in kết quả ra stdout.
