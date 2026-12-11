# BÀI 4 - TRA CỨU DANH BẠ BẰNG B-TREE

## 1. Ngôn ngữ
- C++

## 2. Cấu trúc dữ liệu
- B-Tree (mỗi nút chứa tối đa 20 số điện thoại 12 chữ số, lưu dạng chuỗi ký tự để so sánh trực tiếp và tránh tràn số `int`).

## 3. Thuật toán
- Chèn các số điện thoại vào B-Tree có tự động tách nút khi đầy (tối đa 20 khóa/nút).
- Tìm kiếm từ nút gốc đi xuống; mỗi lần đọc một nút và xét các số bên trong tính là 1 bước.
- Tìm thấy in số bước dương; tới nút lá mà không thấy thì in số bước kèm dấu âm (`-so_buoc`); chuỗi truy vấn không đủ 12 chữ số hoặc chứa ký tự không phải số thì in `INVALID`.

## 4. Cách chạy
- Mở file `solution.cpp`.
- Biên dịch chương trình C++ (ví dụ: `g++ -O3 solution.cpp -o solution`).
- Nhập dữ liệu đầu vào từ bàn phím hoặc chuyển hướng file test.
- Xem kết quả hiển thị trên màn hình.

## 5. Giới hạn
- Số điện thoại hợp lệ gồm đúng 12 chữ số (`0-9`), mỗi nút xét tối đa 20 số mỗi bước.
- Đây là bài mở rộng tùy chọn trong đồ án; kích thước danh bạ thiết kế phù hợp với $N \le 10.000$ và $Q \le 1.000$.