# DOANLT – Đoạn con liên tiếp

*Phần 2 – chương V. Đoạn con ([05-doan-con.md](../../cpp/05-doan-con.md), bài 26)*

Cho số nguyên dương **N** và dãy **A** gồm **N** số nguyên. Bạn được cho **M** truy vấn, mỗi truy vấn cung cấp 2 số **x, y.**

**Yêu cầu:** với mỗi truy vấn bạn phải tính tổng đoạn con liên tiếp từ **a[x]** đến **a[y]**

**Input**
- Dòng đầu là số nguyên **N (0 < N ≤ 10⁶)**
- Dòng sau gồm **N** số nguyên **a₁, a₂, ..., a_N. (|aᵢ|<1000)**
- Dòng tiếp theo là số nguyên dương **M (0 < M ≤ 10⁶)**
- **M** dòng tiếp theo, mỗi dòng ghi 2 số **x, y (1 ≤ x ≤ y ≤ N)**

**Output**: Xuất **M** dòng, dòng thứ **i** là kết quả của truy vấn thứ **i.**

**Giới hạn:**
- 75% số test có **N, M ≤ 1000**
- 25% không có ràng buộc.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>-1 <u>8 -3 -1 8</u> -7<br>2<br>2 5<br>4 6 | 12<br>0 |
