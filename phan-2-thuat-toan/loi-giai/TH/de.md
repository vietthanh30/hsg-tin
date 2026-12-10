# TH – Tiền tố, hậu tố

*Phần 2 – chương V. Đoạn con ([05-doan-con.md](../../cpp/05-doan-con.md), bài 25)*

Cho dãy gồm **N** số nguyên **a₁, a₂, …, a_N (N ≤ 10⁵; |aᵢ| ≤ 10⁹).**

**Yêu cầu**: thực hiện **Q (Q ≤ 10⁵)** truy vấn, mỗi truy vấn thuộc 1 trong 2 loại sau:
- **T x**: tính tổng các phần tử đầu dãy đến phần tử thứ **x**, tức là **a₁ + a₂ + … + aₓ**.
- **H x**: tính tổng các phần tử từ thứ **x** cho đến cuối dãy số, tức là **aₓ + aₓ₊₁ + … + a_N.**

**Input:**
- Dòng đầu ghi hai số nguyên dương **N** và **Q (1 ≤ N, Q ≤ 10⁵)**
- Dòng thứ hai ghi **N** số nguyên **a₁, a₂, …, a_N (aᵢ ≤ 10⁹)**
- **Q** dòng sau, mỗi dòng ghi một kí tự (**T** hoặc **H**) và một số nguyên **x** mô tả một truy vấn **(1 ≤ x ≤ N)**

**Output:** mỗi dòng ghi câu trả lời cho một truy vấn.

**Giới hạn:**
- 75% test có **N, Q ≤ 10³**
- 25% test không ràng buộc.

**Ví dụ:**

| Input | Output |
|---|---|
| 7 3<br>5 -2 1 6 -3 4 5<br>T 3<br>H 6<br>H 2 | 4<br>9<br>11 |
