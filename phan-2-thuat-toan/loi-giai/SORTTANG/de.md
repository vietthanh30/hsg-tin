# SORTTANG – Sắp xếp tăng

*Phần 2 – chương IX. Sort – tìm kiếm nhị phân ([09-sap-xep-tim-kiem-nhi-phan.md](../../cpp/09-sap-xep-tim-kiem-nhi-phan.md), bài 45)*

Cho 1 dãy **N** số nguyên **a₁, a₂, …, a_N** và số nguyên dương **K.**

**Yêu cầu**: Sắp xếp dãy số tăng dần (phần tử sau ≥ phần tử trước) và cho biết giá trị phần tử thứ **K** của dãy sau khi sắp xếp.

**Input**
- Dòng đầu ghi 2 số nguyên dương **N** và **K (N ≤ 10⁶; 1 ≤ K ≤ N)**
- Dòng thứ hai ghi **N** số nguyên **a₁, a₂, …, a_N (|aᵢ| ≤ 10⁹)**

**Output:** Ghi giá trị của phần tử thứ **K** trong dãy sau khi sắp xếp

**Giới hạn:**
- 50% test có **N <= 1000**
- 50% test không ràng buộc gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 11 4<br>6 -2 3 -1 4 -1 3 -1 0 5 4 | -1 | Dãy sau khi sắp xếp<br>-2 -1 -1 <u>**-1**</u> 0 3 3 4 4 5 6 |
