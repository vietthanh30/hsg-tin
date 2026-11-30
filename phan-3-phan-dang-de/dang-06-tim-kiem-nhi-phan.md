# Dạng 6. Tìm kiếm nhị phân (5 bài)

**Vị trí:** bài 3–4, xuất hiện đều đặn từ 2019. **Dấu hiệu:**
- Nhiều truy vấn "có bao nhiêu phần tử trong đoạn…", "phần tử lớn nhất ≤ x" ⇒ sort + `lower_bound/upper_bound`.
- "Tìm giá trị **nhỏ nhất/lớn nhất** sao cho…" + điều kiện **đơn điệu** ⇒ chặt nhị phân đáp án.

**Lý thuyết:** [Chương 9](../phan-2-thuat-toan/09-sap-xep-tim-kiem-nhi-phan.md).

---

### DAYDEN – Dây đèn · HSG 2025, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DAYDEN](de-goc/DAYDEN.png)

</details>

N ≤ 10^9 bóng, M lệnh X đảo màu các bóng trong [X−K, X+K]; Q câu hỏi màu bóng P.
**Hướng giải:** bóng P bị đảo bởi lệnh X ⇔ |X − P| ≤ K. Sort X, đếm X ∈ [P−K, P+K] bằng `upper_bound − lower_bound`; lẻ ⇒ đỏ.
Subtask N, M, Q ≤ 1000: mô phỏng; N ≤ 10^5: mảng hiệu. → [Lời giải](loi-giai/DAYDEN/DAYDEN.cpp)

### TROCHOI2 – Trò chơi 2 · Chuyên Tin ĐHSP 2024, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TROCHOI2](de-goc/TROCHOI2.png)

</details>

Dãy dương n ≤ 10^6; tìm k nhỏ nhất để **mọi** đoạn dài k có tổng ≥ m.
**Hướng giải:** số dương ⇒ k thỏa thì k+1 thỏa ⇒ chặt nhị phân k; check bằng tiền tố O(n). Subtask n ≤ 5000: thử từng k. → [Lời giải](loi-giai/TROCHOI2/TROCHOI2.cpp)

### TIMSO6 – Tìm số 6 · Chuyên Tin ĐHSP 2024, bài 4 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TIMSO6](de-goc/TIMSO6.png)

</details>

T ≤ 10^6 truy vấn: số x ≤ a lớn nhất có các chữ số tăng nghiêm ngặt.
**Hướng giải:** chỉ có 511 số như vậy (tập con của {1..9}) + số 0 ⇒ sinh bằng bitmask, sort, `upper_bound − 1`. → [Lời giải](loi-giai/TIMSO6/TIMSO6.cpp)

### TPS – Trạm phát sóng · HSG 2023, bài 3 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TPS](de-goc/TPS.png)

</details>

N ≤ 1000 trạm thu trên vòng tròn 10^6 điểm; đặt K trạm phát cùng bán kính R nhỏ nhất phủ hết.
**Hướng giải:** chặt nhị phân R; check: một trạm phủ cung dài 2R; cắt vòng tròn tại mỗi trạm thu (N cách), tham lam đếm số nhóm trên đường thẳng; ≤ K ⇒ được. O(N² log 10^6). → [Lời giải](loi-giai/TPS/TPS.cpp)

### HVCON – Hình vuông con · HSG 2019, bài 4 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề HVCON](de-goc/HVCON.png)

</details>

Bảng ≤ 1000×1000, chọn hình vuông k×k có **min lớn nhất**.
**Hướng giải:** chặt nhị phân giá trị v; check: có hình vuông k×k không chứa ô < v (tiền tố 2D trên mảng 0/1). Cách khác O(mn): min cửa sổ trượt bằng deque theo hàng rồi theo cột. → [Lời giải](loi-giai/HVCON/HVCON.cpp)
