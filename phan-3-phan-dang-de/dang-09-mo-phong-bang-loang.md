# Dạng 9. Mô phỏng – xử lý bảng – loang (4 bài)

**Vị trí:** bài 3–4. **Dấu hiệu:** mô tả một trò chơi/quy trình từng bước; bảng 2 chiều với vùng, dãy liền nhau.
**Kỹ thuật:** mô phỏng trực tiếp (subtask) → mô phỏng "thông minh" (chỉ lưu thứ cần thiết); BFS loang.
**Lý thuyết:** [Chương 14](../phan-2-thuat-toan/14-loang-bfs-dfs.md), [Phần 1 – Bài 4](../phan-1-kien-thuc/04-mang-vector-struct.md).

---

### TROCHOI3 – Trò chơi 3 · HSG 2025, bài 4 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TROCHOI3](de-goc/TROCHOI3.png)

</details>

Bảng N×N (N ≤ 30000) ghi 1..N²; Q ≤ 2000 lượt: đưa số P tới (X, Y) bằng dịch vòng hàng chứa P rồi dịch vòng cột Y, ít lần nhất; bảng giữ nguyên giữa các lượt.
**Hướng giải:** không lưu được bảng (9·10^8 ô). Chỉ lưu danh sách thao tác (≤ 2 mỗi lượt). Vị trí hiện tại của P = vị trí gốc áp dụng lần lượt các thao tác đã làm (thao tác chỉ ảnh hưởng nếu P ở đúng hàng/cột đó) ⇒ O(Q²). Số lần dịch vòng từ a đến b: min(d, N − d), d = (b − a) mod N.
Subtask N < 100: mô phỏng cả bảng. → [Lời giải](loi-giai/TROCHOI3/TROCHOI3.cpp)

### MQSO – Máy quét số · Chuyên Tin ĐHSP 2024, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề MQSO](de-goc/MQSO.png)

</details>

Đếm số ≤ n (≤ 10^7) không chứa chữ số hỏng.
**Hướng giải:** duyệt mọi số, tách chữ số (~8·10^7 phép). Nâng cao (n ≤ 10^18): đếm theo từng chữ số (digit DP). Chú ý dòng chữ số hỏng có thể rỗng. → [Lời giải](loi-giai/MQSO/MQSO.cpp)

### DCC – Di chuyển cây · HSG 2016, bài 4 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DCC](de-goc/DCC.png)

</details>

Bảng ≤ 100×100; giữ các cây thuộc dãy ≥ t cây cùng loại liền nhau theo hàng hoặc cột; đếm cây phải dời.
**Hướng giải:** quét từng hàng, từng cột tìm các "dãy chạy" (run) cùng loại, đánh dấu nếu dài ≥ t; đếm ô có cây chưa đánh dấu. Lời giải: [Phần 1 – Bài 4](../phan-1-kien-thuc/04-mang-vector-struct.md).

### BANGSO1 – Bảng số · HSG 2015, bài 4 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề BANGSO1](de-goc/BANGSO1.png)

</details>

Vùng = các ô cùng giá trị kề cạnh hoặc kề đỉnh (≥ 2 ô). Đếm vùng và diện tích lớn nhất.
**Hướng giải:** BFS 8 hướng. → [Lời giải](loi-giai/BANGSO1/BANGSO1.cpp)
