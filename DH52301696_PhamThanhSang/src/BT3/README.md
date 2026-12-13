# BT3 - Xử lý đơn hàng theo mức ưu tiên

## Ý tưởng
- Đơn ưu tiên cao hơn được xử lý trước.
- Nếu cùng mức ưu tiên thì đơn đến trước được xử lý trước.

## Cấu trúc dữ liệu
- Priority Queue (Heap).
- unordered_set kiểm tra mã đơn trùng.

## Độ phức tạp
- ORDER: O(log n)
- NEXT: O(log n)
- PEEK: O(1)
- SIZE: O(1)

## Hạn chế
- Chưa hỗ trợ cập nhật độ ưu tiên.
- Chưa hỗ trợ khôi phục đơn đã xử lý.
