BT1 - Tìm đường đi ngắn nhất trong kho hàng

1. Mô tả bài toán

Chương trình tìm đường đi ngắn nhất trong kho hàng được biểu diễn bằng ma trận R × C.

- `.`: Ô có thể di chuyển.
- `#`: Ô bị chặn, không thể di chuyển.

Mỗi truy vấn gồm từ 2 đến 8 điểm cần đi qua. Chương trình tìm thứ tự ghé thăm các điểm sao cho tổng số bước di chuyển là nhỏ nhất.

2. Thuật toán sử dụng

- **BFS:** Tìm khoảng cách ngắn nhất giữa các điểm trong kho.
- **Bitmask DP:** Tìm thứ tự đi qua các điểm với tổng quãng đường nhỏ nhất.
- **Truy vết:** Khôi phục thứ tự các điểm và đường đi tương ứng.

3. Cấu trúc dữ liệu

- `vector`: Lưu bản đồ, khoảng cách và các trạng thái DP.
- `Ma trận khoảng cách`: Lưu khoảng cách giữa các điểm cần ghé thăm.
- `Hàng đợi`: Lưu các ô cần xét trong quá trình BFS.
- `Bitmask`: Biểu diễn tập hợp các điểm đã ghé thăm.
- `Mảng truy vết`: Lưu thông tin để khôi phục thứ tự di chuyển.

4. Biên dịch chương trình

Sử dụng trình biên dịch hỗ trợ C++17:

```bash
g++ -std=c++17 solution.cpp -o BT1.exe
```
5. Giới hạn và kết quả

- Kích thước kho được biểu diễn bằng ma trận R × C.
- Mỗi truy vấn có từ 2 đến 8 điểm.
- Các điểm truy vấn phải nằm trong phạm vi kho và thuộc ô có thể di chuyển.
- Nếu dữ liệu không hợp lệ, chương trình in `INVALID`.
- Nếu không thể đi đến các điểm yêu cầu, chương trình in `-1`.
- Nếu tìm được đường đi, chương trình in tổng số bước tối thiểu và đường đi tương ứng.