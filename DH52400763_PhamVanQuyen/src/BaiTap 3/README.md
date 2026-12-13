# BÀI 3 – XỬ LÝ ĐƠN HÀNG THEO MỨC ƯU TIÊN

## 1. Mô tả bài toán

Chương trình quản lý các đơn hàng theo mức độ ưu tiên.

Đơn hàng có số ưu tiên càng lớn thì được xử lý trước. Nếu hai đơn hàng có cùng mức ưu tiên thì đơn hàng được thêm vào trước sẽ được xử lý trước.

Chương trình sử dụng cấu trúc dữ liệu Priority Queue (Heap) để quản lý đơn hàng.

## 2. Cách hoạt động của chương trình

Đầu tiên, chương trình nhập số lượng lệnh Q. Sau đó lần lượt đọc và thực hiện từng lệnh.

Chương trình hỗ trợ 4 lệnh:

- ORDER: Thêm đơn hàng mới vào hàng đợi. Nếu mã đơn đã từng được sử dụng thì thông báo DUPLICATE. Nếu thêm thành công thì thông báo OK.
- NEXT: Lấy đơn hàng có mức ưu tiên cao nhất ra khỏi hàng đợi và hiển thị mã đơn cùng mức ưu tiên. Nếu không có đơn hàng thì hiển thị EMPTY.
- PEEK: Xem đơn hàng có mức ưu tiên cao nhất nhưng không xóa đơn hàng khỏi hàng đợi. Nếu hàng đợi rỗng thì hiển thị EMPTY.
- SIZE: Hiển thị số lượng đơn hàng hiện đang chờ xử lý.

Nếu lệnh sai, nhập sai số lượng tham số, mã đơn dài quá 20 ký tự hoặc mức ưu tiên không hợp lệ thì chương trình hiển thị INVALID.

## 3. Các cấu trúc dữ liệu sử dụng

- Priority Queue: Lưu trữ và sắp xếp đơn hàng theo mức ưu tiên.
- Struct Order: Lưu thông tin gồm mã đơn hàng, mức ưu tiên và thứ tự đến.
- Struct Compare: Xác định quy tắc ưu tiên. Đơn có priority lớn hơn được xử lý trước; nếu bằng nhau thì đơn đến trước được xử lý trước.
- Unordered Set: Lưu các mã đơn đã từng được thêm vào để tránh thêm trùng mã.

## 4. Cách chạy chương trình

Bước 1: Nhập số lượng lệnh Q.

Bước 2: Nhập lần lượt các lệnh ORDER, NEXT, PEEK hoặc SIZE.

Bước 3: Chương trình kiểm tra tính hợp lệ của dữ liệu.

Bước 4: Thực hiện lệnh tương ứng và xuất kết quả ra màn hình.

Bước 5: Tiếp tục thực hiện cho đến khi xử lý đủ Q lệnh.

## 5. Ví dụ minh họa

### Input

    11
    ORDER DH01 2
    ORDER DH02 5
    ORDER DH03 5
    ORDER DH04 1
    PEEK
    NEXT
    NEXT
    SIZE
    ORDER DH01 9
    ORDER DH05 0
    NEXT

### Output

    OK
    OK
    OK
    OK
    DH02 5
    DH02 5
    DH03 5
    2
    DUPLICATE
    INVALID
    DH01 2

## 6. Giải thích ví dụ

- ORDER DH01 2: Thêm đơn DH01 có mức ưu tiên 2, kết quả OK.
- ORDER DH02 5: Thêm đơn DH02 có mức ưu tiên 5, kết quả OK.
- ORDER DH03 5: Thêm đơn DH03 có mức ưu tiên 5, kết quả OK.
- ORDER DH04 1: Thêm đơn DH04 có mức ưu tiên 1, kết quả OK.
- PEEK: Xem đơn DH02 có mức ưu tiên 5, không xóa khỏi hàng đợi.
- NEXT: Lấy đơn DH02 ra xử lý.
- NEXT: Tiếp tục lấy đơn DH03 ra xử lý vì cùng mức ưu tiên 5 nhưng đến sau DH02.
- SIZE: Còn 2 đơn hàng đang chờ xử lý.
- ORDER DH01 9: Báo DUPLICATE vì mã DH01 đã từng được thêm.
- ORDER DH05 0: Báo INVALID vì mức ưu tiên phải từ 1 đến 10^9.
- NEXT: Lấy đơn DH01 có mức ưu tiên 2 ra xử lý.

## 7. Độ phức tạp

- ORDER: O(log Q) trung bình.
- NEXT: O(log Q).
- PEEK: O(1).
- SIZE: O(1).
- Kiểm tra mã đơn trùng: O(1) trung bình.

## 8. Kết luận

Chương trình sử dụng Priority Queue (Heap) kết hợp với Unordered Set để quản lý và xử lý đơn hàng hiệu quả. Đảm bảo đơn hàng có mức ưu tiên cao được xử lý trước và những đơn hàng cùng mức ưu tiên được xử lý theo thứ tự đến trước, phục vụ đúng yêu cầu bài toán.