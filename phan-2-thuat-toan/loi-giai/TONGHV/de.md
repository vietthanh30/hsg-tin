# TONGHV – Tổng của các hoán vị

*Phần 2 – chương III. Công thức toán học ([03-cong-thuc-toan-hoc.md](../../cpp/03-cong-thuc-toan-hoc.md), bài 18)*

Cho trước một số tự nhiên **x** có **n** chữ số và không có hai chữ số nào giống nhau. Người ta thay đổi trật tự các chữ số của số **x** cho nhau để được số tự nhiên mới cũng có **n** chữ số và mỗi số mới này được gọi là một hoán vị của số **x**.

**Yêu cầu**: Tính tổng của số **x** và tất cả các hoán vị của **x**.

**Input**: một số nguyên dương **x**

**Output**: Ghi số nguyên **m** thỏa mãn yêu cầu của đề bài.

**Giới hạn:**
- Có 30% test tương ứng với **x ≤ 10³**.
- Có 20% test tương ứng với **x ≤ 10⁵**.
- Có 30% test tương ứng với **x ≤ 10⁸**.
- Có 20% test tương ứng với **x ≤ 10¹⁰**.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 123 | 1332 | Tổng của số 123 và các hoán vị của nó là: 123 + 132 + 213 + 231 + 312 + 321 = 1332 |
