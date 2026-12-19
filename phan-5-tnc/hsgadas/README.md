# HSG ADAS – 35 bài

File này gồm bài 1–11. **Bài 12–35** (24 bài ôn thi HSG 9 theo 7 chủ đề: đếm tần suất, cộng dồn, mảng hiệu, cửa sổ trượt, sắp xếp, tìm kiếm nhị phân, hai con trỏ) ở [bai-tap-hsg-9.md](bai-tap-hsg-9.md).

Bài 1–6 về mảng một chiều (đề gốc là ảnh), bài 7–11 lấy từ file *Đề luyện.docx*. Đề gốc đọc/ghi file `.INP/.OUT`; dưới đây giữ nguyên yêu cầu, bổ sung chỗ đề còn thiếu (giới hạn, cách chọn khi có nhiều đáp án, ví dụ). Lời giải C++ và Python ở [`loi-giai/`](loi-giai/), mỗi bài 10–12 test sinh bằng [`loi-giai/sinh_test.py`](loi-giai/sinh_test.py) (đáp án tính bằng vét cạn độc lập rồi đối chiếu với cả hai lời giải).

Trên HSG Judge: bài `nguyento`, `phanbiet`, `daytang`, `daycon`, `doancon`, `doanchia`, `sohoc`, `mistake`, `bhk`, `chiaqua`, `humberger`, nhóm **HSG ADAS**, do giáo viên `gv_linhtl` (Trần Thị Linh) tạo. Trên hệ thống mọi bài **đọc từ bàn phím, ghi ra màn hình**, giới hạn 1 giây (Python 3 giây), 256 MB, 100 điểm, có điểm từng test.

Nạp lại (sau khi sửa đề/test): dựng gói `bai.json` + `tests/<MA>/` + `loigiai/` rồi chạy trên máy chủ [`hsg-judge/vnoj/nap-bai/nap_bai_gv.py`](../../hsg-judge/vnoj/nap-bai/nap_bai_gv.py) `<gói> gv_linhtl` – tạo bài như trên web (giáo viên là người quản lý bài, bộ test tải qua *Sửa dữ liệu test*), giáo viên sửa tiếp được trên web; nộp thử lời giải mẫu bằng tài khoản giáo viên. Lần nạp 12/12/2026: 10/10 lời giải (C++ và Python) AC; DOANCHIA nạp 15/12/2026: 2/2 AC; bài 7–11 nạp 17/12/2026: 10/10 AC; bài 12–35 nạp 19/12/2026: 48/48 AC.

| Bài | Mã | Tên bài | Kiến thức |
|---|---|---|---|
| 1 | NGUYENTO | Đếm số nguyên tố | Sàng Eratosthenes |
| 2 | PHANBIET | Phân biệt | Đánh dấu giá trị đã gặp |
| 3 | DAYTANG | Dãy tăng | Dãy con liên tục, đếm độ dài |
| 4 | DAYCON | Đoạn con dài nhất | Dãy con liên tục, đếm độ dài |
| 5 | DOANCON | Đoạn con | Hai con trỏ |
| 6 | DOANCHIA | Đoạn con chia hết | Tổng tiền tố, đếm số dư |
| 7 | SOHOC | Số đặc biệt | Số chính phương, số nguyên tố |
| 8 | MISTAKE | Nhầm lẫn | Xâu, thay chữ số |
| 9 | BHK | Số bảy hai không | Sinh số theo tập chữ số |
| 10 | CHIAQUA | Tặng quà | Quy hoạch động (balo) |
| 11 | HUMBERGER | Làm bánh | Chặt nhị phân đáp án |

---

## Bài 1. NGUYENTO – Đếm số nguyên tố

Cho dãy số nguyên gồm N phần tử A<sub>i</sub> (0 < N < 10³, 0 < A<sub>i</sub> < 10⁶). Viết chương trình đếm xem trong dãy số đã cho có bao nhiêu phần tử là số nguyên tố?

