# Bai4 – Tra cứu danh bạ bằng B-Tree

## 1. Mô tả chương trình

Chương trình C++ sử dụng cấu trúc dữ liệu **B-Tree** để lưu trữ và tra cứu số điện thoại gồm đúng 12 chữ số trong một khoảng giá trị cho trước.

- Mỗi nút chứa tối đa 20 khóa.
- Chỉ thêm các số điện thoại hợp lệ và nằm trong khoảng `[A, B]`.
- Khi nút có hơn 20 khóa, chương trình tách nút và đưa khóa ở giữa lên nút cha.
- Với mỗi truy vấn, chương trình in số bước tìm kiếm nếu tìm thấy, hoặc số bước âm nếu không tìm thấy.

## 2. Mô tả thuật toán

### 2.1. Kiểm tra và chuyển đổi dữ liệu

- `kiemTraSoDienThoai()` kiểm tra số điện thoại có đúng 12 ký tự và chỉ chứa chữ số `0–9`.
- `chuyenSo()` chuyển chuỗi số thành kiểu `long long` để so sánh và lưu trong cây.

### 2.2. Xây dựng B-Tree

1. Đọc hai giới hạn `A` và `B`, yêu cầu cả hai đúng định dạng 12 chữ số và `A < B`.
2. Đọc `N` số điện thoại.
3. Với mỗi số, kiểm tra định dạng và xem số có thuộc khoảng `[A, B]` hay không.
4. Nếu hợp lệ, chèn số vào B-Tree theo thứ tự tăng dần trong từng nút.
5. Khi một nút có 21 khóa, tách nút thành hai nút và đưa khóa giữa lên nút cha.
6. Nếu nút gốc bị tách, tạo nút gốc mới.

### 2.3. Tra cứu

Với mỗi truy vấn:
1. Nếu chuỗi không gồm đúng 12 chữ số, in `INVALID`.
2. Nếu hợp lệ, bắt đầu tìm từ nút gốc.
3. Dùng `lower_bound()` để xác định vị trí khóa trong mỗi nút.
4. Mỗi nút được duyệt tính là một bước.
5. Nếu tìm thấy, in số bước dưới dạng số dương.
6. Nếu không tìm thấy, in số bước dưới dạng số âm.

Ví dụ:
- `1`: tìm thấy tại nút gốc sau 1 bước.
- `2`: tìm thấy sau khi duyệt 2 nút.
- `-2`: không tìm thấy sau khi duyệt 2 nút.

## 3. Cách chạy chương trình

### Cách 1: Visual Studio

1. Mở Visual Studio và tạo dự án **Console App (C++)**.
2. Thêm mã nguồn vào tệp `Bai4.cpp`.
3. Nhấn `Ctrl + F5` để biên dịch và chạy.
4. Nhập dữ liệu theo định dạng ở mục 4.

### Cách 2: Dùng trình biên dịch g++

Lưu mã nguồn thành `Bai4.cpp`, mở Terminal/CMD tại thư mục chứa tệp và chạy:

```bash
g++ Bai4.cpp -o Bai4
```

Trên Windows:

```bash
Bai4.exe
```

Trên Linux/macOS:

```bash
./Bai4
```

## 4. Định dạng dữ liệu đầu vào

Nhập theo thứ tự:

1. `A B`: hai số điện thoại giới hạn, mỗi số gồm 12 chữ số và `A < B`.
2. `N`: số lượng số điện thoại đầu vào (`1 <= N <= 10000`).
3. `N` số điện thoại cần xét.
4. `Q`: số lượng truy vấn (`1 <= Q <= 1000`).
5. `Q` số điện thoại cần tra cứu.

Các giá trị có thể cách nhau bằng dấu cách hoặc xuống dòng.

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

### Giải thích

- `123456789012` được lưu và tìm thấy tại nút gốc nên kết quả là `1`.
- `111111111111` đúng định dạng nhưng không có trong cây; cây chỉ có một nút nên kết quả là `-1`.
- `12345` không đủ 12 chữ số nên kết quả là `INVALID`.

## 6. Độ phức tạp

Gọi `n` là số khóa được lưu và `m` là số khóa tối đa trong một nút (ở đây `m = 20`):
- Tra cứu đi qua số nút phụ thuộc chiều cao của B-Tree; với cây cân bằng, chiều cao thường là `O(log_m n)`.
- Tại mỗi nút, `lower_bound()` tìm vị trí khóa trong `O(log m)`.
- Chèn khóa cũng đi qua chiều cao cây; khi tách nút có thể cần cập nhật nút cha.

## 7. Lưu ý

- Các số điện thoại không hợp lệ hoặc nằm ngoài `[A, B]` sẽ bị bỏ qua khi xây dựng cây.
- Chương trình không in thông báo lỗi khi `A`, `B`, `N` hoặc `Q` không thỏa điều kiện; chương trình kết thúc.
- Chương trình hiện không loại bỏ số điện thoại trùng lặp.
- Vì số điện thoại được chuyển sang `long long`, số có chữ số `0` ở đầu sẽ mất chữ số `0` đó khi lưu trong cây. Nếu cần bảo toàn số điện thoại có số `0` đầu, nên lưu khóa dưới dạng chuỗi.
