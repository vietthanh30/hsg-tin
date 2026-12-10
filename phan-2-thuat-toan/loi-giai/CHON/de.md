# CHON – Chọn đội tuyển

*Phần 2 – chương IX. Sort – tìm kiếm nhị phân ([09-sap-xep-tim-kiem-nhi-phan.md](../../cpp/09-sap-xep-tim-kiem-nhi-phan.md), bài 47)*

Trường THPT XYZ cần chọn 3 học sinh để lập đội tuyển tham dự kỳ thi Tin học trẻ tỉnh Đồng Nai năm 2013. Cho một danh sách gồm **n** học sinh, mỗi học sinh có các thông tin sau:
- Số thứ tự.
- Họ tên: là một xâu kí tự độ dài không quá **30**.
- Điểm toán, điểm tin: là số nguyên trong đoạn từ **0** đến **10.**

Các học sinh được đánh giá theo các tiêu chí như sau:
- Chọn các học sinh có tổng (điểm toán + điểm tin) cao nhất.
- Nếu có nhiều học sinh có tổng (điểm toán + điểm tin) bằng nhau, thì chọn học sinh có điểm tin cao hơn.
- Nếu có nhiều học sinh có tổng (điểm toán + điểm tin) bằng nhau và có điểm tin bằng nhau, thì chọn học sinh có số thứ tự nhỏ hơn.

**Yêu cầu**: Hãy chọn ra 3 học sinh giỏi nhất, giỏi nhì, giỏi ba trong **n** học sinh để lập đội tuyển.

**Input**:
- Dòng đầu tiên là số **n (3 ≤ n ≤ 10⁶).**
- N nhóm dòng sau là thông tin của n học sinh theo số thứ tự từ 1 đến n. Thông tin mỗi học sinh ghi trên 2 dòng
  - Dòng 1: họ tên
  - Dòng 2: điểm toán và điểm tin cách nhau một khoảng trắng.

**Output**: ghi thông tin 3 học sinh được chọn theo thứ tự giỏi nhất, giỏi nhì, giỏi ba. Mỗi thông tin của học sinh được mô tả trên 2 dòng:
- Dòng 1: số thứ tự của học sinh đó
- Dòng 2: họ tên của học sinh đó.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4<br>Nguyen Van A<br>6 7<br>Tran Thi B<br>5 8<br>Lam Tam C<br>5 9<br>Trieu D<br>6 7 | 3<br>Lam Tam C<br>2<br>Tran Thi B<br>1<br>Nguyen Van A | học sinh Lam Tam C (có số thứ tự là 3) có tổng (điểm Toán + điểm Tin) = 14 cao nhất trong các học sinh nên là học sinh giỏi nhất. 3 học sinh còn lại đều có tổng (điểm Toán + điểm Tin) = 13, nhưng học sinh Trần Thị B (số thứ tự 2) có điểm Tin = 8 cao nhất nên là học sinh giỏi thứ nhì, hai học sinh còn lại có cùng điểm Tin = 7, ta chọn học sinh Nguyen Van A vì có số thứ tự bằng 1 nhỏ hơn số thự tự của học sinh Trieu D (có số thứ tự bằng 4) |
