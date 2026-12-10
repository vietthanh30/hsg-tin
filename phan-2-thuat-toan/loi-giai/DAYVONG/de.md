# DAYVONG – Dãy vòng tròn

*Phần 2 – chương V. Đoạn con ([05-doan-con.md](../../cpp/05-doan-con.md), bài 24)*

Xét dãy **a** gồm **n** số nguyên **a₁, a₂, …, aₙ xếp theo hình vòng tròn** và một số nguyên dương **k.**

**Yêu cầu**: Tìm một đoạn gồm **k** phần tử liên tiếp trong dãy **a** có tổng lớn nhất.

**Input**
- Dòng đầu tiên của dữ liệu vào chứa hai số nguyên **n** và **k ( 1≤ n ≤ 10⁵, 1 ≤ k ≤ 10⁴)**
- Dòng thứ hai chứa **n** số nguyên của dãy **a**, mỗi phần tử có giá trị tuyệt đối không vượt quá **10⁹.**

**Output**: tổng của đoạn tìm được.

**Giới hạn:**
- 75% test có **k ≤ n ≤ 10³.**
- 25% test **có k ≤ n ≤ 10⁵.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 3<br>2 -5 4 7 -8 3 6 -4 8 -1 | 10 | Đoạn gồm 3 số có tổng lớn nhât là 6 -4 8 với tổng bằng 10. |
