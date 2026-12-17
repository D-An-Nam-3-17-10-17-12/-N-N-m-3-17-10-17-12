Bài 2 – Quản lý nhập/xuất đơn hàng trong kho theo nguyên tắc FIFO

1. Giới thiệu

-Chương trình mô phỏng hệ thống quản lý nhập, xuất và kiểm tra tồn kho theo từng mặt hàng (SKU) và lô hàng (LoHang) dựa trên nguyên tắc FIFO (First-In, First-Out – Nhập trước, Xuất trước). Ứng dụng kết hợp lớp đối tượng LoHang, cấu trúc hàng đợi và bảng băm để ưu tiên xuất hàng từ các lô nhập sớm nhất, tự động tách số lượng qua nhiều lô kế tiếp nếu lô đầu không đủ, đồng thời kiểm soát tính duy nhất của mã lô trên toàn kho và kiểm tra tính hợp lệ của dữ liệu đầu vào.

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

+Số lượng lệnh (Q): Số nguyên int (1 <= Q <= 100000) đại diện cho tổng số thao tác cần thực hiện.

+Các dòng lệnh tiếp theo: Nhập đúng cú pháp của 1 trong 3 loại lệnh (các thành phần cách nhau bởi dấu cách):

 +IMPORT <sku> <lot> <qty>: Nhập thêm một lô hàng mới có mã lô <lot> và số lượng <qty> cho mặt hàng <sku> (ví dụ: IMPORT MILK L01 40).

 +EXPORT <sku> <qty>: Xuất kho số lượng <qty> của mặt hàng <sku> theo nguyên tắc FIFO (ví dụ: EXPORT MILK 50).

 +STOCK <sku>: Kiểm tra tổng số lượng hàng tồn kho hiện tại của mặt hàng <sku> (ví dụ: STOCK MILK).

+Quy tắc ràng buộc: Mã hàng (sku) và mã lô (lot) có độ dài tối đa 20 ký tự; số lượng (qty) là số nguyên nằm trong đoạn [1, 10^9]; mã lô không được phép trùng lặp trên toàn bộ kho.

5. Cấu trúc dữ liệu & Thuật toán áp dụng

-Lớp LoHang: Đóng gói thông tin của từng lô hàng gồm MaLo (string) và SoLuong (long).

-Từ điển Dictionary<string, Queue<LoHang>> (khoTheoSKU): Ánh xạ từng mã mặt hàng (sku) tới một hàng đợi các lô hàng riêng biệt. Khi xuất kho, chương trình dùng Peek() để kiểm tra lô đầu tiên và Dequeue() nếu xuất hết lô đó, hoặc trừ trực tiếp số lượng còn dư nếu lô đầu vẫn còn hàng.

-Từ điển Dictionary<string, long> (tongTonKho): Lưu tổng số lượng tồn kho hiện tại của từng mặt hàng giúp kiểm tra nhanh điều kiện đủ hàng trước khi xuất và trả kết quả lệnh STOCK với độ phức tạp O(1).

-Tập hợp HashSet<string> (danhSachMaLo): Lưu danh sách tất cả các mã lô đã từng nhập vào kho để kiểm tra trùng lặp mã lô (DUPLICATE_LOT) tức thì.

6. Kết quả đầu ra

-Với mỗi dòng lệnh, chương trình xử lý và in ra kết quả tương ứng trên cửa sổ Console:

+Lệnh IMPORT:

 +In OK nếu nhập lô hàng thành công và cộng dồn vào tồn kho.

 +In DUPLICATE_LOT nếu mã lô đã tồn tại trước đó trong kho.

+Lệnh EXPORT:

 +Nếu đủ hàng: In danh sách các lô đã lấy theo định dạng <lot>:<số_lượng> cách nhau bởi dấu cách theo thứ tự từ lô cũ nhất đến mới nhất (ví dụ: L01:40 L02:10).

 +Nếu không đủ hàng: Không thực hiện xuất kho và in NOT_ENOUGH <tồn kho hiện tại>.

+Lệnh STOCK: In ra tổng số lượng tồn kho còn lại của mặt hàng (in 0 nếu mặt hàng chưa từng được nhập vào kho).

+Trường hợp lỗi cú pháp: In INVALID nếu sai tên lệnh, thiếu/thừa tham số, độ dài mã vượt quá 20 ký tự hoặc số lượng nằm ngoài phạm vi [1, 10^9].
