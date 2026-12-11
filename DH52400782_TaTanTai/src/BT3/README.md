# BÀI 3 - XỬ LÝ ĐƠN HÀNG THEO MỨC ƯU TIÊN

## 1. Ngôn ngữ
- C++

## 2. Cấu trúc dữ liệu
- Priority Queue (Max-Heap cài đặt bằng mảng tĩnh): Luôn đưa đơn hàng có mức ưu tiên cao nhất lên đỉnh; khi bằng mức ưu tiên thì ưu tiên đơn có số thứ tự đến nhỏ hơn (đến trước).
- HashMap (bảng băm địa chỉ chuỗi): Kiểm tra nhanh mã đơn hàng đã từng tồn tại hay chưa (`DUPLICATE`).

## 3. Thuật toán
- Duy trì tính chất Max-Heap thông qua hai thao tác đẩy lên (`dayLen`) và đẩy xuống (`dayXuong`) với độ phức tạp $O(\log N)$.
- Kiểm tra tính hợp lệ của lệnh, số lượng tham số, độ dài mã đơn ($\le 20$ ký tự) và giá trị `priority` trong $[1, 10^9]$; in `INVALID` nếu sai quy định.

## 4. Cách chạy
- Mở file `solution.cpp`.
- Biên dịch chương trình C++ (ví dụ: `g++ -O3 solution.cpp -o solution`).
- Nhập dữ liệu đầu vào từ bàn phím hoặc chuyển hướng file test.
- Xem kết quả hiển thị trên màn hình.

## 5. Giới hạn
- Số lượng lệnh tối đa theo đề bài ($Q \le 10^5$), mã đơn tối đa 20 ký tự, `priority` trong $[1, 10^9]$.
- Mã đơn không được trùng với bất kỳ đơn nào đã từng được thêm trước đó.