# Bài 1 – Tìm đường ngắn nhất trong kho hàng

## Giới thiệu

Kho là một lưới R hàng × C cột, ô `.` là lối đi, ô `#` là vật cản. Xe đi lên/xuống/trái/phải, mỗi bước sang một ô kề. Chương trình trả lời Q truy vấn, mỗi truy vấn cho một vị trí xe và từ 1 đến 7 điểm lấy hàng (thứ tự tùy ý). Kết quả là **tổng số bước ít nhất** để xe đi qua hết các điểm (không cần quay về điểm xuất phát).

Chương trình đọc dữ liệu từ bàn phím (stdin) và in kết quả ra màn hình (stdout) gồm 2 phần:

- **Phần 1 (được chấm):** Q dòng, mỗi truy vấn một dòng: số bước ít nhất, hoặc `-1` nếu không thể đi tới hết các điểm, hoặc `INVALID` nếu truy vấn sai.
- **Phần 2 (không chấm):** Q dòng tiếp theo, mỗi truy vấn một dòng liệt kê ô xuất phát và tối đa 10 ô đầu tiên xe đi qua, dạng `(dòng,cột)`; nếu đường đi dài hơn 10 bước thì thêm `...`. Truy vấn `-1` hoặc `INVALID` thì in `-`.

## Cấu trúc dữ liệu

| Cấu trúc | Kiểu (C++) | Vai trò |
| --- | --- | --- |
| Bản đồ kho | `vector<string> grid` | Mỗi dòng của kho là một `string`, truy cập ô `(r, c)` bằng `grid[r][c]` trong O(1). |
| Hàng đợi BFS | `queue<pair<int, int>>` | Chứa các ô đang chờ duyệt theo từng lớp khoảng cách. |
| Khoảng cách | `vector<vector<int>> dist` | `dist[r][c]` là số bước ít nhất từ điểm xuất phát tới ô `(r, c)`; `-1` nghĩa là chưa tới được. |
| Truy vết | `vector<vector<pair<int, int>>> parent` | `parent[r][c]` là ô đứng trước `(r, c)` trên đường ngắn nhất, dùng để dựng lại đường đi cho Phần 2. |
| Ma trận khoảng cách giữa các điểm | `vector<vector<int>> d` (k × k) | `d[i][j]` là số bước ngắn nhất giữa điểm thứ i và điểm thứ j của một truy vấn. |

**Lý do chọn:**

- Mỗi ô là một đỉnh của đồ thị, hai ô kề nhau (không phải `#`) là một cạnh. Lưới 2D lưu trực tiếp bằng mảng hai chiều, không cần danh sách kề.
- BFS tìm đường ngắn nhất trên đồ thị mà mọi cạnh có độ dài bằng 1, mỗi ô chỉ được thăm một lần.
- Số điểm k nhỏ (2 ≤ k ≤ 8) nên sau khi có ma trận khoảng cách `d`, chương trình thử mọi thứ tự ghé thăm là đủ nhanh.

## Cách hoạt động

Với mỗi truy vấn:

1. **Kiểm tra dữ liệu:** nếu có lỗi thì in `INVALID` (Phần 1) và `-` (Phần 2), chuyển sang truy vấn sau (xem mục bên dưới).
2. **Tính khoảng cách:** chạy BFS từ từng điểm trong k điểm để lấy khoảng cách tới k − 1 điểm còn lại, điền vào ma trận `d` và lưu `parent` của mỗi lần BFS.
3. **Kiểm tra khả năng đi tới:** nếu có cặp điểm có khoảng cách `-1` thì không thể đi hết các điểm, in `-1` (Phần 1) và `-` (Phần 2).
4. **Chọn thứ tự tốt nhất:** điểm đầu tiên (vị trí xe) cố định, thử mọi hoán vị của k − 1 điểm còn lại bằng `std::next_permutation`, tính tổng khoảng cách theo thứ tự đó và giữ thứ tự có tổng nhỏ nhất.
5. **In kết quả:** tổng nhỏ nhất là đáp án của Phần 1. Với Phần 2, chương trình dựng đường đi bằng `parent` cho từng đoạn giữa hai điểm liên tiếp trong thứ tự tốt nhất, ghép lại và in tối đa 11 ô đầu (ô xuất phát và 10 bước), thêm `...` nếu còn nữa.

Chương trình lưu kết quả của cả Q truy vấn rồi in Phần 1 trước, Phần 2 sau.

## Kiểm tra dữ liệu sai

Một truy vấn bị coi là `INVALID` (chương trình vẫn xử lý tiếp truy vấn sau) khi:

