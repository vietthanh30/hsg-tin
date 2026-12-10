# TONGBANGCON – Tính tổng bảng con

*Phần 2 – chương VI. Bảng con ([06-bang-con.md](../../cpp/06-bang-con.md), bài 28)*

Cho bảng A gồm **m x n** số nguyên và **k** truy vấn. Mỗi truy vấn dạng **x[1] y[1] x[2] y[2] (x[1] ≤ x[2]; y[1] ≤ y[2]).**

**Yêu cầu**: với mỗi truy vấn, hãy tính tổng các số nguyên trong bảng con có góc trái trên là **x[1] y[1]** và góc phải dưới là **x[2] y[2].**

**Input**
- Dòng đầu ghi 2 số nguyên dương **m n. (1 ≤ m, n ≤ 1000)**
- **m** dòng sau, mỗi dòng ghi **n** số nguyên của bảng **a. (a[i] ≤ 10¹²)**
- Dòng tiếp theo ghi số nguyên dương **k (1 ≤ k ≤ 10⁵)**
- k dòng tiếp theo, mỗi dòng ghi bốn số nguyên **x[1] y[1] x[2] y[2] (1 ≤ x[1] ≤ x[2] ≤ m; 1 ≤ y[1] ≤ y[2] ≤ n)**

**Output:** xuất **k** dòng, mỗi dòng là đáp án của một truy vấn.

**Giới hạn:**
- 75% test có **m, n, k ≤ 500**
- 25% test không có ràng buộc thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4 6<br>1 9 1 1 4 1<br>9 9 9 9 3 2<br>1 9 9 9 2 3<br>1 9 9 1 1 4<br>3<br>1 1 2 2<br>2 1 3 4<br>3 5 4 5 | 28<br>64<br>3 | 3 bảng con cần tính tổng như sau:<br>![3 bảng con](../../hinh/tongbangcon-vidu.png) |