**Input** (file gốc `NGUYENTO.INP`)
- Dòng đầu tiên ghi số N.
- Dòng thứ hai ghi N số nguyên, các số cách nhau một khoảng trắng.

**Output** (file gốc `NGUYENTO.OUT`): Dòng đầu tiên ghi kết quả đếm được.

**Ví dụ:**

| Input | Output |
|---|---|
| 2<br>2 4 | 1 |
| 5<br>7 13 27 13 29 | 4 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Số 13 xuất hiện hai lần thì đếm hai lần. Số 1 không phải số nguyên tố.
- Thử chia đến √x: mỗi số tối đa 1000 phép chia, cả dãy 10⁶ phép – đủ nhanh.
- Cách tốt hơn: sàng Eratosthenes đến 10⁶ một lần, sau đó kiểm tra mỗi số trong O(1).

→ [Lời giải C++](loi-giai/NGUYENTO/NGUYENTO.cpp) · [Lời giải Python](loi-giai/NGUYENTO/NGUYENTO.py)

</details>

---

## Bài 2. PHANBIET – Phân biệt

Cho dãy số A[n] với n < 100 gồm các hạng tử A[i] là các số nguyên (0 < A[i] < 10000). Viết chương trình tìm các phần tử phân biệt (các phần tử phân biệt là phần tử đôi một khác nhau) trong dãy số trên và in ra các số vừa tìm được với thứ tự không thay đổi.

**Input** (file gốc `PHANBIET.INP`)
- Dòng 1: Ghi số n.
- Dòng 2: Ghi các phần tử của dãy số, mỗi số viết cách nhau ít nhất một khoảng trắng.

**Output** (file gốc `PHANBIET.OUT`)
- Dòng 1: In ra số phần tử phân biệt của dãy số.
- Dòng 2: In ra các phần tử phân biệt tìm được (mỗi giá trị in một lần, theo thứ tự xuất hiện đầu tiên).

**Ví dụ:**

| Input | Output |
|---|---|
| 8<br>7 12 4 9 8 12 9 15 | 6<br>7 12 4 9 8 15 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Ví dụ cho thấy: mỗi giá trị giữ lại **lần xuất hiện đầu tiên**, bỏ các lần lặp sau.
- Mảng đánh dấu `da[x]` (x < 10000): gặp x chưa đánh dấu thì in và đánh dấu. Python dùng `set`.

→ [Lời giải C++](loi-giai/PHANBIET/PHANBIET.cpp) · [Lời giải Python](loi-giai/PHANBIET/PHANBIET.py)

</details>

---

## Bài 3. DAYTANG – Dãy tăng

Cho dãy số C[n] với n < 100 gồm các hạng tử C[i] là các số nguyên có giá trị trong khoảng −10000 < C[i] < 10000. Viết chương trình in ra dãy con liên tục tăng dài nhất theo chiều từ trái sang phải của mảng C (nếu tìm được nhiều dãy con thì lấy dãy con cuối cùng).

*Bổ sung:* "tăng" là tăng ngặt (phần tử sau lớn hơn hẳn phần tử trước).

**Input** (file gốc `DAYTANG.INP`)
- Dòng 1: Ghi số n.
- Dòng 2: Ghi các phần tử của dãy số, mỗi số viết cách nhau ít nhất một khoảng trắng.

**Output** (file gốc `DAYTANG.OUT`)
- Dòng 1: In ra số phần tử của dãy con tìm được.
- Dòng 2: In ra các phần tử của dãy con tìm được, mỗi số viết cách nhau ít nhất một khoảng trắng.

**Ví dụ** (đề gốc không có, bổ sung):

