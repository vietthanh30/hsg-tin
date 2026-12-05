# Dạng 3. Xử lí xâu (10 bài)

**Vị trí trong đề:** thường là **bài 2** (DNA 2025, MM1 2023, ARN 2022), đôi khi bài 3. **Dấu hiệu:** input là xâu; yêu cầu tách số, đếm, so sánh, biến đổi, tìm xâu con.
**Kỹ thuật:** duyệt ký tự, tách số, `find/substr`, mảng đếm ký tự, tham lam trên xâu, QHĐ xâu (XCLN), hash.
**Lý thuyết:** [Phần 1 – Bài 5](../phan-1-kien-thuc/cpp/05-xau-ky-tu.md), [Chương I](../phan-2-thuat-toan/cpp/01-ky-thuat-can-luu-y.md), [Chương X – xâu con chung](../phan-2-thuat-toan/cpp/10-quy-hoach-dong.md).

> **Bẫy chung:** số trong xâu có **nhiều chữ số** (DNA: "11T"); số 0 ở đầu ("00023" = 23); số nằm **cuối xâu**; xâu chứa dấu cách → `getline`.

Số bài `3.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

---

### 3.1. DNA – Mạch DNA · HSG 2025, bài 2 · ★

![Đề DNA](de-goc/DNA.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Xâu nén dạng `3A1C2A…` (số lần + nucleotide), giải nén rồi in mạch bổ sung (A↔T, G↔C).
**Hướng giải:** duyệt, gom chữ số thành số `cnt`, gặp chữ cái thì `append(cnt, bù)`.

**Code:** [DNA.cpp](loi-giai/DNA/DNA.cpp) (code trong sách)

</details>

### 3.2. MM1 – Mật mã · HSG 2023, bài 2 · ★

![Đề MM1](de-goc/MM1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm số các số nguyên **phân biệt** xuất hiện trong xâu gồm chữ số và chữ thường.
**Hướng giải:** tách số (chuyển thành số để bỏ số 0 đầu), cho vào `set`.

**Code:** [MM1.cpp](loi-giai/MM1/MM1.cpp) (code trong sách)

</details>

### 3.3. ARN – Chuỗi ARN · HSG 2022, bài 2 · ★

![Đề ARN](de-goc/ARN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Cắt được tối đa bao nhiêu đoạn X từ S (không chồng nhau)?
**Hướng giải:** tham lam: tìm lần xuất hiện đầu tiên, cắt, tìm tiếp từ sau đoạn vừa cắt (`s.find(x, p + |x|)`).

**Code:** [ARN.cpp](loi-giai/ARN/ARN.cpp) (code trong sách)

</details>

### 3.4. BDXKT – Biến đổi xâu ký tự · HSG 2017, bài 3 · ★★

![Đề BDXKT](de-goc/BDXKT.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

n xâu cùng độ dài, phép (i, j, k) đổi chỗ ký tự thứ k của xâu i và j; số phép ít nhất để có xâu mẫu s.
**Hướng giải:** thử từng xâu i làm đích: mỗi vị trí sai cần đúng 1 phép với một xâu j có ký tự đúng ở cột đó; không có ⇒ i không dùng được. Lấy min, không có ⇒ −1. Lời giải: [Phần 1 – Bài 5](../phan-1-kien-thuc/cpp/05-xau-ky-tu.md).

**Code:** [BDXKT.cpp](loi-giai/BDXKT/BDXKT.cpp) (code trong sách)

</details>

### 3.5. SNTLN – Số nguyên tố lớn nhất · HSG 2020, bài 3 · ★

![Đề SNTLN](de-goc/SNTLN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tìm số nguyên tố lớn nhất (< 10^5) tạo bởi một xâu con liên tiếp trong T.
**Hướng giải:** sàng tới 10^5; với mỗi vị trí, ghép tối đa 5 chữ số liên tiếp, kiểm tra.

**Code:** [SNTLN.cpp](loi-giai/SNTLN/SNTLN.cpp) (code trong sách)

</details>

### 3.6. TIMXAU – Tìm xâu · HSG 2016, bài 3 · ★★

![Đề TIMXAU](de-goc/TIMXAU.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Biết x (một phép quay vòng của s) và vị trí k của s trong danh sách các phép quay vòng phân biệt đã sắp xếp; tìm s.
**Hướng giải:** tập các phép quay của x trùng với tập các phép quay của s ⇒ sinh n phép quay của x, sort, bỏ trùng, lấy phần tử thứ k (k > m ⇒ −1). Code: [Phần 1 – Bài 5, mục 6](../phan-1-kien-thuc/cpp/05-xau-ky-tu.md).

</details>

### 3.7. XCLN – Xâu chung lớn nhất · HSG 2018, bài 3 · ★★

![Đề XCLN](de-goc/XCLN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tìm xâu con chung **liên tiếp** toàn chữ số của X, Y (≤ 1000) có giá trị số lớn nhất.
**Hướng giải:** f[i][j] = độ dài đoạn chung toàn chữ số kết thúc tại (i, j). Đoạn càng dài giá trị càng lớn ⇒ chỉ xét đoạn **không kéo dài thêm được**; so sánh giá trị: bỏ số 0 đầu, so độ dài, rồi so từ điển.

**Code:** [XCLN.cpp](loi-giai/XCLN/XCLN.cpp) (code trong sách) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 3.8. CX – Chọn xâu · HSG 2019, bài 3 · ★★

![Đề CX](de-goc/CX.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Xâu con chung (không cần liên tiếp) của S1, S2 có thứ tự từ điển lớn nhất.
**Hướng giải:** tham lam: lặp chọn ký tự lớn nhất còn xuất hiện ở cả hai phần còn lại, lấy vị trí **sớm nhất** ở mỗi xâu.

**Code:** [CX.cpp](loi-giai/CX/CX.cpp) (code trong sách)

</details>

### 3.9. DELROW – Xóa dòng · HSG 2021, bài 3 · ★★★

![Đề DELROW](de-goc/DELROW.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng N×M chữ cái, các cột (đọc từ trên xuống) đôi một khác nhau. Xóa nhiều dòng đầu nhất mà các cột vẫn khác nhau (N, M ≤ 5000).
**Hướng giải:** tính đơn điệu: xóa càng nhiều càng khó ⇒ có thể chặt nhị phân số dòng giữ lại, kiểm tra các xâu cột (hậu tố) đôi một khác nhau bằng **hash** + sort. Cách O(N·M): duyệt các dòng **từ dưới lên**, duy trì "lớp tương đương" của các cột (cặp (lớp cũ, ký tự mới) → lớp mới); dừng khi mọi cột thuộc lớp riêng. Subtask N, M ≤ 100: thử từng số dòng xóa, so sánh mọi cặp cột.

**Code:** [DELROW.cpp](loi-giai/DELROW/DELROW.cpp) (code trong sách) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 3.10. KHOANGCACH – Khoảng cách · HSG 2026, bài 3 · ★★

![Đề KHOANGCACH](de-goc/KHOANGCACH.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Khoảng cách của xâu = khoảng cách vòng tròn lớn nhất giữa hai ký tự của nó; Q truy vấn xâu con [L, R].
**Hướng giải:** mảng đếm tiền tố `cnt[i][c]` cho 26 chữ cái; mỗi truy vấn lấy các chữ có mặt rồi thử mọi cặp (≤ 26²).

**Code:** [KHOANGCACH.cpp](loi-giai/KHOANGCACH/KHOANGCACH.cpp) (code trong sách)

</details>
