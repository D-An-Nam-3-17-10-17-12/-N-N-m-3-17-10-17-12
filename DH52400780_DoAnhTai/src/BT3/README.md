# Bài 3 – Xử lý đơn hàng theo mức ưu tiên

## Giới thiệu

Chương trình mô phỏng hàng đợi xử lý đơn hàng theo **mức ưu tiên**: đơn có `priority` càng lớn càng gấp và được xử lý trước; hai đơn cùng mức ưu tiên thì đơn đến trước được xử lý trước.

Chương trình đọc dữ liệu từ bàn phím (stdin) và in kết quả ra màn hình (stdout), mỗi lệnh in đúng một dòng.

## Cấu trúc dữ liệu

| Cấu trúc | Kiểu (C++) | Vai trò |
| --- | --- | --- |
| Hàng đợi ưu tiên (Heap) | `priority_queue<Don, vector<Don>, SoSanh>` | Chứa các đơn đang chờ. Đơn gấp nhất luôn nằm ở đỉnh heap. |
| Mã đơn đã dùng | `unordered_set<string>` | Lưu mọi mã đơn đã từng thêm thành công, **không bao giờ xóa** (kể cả khi đơn đã được lấy ra bằng `NEXT`) để phát hiện `DUPLICATE`. |
| Số thứ tự đến | `long long dem` | Bộ đếm tăng dần, gán cho mỗi đơn được thêm để phân xử khi trùng mức ưu tiên. |

Mỗi đơn là một `struct Don` gồm `id` (mã đơn), `muc` (mức ưu tiên) và `thuTu` (số thứ tự đến).

**Quy tắc so sánh (`SoSanh`):**

- `muc` lớn hơn thì được ưu tiên hơn.
- Nếu `muc` bằng nhau thì `thuTu` nhỏ hơn (đến trước) được ưu tiên hơn.

**Lý do chọn:**

- Heap lấy phần tử ưu tiên cao nhất trong O(log n) và xem phần tử đó trong O(1), đúng với yêu cầu của `NEXT` và `PEEK`.
- Heap không đảm bảo thứ tự giữa các phần tử bằng nhau, nên phải lưu thêm `thuTu` để đơn đến trước ra trước khi trùng mức ưu tiên.
- Tập mã đơn đã dùng được tách riêng khỏi heap, vì đơn đã lấy ra khỏi heap thì mã của nó vẫn không được dùng lại.

## Cách hoạt động

- `ORDER id priority`: nếu `id` đã có trong tập mã đơn thì in `DUPLICATE`. Ngược lại thêm `id` vào tập mã đơn, đẩy đơn `(id, priority, thuTu)` vào heap, tăng bộ đếm và in `OK`.
- `NEXT`: nếu heap rỗng thì in `EMPTY`. Ngược lại in `<id> <priority>` của đơn ở đỉnh heap rồi lấy đơn đó ra.
- `PEEK`: giống `NEXT` nhưng không lấy đơn ra khỏi heap.
- `SIZE`: in số đơn đang chờ trong heap.

Chỉ những đơn được thêm thành công (in `OK`) mới tăng bộ đếm thứ tự đến. Lệnh `DUPLICATE` và `INVALID` không làm thay đổi heap.

## Kiểm tra dữ liệu sai

**Dòng đầu (giá trị Q):** phải là đúng một số nguyên từ 1 đến 10^5. Nếu sai (có chữ, có thêm token, bằng 0, vượt 10^5, dòng rỗng) thì chương trình in `INVALID` và đọc dòng kế tiếp làm dòng Q mới.

**Các dòng lệnh:** một dòng bị coi là `INVALID` (chương trình vẫn xử lý tiếp dòng sau) khi:

- dòng rỗng, hoặc sai tên lệnh (tên lệnh phân biệt chữ hoa/thường, ví dụ `order` là sai);
- sai số lượng tham số (`ORDER` cần 2 tham số, `NEXT`, `PEEK`, `SIZE` không có tham số);
- `id` dài hơn 20 ký tự;
- `priority` không hợp lệ: chứa ký tự không phải chữ số (ví dụ `-3`, `1e5`, `12abc`), hoặc nằm ngoài khoảng từ 1 đến 10^9.

Thứ tự kiểm tra: dữ liệu sai được kiểm tra **trước**, nên một lệnh vừa trùng mã vừa có `priority` sai sẽ in `INVALID` chứ không phải `DUPLICATE` (ví dụ nếu `DH01` đã tồn tại thì `ORDER DH01 0` in `INVALID`).

## Độ phức tạp

Mỗi lệnh `ORDER` tốn O(log n) cho thao tác đẩy vào heap (kiểm tra trùng mã trung bình O(1)). Lệnh `NEXT` tốn O(log n), còn `PEEK` và `SIZE` tốn O(1). Tổng thời gian cho Q lệnh là O(Q log Q). Mức ưu tiên và số thứ tự đến dùng `long long` để tránh tràn số.

