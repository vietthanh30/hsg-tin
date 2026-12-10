# MLT – Miền liên thông

*Phần 2 – chương XIII. Loang ([13-loang.md](../../cpp/13-loang.md), bài 63)*

Cho một bảng hình chữ nhật chia thành **M x N** ô vuông đơn vị (**M** dòng, **N** cột). Mỗi ô vuông đơn vị ghi một số **0** hoặc **1**. Một miền **0** của bảng là tập hợp các ô ghi giá trị **0** và có chung cạnh. Địa chỉ của một miền là địa chỉ (dòng, cột) của ô đầu tiên thuộc miền theo thứ tự duyệt từ trái sang phải, từ trên xuống dưới.

**Yêu cầu**: Hãy tính số miền **0** và tìm miền **0** có diện tích lớn nhất của bảng.

**Input**:
- Dòng đầu có hai số nguyên dương **M** và **N (0 < M, N ≤ 100)**.
- **M** dòng tiếp theo thể hiện ma trận kề biểu diễn đồ thị.

**Output**:
- Dòng đầu ghi số lượng miền **0.**
- Dòng thứ hai ghi diện tích của miền **0** lớn nhất.
- Dòng thứ ba ghi hai số nguyên dương **u v** là tọa độ của một ô trong một miền **0** có diện tích lớn nhất. Nếu có nhiều ô thỏa đề bài, xuất ô đầu tiên gặp được khi đi từ trái sang phải, từ trên xuống dưới. Nếu không có ô thỏa, xuất **0 0**.

**Ví dụ:**

| Input | Output |
|---|---|
| ![bảng ví dụ (các miền 0 được tô màu)](../../hinh/mlt-vidu.png) | 3<br>5<br>1 2 |

*(Input dạng chữ: `4 5` / `1 0 0 0 1` / `0 1 0 0 1` / `1 0 1 1 1` / `1 0 0 0 0`)*

**Tóm tắt đề**

Cho bảng m × n gồm các ô 0 1. Tìm số lượng miền 0 và miền 0 lớn nhất.
