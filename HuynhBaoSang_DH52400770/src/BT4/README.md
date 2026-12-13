Bài 4 - Tra cứu danh bạ bằng B-Tree



1\. Giới thiệu

Chương trình mô phỏng việc tra cứu số điện thoại trong danh bạ bằng cấu trúc B-Tree.

\- Danh bạ gồm N số điện thoại có độ dài cố định 12 chữ số.

\- Các số điện thoại được lưu trong cây B-Tree với tối đa 20 khóa trên mỗi nút.

\- Khi nhập một số cần tìm, chương trình sẽ xác định số bước cần thực hiện để tìm thấy số đó.

\- Nếu số không tồn tại trong danh bạ, chương trình trả về số bước dưới dạng số âm.

\- Nếu dữ liệu truy vấn không phải số điện thoại 12 chữ số hợp lệ thì trả về INVALID.



2\. Thuật toán

\- Sắp xếp toàn bộ danh bạ theo thứ tự tăng dần.

\- Xây dựng B-Tree từ danh sách số điện thoại đã sắp xếp.

\- Mỗi nút của cây chứa tối đa 20 khóa.

\- Khi tìm kiếm, bắt đầu từ nút gốc:

&#x20; + So sánh số cần tìm với các khóa trong nút hiện tại.

&#x20; + Nếu tìm thấy thì dừng và trả về số bước.

&#x20; + Nếu chưa tìm thấy thì chuyển xuống nút con phù hợp.

\- Mỗi lần đọc và xét một nút được tính là 1 bước.

\- Nếu tìm đến nút lá mà vẫn không tìm thấy thì trả về số bước âm.



3\. Input

Phần 1:

\- Dòng đầu gồm hai số điện thoại A và B (A < B).

\- Dòng tiếp theo: N (1 ≤ N ≤ 10000).

\- N dòng tiếp theo: các số điện thoại trong danh bạ.

Phần 2:

\- Q (1 ≤ Q ≤ 1000): số lượng truy vấn.

\- Q dòng tiếp theo, mỗi dòng chứa một số điện thoại cần tìm.

Điều kiện:

\- Mỗi số điện thoại gồm đúng 12 chữ số.

\- Các số điện thoại trong danh bạ đã được cung cấp sẵn trong dữ liệu vào.

\- Chương trình không tự sinh dữ liệu.



4\. Output

Với mỗi truy vấn:

\- In số bước tìm kiếm nếu tìm thấy số điện thoại.

\- In số âm nếu không tìm thấy.

\- In INVALID nếu số cần tìm không đúng định dạng 12 chữ số.



5\. Cấu trúc chương trình

\- Ngôn ngữ lập trình: C++.

\- struct Node: lưu các khóa và các nút con của B-Tree.

\- build(): xây dựng cây B-Tree từ danh sách số điện thoại đã sắp xếp.

\- hopLe(): kiểm tra số điện thoại có đúng 12 chữ số hay không.

\- timKiem(): tìm kiếm số điện thoại trên B-Tree và đếm số bước thực hiện.

\- docDanhBa(): đọc dữ liệu danh bạ và sắp xếp dữ liệu.

\- xuLyTruyVan(): đọc và xử lý các truy vấn tìm kiếm.

\- vector danhba: lưu danh sách số điện thoại.

\- Node\* root: nút gốc của cây B-Tree.

