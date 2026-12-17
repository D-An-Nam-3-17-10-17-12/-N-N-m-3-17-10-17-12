# Bài 4 – Tra cứu danh bạ bằng B-Tree

## Giới thiệu

Chương trình tra cứu danh bạ số điện thoại 12 chữ số bằng **B-Tree**, mỗi nút chứa tối đa 20 số. Với mỗi số cần tìm, chương trình in **số bước** (số nút đã đọc); nếu không tìm thấy thì in số bước kèm dấu âm.

Chương trình đọc dữ liệu từ bàn phím (stdin) và in kết quả ra màn hình (stdout), mỗi truy vấn in đúng một dòng.

## Cấu trúc dữ liệu

| Thành phần | Kiểu (C++) | Vai trò |
| --- | --- | --- |
| Các số trong nút | `vector<string> keys` | Tối đa 20 số, xếp tăng dần. |
| Các nút con | `vector<Node*> nutCon` | Nút có k số thì có k + 1 nút con; nút lá thì rỗng. |
| Gốc cây | `Node* goc` | Điểm bắt đầu khi chèn và tìm. |

**Lý do chọn:**

- Mỗi lần chỉ được xét tối đa 20 số, nên một nút B-Tree đúng bằng một khối đọc.
- B-Tree luôn cân bằng: mọi nút lá cùng độ sâu, kể cả khi dữ liệu vào đã được sắp xếp.
- Số điện thoại lưu dạng chuỗi. Mọi số đều dài 12 chữ số nên so sánh chuỗi cho kết quả giống so sánh số.

## Cách hoạt động

- **Chèn (`themSo`, `chenVao`):** đi từ gốc xuống nút lá phù hợp rồi chèn đúng thứ tự. Nút nào có 21 số thì tách: số thứ 11 đẩy lên nút cha, mỗi bên còn 10 số. Nếu gốc bị tách thì tạo gốc mới, cây cao thêm một tầng.
- **Tìm (`timKiem`):** đọc từng nút từ gốc, dùng `lower_bound` để tìm vị trí trong nút. Thấy thì in số nút đã đọc; tới nút lá mà không thấy thì in số âm.

## Kiểm tra dữ liệu sai

- Số cần tìm không gồm đúng 12 chữ số (thiếu, thừa, có chữ cái, dòng rỗng) thì in `INVALID` và xử lý tiếp dòng sau.
- Khoảng trắng và tab ở đầu, cuối dòng truy vấn được bỏ đi trước khi kiểm tra.
- Số trong danh bạ không hợp lệ hoặc bị trùng thì bỏ qua, không chèn vào cây.

## Độ phức tạp

Với n số, chiều cao cây là O(log n). Mỗi lần tìm đọc O(log n) nút. Mỗi lần chèn đi qua O(log n) nút, việc chèn và tách trong một nút tốn tối đa khoảng 21 thao tác. Với n = 10.000, cây cao tối đa 4 tầng.

## Cấu trúc thư mục

```
MSSV_HO_TEN/
└─ src/
   └─ BT4/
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

**Chạy (Command Prompt):**

```
solution < input.txt
```

Trong PowerShell dùng `Get-Content input.txt | .\solution.exe`, hoặc chạy `solution` rồi dán dữ liệu trực tiếp.

## Ví dụ

Input là file `tests/test_De.txt` (ví dụ 25 số của đề), gồm 6 truy vấn:

```
840900001400
840900000500
840900002100
840900001450
84090000140
8409000O0500
```

Output:

```
1
2
2
-2
INVALID
INVALID
```

Giải thích: sau khi chèn 25 số, gốc chứa `...1400`, lá trái có 13 số, lá phải có 11 số. `...1400` nằm ở gốc nên 1 bước; `...0500` và `...2100` nằm ở lá nên 2 bước; `...1450` không có nên in `-2`; hai dòng cuối không hợp lệ.

## Kết quả chạy bộ test

| File | Nội dung kiểm tra | Output | Kết quả |
| --- | --- | --- | --- |
| `test_De.txt` | Ví dụ của đề | `1 2 2 -2 INVALID INVALID` | Đúng |
| `test_n1.txt` | Danh bạ chỉ có 1 số | `1 1 1 -1 INVALID` | Đúng |
| `test_n20.txt` | Nút gốc đầy, chưa tách | `1 1 1 -1 INVALID` | Đúng |
| `test_n21.txt` | Lần tách nút đầu tiên | `2 2 1 -2 INVALID` | Đúng |
| `test_random.txt` | 10.000 số ngẫu nhiên, 1.000 truy vấn (500 có, 500 không) | Tối đa 4 bước | Đúng |
| `test_sorted.txt` | Cùng dữ liệu nhưng danh bạ đã sắp xếp | Tối đa 4 bước | Đúng |

Cách kiểm tra hai bộ 10.000 số: output được so sánh từng dòng với output của một chương trình tham chiếu (`fc.exe`). Riêng kết quả có/không tìm thấy được đối chiếu độc lập với danh sách gốc bằng Python.

## Giới hạn còn tồn tại

- Chỉ các số cần tìm được báo `INVALID`; chương trình không kiểm tra định dạng của A, B, N, Q.
- Chương trình không kiểm tra số trong danh bạ có nằm trong khoảng [A, B] hay không.
- Chỉ hỗ trợ chèn và tìm, chưa hỗ trợ xóa số.
- Bộ nhớ của các nút không được giải phóng trước khi chương trình kết thúc.
