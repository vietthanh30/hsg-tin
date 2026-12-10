# TONGSLUOC – Tổng số lượng ước

*Phần 2 – chương VII. Số học ([07-so-hoc.md](../../cpp/07-so-hoc.md), bài 39)*

Cho dãy **N** số nguyên **a₁, a₂, …, a_N**. Gọi **d(i)** là số lượng ước của số nguyên **i**.
Hãy tính tổng **S = d(a₁) + d(a₂) + … + d(a_N).**

**Input**
Dòng 1 là số nguyên dương N (N ≤ 10⁶)
Dòng 2 là N số a1, a2, …, aN (1 ≤ aᵢ ≤ 10⁶)
Output: tổng S.

**Giới hạn:**
50% test có **N ≤ 10³.**
50% test có N ≤ 10⁶.

Ví dụ:

| Input | Output | Giải thích |
|---|---|---|
| 3<br>2 6 24 | 14 | d(2) = 2<br>d(6) = 4<br>d(24) = 8<br>S = 14 |
