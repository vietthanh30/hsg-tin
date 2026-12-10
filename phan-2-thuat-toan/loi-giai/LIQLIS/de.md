# LIQLIS – Dãy con tăng dài nhất

*Phần 2 – chương X. Quy hoạch động ([10-quy-hoach-dong.md](../../cpp/10-quy-hoach-dong.md), bài 50)*

Cho dãy **a₁, a₂, .., aₙ** có **n** phần tử. Dãy con của dãy **a** được tạo thành bằng các xóa một số phần tử trong dãy **a** và vẫn giữ nguyên các vị trí còn lại.

Ví dụ cho dãy a: **2 4 6 1 7**
- Dãy **2 1 7** là một dãy con của **a** (xóa **4 6**)
- Dãy **2 4 1** là một dãy con của **a** (xóa **6 7**)
- Dãy **4 2** không phải là một dãy con của **a**.

**Yêu cầu**: Hãy tìm một dãy con tăng có nhiều phần tử nhất của dãy.

**Input**:
- Dòng đầu là số nguyên dương **n (n ≤ 10⁵)**
- Dòng sau gồm **N** số, mỗi số là một số nguyên **aᵢ** của dãy **(|aᵢ| ≤10⁹)**

**Output**
- Dòng đầu ghi số lượng phần tử của dãy con
- Dòng sau ghi chỉ số các phần tử thuộc dãy con.

**Subtask**:
- Sub 1: 40 test từ 1 - 40 = 40 điểm có 50% test có **n ≤ 20;**
- Sub 2: 3 test từ 41 - 43 = 30 điểm có **n ≤ 10³;**
- Sub 3: 3 test từ 44 - 46 = 30 điểm có **n ≤ 10⁵.**

**Ví dụ:**

| Input | Output |
|---|---|
| 10<br>5 <u>**2 3 4**</u> 9 10 <u>**5 6 7**</u> 3 | 6<br>2 3 4 7 8 9 |