| Input | Output | Giải thích |
|---|---|---|
| 8<br>1 2 3 1 2 3 4 0 | 4<br>1 2 3 4 | |
| 6<br>1 2 1 2 1 2 | 2<br>1 2 | Ba dãy dài 2, lấy dãy cuối (vị trí 5–6) |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Gọi `len` là độ dài dãy tăng liên tục **kết thúc tại i**: nếu `C[i] > C[i-1]` thì `len` tăng 1, ngược lại đặt lại `len = 1`.
- Lưu độ dài lớn nhất `best` và vị trí cuối `cuoi`. **Bẫy:** cập nhật khi `len >= best` (không phải `>`) để lấy dãy **cuối cùng**.
- Dãy cần in là `C[cuoi - best + 1 .. cuoi]`.

→ [Lời giải C++](loi-giai/DAYTANG/DAYTANG.cpp) · [Lời giải Python](loi-giai/DAYTANG/DAYTANG.py)

</details>

---

## Bài 4. DAYCON – Đoạn con dài nhất

Cho dãy N số nguyên (0 < N ≤ 10⁵) và số nguyên dương K.

**Yêu cầu:** Hãy tìm đoạn con dài nhất các phần tử liên tiếp nhau cùng chia hết cho K.

**Input** (file gốc `DAYCON.INP`)
- Dòng thứ nhất ghi 2 số nguyên N và K cách nhau một dấu cách (K ≤ 10⁹).
- Dòng thứ hai ghi N số nguyên dương a<sub>i</sub> (a<sub>i</sub> ≤ 10⁹, i ≤ N), mỗi số cách nhau một dấu cách.

**Output** (file gốc `DAYCON.OUT`): một số nguyên duy nhất là độ dài của đoạn con tìm được (in 0 nếu không có phần tử nào chia hết cho K).

**Ví dụ:**

| Input | Output |
|---|---|
| 4 6<br>6 14 6 24 | 2 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Cùng ý tưởng bài DAYTANG: `len` = số phần tử liên tiếp chia hết cho K kết thúc tại vị trí đang xét; gặp số không chia hết thì `len = 0`. Đáp án là `len` lớn nhất.
- O(N), không cần lưu mảng.

→ [Lời giải C++](loi-giai/DAYCON/DAYCON.cpp) · [Lời giải Python](loi-giai/DAYCON/DAYCON.py)

</details>

---

## Bài 5. DOANCON – Đoạn con

Cho dãy A gồm N số nguyên dương (0 < N ≤ 10³). Một đoạn con của dãy A, kí hiệu A[i..j] là dãy gồm các phần tử đứng liên tiếp nhau trong dãy A, tính cả phần tử A<sub>i</sub> đến phần tử A<sub>j</sub> (1 ≤ i ≤ j ≤ N). Hãy tìm đoạn con dài nhất gồm các phần tử đôi một khác nhau.

*Bổ sung:* đề gốc in "N ≤ 103", hiểu là N ≤ 10³; A<sub>i</sub> ≤ 10⁹. Nếu có nhiều đoạn dài nhất, in đoạn có chỉ số đầu nhỏ nhất.

**Input** (file gốc `DOANCON.INP`)
- Dòng đầu tiên chứa số N.
- Dòng thứ hai chứa N số nguyên dương, các số cách nhau một khoảng trắng.

**Output** (file gốc `DOANCON.OUT`)
- Dòng đầu tiên ghi chỉ số đầu tiên của đoạn dài nhất tìm được trong dãy A.
- Dòng thứ hai ghi số phần tử của đoạn dài nhất tìm được.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10<br>5 2 4 1 5 3 2 7 6 9 | 3<br>8 | Tính từ phần tử thứ 3 có 8 số đôi một khác nhau là: 4 1 5 3 2 7 6 9 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Vét cạn: với mỗi i, kéo dài j tới khi gặp số đã có trong đoạn – O(N²), đủ với N ≤ 10³.
- Hai con trỏ (O(N log N)): giữ đoạn [l, r] không có số lặp; `vt[x]` là vị trí gần nhất của x. Thêm `A[r]`: nếu `vt[A[r]] >= l` thì dời `l = vt[A[r]] + 1`.
- Chỉ số đánh từ 1. Cập nhật khi độ dài **lớn hơn hẳn** để giữ đoạn đầu tiên.

