# TANGBANG – Tăng bảng

*Phần 2 – chương VI. Bảng con ([06-bang-con.md](../../cpp/06-bang-con.md), bài 29)*

Cho bảng **C** gồm **M \* N** số nguyên, ban đầu có giá trị **0**. Ta thực hiện **Q** truy vấn, mỗi truy vấn có dạng **a₁ b₁ a₂ b₂** sẽ tăng các phần tử trong bảng con có góc trái trên **(a₁, b₁)**, góc phải dưới **(a₂, b₂)** lên 1 đơn vị.

**Yêu cầu**: tìm giá trị lớn nhất có trong bảng.

**Input**
- Dòng đầu ghi 3 số nguyên dương **M, N, Q (1 ≤ M, N, Q ≤ 10³)**
- **Q** dòng tiếp theo, mỗi dòng ghi bốn số **a₁ b₁ a₂ b₂** mô tả một truy vấn **(1 ≤ a₁ ≤ a₂ ≤ M; 1 ≤ b₁ ≤ b₂ ≤ N)**

**Output:** Ghi giá trị lớn nhất của bảng.

**Giới hạn:**
- 75% test có **1 ≤ M, N, Q ≤ 100**
- 25% test không có giới hạn thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 4 2<br>1 2 3 3<br>2 1 3 4 | 2 | Giá trị của bảng sau truy vấn 1:<br>0 1 1 0<br>0 1 1 0<br>0 1 1 0<br>Giá trị của bảng sau truy vấn 2:<br>0 1 1 0<br>1 2 2 1<br>1 2 2 1 |
