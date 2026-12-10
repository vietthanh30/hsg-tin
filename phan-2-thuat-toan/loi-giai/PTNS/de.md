# PTNS – Phân tích nhiều số

*Phần 2 – chương VII. Số học ([07-so-hoc.md](../../cpp/07-so-hoc.md), bài 41)*

Cho dãy số **a₁, a₂, …, a_N (N ≤ 10⁵; aᵢ ≤ 5\*10⁶).** Hãy cho biết phần tử **aᵢ** nào khi phân tích thừa số nguyên tố thì có tổng số mũ của các thừa số lớn nhất.

**Input:**
- Dòng đầu ghi số nguyên dương **N (1 ≤ N ≤ 10⁶)**
- Dòng sau ghi **N** số nguyên dương **a₁, a₂, …, a_N (2 ≤ aᵢ ≤ 5\*10⁶)**

**Output**: ghi tổng số mũ lớn nhất tìm được.

**Giới hạn:**
- 50% số test có **n ≤ 10³.**
- 50% số test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>8 9 10 81 100 | 4 | 8 = 2³<br>9 = 3²<br>10 = 2¹ . 5¹<br>81 = 3⁴<br>100 = 2². 5² |
