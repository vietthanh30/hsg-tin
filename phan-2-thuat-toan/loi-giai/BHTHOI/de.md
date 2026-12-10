# BHTHOI – Bảng hình thoi

*Phần 2 – chương VI. Bảng con ([06-bang-con.md](../../cpp/06-bang-con.md), bài 30)*

Cho bảng số nguyên **n x n**. Cho **m** truy vấn, mỗi truy vấn gồm ba số **x y k,** yêu cầu tính tổng bảng con **hình thoi vuông** có tâm là ô **(x, y)** và đường chéo **2\*k + 1** (tính tổng các phần tử cách ô **(x, y)** không quá **k** theo khoảng cách Mahatan, **|x₁ – x| + |y₁ – y| ≤ k)**

**Input:**
- Dòng đầu ghi số nguyên dương **n (1 ≤ n ≤ 500)**
- **n** dòng sau, mỗi dòng ghi n số nguyên **aᵢ,ⱼ (|aᵢ,ⱼ| ≤ 10⁹)**
- dòng tiếp theo ghi số nguyên dương m là số lượng truy vấn **(1 ≤ m ≤ 10⁵)**
- **m** dòng tiếp theo, mỗi dòng ghi ba số nguyên dương **x y k** thể hiện một truy vấn **(1 ≤ x, y, k ≤ n).** Dữ liệu đảm bảo toàn bộ bảng hình thoi nằm trong bảng lớn.

**Output**: ghi m dòng, mỗi dòng là kết quả một truy vấn.

**Giới hạn:**
- 75% test có **m, k ≤ 100**
- 25% test không có giới hạn gì thêm

**Ví dụ:** (các số in đậm là hình thoi tâm (3, 3), k = 2)

| Input | Output |
|---|---|
| 5<br>2 2 **1** 4 5<br>4 **1 1 1** 9<br>**1 1 <u>1</u> 1 1**<br>2 **1 1 1** 5<br>6 7 **1** 9 2<br>3<br>3 3 2<br>2 2 1<br>2 3 1 | 13<br>9<br>5 |
