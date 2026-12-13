Bài 3 - Xử lý đơn hàng theo mức ưu tiên



1\. Giới thiệu

Chương trình mô phỏng hệ thống xử lý đơn hàng theo mức ưu tiên.

\- Mỗi đơn hàng có một mã đơn (id) và mức ưu tiên (priority).

\- Đơn hàng có mức ưu tiên cao hơn sẽ được xử lý trước.

\- Nếu nhiều đơn có cùng mức ưu tiên thì đơn được thêm vào trước sẽ được xử lý trước.

\- Hệ thống hỗ trợ thêm đơn hàng, lấy đơn để xử lý, xem đơn ưu tiên nhất và kiểm tra số lượng đơn đang chờ.



2\. Thuật toán

\- Priority Queue (Heap): dùng để quản lý các đơn hàng theo mức ưu tiên.

\- Mỗi đơn hàng được lưu thêm số thứ tự nhập vào hệ thống để xử lý trường hợp trùng mức ưu tiên.

\- Set: dùng để kiểm tra mã đơn đã tồn tại hay chưa.

\- ORDER: thêm đơn hàng mới vào hàng đợi ưu tiên.

\- NEXT: lấy và xóa đơn hàng có độ ưu tiên cao nhất.

\- PEEK: xem đơn hàng có độ ưu tiên cao nhất mà không xóa.

\- SIZE: trả về số lượng đơn hàng đang chờ xử lý.



3\. Input

Phần 1:

\- Q (1 ≤ Q ≤ 10^5): số lượng lệnh.

Phần 2:

\- Q dòng lệnh, mỗi dòng thuộc 1 trong 4 dạng: ORDER id priority

\- Thêm đơn hàng mới.

\- NEXT: Lấy đơn hàng có mức ưu tiên cao nhất để xử lý.

\- PEEK: Xem đơn hàng có mức ưu tiên cao nhất.

\- SIZE: Kiểm tra số lượng đơn hàng đang chờ.



Điều kiện:

\- id có độ dài tối đa 20 ký tự.

\- priority là số nguyên từ 1 đến 10^9.

\- Mỗi mã đơn chỉ được xuất hiện một lần.



4\. Output

ORDER:

\- OK: thêm đơn thành công.

\- DUPLICATE: mã đơn đã tồn tại.

NEXT:

\- In theo dạng: id priority

\- Nếu không có đơn hàng: EMPTY

PEEK:

\- In theo dạng: id priority

\- Nếu không có đơn hàng: EMPTY

SIZE: In số lượng đơn hàng đang chờ xử lý.

\- Lỗi dữ liệu: INVALID nếu tên lệnh sai, sai số tham số, priority không hợp lệ hoặc id dài quá 20 ký tự.



5\. Cấu trúc chương trình

\- Ngôn ngữ lập trình: C++.

\- struct Order: lưu thông tin đơn hàng gồm mã đơn, mức ưu tiên và thứ tự thêm.

\- laSoHopLe(): kiểm tra chuỗi số hợp lệ.

\- PriorityHopLe(): kiểm tra giá trị priority hợp lệ.

\- tachTu(): tách các thành phần của lệnh nhập vào.

\- xulyOrder(): xử lý thêm đơn hàng.

\- xulyNext(): lấy và xóa đơn hàng ưu tiên cao nhất.

\- xulyPeek(): xem đơn hàng ưu tiên cao nhất.

\- xulySize(): trả về số lượng đơn hàng đang chờ.

\- priority\_queue hangDoi: quản lý các đơn hàng theo mức ưu tiên.

\- set Ma: lưu các mã đơn đã tồn tại để tránh trùng lặp.

