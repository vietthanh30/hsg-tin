# HSG ADAS – 6 bài mảng một chiều

Đề gốc (ảnh) đọc/ghi file `.INP/.OUT`; dưới đây giữ nguyên yêu cầu, bổ sung chỗ đề còn thiếu (giới hạn, cách chọn khi có nhiều đáp án, ví dụ). Lời giải C++ và Python ở [`loi-giai/`](loi-giai/), mỗi bài 10–12 test sinh bằng [`loi-giai/sinh_test.py`](loi-giai/sinh_test.py) (đáp án tính bằng vét cạn độc lập rồi đối chiếu với cả hai lời giải).

Trên HSG Judge: bài `nguyento`, `phanbiet`, `daytang`, `daycon`, `doancon`, `doanchia`, nhóm **HSG ADAS**, do giáo viên `gv_linhtl` (Trần Thị Linh) tạo. Trên hệ thống mọi bài **đọc từ bàn phím, ghi ra màn hình**, giới hạn 1 giây (Python 3 giây), 256 MB, 100 điểm, có điểm từng test.

Nạp lại (sau khi sửa đề/test): dựng gói `bai.json` + `tests/<MA>/` + `loigiai/` rồi chạy trên máy chủ [`hsg-judge/vnoj/nap-bai/nap_bai_gv.py`](../../hsg-judge/vnoj/nap-bai/nap_bai_gv.py) `<gói> gv_linhtl` – tạo bài như trên web (giáo viên là người quản lý bài, bộ test tải qua *Sửa dữ liệu test*), giáo viên sửa tiếp được trên web; nộp thử lời giải mẫu bằng tài khoản giáo viên. Lần nạp 12/12/2026: 10/10 lời giải (C++ và Python) AC; DOANCHIA nạp 15/12/2026: 2/2 AC.

| Bài | Mã | Tên bài | Kiến thức |
|---|---|---|---|
| 1 | NGUYENTO | Đếm số nguyên tố | Sàng Eratosthenes |
| 2 | PHANBIET | Phân biệt | Đánh dấu giá trị đã gặp |
| 3 | DAYTANG | Dãy tăng | Dãy con liên tục, đếm độ dài |
| 4 | DAYCON | Đoạn con dài nhất | Dãy con liên tục, đếm độ dài |
| 5 | DOANCON | Đoạn con | Hai con trỏ |
| 6 | DOANCHIA | Đoạn con chia hết | Tổng tiền tố, đếm số dư |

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
