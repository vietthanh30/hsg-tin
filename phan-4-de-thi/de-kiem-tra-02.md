# HSG9 – Đề kiểm tra số 2

**Thời gian làm bài: 150 phút** · [Bản PDF gốc](de-goc/de-kiem-tra-02.pdf)

| Bài | Tên bài | File CT | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | Tìm ước chung lớn nhất | CDIV.* | CDIV.INP | CDIV.OUT | 6 |
| 2 | Đố vui tin học | GIFT.* | GIFT.INP | GIFT.OUT | 6 |
| 3 | Trò chơi | GAME.* | GAME.INP | GAME.OUT | 8 |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng.*

---

## Bài 1. CDIV – Tìm ước chung lớn nhất

Cho một mảng A gồm N số nguyên dương: a₁, a₂, …, a_N.

**Yêu cầu:** Hãy tìm hai số nguyên trong mảng A sao cho ước chung lớn nhất của 2 số đó là lớn nhất.

**Input (CDIV.INP):**
- Dòng đầu tiên chứa số nguyên N (2 ≤ N ≤ 2·10⁵).
- Dòng thứ hai chứa N số nguyên aᵢ, mỗi số cách nhau một ký tự trắng (1 ≤ aᵢ ≤ 10⁶).

**Output (CDIV.OUT):** Ghi một số nguyên duy nhất là ước chung lớn nhất tìm được.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>12 5 6 4 7 10 | 6 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- **Subtask nhỏ (N ≤ 5000):** thử mọi cặp, `__gcd(a[i], a[j])` — O(N² log). Với N = 2·10⁵ là 2·10¹⁰ cặp: quá thời gian.
- **Đủ điểm – đếm theo ước:** "ƯCLN của một cặp ≥ d" ⇔ có ít nhất 2 phần tử chia hết cho d. Đếm `cnt[v]` = số lần v xuất hiện; duyệt d từ 10⁶ xuống 1, đếm số phần tử là bội của d bằng cách cộng `cnt[d] + cnt[2d] + cnt[3d] + …`; d **đầu tiên** đạt ≥ 2 là đáp án. Tổng số bước M/1 + M/2 + … + M/M ≈ M·ln M ≈ 1,4·10⁷ (như sàng Eratosthenes).
- **Bẫy:** hai số **bằng nhau** (ví dụ `7 7` → 7) — dùng mảng đếm chứ không đánh dấu có/không; mảng toàn số nguyên tố khác nhau → đáp án 1.
- Kỹ thuật: [Chương IV – mảng đếm](../phan-2-thuat-toan/cpp/04-mang-dem-map.md), [Chương VII – số học](../phan-2-thuat-toan/cpp/07-so-hoc.md).

→ [Lời giải C++](loi-giai/CDIV/CDIV.cpp) · [Lời giải Python](loi-giai/CDIV/CDIV.py)

</details>

---

## Bài 2. GIFT – Đố vui tin học

Để tổng kết phát thưởng cho cuộc thi Đố vui tin học, Ban tổ chức có N phần quà được đánh thứ tự từ 1 tới N, phần quà thứ i có giá trị là aᵢ. Ban tổ chức yêu cầu học sinh chọn các phần quà theo quy tắc sau:
- Phần quà chọn sau phải có số thứ tự lớn hơn phần quà chọn trước đó.
- Phần quà chọn sau phải có giá trị lớn hơn phần quà chọn trước đó ít nhất K giá trị.

**Yêu cầu:** Hãy giúp các bạn học sinh lựa chọn theo quy tắc Ban tổ chức đặt ra sao cho số lượng phần quà được chọn là nhiều nhất.

**Input (GIFT.INP):**
- Dòng đầu chứa 2 số nguyên dương N và K cách nhau một ký tự trắng (N ≤ 10⁴; K ≤ 10³).
- N dòng tiếp theo, dòng thứ i chứa số nguyên dương aᵢ (aᵢ ≤ 10⁶) là giá trị của phần quà thứ i.

**Output (GIFT.OUT):** Ghi một dòng duy nhất là số lượng phần quà nhiều nhất thỏa mãn yêu cầu.

**Ví dụ:**

