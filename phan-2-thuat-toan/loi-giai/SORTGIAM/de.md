# SORTGIAM – Sắp xếp giảm

*Phần 2 – chương IX. Sort – tìm kiếm nhị phân ([09-sap-xep-tim-kiem-nhi-phan.md](../../cpp/09-sap-xep-tim-kiem-nhi-phan.md), bài 46)*

Cho 1 dãy **N** số nguyên **a₁, a₂, …, a_N** và số nguyên dương **K.**

Yêu cầu: **Sắp xếp dãy số giảm dần (phần tử sau ≤ phần tử trước) và cho biết giá trị phần tử thứ K của dãy**

**Input**
- Dòng đầu ghi 2 số nguyên dương n và k (n ≤ 10⁶; 1 ≤ K ≤ N)
- Dòng thứ hai ghi n số nguyên a1, a2, …, an (|aᵢ| ≤ 10⁹)

**Output:** Ghi giá trị của phần tử thứ K trong dãy sau khi sắp xếp

**Giới hạn:**
- 75% test có n ≤ 10³
- 25% test có n ≤ 10⁶.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 11 4<br>6 -2 3 -1 4 -1 3 -1 0 5 4 | 4 | Dãy sau khi sắp xếp<br>6 5 4 <u>**4**</u> 3 3 0 -1 -1 -1 -2 |
