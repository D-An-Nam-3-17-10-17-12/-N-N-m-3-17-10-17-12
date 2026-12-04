# Bài 4 (không bắt buộc) – Tra cứu danh bạ bằng B-Tree

## Ý tưởng
- Mỗi nút B-Tree chứa tối đa **20 số** đã sắp xếp; đọc một nút = **1 bước**.
- **Tìm kiếm:** từ nút gốc, đọc nút (1 bước), xét các số trong nút. Thấy thì dừng. Không thấy thì xuống nút con
  phù hợp (vị trí đầu tiên có số lớn hơn số cần tìm). Tới nút lá mà vẫn không thấy thì in số bước dạng **âm**.
- **Chèn:** chèn vào nút lá đúng chỗ. Nếu nút có 21 số (tràn) thì tách đôi tại số ở giữa (số thứ 11):
  10 số bên trái, 10 số bên phải, số ở giữa được đẩy lên nút cha. Nếu gốc bị tách thì tạo gốc mới (cây cao thêm một tầng).
  Nhờ vậy mọi nút lá luôn cùng độ sâu (cây cân bằng).
- Số điện thoại 12 chữ số lưu bằng `long long`. Số cần tìm không đúng 12 chữ số, hoặc có ký tự không phải chữ số, in `INVALID`.

Với danh bạ ví dụ (25 số), cây dựng ra gồm 1 nút gốc `[1400]`, nút lá trái 13 số và nút lá phải 11 số,
đúng như hình trong đề.

## Cách chạy
Visual Studio: mở `solution.cpp` trong project C++, nhấn Ctrl + F5, dán dữ liệu vào cửa sổ.

Dòng lệnh:

    g++ -O2 -std=c++17 -o solution solution.cpp
    ./solution < tests/test_example.in

## Kiểm tra với các test
    ./solution < tests/test_example.in | diff - tests/test_example.out

| Test | Nội dung |
|---|---|
| test_example | Ví dụ trong đề (25 số, kết quả 1, 2, 2, -2, INVALID, INVALID) |
| test_mot_so | Danh bạ chỉ có 1 số |
| test_tuan_tu | 21 số nhập theo thứ tự tăng dần, cây tách đúng một lần |

## Số liệu thực nghiệm cho báo cáo
Danh bạ N = 10.000 số ngẫu nhiên (12 chữ số), tìm lại tất cả 10.000 số, đếm số bước:

| Cấu trúc | Nhập ngẫu nhiên | Nhập đã sắp xếp |
|---|---|---|
| B-Tree, 20 số/nút | tối đa 4 bước, trung bình 3,93 | tối đa 4 bước, trung bình 3,90 |
| B-Tree, 100 số/nút | tối đa 3 bước, trung bình 2,99 | tối đa 3 bước, trung bình 2,98 |
| Cây nhị phân tìm kiếm (1 số/nút) | tối đa 30 bước, trung bình 15,60 | tối đa 10.000 bước, trung bình 5.000,5 |
| Tìm tuần tự theo khối 20 số | tối đa 500 bước, trung bình 250,5 | (như bên trái) |

## Trả lời câu hỏi gợi ý
1. **N = 10.000 cần tối đa bao nhiêu bước?** B-Tree: **4 bước** (cây cao 4 tầng). Tìm tuần tự theo khối 20 số: tối đa
   500 bước. Cây nhị phân tìm kiếm: tối đa 30 bước với dữ liệu ngẫu nhiên (lý thuyết cân bằng hoàn hảo là khoảng 14).
   B-Tree thấp vì mỗi nút rẽ nhánh nhiều hướng (tới 21 nhánh) thay vì 2.
2. **Danh bạ nhập vào đã sắp xếp sẵn:** cây nhị phân tìm kiếm bị suy biến thành danh sách liên kết, tối đa 10.000 bước.
   B-Tree không bị ảnh hưởng (vẫn tối đa 4 bước) vì tự cân bằng bằng cách tách nút.
3. **Mỗi nút chứa 100 số:** cây thấp hơn, số bước giảm từ tối đa 4 xuống 3 với N = 10.000.
   Tổng quát, chiều cao tỉ lệ log theo cơ số (số nhánh của nút), nên nút càng lớn thì cây càng thấp.

