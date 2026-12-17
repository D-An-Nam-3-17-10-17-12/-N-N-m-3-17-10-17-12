Bài 1 – Tìm đường ngắn nhất trong kho hàng

1. Giới thiệu

Chương trình mô phỏng hệ thống quản lý, định vị và tối ưu hóa lộ trình lấy hàng trong kho hàng lưới 2D kích thước tùy chỉnh R x C có bố trí vật cản. Ứng dụng kết hợp thuật toán Tìm kiếm theo chiều rộng (BFS - Breadth-First Search) và Đệ quy quay lui (Backtracking) để tìm lộ trình di chuyển ngắn nhất từ cửa kho xuất phát [0, 0] đi qua 1 hoặc nhiều vị trí kệ chứa mã đơn hàng cần lấy (theo thứ tự tối ưu nhất) sao cho tổng số bước di chuyển là nhỏ nhất.

2. Công nghệ sử dụng

- Ngôn ngữ lập trình: C#

- Môi trường chạy: Visual Studio 2022 / 2026 (.NET Framework / Console App)

- Thư viện chính:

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

 +Kích thước kho (R, C): Số nguyên int đại diện cho số hàng (R) và số cột (C) của kho hàng..

 +Bản đồ kho: Nhập R dòng, mỗi dòng gồm đúng C ký tự liền nhau chỉ bao gồm . (lối đi hợp lệ) hoặc # (vật cản/tường không thể đi qua). Nếu nhập sai độ dài hoặc sai ký tự, chương trình yêu cầu nhập lại dòng đó.

 +Số lượng đơn hàng (n): Số nguyên int đại diện cho tổng số đơn hàng cần thêm vào kho.

 +Thông tin từng đơn hàng:

  +Mã đơn hàng

  +Vị trí Hàng (Row) và Vị trí Cột (Col)

 +Danh sách mã đơn hàng cần lấy: Nhập 1 hoặc nhiều mã đơn hàng muốn xe di chuyển tới lấy tính từ vị trí [0, 0], các mã cách nhau bởi dấu cách (ví dụ: A1 hoặc A1 B2 C3).

5. Thuật toán áp dụng

-BFS (ChayBFS): Sử dụng cấu trúc hàng đợi Queue<KHOHANG> kết hợp mảng đánh dấu oldNode, mảng đếm bước sobuoc và mảng truy vết parent để loang đều theo 4 hướng (Lên, Xuống, Trái, Phải) né các ô vật cản #, tính khoảng cách ngắn nhất giữa tất cả các cặp điểm trong truy vấn (distMatrix).

-Đệ quy quay lui kết hợp Nhánh cận (TimThuTuToiUu): Thử nghiệm các hoán vị thứ tự ghé thăm các đơn hàng từ điểm xuất phát [0, 0] để chọn ra thứ tự có tổng số bước di chuyển nhỏ nhất (minTotalSteps) và lưu lại lộ trình tối ưu (bestOrder).

-Truy vết đường đi (TruyVetDuongDi): Lần ngược từ điểm đích về điểm xuất phát thông qua mảng parent, đảo ngược danh sách và ghép nối các chặng đường thành lộ trình hoàn chỉnh (fullPath).

6. Kết quả đầu ra

-Hiển thị sơ đồ kho hàng: In ra ma trận kho hàng kích thước R x C được căn lề thẳng hàng (5 ký tự mỗi ô), hiển thị rõ vị trí lối đi '.'  , vật cản '#' và mã các đơn hàng đã thêm.

-Xử lý các trường hợp kết quả:

+Trường hợp hợp lệ:

 +In ra tổng số bước di chuyển ít nhất (So buoc it nhat).

 +In ra thứ tự lấy hàng tối ưu nhất từ điểm xuất phát qua các đơn hàng.

 +In ra chi tiết lộ trình từng bước (tối đa 10 bước đầu tiên kèm tọa độ (dòng,cột), nếu đường đi dài hơn 10 bước sẽ hiển thị thêm dấu ... ở cuối).

+Trường hợp không hợp lệ:

 +Không có đường đi (-1): Nếu có đơn hàng bị vật cản # bao vây kín không thể di chuyển tới được, in ra -1 và lộ trình -.

 +Dữ liệu không hợp lệ (INVALID): điểm xuất phát [0, 0] là vật cản #, hoặc nhập mã đơn hàng không tồn tại, in ra INVALID và lộ trình -.