| Input | Output |
|---|---|
| 5 2<br>4<br>5<br>6<br>4<br>8 | 3 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Đây là **dãy con tăng dài nhất (LIS)** với điều kiện chặt hơn: a_j − a_i ≥ K. Ví dụ chọn 4 → 6 → 8.
- **QHĐ O(N²):** `f[i]` = số quà nhiều nhất của cách chọn kết thúc ở quà i; `f[i] = 1 + max{ f[j] : j < i, a[j] + K ≤ a[i] }`. Đáp án `max f[i]`. N = 10⁴ ⇒ 5·10⁷ phép so sánh: C++ chạy kịp, **Python thì không**.
- **O(N log V):** lưu `best[v]` = max f của các quà giá trị v đã xét; câu hỏi là max trên đoạn giá trị [1, a[i] − K] → cây Fenwick (BIT) lấy max theo tiền tố. Lời giải mẫu dùng cách này.
- **Bẫy:** đọc a[i] **mỗi số một dòng**; a[i] − K ≤ 0 thì không có quà nào đứng trước được.
- Kỹ thuật: [Chương X – QHĐ (dãy con tăng)](../phan-2-thuat-toan/cpp/10-quy-hoach-dong.md), [Chương XIV – Fenwick](../phan-2-thuat-toan/cpp/14-ctdl-nang-cao.md).

→ [Lời giải C++](loi-giai/GIFT/GIFT.cpp) · [Lời giải Python](loi-giai/GIFT/GIFT.py)

</details>

---

## Bài 3. GAME – Trò chơi

Nhân kỷ niệm ngày thành lập Đoàn, cô Tổng phụ trách tổ chức 1 trò chơi có thưởng cho các bạn lớp 9 như sau: có N ô vuông được vẽ thẳng hàng trên sân trường, các ô vuông được đánh số từ 1, 2, …, N. Mỗi ô vuông i (1 ≤ i ≤ N) có giá trị năng lượng là hᵢ. Một bạn học sinh đang ở ô vuông thứ i có thể nhảy tới ô vuông tiếp theo theo các cách:
- Nếu bạn ở ô vuông thứ i thì bạn có thể nhảy đến ô vuông thứ i + 1, i + 2, …, i + K.
- Chi phí năng lượng của bạn tiêu hao cho 1 lần nhảy là |h_j − h_i| với j là ô vuông đích mà bạn nhảy tới.

Bạn học sinh nào di chuyển từ ô số 1 đến ô số N với chi phí năng lượng thấp nhất sẽ được cô thưởng 1 phần quà.

**Yêu cầu:** Hãy tìm chi phí thấp nhất để giúp các bạn học sinh nhảy từ ô vuông số 1 đến ô vuông thứ N.

**Input (GAME.INP):**
- Dòng đầu ghi 2 số N và K cách nhau một ký tự trắng: N là số ô vuông (2 ≤ N ≤ 10⁵), K là số ô vuông tối đa bạn học sinh có thể nhảy qua (1 ≤ K ≤ 100).
- Dòng thứ hai chứa N giá trị hᵢ (1 ≤ hᵢ ≤ 10⁴), mỗi số cách nhau một ký tự trắng, là năng lượng của ô vuông thứ i tương ứng.

*Lưu ý: các giá trị là số nguyên.*

**Output (GAME.OUT):** Ghi một số là tổng chi phí phát sinh tối thiểu.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5 3<br>10 25 35 40 20 | 20 | Cách nhảy của bạn học sinh sẽ là 1 → 2 → 5. Tổng chi phí phát sinh sẽ là \|25 − 10\| + \|20 − 25\| = 20. |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Bài QHĐ kinh điển "ếch nhảy" (Frog 2 – AtCoder DP Contest).
- `f[i]` = chi phí nhỏ nhất để đứng ở ô i; `f[1] = 0`; `f[i] = min{ f[j] + |h[i] − h[j]| : max(1, i−K) ≤ j < i }`. Đáp án `f[N]`.
- Độ phức tạp O(N·K) = 10⁷ — đủ nhanh cả với Python nếu vòng trong viết bằng `min(...)` trên generator (~1 giây).
- **Bẫy:** tham lam "luôn nhảy tới ô có |chênh lệch| nhỏ nhất" là **sai**; nhớ chặn j ≥ 1 khi i ≤ K. Đáp án tối đa (N−1)·10⁴ ≈ 10⁹ — vừa `int` nhưng sát, dùng `long long` cho an toàn.
- Kỹ thuật: [Chương X – QHĐ](../phan-2-thuat-toan/cpp/10-quy-hoach-dong.md).

→ [Lời giải C++](loi-giai/GAME/GAME.cpp) · [Lời giải Python](loi-giai/GAME/GAME.py)

</details>

— HẾT —
