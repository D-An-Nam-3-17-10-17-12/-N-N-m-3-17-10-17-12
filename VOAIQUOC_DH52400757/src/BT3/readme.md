QUẢN LÝ ĐƠN HÀNG BẰNG HEAP

1. Giới thiệu

Chương trình được viết bằng C++ để quản lý đơn hàng theo mức độ ưu tiên bằng cấu trúc Max Heap.

Đơn hàng có mức ưu tiên cao hơn sẽ được xử lý trước. Nếu cùng mức ưu tiên thì đơn hàng được thêm trước sẽ được xử lý trước.

2. Chức năng

- ORDER: Thêm đơn hàng mới.
- NEXT: Lấy và xóa đơn hàng ưu tiên cao nhất.
- PEEK: Xem đơn hàng ưu tiên cao nhất.
- SIZE: Đếm số lượng đơn hàng.

3. Cấu trúc dữ liệu

- Vector: Lưu danh sách đơn hàng.
- Max Heap: Quản lý thứ tự ưu tiên.
- Unordered Set: Kiểm tra mã đơn hàng trùng lặp.

4. Kiểm tra dữ liệu

- Mã đơn hàng tối đa 20 ký tự.
- Mức ưu tiên từ 1 đến 1.000.000.000.
- Không cho phép mã đơn hàng trùng lặp.
- Dữ liệu không hợp lệ sẽ trả về INVALID.

5. Độ phức tạp

- ORDER: O(log n).
- NEXT: O(log n).
- PEEK: O(1).
- SIZE: O(1).
- Kiểm tra mã trùng: O(1) trung bình.

6. Kết luận
Chương trình giúp quản lý đơn hàng theo thứ tự ưu tiên bằng Max Heap, kết hợp Unordered Set để kiểm tra mã trùng lặp và nâng cao hiệu quả xử lý.
