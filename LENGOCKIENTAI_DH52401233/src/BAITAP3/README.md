Bài 3 – Quản lý đơn hàng theo Độ ưu tiên kết hợp FIFO
1. Giới thiệu
-Chương trình mô phỏng hệ thống điều phối và xử lý đơn hàng theo quy tắc **Độ ưu tiên cao nhất trước; nếu cùng độ ưu tiên thì đơn đến trước xuất trước (Priority > FIFO)**. Điểm nổi bật của chương trình là tự xây dựng lớp hàng đợi ưu tiên `PriorityQueue<TElement, TPriority>` dựa trên cấu trúc cây nhị phân **Min-Heap**, kết hợp bảng băm `Dictionary` để kiểm soát tính duy nhất của mã đơn hàng.
2. Công nghệ sử dụng
-Ngôn ngữ lập trình: C#
-Môi trường chạy: Visual Studio 2022 / 2026 (.NET Framework / Console App)
-Thư viện chính:
using System;
  using System.Collections.Generic;
3. Cách chạy chương trình
-Mở Visual Studio.
-Tạo dự án Console App (.NET Framework) hoặc mở dự án của bài.
-Dán mã nguồn (gồm lớp PriorityQueue, lớp Order và lớp Program) vào tệp Program.cs.
-Nhấn F5 hoặc Ctrl + F5 để biên dịch và chạy chương trình trên cửa sổ Console.
4. Định dạng dữ liệu đầu vào
-Người dùng tương tác qua menu điều khiển trên cửa sổ Console bằng cách nhập phím chức năng:
+Lựa chọn chức năng (chon):
 +Nhập đơn hàng mới kèm độ ưu tiên.
 +Xuất 1 đơn hàng tiếp theo có độ ưu tiên cao nhất (nếu bằng nhau thì lấy đơn đến trước).
 +Xuất toàn bộ đơn hàng trong hàng đợi theo đúng thứ tự ưu tiên cho đến khi trống.
 +Xem trước danh sách đơn hàng đã được sắp xếp theo thứ tự chuẩn bị xuất (không làm mất dữ liệu trong hàng đợi).
 +Thoát chương trình.
+Mã đơn hàng (OrderId): Chuỗi ký tự bất kỳ (ví dụ: 01, 02, 05...), không được để trống và không được trùng với các đơn đang chờ xử lý.
+Độ ưu tiên (Priority): Số nguyên int (số càng lớn thể hiện mức độ ưu tiên càng cao).
5. Cấu trúc dữ liệu và Thuật toán áp dụng
-Hàng đợi ưu tiên tự cài đặt PriorityQueue<TElement, TPriority> (Min-Heap):
 +Lưu trữ các phần tử bằng mảng động List<(TElement, TPriority)> và duy trì tính chất đống thông qua hai phép toán HeapifyUp (khi Enqueue – O(log n)) và HeapifyDown (khi Dequeue – O(log n)).
 +Mẹo xử lý tiêu chí kép (-Priority, ArrivalOrder): Vì cấu trúc cài đặt là Min-Heap (luôn đưa giá trị nhỏ nhất lên đỉnh), chương trình đảo dấu độ ưu tiên thành -Priority để số ưu tiên lớn nhất trở thành nhỏ nhất. Khi hai đơn có cùng -Priority, tuple tự động so sánh tiếp ArrivalOrder (số thứ tự đến nhỏ hơn rightarrow đến trước được xuất trước).
+Từ điển Dictionary<string, Order> (orderMap): Kiểm tra trùng lặp mã đơn hàng ngay khi nhập với độ phức tạp trung bình O(1).
+Lớp Order: Đóng gói thông tin đơn hàng gồm OrderId, ArrivalOrder và Priority
6. Kết quả đầu ra
-Chức năng 1: Xác nhận thêm đơn thành công kèm thông tin
-Chức năng 2 và 3: In ra thông tin đơn hàng được xuất theo đúng thứ tự Độ ưu tiên cao nhất rightarrow Đến sớm nhất, đồng thời xóa đơn khỏi cả orderQueue và orderMap.
-Chức năng 4: Hiển thị bảng xếp hạng thứ tự xuất dự kiến (hang 1, hang 2, ...) mà vẫn giữ nguyên toàn bộ đơn hàng trong hàng đợi.