→ [Lời giải C++](loi-giai/DOANCON/DOANCON.cpp) · [Lời giải Python](loi-giai/DOANCON/DOANCON.py)

</details>

---

## Bài 6. DOANCHIA – Đoạn con chia hết

Nguyên lí Dirichlet cho một kết quả đẹp: trong n số nguyên bất kỳ a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> luôn tồn tại một số hoặc một vài số đứng liên tiếp có tổng chia hết cho n. Bạn An muốn biết có tất cả bao nhiêu đoạn như vậy.

**Yêu cầu:** Đếm số cặp chỉ số (i, r) với 1 ≤ i ≤ r ≤ n sao cho tổng a<sub>i</sub> + a<sub>i+1</sub> + … + a<sub>r</sub> chia hết cho n.

**Input** (file gốc `DOANCHIA.INP`)
- Dòng thứ nhất ghi số nguyên dương n (n ≤ 10⁵).
- Dòng thứ hai ghi n số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> (|a<sub>i</sub>| ≤ 10⁹), các số cách nhau ít nhất một dấu cách.

**Output** (file gốc `DOANCHIA.OUT`): Một số nguyên duy nhất là số đoạn tìm được.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>3 1 4 1 5 | 4 | Có 4 đoạn (i, r) thỏa mãn:<br>(2, 3): 1 + 4 = 5<br>(3, 4): 4 + 1 = 5<br>(3, 5): 4 + 1 + 5 = 10<br>(5, 5): 5 |
| 4<br>2 4 1 3 | 3 | Có 3 đoạn (i, r) thỏa mãn:<br>(2, 2): 4<br>(2, 4): 4 + 1 + 3 = 8<br>(3, 4): 1 + 3 = 4 |

**Ràng buộc:**
- Có 50% số test thỏa mãn n ≤ 100.
- Có 25% số test khác thỏa mãn n ≤ 1000.
- 25% số test còn lại không có ràng buộc gì thêm.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- **n ≤ 1000** – vét cạn O(n²): với mỗi i, cộng dồn s từ a<sub>i</sub> đến a<sub>r</sub>, đếm khi `s % n == 0`.
- **n ≤ 10⁵** – tổng tiền tố: đặt s<sub>0</sub> = 0, s<sub>r</sub> = a<sub>1</sub> + … + a<sub>r</sub>. Đoạn (i, r) thỏa mãn ⇔ s<sub>i−1</sub> và s<sub>r</sub> có **cùng số dư** khi chia cho n. Duyệt r, `cnt[d]` là số tổng tiền tố trước đó có số dư d: cộng `cnt[s_r mod n]` vào đáp án rồi tăng nó lên. O(n).
- **Bẫy:**
  - a<sub>i</sub> có thể âm – trong C++ `%` cho số dư âm, phải lấy `((s % n) + n) % n`.
  - Kết quả có thể tới n(n + 1)/2 ≈ 5·10⁹ (ví dụ mọi a<sub>i</sub> chia hết cho n) – dùng `long long`.

→ [Lời giải C++](loi-giai/DOANCHIA/DOANCHIA.cpp) · [Lời giải Python](loi-giai/DOANCHIA/DOANCHIA.py)

</details>

---

## Bài 7. SOHOC – Số đặc biệt

Nhân một ngày nghỉ, Sơn ngồi học toán và nghĩ ra một số có tính chất đặc biệt: số chỉ có đúng 3 ước. Ví dụ số 25 có 3 ước là 1, 5, 25.

**Yêu cầu:** Cho số tự nhiên n (n ≤ 10⁹), hãy kiểm tra n có là số đặc biệt không?

**Input** (file gốc `SOHOC.INP`): chứa số n.

**Output** (file gốc `SOHOC.OUT`): số 1 nếu n là số đặc biệt hoặc số 0 nếu n không là số đặc biệt.

