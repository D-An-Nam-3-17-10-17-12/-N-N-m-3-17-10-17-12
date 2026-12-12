# Bai2 – Tìm kiếm số điện thoại bằng cây B-Tree

## 1. Mô tả chương trình

Chương trình C++ sử dụng cấu trúc dữ liệu **B-Tree** để lưu trữ và tìm kiếm số điện thoại gồm 12 chữ số.

- Mỗi nút của cây chứa tối đa 20 khóa.
- Chỉ chèn các số điện thoại hợp lệ và nằm trong khoảng `[A, B]`.
- Khi một nút có hơn 20 khóa, nút sẽ được tách và khóa ở giữa được đưa lên nút cha.
- Với mỗi truy vấn, chương trình tìm số điện thoại trong cây và in ra số bước tìm kiếm.

## 2. Mô tả thuật toán

### 2.1. Kiểm tra dữ liệu

Hàm `kiemTraSoDienThoai()` kiểm tra chuỗi có đúng 12 ký tự và tất cả ký tự đều là chữ số từ `0` đến `9`.

Hàm `chuyenSo()` chuyển chuỗi số điện thoại thành số nguyên `long long` để so sánh và lưu trữ.

### 2.2. Xây dựng B-Tree

1. Khởi tạo cây với một nút gốc là nút lá.
2. Đọc từng số điện thoại.
3. Nếu số hợp lệ và nằm trong khoảng từ `A` đến `B`, chèn số vào cây theo thứ tự tăng dần.
4. Nếu một nút có hơn 20 khóa, tách nút thành hai phần và đưa khóa giữa lên nút cha.
5. Nếu nút gốc bị tách, tạo một nút gốc mới.

### 2.3. Tìm kiếm

Với mỗi số điện thoại truy vấn:

1. Kiểm tra định dạng. Nếu không hợp lệ, in `INVALID`.
2. Bắt đầu từ nút gốc và dùng `lower_bound()` để xác định vị trí khóa cần tìm.
3. Mỗi nút được duyệt tính là một bước.
4. Nếu tìm thấy số, in số bước dưới dạng số dương.
5. Nếu không tìm thấy, in số bước dưới dạng số âm.

Ví dụ: `2` nghĩa là tìm thấy sau 2 nút được duyệt; `-3` nghĩa là không tìm thấy sau khi duyệt 3 nút.

## 3. Cách chạy chương trình

### Cách 1: Visual Studio

1. Mở Visual Studio và tạo dự án **Console App (C++)**.
2. Thêm mã nguồn vào tệp `Bai2.cpp`.
3. Nhấn `Ctrl + F5` để biên dịch và chạy chương trình.
4. Nhập dữ liệu theo đúng thứ tự ở mục 4.

### Cách 2: Dùng trình biên dịch g++

Lưu mã nguồn thành `Bai2.cpp`, mở Terminal/CMD tại thư mục chứa tệp và chạy:

```bash
g++ Bai2.cpp -o Bai2
```

Trên Windows:

```bash
Bai2.exe
```

Trên Linux/macOS:

```bash
./Bai2
```

## 4. Định dạng dữ liệu đầu vào

Nhập lần lượt:

1. `A B`: hai chuỗi số điện thoại 12 chữ số, với `A < B`.
2. `N`: số lượng số điện thoại cần thêm vào cây (`1 <= N <= 10000`).
3. `N` số điện thoại, mỗi số gồm 12 chữ số.
4. `Q`: số lượng truy vấn (`1 <= Q <= 1000`).
5. `Q` số điện thoại cần tìm.

Các giá trị có thể được nhập cách nhau bằng dấu cách hoặc xuống dòng.

## 5. Ví dụ chạy thử

### Input

```text
100000000000 999999999999
5
123456789012
234567890123
345678901234
456789012345
567890123456
3
123456789012
111111111111
12345
```

### Output

```text
1
-1
INVALID
```

Giải thích:
- `123456789012` có trong cây và được tìm thấy tại nút gốc nên kết quả là `1`.
- `111111111111` không có trong cây; cây chỉ có một nút nên kết quả là `-1`.
- `12345` không đủ 12 chữ số nên kết quả là `INVALID`.

## 6. Lưu ý

- Chương trình không in thông báo nhập dữ liệu; cần nhập đúng thứ tự quy định.
- Các số điện thoại không hợp lệ hoặc nằm ngoài khoảng `[A, B]` sẽ không được chèn vào cây.
- Nếu `A`, `B`, `N` hoặc `Q` không thỏa điều kiện kiểm tra trong chương trình, chương trình kết thúc mà không in thông báo lỗi.
- Chương trình hiện không loại bỏ số điện thoại trùng lặp khi chèn.
- Do số điện thoại được chuyển sang `long long`, các số có chữ số `0` ở đầu vẫn được đọc đúng về mặt định dạng, nhưng khi lưu trong cây, các số như vậy sẽ mất số `0` đầu. Nếu cần giữ nguyên định danh số điện thoại, nên lưu chuỗi thay vì số nguyên.
