# Dạng 10. Số lớn – tràn số (2 bài)

**Vị trí:** bài 1. **Dấu hiệu:** giới hạn tới 10^18 có **phép nhân**, giai thừa, lũy thừa với kết quả rất lớn.
**Lý thuyết:** [Chương 2](../phan-2-thuat-toan/02-xu-ly-so-lon.md), [Phần 1 – Bài 2](../phan-1-kien-thuc/02-kieu-du-lieu-va-tran-so.md).

---

### MAXPRO1 – Tích lớn nhất · HSG 2021, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề MAXPRO1](de-goc/MAXPRO1.png)

</details>

Tích lớn nhất của 2 trong 3 số (|·| ≤ 10^18), in phần dư cho M (≤ 10^18).
**Hướng giải:** tích tới 10^36 ⇒ `__int128` để so sánh và lấy dư; số âm phải đưa phần dư về [0, M). Subtask 70% (≤ 10^9): `long long` đủ cho tích nhưng vẫn phải xử lý dư âm. → [Lời giải](loi-giai/MAXPRO1/MAXPRO1.cpp)

### KCSD – Tìm k chữ số đầu · HSG 2020, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề KCSD](de-goc/KCSD.png)

</details>

k (≤ 18) chữ số đầu của n! với n ≤ 1000.
**Hướng giải:** nhân số lớn (mảng chữ số) với số nhỏ, n lần; 1000! có 2568 chữ số. (Cách khác: dùng `long double` giữ ~18 chữ số đầu — dễ sai số, không khuyến khích.) → [Lời giải](loi-giai/KCSD/KCSD.cpp)
