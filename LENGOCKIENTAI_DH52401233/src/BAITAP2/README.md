Bài 2 – Quản lý nhập/xuất đơn hàng trong kho theo nguyên tắc FIFO
1. Giới thiệu
-Chương trình mô phỏng hệ thống quản lý nhập và xuất đơn hàng trong kho theo nguyên tắc **FIFO (First-In, First-Out – Nhập trước, Xuất trước)**. Ứng dụng kết hợp cấu trúc hàng đợi và bảng băm để đảm bảo đơn hàng nhập vào kho sớm nhất sẽ được ưu tiên xuất kho đầu tiên, đồng thời kiểm soát tính duy nhất của mã đơn hàng và lưu vết thứ tự nhập.
2. Công nghệ sử dụng
-Ngôn ngữ lập trình: C#
- Môi trường chạy: Visual Studio 2022 / 2026 (.NET Framework / Console App)
- Thư viện chính:
  using System;
  using System.Collections.Generic;
3. Cách chạy chương trình
-Mở Visual Studio.
-Tạo dự án Console App (.NET Framework) hoặc mở dự án của bài.
-Dán mã nguồn vào tệp Program.cs.
-Nhấn F5 hoặc Ctrl + F5 để biên dịch và chạy chương trình trên cửa sổ Console.
4. Định dạng dữ liệu đầu vào
-Người dùng tương tác qua menu điều khiển trên cửa sổ Console bằng cách nhập các phím chức năng:
+Lựa chọn chức năng (luaChon): Nhập ký tự số tương ứng với menu:
 +Nhập đơn hàng mới vào kho.
 +Xuất đơn hàng đầu tiên ra khỏi kho theo nguyên tắc FIFO.
 +Xem toàn bộ danh sách đơn hàng đang tồn trong kho.
 +Thoát chương trình.
+Mã đơn hàng (maDon): Chuỗi ký tự bất kỳ (ví dụ: 01, 02, DH03...), không được để trống và không được trùng với các mã đơn đang có trong kho.
5. Cấu trúc dữ liệu & Thuật toán áp dụng
-Hàng đợi Queue<string> (hangDoiKho): Quản lý thứ tự xếp hàng của các mã đơn hàng theo cơ chế FIFO (Enqueue để nhập vào cuối hàng, Dequeue để xuất từ đầu hàng).
-Từ điển Dictionary<string, int> (thongTinDonHang): Ánh xạ cặp khóa – giá trị (Mã đơn hàng -> Số thứ tự nhập) giúp kiểm tra trùng lặp mã đơn nhanh chóng với độ phức tạp trung bình $O(1)$ và tra cứu thứ tự nhập khi xuất kho.
6. Kết quả đầu ra
-Chức năng 1 (Nhập kho): Xác nhận nhập thành công kèm mã đơn hàng và số thứ tự nhập tự động tăng (thuTuHienTai). Báo lỗi nếu để trống mã hoặc mã đã tồn tại trong kho.
-Chức năng 2 (Xuất kho FIFO): Hiển thị mã đơn hàng vừa được xuất ra khỏi kho cùng số thứ tự nhập ban đầu của đơn đó; báo "kho trong !" nếu không còn đơn hàng nào.
-Chức năng 3 (Xem danh sách): Liệt kê lần lượt các đơn hàng đang chờ xuất theo chiều từ cũ tới mới (từ đầu hàng đợi đến cuối hàng đợi) kèm tổng số đơn hiện có.
