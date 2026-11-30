# Dạng 4. Mảng đếm – map – set (5 bài)

**Vị trí:** bài 2. **Dấu hiệu:** đếm số lần xuất hiện, số giá trị khác nhau, cặp có tổng/hiệu cho trước; giá trị nhỏ (≤ 10^6) → mảng; giá trị lớn → map/sort.
**Lý thuyết:** [Chương 4](../phan-2-thuat-toan/04-mang-dem-map.md).

---

### CHUDE – Chủ đề · HSG 2020, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CHUDE](de-goc/CHUDE.png)

</details>

Đếm số giá trị khác nhau trong dãy n ≤ 10^6 số (≤ 10^6).
**Hướng giải:** mảng `bool seen[10^6+1]`, hoặc `sort + unique`.

### TANGQUA – Tặng quà · HSG 2018, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TANGQUA](de-goc/TANGQUA.png)

</details>

n ≤ 10^6 số đôi một khác nhau, |a| ≤ 10^5; đếm cặp có tổng 0.
**Hướng giải:** đánh dấu `has[a + 10^5]`, đếm x > 0 có cả x và −x. Lời giải: [Phần 1 – Bài 4](../phan-1-kien-thuc/04-mang-vector-struct.md).

### TAMBIA – Trò chơi với tấm bìa · HSG 2018, bài 4 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TAMBIA](de-goc/TAMBIA.png)

</details>

Bảng ≤ 300×300; lật một số thì mọi tấm cùng số bị lật; ≤ k lần lật, tối đa số tấm.
**Hướng giải:** đếm tần suất từng giá trị, sort giảm, cộng k tần suất lớn nhất. Lời giải: [Phần 1 – Bài 6](../phan-1-kien-thuc/06-thu-vien-stl.md).

### VOTE – Bỏ phiếu · HSG 2021, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề VOTE](de-goc/VOTE.png)

</details>

N ≤ 5000 phiếu, mỗi phiếu N ô 'X'/'0'. In số người nhiều phiếu nhất, số phiếu, danh sách.
**Hướng giải:** `cnt[j]` += (ô j là 'X'). Dữ liệu 25 triệu ký tự ⇒ đọc nhanh (`cin` đã tắt đồng bộ, đọc từng token `char`). Ô "không hợp lệ" (khác 'X') coi như 0.

### BONUS2 – Phần thưởng · THT 2022 vòng CK, bài 2 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề BONUS2](de-goc/BONUS2.png)

</details>

Bàn cờ N×N (N ≤ 10^9), K ≤ 10^6 ô thưởng. Đặt quân Mã ở ô không thưởng để tổng thưởng bị khống chế lớn nhất.
**Hướng giải:** đảo chiều: mỗi ô thưởng cộng giá trị vào 8 ô Mã có thể đứng; gom theo ô bằng sort (8·10^6 phần tử), loại ô có thưởng, lấy max. → [Lời giải](loi-giai/BONUS2/BONUS2.cpp)