- dòng rỗng;
- `k` không phải số, hoặc nằm ngoài khoảng từ 2 đến 8;
- số lượng số trên dòng khác `1 + 2k` (thiếu hoặc thừa);
- có giá trị chứa ký tự không phải chữ số (ví dụ `-1`, `1e5`, `12abc`, chữ `O` thay cho số 0);
- có giá trị dài hơn 9 chữ số (chắc chắn vượt quá kích thước kho và giới hạn kiểu `int`);
- tọa độ nằm ngoài kho, hoặc rơi vào ô `#`.

## Độ phức tạp

Mỗi truy vấn chạy k lần BFS, mỗi lần O(R × C), nên tốn O(k × R × C). Việc thử mọi thứ tự tốn O((k − 1)! × k), tối đa 7! × 8 ≈ 40.000 phép cộng, rất nhỏ so với BFS. Trường hợp xấu nhất của đề (kho 1000 × 1000, k = 8, Q = 10) là 80 lần BFS trên 10^6 ô.

Về bộ nhớ, mỗi truy vấn giữ k bảng `parent` kích thước R × C, nên trường hợp xấu nhất dùng khoảng 70 MB.

## Cấu trúc thư mục

```
MSSV_HO_TEN/
└─ src/
   └─ BT1/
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
solution < tests/Test1_Kho_1x1.txt
```

Trên Windows PowerShell không dùng được ký hiệu `<`, có thể chạy bằng:

```
Get-Content tests\Test1_Kho_1x1.txt | .\solution.exe
```

hoặc chạy `solution` rồi gõ trực tiếp từ bàn phím.

## Ví dụ

Input:

```
5 6
......
.##.#.
.#....
.#.###
...#..
7
2 0 0 4 5
2 0 0 0 0
2 4 0 2 2
3 0 0 4 0 0 5
2 1 1 0 0
2 0 0 5 0
4 0 0 2 5 2 3 4 2
```

Output:

```
-1
0
4
13
INVALID
INVALID
11
-
(0,0)
(4,0) (4,1) (4,2) (3,2) (2,2)
(0,0) (1,0) (2,0) (3,0) (4,0) (3,0) (2,0) (1,0) (0,0) (0,1) (0,2) ...
-
-
(0,0) (1,0) (2,0) (3,0) (4,0) (4,1) (4,2) (3,2) (2,2) (2,3) (2,4) ...
```

Giải thích: 7 dòng đầu là Phần 1, 7 dòng sau là Phần 2. Ô (4,5) bị vây kín nên truy vấn 1 ra `-1`; ở truy vấn 5, (1,1) là vật cản và ở truy vấn 6, hàng 5 nằm ngoài kho nên cả hai ra `INVALID`. Truy vấn 4 cần đi (0,0) → (4,0) rồi tới (0,5), tốn 4 + 9 = 13 bước. Có nhiều đường ngắn nhất cho cùng một truy vấn, nên đường đi ở Phần 2 của truy vấn 4 có thể khác ví dụ trong đề nhưng cùng độ dài. Đề cho phép in đường nào cũng được và Phần 2 không dùng để chấm.

## Kết quả chạy bộ test

Các file trong thư mục `tests/` (chạy bằng `solution < tests/tên_file.txt`):

