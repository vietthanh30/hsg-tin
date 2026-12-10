# QUERY – Truy vấn

*Phần 2 – chương XIV. CTDL nâng cao ([14-ctdl-nang-cao.md](../../cpp/14-ctdl-nang-cao.md), bài 65)*

Hệ thống quản lý nhân sự của công ty X cần quản lý thông tin về lương của **n** nhân viên dánh số từ **1** tới **n**. Lương khởi điểm của tất cả các nhân viên là **0** và hệ thống cần cung cấp hai lệnh:
- Lệnh cập nhật **S**(i, k): Đặt lương cho nhân viên **i** là **k (1 ≤ i ≤ n; 0 ≤ k ≤ 10⁹)**
- Lệnh truy vấn **Q**(i, j): Cho biết lương của nhân viên hưởng lương cao nhất trong số các nhân viên từ **i** tới **j (i ≤ i ≤ j ≤ n)**

**Yêu cầu:** Cho một dãy **m** lệnh thuộc một trong hai loại trên, hãy trả lời tất cả các lệnh truy vấn

**Input**
- Dòng 1 chứa hai số nguyên dương **n, m** ≤ 10⁵.
- **m** dòng tiếp theo, mỗi dòng chứa thông tin về một lệnh, đầu tiên là một ký tự thuộc **{S; Q}**
  - Nếu ký tự đầu dòng là **S**, tiếp theo là hai số nguyên **i, k** cho biết lệnh đó là **S**(i, k)
  - Nếu ký tự đầu dòng là Q, tiếp theo là hai số nguyên **i, j** cho biết lệnh đó là **Q**(i, j)

**Output** : Tuong ứng với mỗi lệnh truy vấn **Q** trong file dữ liệu, ghi ra trên một dòng một số nguyên là câu trả lời cho truy vấn đó.

**Subtask**
- 80% test có **m, n ≤ 10³.**
- 20% test có **m, n ≤ 10⁵.**

**Ví dụ**

| Input | Output | |
|---|---|---|
| 5 6<br>S 2 1<br>S 4 5<br>Q 2 4<br>S 3 6<br>S 2 7<br>Q 1 4 | 5<br>7 | 0 0 0 0 0<br>0 1 0 0 0<br>0 1 0 5 0<br>5<br>0 1 6 5 0<br>0 7 6 5 0<br>7 |
