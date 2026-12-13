# Bài 4 – Tra cứu danh bạ bằng B-Tree

1.Cách làm

Bài này em dùng B-Tree để lưu các số điện thoại. Mỗi số điện thoại được lưu
dưới dạng chuỗi gồm 13 chữ số (theo dữ liệu ví dụ), vì vậy không bị tràn kiểu `int`. Do tất cả
các số đều có cùng độ dài và chỉ gồm chữ số, so sánh chuỗi cho kết quả
đúng theo thứ tự số.

Mỗi nút chứa tối đa 20 khóa. Khi chèn thêm làm nút có 21 khóa, em tách nút:
10 khóa bên trái, khóa ở giữa được đưa lên nút cha và 10 khóa bên phải.
Nếu nút gốc bị tách thì tạo một nút gốc mới.

Khi tìm kiếm, mỗi nút được đi vào và xét tính là một bước. Nếu tìm thấy
thì in số bước dương. Nếu đi đến nút lá mà không tìm thấy thì in số bước
âm. Số tìm kiếm không đủ 13 chữ số hoặc có ký tự không phải số thì in
`INVALID`.

2.Cấu trúc thư mục

```text
BT4/
├── solution.cpp
├── README.md
└── tests/
    ├── input1.txt
    └── expected1.txt
```

3.Chạy bằng Visual Studio

1. Tạo project Console App bằng C++.
2. Đưa code trong `solution.cpp` vào file `.cpp` của project.
3. Chọn chuẩn C++17 trong Project Properties nếu cần.
4. Nhấn `Ctrl + F5` để chạy.
5. Dán nội dung trong `tests/input1.txt` vào cửa sổ Console rồi nhấn Enter.

Chương trình đọc dữ liệu từ stdin và in kết quả ra stdout.

4.Lưu ý về độ dài số điện thoại

Phần mô tả đề ghi mỗi số có 12 chữ số, nhưng các số trong ví dụ (chẳng hạn
`8409000001400`) có 13 chữ số. Code này chọn 13 chữ số để khớp với ví dụ
và kết quả mẫu của đề. Nếu giảng viên xác nhận độ dài đúng là 12 chữ số,
cần đổi hằng kiểm tra độ dài trong hàm `isPhoneNumber`.
