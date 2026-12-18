Bài 2 - Quản lý kho hàng theo FIFO
1. Giới thiệu
Chương trình quản lý số lượng hàng hóa trong kho bằng ngôn ngữ C++.

Mỗi sản phẩm có thể có nhiều lô hàng. Chương trình hỗ trợ ba thao tác:
- IMPORT: Nhập thêm một lô hàng vào kho.
- EXPORT: Xuất hàng khỏi kho theo nguyên tắc FIFO.
- STOCK: Kiểm tra số lượng hàng hiện có của một sản phẩm.
FIFO (First In, First Out) có nghĩa là lô hàng được nhập trước sẽ được xuất trước.
2. Cấu trúc dữ liệu
Chương trình sử dụng các cấu trúc dữ liệu sau:
- struct LoHang: Lưu mã lô hàng (maLo) và số lượng (soLuong).
- struct SanPham: Lưu danh sách các lô hàng bằng deque và tổng số lượng tồn kho bằng tong.
- map<string, SanPham> kho: Quản lý thông tin các sản phẩm trong kho.
- set<string> maLoDaDung: Lưu các mã lô đã được sử dụng để kiểm tra mã lô trùng.
3. Các chức năng
3.1. IMPORT
Cú pháp:
IMPORT maSP maLo soLuong
Chức năng:
- Kiểm tra số lượng và định dạng dữ liệu.
- Kiểm tra mã lô đã được sử dụng hay chưa.
- Nếu hợp lệ, thêm lô hàng vào cuối danh sách của sản phẩm.
- Cập nhật tổng số lượng tồn kho.
Kết quả:
- OK: Nhập hàng thành công.
- DUPLICATE_LOT: Mã lô đã tồn tại.
- INVALID: Dữ liệu không hợp lệ.
3.2. EXPORT
Cú pháp:
EXPORT maSP soLuong
Chức năng:
- Kiểm tra dữ liệu đầu vào.
- Kiểm tra số lượng hàng tồn kho.
- Nếu đủ hàng, xuất lần lượt từ lô cũ nhất theo nguyên tắc FIFO.
- Nếu một lô đã hết hàng, xóa lô đó khỏi đầu danh sách.
- Cập nhật tổng số lượng tồn kho.
Kết quả:
- In mã lô và số lượng được lấy từ từng lô, theo dạng maLo:soLuong.
- NOT_ENOUGH soLuongHienCo: Không đủ hàng trong kho.
- INVALID: Dữ liệu không hợp lệ.
3.3. STOCK
Cú pháp:
STOCK maSP
Chức năng:
- In tổng số lượng hiện có của sản phẩm.
- Nếu sản phẩm chưa có trong kho, kết quả là 0.
- INVALID: Dữ liệu không hợp lệ.
4. Nguyên tắc FIFO
Ví dụ, kho có hai lô hàng:
Mã lô	Số lượng
LO01	100
LO02	200
Khi thực hiện EXPORT SP01 150, chương trình sẽ:
1. Xuất 100 sản phẩm từ LO01.
2. Xuất 50 sản phẩm từ LO02.
Kết quả:
LO01:100 LO02:50
Sau khi xuất, LO01 hết hàng và bị loại khỏi danh sách. LO02 còn lại 150 sản phẩm.
5. Ví dụ chạy chương trình
Input
5
IMPORT SP01 LO01 100
IMPORT SP01 LO02 200
EXPORT SP01 150
STOCK SP01
EXPORT SP01 200
Output
OK
OK
LO01:100 LO02:50
150
NOT_ENOUGH 150
6. Biên dịch và chạy chương trình
Nếu tên file mã nguồn là solution.cpp, có thể biên dịch bằng lệnh:
g++ -std=c++17 solution.cpp -o BT2
Chạy chương trình:
./BT2
Trên Windows:
BT2.exe
7. Độ phức tạp
Gọi n là số sản phẩm trong kho và k là số lô hàng được xử lý khi xuất.
- IMPORT: O(log n) cho các thao tác tìm kiếm và cập nhật trong map, set.
- EXPORT: O(log n + k) trong trường hợp xử lý k lô hàng.
- STOCK: O(log n) để truy cập sản phẩm trong map.
Chương trình sử dụng deque để lấy và xóa lô hàng ở đầu danh sách, phù hợp với nguyên tắc FIFO.