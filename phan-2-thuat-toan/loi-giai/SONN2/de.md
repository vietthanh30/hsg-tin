# SONN2 – Số nhỏ nhất 2

*Phần 2 – chương IV. Mảng đếm – map ([04-mang-dem-map.md](../../cpp/04-mang-dem-map.md), bài 21)*

Cho **n** số nguyên **a₁, a₂, …, aₙ**. Tìm số nguyên nhỏ nhất chỉ xuất hiện đúng một lần trong dãy.

**Input:**
- Dòng một ghi số nguyên **n (1 ≤ n ≤ 10⁵)**
- Dòng hai ghi n số nguyên **a₁, a₂, …, aₙ. (-10¹⁸ ≤ aᵢ ≤ 10¹⁸)**

**Output:** ghi số tự nhiên nhỏ nhất xuất hiện đúng một lần trong dãy. Nếu không có số nào xuất hiện đúng một lần thì xuất "khong".

**Giới hạn:**
- 25% test có 0 ≤ aᵢ ≤ 3.
- 25% test có 0 ≤ aᵢ ≤ 10⁶.
- 25% test có -10⁶ ≤ aᵢ ≤ 10⁶.
- 25% test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>1 -3 -5 1 -5 6 | -3 |
| 5<br>1 1 1 5 5 | khong |
