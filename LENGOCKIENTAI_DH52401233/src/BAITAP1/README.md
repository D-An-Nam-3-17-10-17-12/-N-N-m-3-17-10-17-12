Bài 1 – Tìm đường ngắn nhất trong kho hàng
1. Giới thiệu
Chương trình mô phỏng hệ thống quản lý và định vị đơn hàng trong kho hàng lưới 2D kích thước 10 x 10. Ứng dụng sử dụng thuật toán **Tìm kiếm theo chiều rộng (BFS - Breadth-First Search)** để tìm lộ trình di chuyển ngắn nhất từ cửa kho xuất phát `[0, 0]` đến vị trí kệ chứa mã đơn hàng cần lấy sao cho tổng số bước di chuyển là nhỏ nhất.

2. Công nghệ sử dụng
- Ngôn ngữ lập trình: C#
- Môi trường chạy: Visual Studio 2022 / 2026 (.NET Framework / Console App)
- Thư viện chính:
  ```csharp
  using System;
  using System.Collections.Generic;
  using System.Linq;
  using System.Text;
  using System.Threading.Tasks;
3. Cách chạy chương trình
-Mở Visual Studio.
-Tạo dự án Console App (.NET Framework) hoặc mở dự án bai1.
-Dán mã nguồn (gồm lớp KHOHANG và lớp Program) vào tệp Program.cs.
-Nhấn F5 hoặc Ctrl + F5 để biên dịch và chạy chương trình trên cửa sổ Console.
4. Định dạng dữ liệu đầu vào
-Người dùng nhập dữ liệu trực tiếp qua bàn phím trên giao diện Console theo từng bước:
 +Số lượng đơn hàng (n): Số nguyên int đại diện cho tổng số đơn hàng cần thêm vào kho.
 +Mã đơn hàng (MaHang): Chuỗi ký tự bất kỳ (ví dụ: 01, 02, A1, b...) dùng để định danh đơn hàng (không phân biệt chữ hoa hay chữ thường khi tìm kiếm).
 +Vị trí Cột (Col) và Vị trí Hàng (Row): Số nguyên int nằm trong phạm vi từ 0 đến 9 (nếu nhập ngoài phạm vi 0 - 9, chương trình yêu cầu nhập lại).
 +Kích thước bản đồ kho: Mặc định khởi tạo ma trận 10 x 10 (từ ô [0,0] đến [9,9]). Các ô trống chưa có đơn hàng tự động hiển thị tọa độ dạng HàngCột (ví dụ: 00, 01, 25...).
 +Mã đơn hàng cần lấy: Chuỗi mã đơn hàng muốn xe di chuyển tới lấy tính từ vị trí [0,0].
5. Thuật toán áp dụng
-BFS (Breadth-First Search): Sử dụng cấu trúc hàng đợi Queue<KHOHANG> kết hợp mảng đánh dấu oldNode, mảng đếm bước sobuoc và mảng truy vết parent để loang đều theo 4 hướng (Lên, Xuống, Trái, Phải) từ [0, 0] cho đến khi chạm tới vị trí đơn hàng mục tiêu.
6. Kết quả đầu ra
-Hiển thị trực quan ma trận kho hàng 10 x 10 có phân biệt màu sắc:
+Màu xanh lá: Điểm xuất phát [0, 0].
+Màu vàng: Các vị trí chứa đơn hàng vừa nhập.
+Màu xám: Các ô kệ trống trong kho.
-Khi tìm thấy mã đơn hàng:
+In ra tọa độ [Row, Col] của đơn hàng và tổng số bước di chuyển ngắn nhất.
+In ra chi tiết lộ trình từng bước màu xanh lá theo định dạng: 00[0,0] --> ... --> MaHang[Row,Col].
