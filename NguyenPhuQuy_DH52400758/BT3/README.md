1. Ý tưởng thiết kế
-Chương trình xử lý đơn hàng theo mức ưu tiên: đơn có priority càng lớn thì càng gấp và được xử lý trước. Nếu hai đơn cùng mức ưu tiên thì đơn đến trước được xử lý trước. Để làm được điều này, mỗi đơn được gán thêm một số thứ tự đến tăng dần. Khi so sánh, chương trình xét mức ưu tiên trước, nếu bằng nhau thì xét số thứ tự đến. Với mỗi lệnh nhập vào, chương trình tách thành các phần, kiểm tra tên lệnh, số tham số và giá trị hợp lệ. Lệnh nào sai thì in INVALID và vẫn xử lý tiếp dòng sau.

2. Cấu trúc dữ liệu đã chọn và lý do
-Priority Queue (Heap): luôn đưa đơn gấp nhất lên đỉnh. Thêm đơn và lấy đơn ra đều mất O(log n), xem đơn gấp nhất mất O(1).
-unordered_set: lưu mọi mã đơn từng được thêm (kể cả đơn đã xử lý) để kiểm tra DUPLICATE trong thời gian O(1).
Lý do chọn: số lệnh Q lên đến 10^5 nên cần thao tác nhanh. Nếu dùng mảng và sắp xếp lại sau mỗi lần thêm thì sẽ chậm hơn nhiều.

3. Kết quả chạy bộ test
-Chương trình chạy đúng với ví dụ trong đề, cho ra lần lượt: OK, OK, OK, OK, DH02 5, DH02 5, DH03 5, 2, DUPLICATE, INVALID, DH01 2. Hai đơn DH02 và DH03 cùng mức 5 được xử lý đúng thứ tự đến. Các trường hợp sai như priority bằng 0, có ký tự lạ, mã đơn dài quá 20 ký tự, sai tên lệnh hoặc sai số tham số đều in INVALID. Khi hàng đợi rỗng, NEXT và PEEK in EMPTY.

4. Giới hạn còn tồn tại
-Tập mã đơn đã dùng chỉ tăng chứ không giảm, nên bộ nhớ tăng theo số đơn đã thêm.
Chương trình chỉ kiểm tra độ dài mã đơn, chưa kiểm tra ký tự bên trong.
Dòng đầu (số Q) nếu không phải số hợp lệ thì chương trình coi như Q = 0 và không xử lý lệnh nào.
