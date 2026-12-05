# Dạng 7. Bảng, mô phỏng, loang và tập đoạn (6 bài)

**Vị trí trong đề:** bài 4–5, dành để phân loại giải cao. **Dấu hiệu:** bảng 2 chiều với vùng, dãy liền nhau; mô tả một trò chơi/quy trình từng bước; tập đoạn được thêm/xóa.
**Kỹ thuật:** mô phỏng trực tiếp (subtask) → mô phỏng "thông minh" (chỉ lưu thứ cần thiết); BFS loang; tiền tố 2D + hai con trỏ; map các đoạn rời nhau.
**Lý thuyết:** [Chương XIII](../phan-2-thuat-toan/cpp/13-loang.md), [Chương XII](../phan-2-thuat-toan/cpp/12-stack-queue-deque.md), [Chương XIV](../phan-2-thuat-toan/cpp/14-ctdl-nang-cao.md), [Phần 1 – Bài 4](../phan-1-kien-thuc/cpp/04-mang-vector-struct.md).

> **Chiến thuật:** đa số học sinh nên **lấy chắc subtask** (30–50%) bằng vét cạn/mô phỏng, chỉ làm trọn khi đã xong các bài khác.

Số bài `7.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

---

### 7.1. DCC – Di chuyển cây · HSG 2016, bài 4 · ★

![Đề DCC](de-goc/DCC.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng ≤ 100×100; giữ các cây thuộc dãy ≥ t cây cùng loại liền nhau theo hàng hoặc cột; đếm cây phải dời.
**Hướng giải:** quét từng hàng, từng cột tìm các "dãy chạy" (run) cùng loại, đánh dấu nếu dài ≥ t; đếm ô có cây chưa đánh dấu. Lời giải: [Phần 1 – Bài 4](../phan-1-kien-thuc/cpp/04-mang-vector-struct.md).

</details>

### 7.2. BANGSO1 – Bảng số · HSG 2015, bài 4 · ★★

![Đề BANGSO1](de-goc/BANGSO1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Vùng = các ô cùng giá trị kề cạnh hoặc kề đỉnh (≥ 2 ô). Đếm vùng và diện tích lớn nhất.
**Hướng giải:** BFS 8 hướng.

**Code:** [BANGSO1.cpp](loi-giai/BANGSO1/BANGSO1.cpp) (tự viết)

</details>

### 7.3. TROCHOI3 – Trò chơi 3 · HSG 2025, bài 4 · ★★★

![Đề TROCHOI3](de-goc/TROCHOI3.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng N×N (N ≤ 30000) ghi 1..N²; Q ≤ 2000 lượt: đưa số P tới (X, Y) bằng dịch vòng hàng chứa P rồi dịch vòng cột Y, ít lần nhất; bảng giữ nguyên giữa các lượt.
**Hướng giải:** không lưu được bảng (9·10^8 ô). Chỉ lưu danh sách thao tác (≤ 2 mỗi lượt). Vị trí hiện tại của P = vị trí gốc áp dụng lần lượt các thao tác đã làm (thao tác chỉ ảnh hưởng nếu P ở đúng hàng/cột đó) ⇒ O(Q²). Số lần dịch vòng từ a đến b: min(d, N − d), d = (b − a) mod N.
Subtask N < 100: mô phỏng cả bảng.

**Code:** [TROCHOI3.cpp](loi-giai/TROCHOI3/TROCHOI3.cpp) (code trong sách), bản subtask: [TROCHOI3_sub1.cpp](loi-giai/TROCHOI3/TROCHOI3_sub1.cpp), [TROCHOI3_sub2.cpp](loi-giai/TROCHOI3/TROCHOI3_sub2.cpp)

</details>

### 7.4. HCN1 – Hình chữ nhật · HSG 2022, bài 4 · ★★★

![Đề HCN1](de-goc/HCN1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng N×M ≤ 10^4×10^4 có K ≤ 1000 ô "X". Tìm hình chữ nhật con diện tích lớn nhất chứa **đúng một** "X".
**Subtask N, M ≤ 50:** tiền tố 2D, duyệt mọi hình chữ nhật O(N²M²).
**N, M ≤ 500:** cố định cặp hàng (x1, x2), mảng c[y] = số X trên cột y giữa hai hàng (cập nhật khi tăng x2) ⇒ đoạn cột dài nhất có tổng đúng 1 bằng hai con trỏ ⇒ O(N²M).
**Đầy đủ:** chỉ có K ô X ⇒ với mỗi X làm "tâm", hình chữ nhật tối ưu bị chặn bởi các X khác; duyệt biên trên/dưới theo các hàng có X (≤ K), mở rộng trái/phải tối đa ⇒ khoảng O(K²) – O(K² log K).

**Code:** [HCN1.cpp](loi-giai/HCN1/HCN1.cpp) (code trong sách), bản subtask: [HCN1_sub1.cpp](loi-giai/HCN1/HCN1_sub1.cpp)

</details>

### 7.5. DOANTOT – Tập đoạn tốt · HSG 2024, bài 5 · ★★★

![Đề DOANTOT](de-goc/DOANTOT.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Thêm lần lượt N đoạn thẳng; các đoạn giao nhau (trực tiếp hoặc qua đoạn khác) gộp thành một tập; sau mỗi lần thêm in **tích số đoạn** của các tập mod 10^9+7.
**Subtask L = R, N ≤ 30:** mô phỏng: lưu danh sách tập, gộp các tập có điểm chung, tính tích.
**Đầy đủ:** mỗi tập là một đoạn hợp [lo, hi] (hợp các đoạn giao nhau là một đoạn liên tục); lưu `map<lo, (hi, size)>` các đoạn rời nhau. Thêm [l, r]: lấy ra mọi đoạn giao [l, r], gộp lại thành một (size = 1 + Σ size). Tích: nhân **nghịch đảo modulo** size cũ (Fermat), nhân size mới. Mỗi đoạn bị lấy ra ≤ 1 lần ⇒ O(N log N).

**Code:** [DOANTOT.cpp](loi-giai/DOANTOT/DOANTOT.cpp) (code trong sách), bản subtask: [DOANTOT_sub1.cpp](loi-giai/DOANTOT/DOANTOT_sub1.cpp)

</details>

### 7.6. LOICHAO – Lời chào · Chuyên Tin ĐHSP 2025, bài 4 · ★★★

![Đề LOICHAO](de-goc/LOICHAO.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Kiến đi hai chiều quanh hồ, đếm số lần mỗi con chạm râu với kiến đi ngược chiều.
**Hướng giải:** hai kiến ngược chiều gặp nhau lần đầu sau dist/2 bước rồi cứ n/2 bước gặp lại; đếm số lần gặp bằng công thức floor, gom theo nhóm phần dư bằng nén số + segment tree. (Bài khó, ưu tiên subtask.)

**Code:** [LOICHAO.cpp](loi-giai/LOICHAO/LOICHAO.cpp) (code trong sách)

</details>
