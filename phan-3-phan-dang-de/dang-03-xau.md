# Dạng 3. Xử lý xâu (7 bài)

**Vị trí:** thường là **bài 2** (DNA 2025, MM 2023, ARN 2022), đôi khi bài 3. **Dấu hiệu:** input là xâu, yêu cầu tách số, đếm, so sánh, biến đổi.
**Kỹ thuật:** duyệt ký tự, tách số, `find/substr`, mảng đếm ký tự, tham lam trên xâu, QHĐ xâu (xem Dạng 8), hash.
**Lý thuyết:** [Phần 1 – Bài 5](../phan-1-kien-thuc/05-xau-ky-tu.md).

> **Bẫy chung:** số trong xâu có **nhiều chữ số** (DNA: "11T"); số 0 ở đầu ("00023" = 23); số nằm **cuối xâu**; xâu chứa dấu cách → `getline`.

---

### DNA – Mạch DNA · HSG 2025, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DNA](de-goc/DNA.png)

</details>

Xâu nén dạng `3A1C2A…` (số lần + nucleotide), giải nén rồi in mạch bổ sung (A↔T, G↔C).
**Hướng giải:** duyệt, gom chữ số thành số `cnt`, gặp chữ cái thì `append(cnt, bù)`. → [Lời giải](loi-giai/DNA/DNA.cpp)

### MM1 – Mật mã · HSG 2023, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề MM1](de-goc/MM1.png)

</details>

Đếm số các số nguyên **phân biệt** xuất hiện trong xâu gồm chữ số và chữ thường.
**Hướng giải:** tách số (chuyển thành số để bỏ số 0 đầu), cho vào `set`. → [Lời giải](loi-giai/MM1/MM1.cpp)

### ARN – Chuỗi ARN · HSG 2022, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề ARN](de-goc/ARN.png)

</details>

Cắt được tối đa bao nhiêu đoạn X từ S (không chồng nhau)?
**Hướng giải:** tham lam: tìm lần xuất hiện đầu tiên, cắt, tìm tiếp từ sau đoạn vừa cắt (`s.find(x, p + |x|)`).

### CX – Chọn xâu · HSG 2019, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CX](de-goc/CX.png)

</details>

Xâu con chung (không cần liên tiếp) của S1, S2 có thứ tự từ điển lớn nhất.
**Hướng giải:** tham lam: lặp chọn ký tự lớn nhất còn xuất hiện ở cả hai phần còn lại, lấy vị trí **sớm nhất** ở mỗi xâu. → [Lời giải](loi-giai/CX/CX.cpp)

### BDXKT – Biến đổi xâu ký tự · HSG 2017, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề BDXKT](de-goc/BDXKT.png)

</details>

n xâu cùng độ dài, phép (i, j, k) đổi chỗ ký tự thứ k của xâu i và j; số phép ít nhất để có xâu mẫu s.
**Hướng giải:** thử từng xâu i làm đích: mỗi vị trí sai cần đúng 1 phép với một xâu j có ký tự đúng ở cột đó; không có ⇒ i không dùng được. Lấy min, không có ⇒ −1. Lời giải: [Phần 1 – Bài 5](../phan-1-kien-thuc/05-xau-ky-tu.md).

### TIMXAU – Tìm xâu · HSG 2016, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TIMXAU](de-goc/TIMXAU.png)

</details>

Biết x (một phép quay vòng của s) và vị trí k của s trong danh sách các phép quay vòng phân biệt đã sắp xếp; tìm s.
**Hướng giải:** tập các phép quay của x trùng với tập các phép quay của s ⇒ sinh n phép quay của x, sort, bỏ trùng, lấy phần tử thứ k (k > m ⇒ −1). Code: [Phần 1 – Bài 5, mục 6](../phan-1-kien-thuc/05-xau-ky-tu.md).

### DELROW – Xóa dòng · HSG 2021, bài 3 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DELROW](de-goc/DELROW.png)

</details>

Bảng N×M chữ cái, các cột (đọc từ trên xuống) đôi một khác nhau. Xóa nhiều dòng đầu nhất mà các cột vẫn khác nhau (N, M ≤ 5000).
**Hướng giải:** tính đơn điệu: xóa càng nhiều càng khó ⇒ có thể chặt nhị phân số dòng giữ lại, kiểm tra các xâu cột (hậu tố) đôi một khác nhau bằng **hash** + sort. Cách O(N·M): duyệt các dòng **từ dưới lên**, duy trì "lớp tương đương" của các cột (cặp (lớp cũ, ký tự mới) → lớp mới); dừng khi mọi cột thuộc lớp riêng. Subtask N, M ≤ 100: thử từng số dòng xóa, so sánh mọi cặp cột.