**Ví dụ:**

| Input | Output |
|---|---|
| 25 | 1 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Các ước đi theo cặp (i, n/i), nên số ước lẻ chỉ khi n là số chính phương. Đúng 3 ước ⇔ n = p² với p là **số nguyên tố** (ba ước là 1, p, p²).
- Lấy p = √n, kiểm tra p² = n rồi kiểm tra p nguyên tố. p ≤ 31622 nên thử chia rất nhanh.
- **Bẫy:** n = 0, n = 1 → 0; số chính phương như 36 (9 ước) hay 16 (5 ước) không phải số đặc biệt.

→ [Lời giải C++](loi-giai/SOHOC/SOHOC.cpp) · [Lời giải Python](loi-giai/SOHOC/SOHOC.py)

</details>

---

## Bài 8. MISTAKE – Nhầm lẫn

Nam được bố mẹ tặng cho chiếc điện thoại mới, do dùng điện thoại quá nhiều nên bây giờ mắt của Nam nhìn không rõ và chỉ nhầm hai số 5 và 6, đôi khi chép nhầm 5 thành 6 và ngược lại. Ví dụ số 25 có thể ghi thành số 26. Do đó, nếu đầu bài cho 12 + 25 thì Nam có thể cho kết quả là 37 hoặc 38.

**Yêu cầu:** Cho 2 số nguyên dương a và b. Hãy xác định tổng nhỏ nhất và lớn nhất của hai số a, b mà ta có thể chờ đợi ở Nam.

**Input** (file gốc `MISTAKE.INP`): một dòng chứa 2 số nguyên dương a và b (a < 10⁹, b < 10⁹).

**Output** (file gốc `MISTAKE.OUT`): trên một dòng gồm 2 số nhỏ nhất và lớn nhất có thể nhận được.

**Ví dụ:**

| Input | Output |
|---|---|
| 12 25 | 37 38 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Tổng nhỏ nhất khi cả hai số đều nhỏ nhất: đổi **mọi** chữ số 6 thành 5. Tổng lớn nhất: đổi **mọi** chữ số 5 thành 6.
- Đọc a, b dạng xâu để thay chữ số, rồi đổi ra số và cộng.

→ [Lời giải C++](loi-giai/MISTAKE/MISTAKE.cpp) · [Lời giải Python](loi-giai/MISTAKE/MISTAKE.py)

</details>

---

## Bài 9. BHK – Số bảy hai không

Cho số nguyên dương N, hãy tìm số nguyên S thoả mãn:
- S ≥ N và S là số nhỏ nhất,
- S chia hết cho N,
- Trong hệ thập phân, S chỉ chứa các chữ số trong tập {7, 2, 0},
- S ≤ 10⁹.

**Input** (file gốc `BHK.INP`): chứa duy nhất một số nguyên dương N (N ≤ 500000).

**Output** (file gốc `BHK.OUT`): chứa một số nguyên S tìm được, hoặc là số 0 nếu không tồn tại S.

**Ví dụ:**

| Input | Output |
|---|---|
| 3 | 27 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Duyệt mọi bội của N đến 10⁹: với N nhỏ mà không có nghiệm sớm thì quá chậm.
- Làm ngược lại: có không quá 3⁹ = 19683 số gồm toàn chữ số 0, 2, 7 và có tối đa 9 chữ số. Sinh chúng **theo thứ tự tăng dần** rồi lấy số đầu tiên chia hết cho N.
- Sinh tăng dần: bắt đầu từ danh sách 2, 7; lần lượt lấy từng số x và thêm 10x, 10x + 2, 10x + 7 vào cuối danh sách.
- S không nhất thiết chứa đủ ba chữ số: N = 2 → 2.

→ [Lời giải C++](loi-giai/BHK/BHK.cpp) · [Lời giải Python](loi-giai/BHK/BHK.py)

</details>

---

## Bài 10. CHIAQUA – Tặng quà

