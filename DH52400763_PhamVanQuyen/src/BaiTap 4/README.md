1. Mô tả bài toán

Kho có danh bạ gồm N số điện thoại, mỗi số có đúng 12 chữ số và không trùng nhau.

Yêu cầu xây dựng cây B-Tree để tìm kiếm số điện thoại theo yêu cầu.

Quy định:

Mỗi nút chứa tối đa 20 số điện thoại.

Mỗi lần đọc một nút được tính là 1 bước.

Nếu tìm thấy số điện thoại thì xuất số bước tìm kiếm.

Nếu không tìm thấy thì xuất số bước kèm dấu âm.

Nếu số nhập không có đúng 12 chữ số hoặc chứa ký tự không phải số thì xuất INVALID.

2. Cấu trúc dữ liệu đã chọn

Sử dụng cấu trúc dữ liệu B-Tree kết hợp với mảng và con trỏ.

Cấu trúc Node gồm:

key[MAX + 1]: Lưu các số điện thoại trong nút.

child[MAX + 2]: Lưu địa chỉ các nút con.

n: Số lượng khóa hiện có trong nút.

leaf: Kiểm tra nút có phải nút lá hay không.

Sử dụng string để lưu số điện thoại 12 chữ số.

3. Lý do chọn cấu trúc dữ liệu

Chọn B-Tree vì:

B-Tree phù hợp với bài toán tìm kiếm dữ liệu lớn.

Mỗi nút có thể chứa nhiều khóa, giúp giảm số lần truy cập nút.

Dữ liệu được sắp xếp trong từng nút.

Khi tìm kiếm có thể đi theo nhánh phù hợp thay vì duyệt toàn bộ danh sách.

B-Tree tự cân bằng thông qua thao tác tách nút khi số lượng khóa vượt giới hạn.

Chọn string để lưu số điện thoại vì:

Số điện thoại có 12 chữ số, vượt giới hạn kiểu int.

Không bị tràn số.

Có thể so sánh trực tiếp hai chuỗi vì tất cả số đều có cùng độ dài.

4. Các bước giải quyết bài toán

Bước 1: Khởi tạo cây B-Tree

Ban đầu cây rỗng.

Khởi tạo con trỏ root bằng NULL.

Quy định mỗi nút chứa tối đa 20 khóa.

Bước 2: Nhập danh bạ

Đọc N số điện thoại từ dữ liệu đầu vào.

Lần lượt chèn từng số vào B-Tree.

Các khóa trong mỗi nút được sắp xếp tăng dần.

Nếu nút có 21 khóa thì thực hiện tách nút.

Đưa khóa ở giữa lên nút cha.

Nếu nút gốc bị tách thì tạo nút gốc mới.

Bước 3: Kiểm tra số điện thoại

Kiểm tra độ dài chuỗi có bằng 12 hay không.

Kiểm tra tất cả ký tự có phải chữ số từ 0 đến 9 hay không.

Nếu không hợp lệ thì xuất INVALID.

Bước 4: Tìm kiếm số điện thoại

Bắt đầu tìm kiếm từ nút gốc.

Mỗi lần đọc một nút thì tăng biến steps lên 1.

So sánh số cần tìm với các khóa trong nút.

Nếu tìm thấy thì trả về số bước.

Nếu không tìm thấy thì chọn nút con phù hợp để tiếp tục.

Nếu đến nút lá mà vẫn không tìm thấy thì trả về số bước âm.

Bước 5: Xuất kết quả

Xuất số bước nếu tìm thấy.

Xuất số bước âm nếu không tìm thấy.

Xuất INVALID nếu dữ liệu không hợp lệ.

5. Các hàm chính trong chương trình

Hàm :Chức năng

insertNode() :Chèn khóa và tách nút khi cần

insert() :Chèn số điện thoại vào cây

valid() :Kiểm tra số điện thoại hợp lệ

search() :Tìm kiếm và tính số bước

main() :Nhập dữ liệu, xây dựng cây và xuất kết quả

6. Phân tích độ phức tạp

Chèn dữ liệu: O(log N) trung bình theo chiều cao cây B-Tree.

Tìm kiếm: O(log N) theo số nút được duyệt, với số khóa trong mỗi nút bị giới hạn tối đa 20.

Bộ nhớ: O(N) để lưu trữ toàn bộ số điện thoại.
