# RUTTIEN4 – Rút tiền 4

*Phần 2 – chương XI. Vét cạn quay lui ([11-vet-can-quay-lui.md](../../cpp/11-vet-can-quay-lui.md), bài 58)*

Trong máy ATM có **n** tờ tiền có mệnh giá **a₁, a₂, …, aₙ** (đồng). Bạn Nam muốn rút một số tiền là **m** đồng. Cho biết có bao nhiêu cách rút khác nhau có xét đến thứ tự rút.

**Ví dụ**: trong máy có 4 tờ mệnh giá **1, 2, 3, 4** đồng, cần rút ra **6** đồng. Thì cách rút **(1, 2, 3)** (lần đầu rút tờ mệnh giá **1**, lần thứ 2 rút tờ mệnh giá **2** đồng, lần thứ 3 rút tờ mệnh giá **3** đồng) và cách rút **(1, 3, 2)** là hai cách khác nhau.

**Input**:
- Dòng đầu gồm 2 số nguyên **n** và **m (0 < n ≤ 10; 0 < m < 1000)**
- N dòng tiếp theo, dòng thứ **i** là số nguyên dương **a[i] < m.**

**Output**: ghi số nguyên dương **k** là số lượng cách rút.

**Ví dụ**:

| Input | Output |
|---|---|
| 4 6<br>1<br>2<br>3<br>4 | 8 |