Jame có N món quà, món quà thứ i có giá trị là A<sub>i</sub>. Jame muốn tặng N món quà này cho hai bạn sao cho độ chênh lệch giữa tổng giá trị các món quà mà mỗi bạn nhận được là nhỏ nhất.

**Yêu cầu:** Tìm độ chênh lệch nhỏ nhất giữa tổng giá trị các món quà mà mỗi bạn nhận được.

**Input** (file gốc `GIFT.INP`)
- Dòng 1: Chứa số nguyên dương N là số món quà (N ≥ 2).
- Dòng 2: Chứa N số nguyên dương A<sub>i</sub> là giá trị của món quà thứ i.

**Output** (file gốc `GIFT.OUT`): độ chênh lệch nhỏ nhất giữa tổng giá trị các món quà mà mỗi bạn nhận được.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 7<br>6 25 41 10 35 27 16 | 4 | Một cách chia: 6 + 10 + 25 + 41 = 82 và 16 + 27 + 35 = 78 |

**Ràng buộc:**
- Các test tương ứng với 50% số điểm có N ≤ 10², A<sub>i</sub> ≤ 10³.
- Các test tương ứng với 50% số điểm có N ≤ 10⁴, A<sub>i</sub> ≤ 10⁵.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

*Đề gốc đặt mã GIFT; đổi thành CHIAQUA vì mã GIFT và TANGQUA đã dùng cho bài khác.*

Gọi S là tổng mọi món quà, c = ⌊S/2⌋. Cần tìm tổng w ≤ c lớn nhất chọn được; đáp án là S − 2w.

- **Subtask 1 — 50%, balo.** `d[w]` = chọn được tổng w hay không; với mỗi món a, duyệt w từ c xuống a: `d[w] |= d[w - a]`. Độ phức tạp O(N·S) với S ≤ 10⁵.
- **Subtask 2 — 50%, balo quanh mốc c.** S tới 10⁹ nên không thể xét mọi tổng. Nhận xét: bắt đầu từ một cách chia gần đều, mọi cách chia khác đều tới được bằng cách **thêm một món khi tổng ≤ c, bớt một món khi tổng > c**. Như vậy tổng không bao giờ ra khỏi đoạn (c − m, c + m] với m = max A<sub>i</sub>, chỉ cần 2m ô nhớ.
  - Cách chia ban đầu: sắp giảm dần rồi chia xen kẽ, bạn thứ nhất nhận dãy p, bạn thứ hai nhận dãy q.
  - `f[w]` = số k lớn nhất sao cho đạt được tổng w mà các món p[0..k−1] **chưa bị bớt** (bớt theo thứ tự từ phải sang trái nên không bớt trùng). Lần lượt xét từng món x của q: thêm x vào các tổng ≤ c, rồi bớt dần các món của p khỏi các tổng > c.
  - `da[w]` ghi các món đã thử bớt từ tổng w ở lượt trước để không thử lại, nhờ đó tổng số bước là O(N·m). Dừng ngay khi đạt đúng c.
- **Bẫy:** tham lam (đưa món lớn nhất còn lại cho bạn đang ít hơn) sai, ví dụ `3 3 2 2 2`: tham lam cho 2, đáp án đúng là 0 (3 + 3 = 2 + 2 + 2).
- Bản Python qua hết bộ test, nhưng với dữ liệu xấu nhất (N ≈ 10⁴, mọi A<sub>i</sub> gần 10⁵) có thể chạy quá 3 giây; bản C++ thì không.

→ [Lời giải C++](loi-giai/CHIAQUA/CHIAQUA.cpp) · [Lời giải Python](loi-giai/CHIAQUA/CHIAQUA.py)

</details>

---

## Bài 11. HUMBERGER – Làm bánh

