# XUATHIEN – Xuất hiện

*Phần 2 – chương IX. Sort – tìm kiếm nhị phân ([09-sap-xep-tim-kiem-nhi-phan.md](../../cpp/09-sap-xep-tim-kiem-nhi-phan.md), bài 48)*

Cho dãy **a** có **m** số nguyên **a₁, a₂, …, aₘ**. Dãy **b** có **n** số nguyên **b₁, b₂, …, bₙ**. Cho biết có bao nhiêu phần tử trong dãy **a** có xuất hiện trong dãy **b**.

**Input**
- Dòng đầu gồm 2 số **m, n (0 < m, n ≤ 10⁵)**
- **m** dòng tiếp theo, dòng thứ **i** là số nguyên **aᵢ (|aᵢ| ≤ 10⁹)**
- **n** dòng tiếp theo, dòng thứ **i** là số nguyên **bᵢ (|bᵢ| ≤ 10⁹; b₁ ≤ b₂ ≤ ... ≤ bₙ)**

**Output**: Số lượng phần tử trong dãy **a** xuất hiện trong **b.**

**Giới hạn**: 75% test có **m, n ≤ 10³.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 5<br>1<br>2<br>3<br>1<br>3<br>3<br>4<br>5 | 2 | các số nguyên 1, 3 của dãy a có xuất hiện trong dãy b. |
