# Bai3 – Xử lý đơn hàng theo mức ưu tiên

## 1. Mô tả chương trình

Chương trình C++ quản lý đơn hàng bằng **Priority Queue (hàng đợi ưu tiên)**.

Mỗi đơn hàng gồm:
- `id`: mã đơn hàng.
- `priority`: mức độ ưu tiên từ `1` đến `1.000.000.000`.
- `thuTu`: thứ tự đơn hàng được thêm vào hệ thống.

Quy tắc xử lý:
1. Đơn hàng có `priority` lớn hơn được xử lý trước.
2. Nếu hai đơn hàng có cùng mức ưu tiên, đơn được thêm vào trước sẽ được xử lý trước.
3. Mã đơn hàng đã từng được thêm thành công không được thêm lại, kể cả khi đơn đó đã được lấy khỏi hàng đợi.

## 2. Các lệnh hỗ trợ

| Lệnh | Chức năng | Kết quả |
|---|---|---|
| `ORDER id priority` | Thêm đơn hàng mới | `OK` nếu thành công |
| `NEXT` | Lấy và xóa đơn hàng ưu tiên cao nhất | In `id priority`; nếu hàng đợi rỗng, in `EMPTY` |
| `PEEK` | Xem đơn hàng ưu tiên cao nhất nhưng không xóa | In `id priority`; nếu hàng đợi rỗng, in `EMPTY` |
| `SIZE` | Đếm số đơn hàng hiện còn trong hàng đợi | In số lượng |

Thông báo khác:
- `DUPLICATE`: mã đơn hàng đã được sử dụng trước đó.
- `INVALID`: lệnh, số lượng tham số, mã đơn hoặc mức ưu tiên không hợp lệ.

## 3. Mô tả thuật toán

### 3.1. Cấu trúc dữ liệu

- `priority_queue`: tự động đưa đơn hàng có mức ưu tiên cao nhất lên đầu.
- `unordered_set`: lưu các mã đơn đã từng được thêm thành công để kiểm tra trùng lặp.
- `thuTu`: ghi nhận thứ tự thêm đơn hàng để xử lý FIFO khi hai đơn có cùng mức ưu tiên.

### 3.2. Xử lý lệnh

1. Đọc số lượng lệnh `Q`.
2. Đọc từng lệnh theo từng dòng và tách thành các từ.
3. Kiểm tra số lượng tham số và dữ liệu đầu vào.
4. Thực hiện lệnh tương ứng:
   - `ORDER`: kiểm tra ID, priority và trùng lặp; nếu hợp lệ thì thêm vào hàng đợi.
   - `NEXT`: in đơn hàng đầu hàng đợi rồi xóa đơn đó.
   - `PEEK`: in đơn hàng đầu hàng đợi nhưng giữ nguyên hàng đợi.
   - `SIZE`: in số đơn đang chờ.
5. Nếu lệnh không đúng định dạng hoặc không được hỗ trợ, in `INVALID`.

## 4. Cách chạy chương trình

### Cách 1: Visual Studio

1. Mở Visual Studio và tạo dự án **Console App (C++)**.
2. Thêm mã nguồn vào tệp `Bai3.cpp`.
3. Nhấn `Ctrl + F5` để biên dịch và chạy.
4. Nhập dữ liệu theo định dạng ở mục 5.

### Cách 2: Dùng trình biên dịch g++

Lưu mã nguồn thành `Bai3.cpp`, mở Terminal/CMD tại thư mục chứa tệp và chạy:

```bash
g++ Bai3.cpp -o Bai3
```

Trên Windows:

```bash
Bai3.exe
```

Trên Linux/macOS:

```bash
./Bai3
```

## 5. Định dạng đầu vào

- Dòng đầu tiên: số nguyên `Q`, số lượng lệnh, với `1 <= Q <= 100000`.
- Tiếp theo là `Q` dòng lệnh. Mỗi lệnh nằm trên một dòng riêng.

Ví dụ cú pháp:

```text
ORDER DH01 5
ORDER DH02 10
NEXT
PEEK
SIZE
```

## 6. Ví dụ chạy thử

### Input

```text
9
ORDER DH01 5
ORDER DH02 10
ORDER DH03 10
PEEK
NEXT
NEXT
SIZE
NEXT
NEXT
```

### Output

```text
OK
OK
OK
DH02 10
DH02 10
DH03 10
1
DH01 5
EMPTY
```

### Giải thích

- `DH02` và `DH03` có cùng priority là `10`, nên `DH02` được xử lý trước vì được thêm trước.
- `PEEK` chỉ xem đơn hàng đầu tiên, không xóa đơn hàng.
- `NEXT` lấy và xóa đơn hàng đầu hàng đợi.
- Khi không còn đơn hàng, `NEXT` trả về `EMPTY`.

## 7. Độ phức tạp

Gọi `n` là số đơn hàng hiện có trong hàng đợi:
- `ORDER`: trung bình `O(log n)` cho thao tác thêm hàng đợi, ngoài ra kiểm tra ID bằng `unordered_set` trung bình `O(1)`.
- `NEXT`: `O(log n)`.
- `PEEK`: `O(1)`.
- `SIZE`: `O(1)`.
- Kiểm tra mã đơn bằng `unordered_set`: trung bình `O(1)`.

## 8. Lưu ý

- Mã đơn hàng không được rỗng và dài tối đa 20 ký tự.
- Priority phải là chuỗi chữ số và có giá trị từ `1` đến `1.000.000.000`.
- Mã đơn chỉ được đánh dấu đã sử dụng sau khi lệnh `ORDER` hợp lệ và thêm thành công.
- Mã đã được sử dụng sẽ tiếp tục bị xem là trùng lặp dù đơn hàng đã được lấy khỏi hàng đợi.
- Chương trình đọc mỗi lệnh trên một dòng riêng.
