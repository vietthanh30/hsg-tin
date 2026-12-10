# FINDDIGIT – Tìm chữ số thứ N

*Phần 2 – chương I. Kỹ thuật cần lưu ý ([01-ky-thuat-can-luu-y.md](../../cpp/01-ky-thuat-can-luu-y.md), bài 5)*

Cho hai số tự nhiên **A** và **N**. Viết liên tiếp các số tự nhiên từ số **A** và cùng tính chẵn lẻ với **A** trên một đường thẳng.

**Yêu cầu:** chữ số thứ **N** là bao nhiêu.

**Input**: Dữ liệu nhập vào từ bàn phím gồm hai dòng:
- Dòng thứ nhất chứa một số tự nhiên **A**
- Dòng thứ hai chứa một số tự nhiên **N (A, N ≤ 10⁹)**

**Output**: In ra màn hình một số duy nhất là số ở vị trí thứ **N.**

**Giới hạn:**
- 75% số test có **N ≤ 10⁴.**
- 25% số test còn lại không có giới hạn gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 12<br>3 | 1 | Khi A = 12, N = 3 thì ta có dãy số 12141618202224 ….<br>Số ở vị trí thứ 3 là 1. |
| 7<br>8 | 5 | Khi A = 7, N = 8 thì ta có dãy 7911131517 …<br>Số ở vị trí thứ 8 là 5. |