Nhân dịp con trai đạt kết quả cao trong kì thi học sinh giỏi, ông Jasson đã nghĩ ra món quà đặc biệt tặng con trai. Đó là chiếc bánh do chính tay ông tự làm, thành phần của bánh là bánh mì (B), xúc xích (X) và pho mát (P) tạo thành từng lớp. Các lớp bánh đi từ dưới lên trên, ví dụ như công thức "BXPBX" là miếng bánh gồm bánh mì, xúc xích, pho mát, bánh mì và xúc xích. Ông Jasson đang có m miếng bánh mì, n miếng xúc xích và k miếng pho mát. Giá mua thêm mỗi thành phần như sau: mỗi miếng bánh mì là t<sub>1</sub> đồng, mỗi miếng xúc xích là t<sub>2</sub> đồng và mỗi miếng pho mát là t<sub>3</sub> đồng.

**Yêu cầu:** Hãy xác định số bánh ông có thể làm được nhiều nhất với chi phí mua thêm các thành phần không quá r đồng.

**Input** (file gốc `HUMBERGER.INP`): gồm nhiều bộ dữ liệu, mỗi bộ dữ liệu cho trên một nhóm 4 dòng:
- Dòng 1: Chứa một xâu (độ dài lớn hơn 0 và không quá 100) chỉ chứa các ký tự 'B', 'X', 'P' thể hiện công thức làm một chiếc bánh của Jasson.
- Dòng 2: Chứa ba số tự nhiên m, n, k.
- Dòng 3: Chứa ba số nguyên dương t<sub>1</sub>, t<sub>2</sub>, t<sub>3</sub>.
- Dòng 4: Chứa 1 số nguyên dương r.

*Bổ sung:* đề gốc ghi số bộ dữ liệu không quá 10⁷ (file vào sẽ lên tới hàng trăm MB); trên hệ thống mỗi test có không quá 1000 bộ. Đề không cho trước số bộ, cần đọc đến hết dữ liệu.

**Output** (file gốc `HUMBERGER.OUT`): tương ứng với mỗi bộ dữ liệu là số lượng bánh tối đa ông có thể làm được, mỗi kết quả trên một dòng.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| BBBXXP<br>6 4 1<br>1 2 3<br>4<br>BBP<br>1 10 1<br>1 10 1<br>21 | 2<br>7 | Bộ thứ nhất: có 4 đồng sẽ mua 1 miếng pho mát hết 3 đồng. Tổng cộng có 6 miếng bánh mì, 4 miếng xúc xích và 2 miếng pho mát nên làm được 2 chiếc bánh. |

**Ràng buộc:**
- Các test tương ứng với 50% số điểm có m, n, k, t<sub>1</sub>, t<sub>2</sub>, t<sub>3</sub> ≤ 10³; r ≤ 10¹².
- Các test tương ứng với 50% số điểm có m, n, k, t<sub>1</sub>, t<sub>2</sub>, t<sub>3</sub> ≤ 10⁹; r ≤ 10¹².

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Đếm số chữ B, X, P trong công thức. Muốn làm x chiếc bánh thì loại i phải mua thêm max(0, can<sub>i</sub>·x − co<sub>i</sub>) miếng.
- Làm được x chiếc thì cũng làm được ít hơn → **chặt nhị phân** x. Cận trên: công thức chỉ có "B", m = 10⁹, giá 1 đồng, r = 10¹² cho đáp án 1 001 000 000 000, nên lấy cận 2·10¹².
- **Bẫy:**
  - Tiền mua có thể tới 100·2·10¹²·10⁹ = 2·10²³, tràn `long long`. So sánh `mua > tien / gia` thay cho `mua * gia > tien`.
  - Loại không có trong công thức thì không cần mua dù đang có 0 miếng.
  - Đọc đến hết file: C++ `while (cin >> s)`, Python đọc tất cả bằng `sys.stdin.read().split()`.

→ [Lời giải C++](loi-giai/HUMBERGER/HUMBERGER.cpp) · [Lời giải Python](loi-giai/HUMBERGER/HUMBERGER.py)

</details>
