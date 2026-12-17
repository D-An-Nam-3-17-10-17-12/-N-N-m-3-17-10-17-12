Bài 4 – Tra cứu danh bạ bằng B-Tree

1. Giới thiệu

-Chương trình mô phỏng hệ thống lưu trữ và tra cứu danh bạ điện thoại quy mô lớn (lên đến 10.000 số) bằng cấu trúc cây B-Tree cân bằng. Mỗi nút trong cây lưu trữ tối đa 19 số điện thoại (tuân thủ giới hạn đọc tối đa 20 số mỗi bước), giúp tối ưu số lần truy xuất khi tìm kiếm các số điện thoại có định dạng đúng 12 chữ số.

2. Công nghệ sử dụng

-Ngôn ngữ lập trình: C#

-Môi trường chạy: Visual Studio 2022 / 2026 (.NET Framework / Console App)

-Thư viện chính:

using System;
using System.Collections.Generic;

3. Cách chạy chương trình

-Mở Visual Studio.

-Tạo dự án Console App (.NET Framework) hoặc mở dự án của bài.

-Dán mã nguồn (gồm lớp BTreeNode, lớp BTree và lớp Program) vào tệp Program.cs.

-Nhấn F5 hoặc Ctrl + F5 để biên dịch và chạy chương trình trên cửa sổ Console.

4. Định dạng dữ liệu đầu vào

-Người dùng nhập dữ liệu trực tiếp qua bàn phím trên cửa sổ Console theo từng bước hướng dẫn:

+Khoảng số điện thoại (A B): Hai chuỗi số cách nhau bởi dấu cách (ví dụ: 840900000000 840999999999).

+Số lượng số điện thoại (N): Số nguyên int (1 <= N <= 10000) đại diện cho tổng số thuê bao cần thêm vào danh bạ.

+Danh sách N số điện thoại: Mỗi dòng nhập một chuỗi số gồm đúng 12 chữ số ('0'–>'9'). Chương trình chỉ chèn các số hợp lệ vào cây B-Tree.

+Số lượng truy vấn (Q): Số nguyên int (1 <= Q <= 1000) đại diện cho số lượt cần tra cứu.

+Danh sách Q số cần tìm: Mỗi dòng nhập một số điện thoại cần kiểm tra (12 chữ số).

5. Cấu trúc dữ liệu & Thuật toán áp dụng

-Lớp BTreeNode: Đại diện cho một nút trên cây B-Tree gồm danh sách khóa Keys (List<string>), danh sách nút con Children (List<BTreeNode>) và cờ đánh dấu nút lá IsLeaf (bool).

-Lớp BTree (Bậc tối thiểu m_t = 10):

+Với t = 10, mỗi nút chứa tối thiểu t - 1 = 9 khóa và tối đa 2t - 1 = 19 khóa (nằm trong giới hạn tối đa 20 số mỗi lần đọc).

+Chèn khóa (Chen, ChenVaoNutChuaDay, TachNutCon): Chèn các số điện thoại dưới dạng chuỗi string và so sánh theo thứ tự từ điển nhị phân (string.CompareOrdinal). Khi một nút đầy (đạt 19 khóa), thuật toán gọi TachNutCon để tách đôi nút đó và đẩy khóa chính giữa (m_t - 1) lên nút cha, giữ cho cây luôn cân bằng.

+Tìm kiếm và đếm bước (TimKiem): Bắt đầu từ nút gốc m_root, mỗi lần đọc một nút để xét các khóa bên trong được tính là 1 bước (soBuoc++). Nếu tìm thấy khóa thì dừng và trả về số bước dương; nếu đi xuống đến nút lá mà vẫn không thấy thì trả về số bước mang dấu âm (-soBuoc).

-Kiểm tra hợp lệ (LaSoHopLe): Đảm bảo chuỗi đầu vào không rỗng, có độ dài đúng 12 ký tự và toàn bộ ký tự đều nằm trong đoạn '0' đến '9' (loại bỏ các trường hợp thiếu/thừa số hoặc chứa chữ cái như 'O').

6. Kết quả đầu ra

-Với mỗi số điện thoại cần tìm trong Q truy vấn, chương trình in ra kết quả tương ứng trên cửa sổ Console:

+Tìm thấy: In ra số bước (số dương) tương ứng với số nút đã đọc từ nút gốc đến nút chứa số điện thoại đó (ví dụ: 1, 2...).

+Không tìm thấy: In ra số bước đã duyệt kèm dấu âm (ví dụ: -2 nếu đã đọc 2 nút đến tận nút lá mà vẫn không có).

+Dữ liệu không hợp lệ: In ra INVALID nếu chuỗi cần tìm không gồm đúng 12 chữ số.