| File | Nội dung kiểm tra | Output | Kết quả |
| --- | --- | --- | --- |
| `Test1_Kho_1x1.txt` | Kho nhỏ nhất 1 × 1, truy vấn `2 0 0 0 0` (điểm đầu trùng điểm đích) | Phần 1: `0`. Phần 2: `(0,0)` | Đúng |
| `Test2_BiVayKin_Kho_3x3.txt` | Kho 3 × 3 có hàng giữa toàn `#` chia kho làm hai nửa, truy vấn từ (0,0) tới (2,2) | Phần 1: `-1`. Phần 2: `-` | Đúng |
| `Test3_ThieuSo.txt` | 5 truy vấn sai định dạng: thiếu số (`2 0 0 1`), thừa số (`2 0 0 1 1 5`), số âm (`-1`), `1e0`, `1a` | 5 dòng `INVALID` rồi 5 dòng `-` | Đúng |
| `Test4_ThuaSo.txt` | Khai báo Q = 4 nhưng chỉ có 3 dòng truy vấn: `3 0 0 0 0 0 0` (k = 3, ba điểm trùng nhau, hợp lệ), `1 0 0` (k = 1), truy vấn k = 9 (ngoài khoảng 2 đến 8), và truy vấn thứ 4 bị thiếu | Phần 1: `0`, `INVALID`, `INVALID`, `INVALID`. Phần 2: `(0,0)`, `-`, `-`, `-` | Đúng |
| `Test5_SaiSo.txt` | Kho 3 × 4 có vật cản ở giữa, 5 truy vấn: hàng 3 nằm ngoài kho, tọa độ rơi vào ô `#`, và 3 truy vấn hợp lệ với k = 2, k = 4, k = 8 | Phần 1: `INVALID`, `INVALID`, `5`, `7`, `8`. Phần 2 của 3 truy vấn hợp lệ là các đường đi có độ dài tương ứng | Đúng |
| `Test6_TruyVanRong.txt` | Kiểm tra tốc độ ở kích thước lớn nhất của đề: kho 1000 × 1000 không có vật cản, 1 truy vấn k = 8 với các điểm (0,0), (999,999), (0,999), (999,0), (500,500), (250,750), (750,250), (100,900) | Phần 1: `3996`. Phần 2: `(0,0) (0,1) (0,2) (0,3) (0,4) (0,5) (0,6) (0,7) (0,8) (0,9) (0,10) ...` | Đúng |
| `Test7_DuongDi_P2.txt` | Kiểm tra Phần 2 (đường đi) ở mốc 10 bước: kho 1 × 12 chỉ có một hàng, 3 truy vấn đi 9, 10 và 11 bước (`2 0 0 0 9`, `2 0 0 0 10`, `2 0 0 0 11`) và một truy vấn k = 3 phải đi về cả hai phía (`3 0 5 0 0 0 11`) | Phần 1: `9`, `10`, `11`, `16`. Phần 2: đi 9 bước in 10 ô, đi 10 bước in 11 ô (ô xuất phát và 10 bước), cả hai không có `...`; đi 11 bước in 11 ô rồi thêm `...`; truy vấn cuối đi sang trái tới (0,0) trước rồi mới quay lại, in 11 ô đầu rồi thêm `...` | Đúng |

Các file `Test1` đến `Test7` dùng kết thúc dòng kiểu Windows (`\r\n`), `Test1` đến `Test5` và `Test7` còn có dòng cuối không có ký tự xuống dòng; chương trình vẫn đọc đúng.

Kiểm tra tốc độ với `Test6_TruyVanRong.txt` (kho 1000 × 1000, k = 8, tức 8 lần BFS trên 10^6 ô): chạy khoảng 3,1 giây ở cấu hình Debug (đo bằng `Measure-Command`, đã gồm thời gian đọc file).

Cách kiểm tra: Phần 1 của `Test1` đến `Test5` được so sánh với một chương trình tham chiếu viết riêng bằng Python (BFS rồi thử mọi hoán vị), hai kết quả khớp hoàn toàn. Ngoài bộ test nộp kèm, Phần 1 cũng được so sánh với chương trình tham chiếu trên 300 bộ test ngẫu nhiên kích thước nhỏ (kho tối đa 7 × 7, có tường, có điểm sai), không có kết quả nào lệch; ví dụ trong đề (mục "Ví dụ" ở trên) cũng cho ra đúng đáp án của đề. Với `Test6`, kho không có vật cản nên khoảng cách giữa hai ô bằng khoảng cách Manhattan; thử mọi thứ tự ghé thăm 7 điểm bằng tay cho cùng kết quả `3996`. Với `Test7`, các đáp án tính tay: đi thẳng 9, 10, 11 ô; truy vấn cuối đi sang trái 5 ô tới (0,0) rồi sang phải 11 ô tới (0,11), tổng 16 (nếu đi sang phải trước thì tốn 6 + 11 = 17), và số ô in ra ở Phần 2 khớp với quy tắc "ô xuất phát cộng tối đa 10 bước, thêm `...` nếu còn nữa".

## Giới hạn còn tồn tại

- Đề không nói rõ cách xử lý khi số dòng truy vấn thực tế ít hơn Q đã khai báo. Chương trình hiện coi các dòng thiếu là dòng rỗng và in `INVALID`.
- Chương trình giả định phần đầu của dữ liệu (dòng `R C`, R dòng bản đồ, dòng Q) đúng định dạng của đề. Bản đồ không được kiểm tra ký tự lạ: ô khác `#` đều được coi là lối đi. Nếu phần này sai định dạng, chương trình đọc không tới được dòng Q nên kết thúc mà không in gì.
- Giá trị có hơn 9 chữ số bị coi là `INVALID`, kể cả khi có nhiều chữ số 0 đứng đầu (ví dụ `0000000002`).
- Mỗi truy vấn lưu k bảng `parent` nên tốn nhiều bộ nhớ ở kho lớn (khoảng 70 MB). Có thể giảm bằng cách chỉ lưu `dist` và chạy lại BFS để dựng đường đi cho các đoạn của thứ tự tốt nhất.
- Phần 2 chỉ in một trong các đường ngắn nhất (theo thứ tự duyệt lên, xuống, trái, phải của BFS), không in tất cả.
