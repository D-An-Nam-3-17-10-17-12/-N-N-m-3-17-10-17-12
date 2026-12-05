# Bài 4 - Tra cứu danh bạ bằng B-Tree

Sinh viên: Huỳnh Thị Như Quỳnh - MSSV: DH52400767

## Giới thiệu
Kho có một danh bạ gồm N số điện thoại (N tối đa 10.000), mỗi số có đúng 12 chữ số và không trùng nhau. Khi nhân viên nhập một số cần tìm, chương trình cho biết phải mất bao nhiêu bước để tìm ra số đó.
Giống như đọc dữ liệu từ ổ đĩa, mỗi lần chỉ được đọc một khối tối đa 20 số. Vì vậy danh bạ được lưu bằng B-Tree, mỗi nút chứa tối đa 20 số, và một bước là một lần đọc một nút.
## Thuật toán và cấu trúc dữ liệu
Mỗi nút của B-Tree chứa tối đa 20 khóa (số điện thoại) được sắp xếp tăng dần, và nếu không phải nút lá thì có số nút con bằng số khóa cộng 1.
Số điện thoại có 12 chữ số nên vượt giới hạn của `int`, chương trình lưu bằng kiểu `long`.
Chèn: các số được chèn lần lượt theo đúng thứ tự trong file input. Mỗi số được chèn vào nút lá thích hợp. Nếu nút có quá 20 khóa (tức 21 khóa) thì tách đôi: khóa ở giữa (khóa thứ 11) đi lên nút cha, mỗi nửa còn 10 khóa. Việc tách có thể lan lên tận nút gốc, khi đó cây cao thêm một mức.
Tìm kiếm: bắt đầu từ nút gốc. Mỗi lần đọc một nút tính là 1 bước. Nếu nút có số cần tìm thì dừng và in số bước. Nếu không thì đi xuống nút con phù hợp. Đến nút lá mà vẫn không thấy thì in số bước đã thực hiện kèm dấu âm.
Số cần tìm phải gồm đúng 12 ký tự và tất cả đều là chữ số, nếu không thì in `INVALID`.
Vì mỗi nút chứa nhiều khóa nên cây rất thấp: với N = 10.000 chỉ cao khoảng 3 đến 4 mức, nên mỗi lần tìm chỉ tốn nhiều nhất 3 đến 4 bước.
## Input
- Dòng 1: `A B`, hai số 12 chữ số, A < B.
- Dòng 2: `N` (1 ≤ N ≤ 10.000).
- N dòng tiếp theo: các số trong danh bạ (đã có sẵn trong file test, chương trình không tự sinh).
- Dòng tiếp: `Q` (1 ≤ Q ≤ 1000).
- Q dòng: mỗi dòng một số cần tìm.
## Output
Mỗi số cần tìm in một dòng:
- Số bước tìm trên B-Tree nếu tìm thấy.
- Số bước kèm dấu âm nếu không tìm thấy (ví dụ đã đọc 4 nút mà không thấy thì in `-4`).
- `INVALID` nếu số cần tìm không gồm đúng 12 chữ số.
## Cấu trúc chương trình
- Ngôn ngữ: C#, file code: `Program.cs`
- Nút B-Tree: lưu danh sách khóa và danh sách nút con.
- Phần chèn: chèn khóa vào nút lá, tách nút khi quá 20 khóa.
- Phần tìm kiếm: đi từ gốc xuống, đếm số nút đã đọc.
- Phần kiểm tra truy vấn: xác định số cần tìm có đúng 12 chữ số hay không.
- `Main()`: đọc danh bạ, dựng B-Tree, xử lý từng truy vấn và in kết quả.