## Cấu trúc thư mục

```
MSSV_HO_TEN/
└─ src/
   └─ BT3/
      ├─ README.md
      ├─ solution.cpp
      └─ tests/        <- các file test tự viết
```

## Hướng dẫn biên dịch và chạy

**Cách 1: dòng lệnh (g++, chuẩn C++17):**

```
g++ -std=c++17 -O2 solution.cpp -o solution
```

**Cách 2: Visual Studio:** tạo Console App C++, thêm `solution.cpp` vào project rồi chọn Build Solution.

**Chạy:**

```
solution < input.txt
```

hoặc chạy `solution` rồi gõ trực tiếp từ bàn phím.

## Ví dụ

Input:

```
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
```

Output:

```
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
```

Giải thích: `DH02` và `DH03` cùng mức 5 nên `DH02` (đến trước) ra trước. Sau hai lần `NEXT` còn `DH01` (mức 2) và `DH04` (mức 1), nên `SIZE` là 2 và `NEXT` cuối lấy `DH01`. `DH01` đã từng được thêm nên `ORDER DH01 9` báo `DUPLICATE`, còn `priority` bằng 0 nên `ORDER DH05 0` báo `INVALID`.

## Kết quả chạy bộ test

Các file trong thư mục `tests/` (chạy bằng `solution < tên_file.txt`):

| File | Nội dung kiểm tra | Output | Kết quả |
| --- | --- | --- | --- |
| `Test_1.txt` | `ORDER` thiếu tham số (`ORDER DH01`), thừa tham số (`ORDER DH01 5 9`), `priority` là `-3`, `1e5`, `0` | 5 dòng `INVALID` | Đúng |
| `Test_2.txt` | `NEXT` có tham số thừa (`NEXT 1`), tên lệnh viết thường (`order`), dòng rỗng, `NEXT` khi hàng đợi rỗng | `INVALID`, `INVALID`, `INVALID`, `EMPTY` | Đúng |
| `Test_3.txt` | mã đơn dài 22 ký tự (vượt giới hạn 20), sau đó `NEXT` để xác nhận đơn sai không bị thêm vào hàng đợi | `INVALID`, `EMPTY` | Đúng |
| `Test_Big.txt` | 100.000 lệnh: 50.000 lệnh `ORDER` (mã `DH000001` đến `DH050000`, mức ưu tiên từ 1 đến 100, nhiều đơn trùng mức) rồi 50.000 lệnh `NEXT` lấy hết hàng đợi; file dùng kết thúc dòng `\r\n` | 50.000 dòng `OK` rồi 50.000 dòng `<id> <priority>` | Đúng |

Cách kiểm tra `Test_Big.txt`: output của chương trình được so sánh từng dòng với một chương trình tham chiếu viết riêng bằng Python (`heapq`, khóa so sánh là mức ưu tiên giảm dần rồi số thứ tự đến tăng dần). Hai kết quả khớp hoàn toàn, trong đó các đơn cùng mức 100 ra đúng thứ tự đến (`DH000099`, rồi `DH000199`, ...), và đơn cuối cùng được lấy ra là `DH050000` mức 1. Không có lệnh `NEXT` nào ra `EMPTY` vì số `NEXT` đúng bằng số đơn đã thêm.

File 100.000 lệnh (Test_Big.txt) chạy khoảng 1,37 giây ở cấu hình Debug và khoảng 0,27 giây ở cấu hình Release (x64). Đo bằng Measure-Command trong PowerShell, đã gồm thời gian đọc file, output chuyển vào NUL.

## Giới hạn còn tồn tại

- Đề không nói rõ cách xử lý khi dòng Q sai. Chương trình hiện in `INVALID` rồi đọc dòng kế tiếp làm Q; nếu input hết mà chưa có Q hợp lệ thì chương trình dừng.
- Đề không nói rõ cách xử lý khi số dòng lệnh thực tế ít hơn Q đã khai báo. Chương trình hiện coi các dòng thiếu là dòng rỗng và in `INVALID`.
- Tên lệnh được so khớp chính xác theo chữ hoa; chương trình không tự chuyển chữ thường thành chữ hoa.
- Số `priority` có quá 10 ký tự bị coi là không hợp lệ, kể cả khi có nhiều chữ số 0 đứng đầu (ví dụ `00000000001`). Số có tối đa 10 ký tự như `007` vẫn được hiểu là 7.
- Mã đơn `id` chỉ được kiểm tra độ dài, không kiểm tra loại ký tự; vì dòng lệnh được tách theo khoảng trắng nên `id` không thể chứa khoảng trắng.
