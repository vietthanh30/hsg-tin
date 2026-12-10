# RUTTIEN1 – Rút tiền 1

*Phần 2 – chương XI. Vét cạn quay lui ([11-vet-can-quay-lui.md](../../cpp/11-vet-can-quay-lui.md), bài 55)*

Một máy ATM có **4** loại tiền với mệnh giá **a** đồng, **b** đồng, **c** đồng, **d** đồng số lượng không giới hạn. Hãy liệt kê tất cả các cách rút được **m** đồng với **4** loại tiền nói trên.

Ví dụ: **m = 5** đồng, ta có **4** loại tiền với mệnh giá **1** đồng, **2** đồng, **3** đồng, **4** đồng thì một cách đổi hợp lệ là: **1** tờ **1** đồng, **2** tờ **2** đồng, **0** tờ **3** đồng, **0** tờ **4** đồng.

**Input**: 5 số **m, a, b, c, d (0 ≤ m ≤ 100, 1 ≤ a, b, c, d ≤ m)**

**Output**:
- Mỗi dòng thể hiện một cách đổi gồm 4 số **x₁, x₂, x₃, x₄** tương ứng với số tờ mệnh giá **a, b, c, d** đồng.
- Dòng cuối cùng in số cách đổi. (nếu chấm bài chỉ in dòng cuối)

**Ví dụ:**

| Input | Output |
|---|---|
| 5 1 2 3 4 | 0 1 1 0<br>1 0 0 1<br>1 2 0 0<br>2 0 1 0<br>3 1 0 0<br>5 0 0 0<br>6 |
