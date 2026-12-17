Bài 3 – Quản lý đơn hàng theo Độ ưu tiên kết hợp FIFO

1. Giới thiệu

-Chương trình mô phỏng hệ thống điều phối và xử lý đơn hàng theo quy tắc Độ ưu tiên cao nhất trước; nếu cùng độ ưu tiên thì đơn đến trước được xử lý trước (Priority > FIFO). Điểm nổi bật của chương trình là tự xây dựng lớp hàng đợi ưu tiên PriorityQueue<TElement, TPriority> dựa trên cấu trúc cây nhị phân Min-Heap, kết hợp tập hợp băm HashSet<string> để kiểm soát tính duy nhất của mã đơn hàng trên toàn bộ lịch sử nhập (ngay cả khi đơn đã được xuất ra khỏi hàng đợi).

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

-Người dùng nhập dữ liệu trực tiếp qua bàn phím trên cửa sổ Console theo hướng dẫn cú pháp:

+Số lượng lệnh (Q): Số nguyên int (1 <= Q <= 100000) đại diện cho tổng số thao tác cần thực hiện.

+Các dòng lệnh tiếp theo: Nhập đúng cú pháp của 1 trong 4 loại lệnh (các thành phần cách nhau bởi dấu cách):
 
 +ORDER <id> <priority>: Thêm một đơn hàng mới có mã <id> và độ ưu tiên <priority> vào hàng đợi (ví dụ: ORDER DH01 5).

 +NEXT: Lấy ra và xử lý đơn hàng gấp nhất (độ ưu tiên cao nhất; nếu bằng nhau thì lấy đơn đến trước).

 +PEEK: Xem thông tin đơn hàng gấp nhất hiện tại mà không lấy ra khỏi hàng đợi.

 +SIZE: Xem tổng số lượng đơn hàng đang chờ xử lý trong hàng đợi.

+Quy tắc ràng buộc: Mã đơn hàng (id) có độ dài tối đa 20 ký tự và không được trùng với bất kỳ mã nào đã từng được thêm trước đó; độ ưu tiên (priority) là số nguyên long nằm trong đoạn [1, 10^9] (số càng lớn mức độ ưu tiên càng cao).

5. Cấu trúc dữ liệu và Thuật toán áp dụng

-Hàng đợi ưu tiên tự cài đặt PriorityQueue<TElement, TPriority> (Min-Heap):

 +Lưu trữ các phần tử bằng mảng động List<(TElement Element, TPriority Priority)> và duy trì tính chất đống thông qua hai phép toán HeapifyUp (khi Enqueue – O(log n)) và HeapifyDown (khi Dequeue – O(log n)) .

 +Mẹo xử lý tiêu chí kép (Priority, ArrivalOrder): Vì cấu trúc cài đặt là Min-Heap (luôn đưa giá trị nhỏ nhất lên đỉnh), chương trình đảo dấu độ ưu tiên thành Priority để số ưu tiên lớn nhất trở thành nhỏ nhất. Khi hai đơn có cùng Priority, tuple tự động so sánh tiếp ArrivalOrder (số thứ tự đến nhỏ hơn -> đến trước được xử lý trước).

+Tập hợp HashSet<string> (usedOrderIds): Lưu vĩnh viễn tất cả mã đơn hàng đã từng được thêm vào hệ thống giúp kiểm tra trùng lặp mã đơn tức thì với độ phức tạp trung bình O(1).

+Lớp Order: Đóng gói thông tin đơn hàng gồm OrderId (string), ArrivalOrder (int) và Priority (long).

6. Kết quả đầu ra

-Với mỗi dòng lệnh, chương trình xử lý và in ra kết quả tương ứng trên cửa sổ Console:

+Lệnh ORDER:
 
 +In OK nếu thêm đơn hàng thành công.

 +In DUPLICATE nếu mã đơn hàng đã từng được thêm trước đó (kể cả đơn đã được lấy ra bằng lệnh NEXT).

+Lệnh NEXT: In ra thông tin đơn hàng được lấy ra theo định dạng <id> <priority>, hoặc in EMPTY nếu hàng đợi đang trống.

+Lệnh PEEK: In ra thông tin đơn hàng gấp nhất theo định dạng <id> <priority> (giữ nguyên trong hàng đợi), hoặc in EMPTY nếu hàng đợi đang trống.

+Lệnh SIZE: In ra số lượng đơn hàng hiện đang chờ trong hàng đợi (orderQueue.Count).

+Trường hợp lỗi cú pháp: In INVALID nếu sai tên lệnh, thiếu/thừa tham số, mã đơn hàng dài quá 20 ký tự hoặc độ ưu tiên nằm ngoài phạm vi [1, 10^9].
