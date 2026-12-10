# MINIMUM – Giá trị nhỏ nhất

*Phần 2 – chương XII. Stack – Queue – Deque ([12-stack-queue-deque.md](../../cpp/12-stack-queue-deque.md), bài 62)*

Cho dãy số nguyên *A* = (*a*₁, *a*₂, … , *aₙ*) và một số nguyên dương *k* ≤ *n*. Với mỗi giá trị *i* **(1 ≤ i ≤ n − k + 1)**, hãy xác định giá trị nhỏ nhất trong *k* phần tử liên tiếp: *aᵢ*, *aᵢ₊₁*, … , *aᵢ₊ₖ₋₁*

**Input**
- Dòng 1 chứa hai số nguyên dương *n* ≤ **5.10⁵**, *k* ≤ *n* cách nhau bởi dấu cách
- Dòng 2 chứa *n* số nguyên dương *a*₁, *a*₂, … , *aₙ* **(∀i: aᵢ ≤ 10⁶)** cách nhau bởi dấu cách

**Output:** *n* − *k* + **1** dòng, dòng thứ *i* ghi giá trị nhỏ nhất trong các phần tử *aᵢ*, *aᵢ₊₁*, … , *aᵢ₊ₖ₋₁*.

**Ví dụ:**

| Input | Output |
|---|---|
| 5 3<br>2 1 5 3 4 | 1<br>1<br>3 |

**Tóm tắt**

*cho dãy số a₁, a₂, …, aₙ. Tìm giá trị nhỏ nhất trong các đoạn gồm k số liên tiếp.*
