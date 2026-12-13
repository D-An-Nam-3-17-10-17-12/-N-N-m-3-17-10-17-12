# BT1 - Tìm đường ngắn nhất trong kho

## Ý tưởng
- Mô hình hóa kho thành đồ thị lưới.
- Dùng BFS để tìm đường ngắn nhất.
- Với nhiều điểm, dùng Bitmask DP để tối ưu thứ tự ghé thăm.

## Cấu trúc dữ liệu
- Mảng 2 chiều lưu kho.
- Queue cho BFS.
- Mảng khoảng cách.
- DP Bitmask.

## Độ phức tạp
O(k × R × C + 2^k × k^2)

## Hạn chế
- BFS phải chạy nhiều lần khi có nhiều truy vấn.
- Chưa hỗ trợ đồ thị có trọng số.
