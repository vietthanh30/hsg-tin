# HSG ADAS – Bài tập ôn thi HSG Tin học 9 (bài 12–35)

24 bài theo 7 chủ đề, lấy từ file *Bai_tap_HSG_9.docx*, đánh số tiếp theo 11 bài trong [README.md](README.md). Đề gốc đọc/ghi file `.INP/.OUT`; dưới đây giữ nguyên yêu cầu, chỗ sửa hoặc thêm đều ghi *Bổ sung* hoặc nói rõ lý do. Lời giải C++ và Python ở [`loi-giai/`](loi-giai/), mỗi bài 10 test sinh bằng [`loi-giai/sinh_test_hsg9.py`](loi-giai/sinh_test_hsg9.py), chia đúng tỉ lệ ràng buộc của đề.

Trên HSG Judge: nhóm **HSG ADAS**, giáo viên `gv_linhtl` (Trần Thị Linh); **đọc từ bàn phím, ghi ra màn hình**, giới hạn 1 giây (Python 3 giây), 256 MB, 100 điểm, có điểm từng test. Nạp lại: như hướng dẫn trong [README.md](README.md).

**Mã bài khác đề gốc** (mã gốc đã dùng cho bài khác, hoặc hai bài trong file trùng mã): XUATHIEN → XHNHIEU, CDIV → UCLNMAX, TPS → TRAMPS, CAU3 → YEUTHICH (trò chơi) và DAYSO (dãy số), TONG → TONGKHONG và TINHTONG.

**Không nạp lại:** bài 4 chủ đề *Cửa sổ trượt* (DAYCON – Đoạn con dài nhất) trùng hoàn toàn với [bài 4 trong README](README.md#bài-4-daycon--đoạn-con-dài-nhất).

| Bài | Mã | Tên bài | Kiến thức |
|---|---|---|---|
| | | **1. Mảng đánh dấu và đếm tần suất** | |
| 12 | XHNHIEU | Xuất hiện nhiều nhất | Đếm tần suất, sắp xếp |
| 13 | DEMKITU | Đếm kí tự | Mảng đếm kí tự |
| 14 | COUNT | Đếm giá trị | Mảng đếm |
| 15 | CAPSO | Cặp số hoàn hảo | Đếm tần suất (map) |
| 16 | SIMILAR | Cặp số tương đồng | Đánh dấu theo tổng chữ số |
| 17 | UCLNMAX | Tìm ước chung lớn nhất | Mảng đếm, duyệt bội |
| | | **2. Mảng cộng dồn** | |
| 18 | BOSOI | Bỏ sỏi | Mô phỏng, cộng dồn |
| 19 | YEUTHICH | Trò chơi | Đoạn con có tổng lớn nhất |
| 20 | CHUMDEN | Chùm đèn | Cộng dồn, đếm tiền tố |
| 21 | TONGKHONG | Tổng không | Cộng dồn, đếm tiền tố |
| | | **3. Mảng hiệu** | |
| 22 | HANGCAY | Hàng cây sân trường | Mảng hiệu |
| 23 | DAYSO | DS Dãy số | Mảng hiệu, cây Fenwick |
| | | **4. Cửa sổ trượt** | |
| 24 | BOMAX | Bộ ba số lớn nhất | Cửa sổ trượt |
| 25 | KHOBAU | Tìm kho báu | Sắp xếp, cửa sổ trượt |
| 26 | DONU | Bánh mì và bánh rán | Cửa sổ trượt, mảng trái – phải |
| | | **5. Sắp xếp** | |
| 27 | SOANHCA | Số anh cả | Sắp xếp chữ số |
| 28 | TINHTONG | Tính tổng | Sắp xếp |
| 29 | NHAC | Nghe nhạc | Tham lam, sắp xếp |
| 30 | MAXPRO | Tích lớn nhất | Số lớn, phép chia dư |
| 31 | SHOES | Chọn giày | Tham lam, sắp xếp |
| | | **6. Tìm kiếm nhị phân** | |
| 32 | PHILAO | Hàng cây phi lao | Chặt nhị phân đáp án |
| 33 | TRAMPS | Trạm phát sóng | Chặt nhị phân đáp án, tham lam |
| | | **7. Hai con trỏ** | |
| 34 | TB | Khảo sát TB | Sắp xếp, hai con trỏ |
| 35 | XAUDX | Xâu đối xứng | Hai con trỏ, mở rộng từ tâm |

---

# 1. Mảng đánh dấu và đếm tần suất

## Bài 12. XHNHIEU – Xuất hiện nhiều nhất

Cho dãy A gồm N số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>. Hãy cho biết giá trị nào xuất hiện nhiều lần nhất trong dãy và số lần xuất hiện của giá trị đó (nếu có nhiều giá trị cùng xuất hiện nhiều lần nhất thì đưa ra giá trị nhỏ nhất trong các giá trị đó).

Ví dụ, dãy A gồm 7 phần tử 9 7 6 9 6 5 8: giá trị 9 và giá trị 6 cùng xuất hiện 2 lần, các giá trị 7, 5, 8 xuất hiện 1 lần. Có hai giá trị xuất hiện nhiều nhất là 9 và 6, ta chọn giá trị 6.

**Input** (file gốc `XUATHIEN.INP`)
- Dòng đầu chứa số nguyên dương N.
- Dòng hai chứa N số nguyên.

**Output** (file gốc `XUATHIEN.OUT`)
- Dòng đầu ghi giá trị xuất hiện nhiều nhất trong dãy (giá trị nhỏ nhất nếu có nhiều).
- Dòng hai ghi số lần xuất hiện của giá trị ở dòng đầu.

**Ví dụ:**

| Input | Output |
|---|---|
| 7<br>9 7 6 9 6 5 8 | 6<br>2 |
| 8<br>4 8 9 3 15 5 6 10 | 3<br>1 |

**Ràng buộc** (các số có thể âm, giới hạn tính theo giá trị tuyệt đối):
- Có 60% số test có N ≤ 10³, |a<sub>i</sub>| ≤ 10³.
- Có 20% số test có N ≤ 10⁵, |a<sub>i</sub>| ≤ 10⁴.
- Có 20% số test có N ≤ 10⁶, |a<sub>i</sub>| ≤ 10⁹.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- |a<sub>i</sub>| ≤ 10⁴: mảng đếm `cnt[x]`, số âm thì cộng thêm một khoảng cho chỉ số không âm.
- |a<sub>i</sub>| ≤ 10⁹: không mở được mảng đếm. Sắp xếp để các số bằng nhau đứng liền nhau rồi đếm từng nhóm, O(N log N). Python: với 10⁶ giá trị khác nhau, `Counter` mất hơn 3 giây trên máy chấm, sắp xếp nhanh hơn.
- **Bẫy:** duyệt tăng dần và chỉ cập nhật khi số lần **lớn hơn hẳn** thì tự giữ được giá trị nhỏ nhất.

→ [Lời giải C++](loi-giai/XHNHIEU/XHNHIEU.cpp) · [Lời giải Python](loi-giai/XHNHIEU/XHNHIEU.py)

</details>

---

## Bài 13. DEMKITU – Đếm kí tự

Xâu là dãy liên tiếp các kí tự (bao gồm kí tự chữ Latinh, số và dấu cách).

**Yêu cầu:** Cho xâu S có N kí tự (chỉ chứa các kí tự chữ Latinh in thường). Hãy đếm số lần xuất hiện của các kí tự có trong xâu S.

**Input** (file gốc `demkitu.inp`): một dòng duy nhất chứa xâu S có N kí tự (1 ≤ N ≤ 10⁶).

**Output** (file gốc `demkitu.out`): gồm nhiều dòng, mỗi dòng gồm kí tự và số lần xuất hiện của nó trong xâu S (các kí tự sắp xếp theo thứ tự bảng chữ cái), cách nhau bởi một khoảng trắng.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| dbakabk | a 2<br>b 2<br>d 1<br>k 2 | Có 4 kí tự xuất hiện trong xâu S là a, b, d và k |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Mảng đếm theo mã kí tự: `cnt[c]++`, sau đó duyệt từ 'a' đến 'z', in các kí tự có `cnt > 0`. O(N).
- Python: vòng lặp 26 lần `s.count(c)` nhanh hơn tự duyệt từng kí tự.

→ [Lời giải C++](loi-giai/DEMKITU/DEMKITU.cpp) · [Lời giải Python](loi-giai/DEMKITU/DEMKITU.py)

</details>

---

## Bài 14. COUNT – Đếm giá trị

Hưng có người bạn thân tên Hà. Hưng đang tìm cách giải một bài toán liên quan đến số tự nhiên và cần sự giúp đỡ của Hà. Thử thách lần này là một dãy gồm N số tự nhiên bất kỳ nằm trong đoạn từ 0 tới 10⁷. Vấn đề đặt ra là đếm số lượng giá trị khác nhau có trong dãy số và đưa ra số lần lặp của giá trị xuất hiện nhiều nhất.

Ví dụ, dãy gồm 8 số 2, 3, 1, 3, 5, 2, 2, 8 có 5 giá trị khác nhau và số lần lặp của giá trị xuất hiện nhiều nhất là 3.

**Yêu cầu:** Cho một dãy A gồm N số tự nhiên. Gọi Q là số lượng giá trị khác nhau có trong dãy và P là số lần lặp của giá trị xuất hiện nhiều nhất trong dãy A. Hãy tìm Q và P.

**Input** (file gốc `COUNT.INP`)
- Dòng 1: chứa số nguyên N (1 ≤ N ≤ 10⁷).
- Dòng 2: chứa N số tự nhiên A<sub>1</sub>, A<sub>2</sub>, …, A<sub>N</sub> (0 ≤ A<sub>i</sub> ≤ 10⁷; các số cách nhau ít nhất một dấu cách).

*Bổ sung:* trên hệ thống mỗi test có **N ≤ 10⁶** (N = 10⁷ làm file vào nặng khoảng 80 MB); giới hạn của A<sub>i</sub> giữ nguyên.

**Output** (file gốc `COUNT.OUT`)
- Dòng 1: ghi số Q.
- Dòng 2: ghi số P.

**Ví dụ:**

| Input | Output |
|---|---|
| 8<br>2 3 1 3 5 2 2 8 | 5<br>3 |

**Ràng buộc:**
- Có 70% số test có N và A<sub>i</sub> ≤ 10⁴.
- Có 30% số test có N ≤ 10⁶ và A<sub>i</sub> ≤ 10⁷.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Mảng đếm `cnt` có 10⁷ + 1 ô kiểu `int` (40 MB): gặp x mà `cnt[x] = 0` thì tăng Q; tăng `cnt[x]` rồi cập nhật P. O(N).
- **Bẫy:** giá trị 0 cũng là một giá trị; khai báo mảng lớn ở ngoài `main`.

→ [Lời giải C++](loi-giai/COUNT/COUNT.cpp) · [Lời giải Python](loi-giai/COUNT/COUNT.py)

</details>

---

## Bài 15. CAPSO – Cặp số hoàn hảo

Hai số nguyên được gọi là một "cặp số hoàn hảo" nếu như tổng của chúng bằng giá trị s cho trước. Hai bạn học sinh lúc ngồi nhàn rỗi nghĩ ra trò chơi để tăng khả năng tư duy toán học: cho dãy số a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>, các bạn chọn trong dãy hai số a<sub>i</sub>, a<sub>j</sub> với i < j thỏa mãn a<sub>i</sub> + a<sub>j</sub> = s.

**Yêu cầu:** Cho dãy số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> và số nguyên s. Hãy đếm xem trong dãy số đã cho có bao nhiêu cặp số hoàn hảo.

**Input** (file gốc `CAPSO.INP`)
- Dòng thứ nhất ghi số nguyên dương n (n ≤ 10⁵) và số nguyên s (|s| ≤ 10⁹).
- Các dòng tiếp theo lần lượt ghi các số a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> (|a<sub>i</sub>| ≤ 10⁹).

**Output** (file gốc `CAPSO.OUT`): một số nguyên duy nhất là số lượng cặp số hoàn hảo.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 7<br>5 2 5 3 4 3 1 6 4 0 | 7 | 5 + 2 (2 cặp), 3 + 4 (4 cặp), 1 + 6 (1 cặp) |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Vét cạn mọi cặp i < j: O(n²), chỉ đủ với n nhỏ.
- Duyệt j từ trái sang phải, `cnt[x]` là số phần tử bằng x **đứng trước** j: cộng `cnt[s - a_j]` vào đáp án rồi tăng `cnt[a_j]`. Dùng `map` / `dict` vì a<sub>i</sub> lớn và có thể âm. O(n log n).
- **Bẫy:** đáp án có thể tới n(n − 1)/2 ≈ 5·10⁹, dùng `long long`. Cặp tính theo vị trí nên các số bằng nhau vẫn đếm riêng.

→ [Lời giải C++](loi-giai/CAPSO/CAPSO.cpp) · [Lời giải Python](loi-giai/CAPSO/CAPSO.py)

</details>

---

## Bài 16. SIMILAR – Cặp số tương đồng

Bạn An rất yêu thích toán học, đặc biệt là Số học. Một ngày nọ, trong lúc giải một bài toán số học, An nhận ra có nhiều cặp số có tổng các chữ số trong biểu diễn thập phân của chúng bằng nhau và An gọi những cặp số như thế là cặp số tương đồng. Ví dụ, 69 và 555 là cặp số tương đồng vì cả hai đều có tổng các chữ số là 6 + 9 = 5 + 5 + 5 = 15.

**Yêu cầu:** Cho hai số nguyên l, r. Hãy giúp An tìm cặp số tương đồng có giá trị trong đoạn từ l tới r và hiệu hai số là lớn nhất.

**Input** (file gốc `SIMILAR.INP`): một dòng chứa hai số nguyên không âm l, r (l ≤ r ≤ 10⁷).

**Output** (file gốc `SIMILAR.OUT`): một số nguyên là hiệu lớn nhất tìm được.

*Bổ sung:* nếu trong đoạn không có hai số khác nhau nào tương đồng thì in 0. Đề gốc in "đoạn từ 1 tới r", sửa thành "từ l tới r" theo ví dụ.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 30 | 18 | Cặp số cần tìm là 12 và 30 (cùng có tổng các chữ số là 3). Ngoài ra còn một số cặp số tương đồng khác như 14 và 23 hay 16 và 25. |

**Ràng buộc:** 50% số test có l, r ≤ 10³.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Với mỗi tổng chữ số t (nhiều nhất 63), cặp có hiệu lớn nhất gồm **số nhỏ nhất** và **số lớn nhất** trong đoạn có tổng chữ số bằng t.
- Duyệt x từ l đến r: lần đầu gặp tổng t thì lưu `nho[t] = x`, lần nào cũng gán `lon[t] = x`. Khoảng 7·10⁷ phép tính, C++ đủ nhanh.
- Python không duyệt nổi 10⁷ số trong 3 giây: gom từng khối 1000 số có cùng phần đầu h. Trong khối, tổng chữ số là (tổng chữ số của h) + (tổng chữ số của 3 chữ số cuối), tính sẵn số đầu và số cuối cho từng tổng 0..27.

→ [Lời giải C++](loi-giai/SIMILAR/SIMILAR.cpp) · [Lời giải Python](loi-giai/SIMILAR/SIMILAR.py)

</details>

---

## Bài 17. UCLNMAX – Tìm ước chung lớn nhất

Cho một mảng A gồm N số nguyên dương a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>.

**Yêu cầu:** Hãy tìm hai số nguyên trong mảng A sao cho ước chung lớn nhất của 2 số đó là lớn nhất.

**Input** (file gốc `CDIV.INP`)
- Dòng đầu tiên chứa số nguyên N (2 ≤ N ≤ 2·10⁵).
- Dòng thứ hai chứa N số nguyên a<sub>i</sub>, mỗi số cách nhau một ký tự trắng (1 ≤ a<sub>i</sub> ≤ 10⁶).

**Output** (file gốc `CDIV.OUT`): một số nguyên duy nhất là ước chung lớn nhất tìm được.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>12 5 6 4 7 10 | 6 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Tính ƯCLN mọi cặp: O(N²), quá chậm với N = 2·10⁵.
- Đảo lại câu hỏi: d là ước chung của hai số trong dãy ⇔ dãy có **ít nhất hai bội** của d. Đếm `cnt[x]`, thử d từ 10⁶ xuống 1, cộng `cnt[d] + cnt[2d] + …`; gặp d đầu tiên có tổng ≥ 2 thì in.
- Số bước là 10⁶·(1 + 1/2 + 1/3 + …) ≈ 1,4·10⁷.

→ [Lời giải C++](loi-giai/UCLNMAX/UCLNMAX.cpp) · [Lời giải Python](loi-giai/UCLNMAX/UCLNMAX.py)

</details>

---

# 2. Mảng cộng dồn

## Bài 18. BOSOI – Bỏ sỏi

Cho một dãy có N ô vuông. Người ta bỏ các viên sỏi vào các ô vuông theo quy luật: hai ô đầu tiên chỉ bỏ một viên sỏi, từ ô thứ ba trở đi số sỏi được bỏ vào bằng tổng các viên sỏi ở các ô trước nó. Mỗi lượt thực hiện là bỏ từ ô đầu tiên đến ô thứ N.

**Yêu cầu:** Sau K lượt bỏ sỏi, hãy cho biết số sỏi tại ô thứ M (0 < M ≤ N).

Chẳng hạn với N = 5, K = 3 ta được:

| Lượt | Ô 1 | Ô 2 | Ô 3 | Ô 4 | Ô 5 |
|---|---|---|---|---|---|
| K = 1 | 1 | 1 | 2 | 4 | 8 |
| K = 2 | 2 | 2 | 6 | 14 | 32 |
| K = 3 | 3 | 3 | 12 | 32 | 82 |

**Input** (file gốc `bosoi.inp`): ba số nguyên N, K, M.

**Output** (file gốc `bosoi.out`): một số nguyên là số sỏi của ô thứ M sau K lượt bỏ.

**Ví dụ:**

| Input | Output |
|---|---|
| 4 1 3 | 2 |
| 5 2 4 | 14 |

**Giới hạn:** N, K ≤ 30.

*Bổ sung:* khi N, K gần 30, kết quả có thể tới 1,7·10²¹, **vượt quá số nguyên 64 bit**; 80% số test có kết quả nằm trong phạm vi `long long`.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Mô phỏng từng lượt, giữ biến `tong` là tổng số sỏi ở các ô đứng trước (đã tính cả phần vừa bỏ trong lượt này): ô 1, 2 cộng 1; ô i ≥ 3 cộng `tong`. O(N·K).
- **Bẫy:** với N = K = 30, ô cuối có 1 675 317 670 131 611 702 430 viên sỏi, `long long` và cả `unsigned long long` đều tràn. C++ dùng `__int128` (tự viết hàm in từng chữ số); Python không phải lo.

→ [Lời giải C++](loi-giai/BOSOI/BOSOI.cpp) · [Lời giải Python](loi-giai/BOSOI/BOSOI.py)

</details>

---

## Bài 19. YEUTHICH – Trò chơi

Khu du lịch có n trò chơi khác nhau được đánh chỉ số từ 1 đến n. Tại mỗi lượt chơi, người chơi được quyền chọn tham gia một hoặc nhiều trò chơi liên tiếp nhau, mỗi trò chơi chỉ được chơi đúng một lần.

Đối với Nam, trò chơi thứ i có độ yêu thích a<sub>i</sub> (1 ≤ i ≤ n; |a<sub>i</sub>| ≤ 10⁹). Nam luôn chọn cách chơi sao cho tổng độ yêu thích thu được sau khi kết thúc lượt chơi lớn nhất.

**Yêu cầu:** Tính tổng độ yêu thích lớn nhất có thể thu được biết rằng Nam chỉ tham gia một lượt chơi và chơi ít nhất một trò chơi.

**Input** (file gốc `CAU3.INP`)
- Dòng đầu tiên ghi số nguyên dương n.
- Dòng thứ hai ghi lần lượt a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>, cách nhau một dấu cách.

**Output** (file gốc `CAU3.OUT`): một số duy nhất là tổng độ yêu thích lớn nhất mà Nam có thể thu được.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>2 -5 4 -2 3 | 5 | Nam chọn chơi các trò 3, 4, 5 có tổng độ yêu thích là 4 + (−2) + 3 = 5 |

**Ràng buộc:**
- Có 50% số test n ≤ 500.
- Có 30% số test 500 < n ≤ 5000.
- Có 20% số test 5000 < n ≤ 2·10⁵.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- **n ≤ 500:** thử mọi đoạn và cộng lại, O(n³). **n ≤ 5000:** cộng dồn khi kéo dài đoạn, O(n²).
- **n ≤ 2·10⁵:** tổng đoạn (i, r) bằng s<sub>r</sub> − s<sub>i−1</sub>. Duyệt r, giữ tổng tiền tố nhỏ nhất đứng trước, O(n).
- **Bẫy:** phải chơi ít nhất một trò nên khi mọi a<sub>i</sub> đều âm, đáp án là số lớn nhất (âm), không phải 0. Tổng tới 2·10¹⁴, dùng `long long`.

→ [Lời giải C++](loi-giai/YEUTHICH/YEUTHICH.cpp) · [Lời giải Python](loi-giai/YEUTHICH/YEUTHICH.py)

</details>

---

## Bài 20. CHUMDEN – Chùm đèn

Dọc theo khu vườn nhà Tí được trang trí bởi n chùm bóng đèn, chùm bóng đèn thứ i có a<sub>i</sub> bóng. Để chuẩn bị cho buổi tiệc sinh nhật của mình, Tí quyết định chọn một dãy các chùm đèn liên tiếp trong khu vườn để bố trí khu vực chụp hình cho khách mời đến dự tiệc. Ngoài ra, để khu vực chụp hình không quá đơn điệu, Tí muốn dãy các chùm đèn được chọn có đúng k chùm đèn có số bóng là số lẻ. Vì có nhiều cách chọn, Tí đang rất phân vân không biết nên chọn như thế nào.

**Yêu cầu:** Hãy giúp Tí đếm số cách chọn các chùm đèn trong khu vườn thỏa mãn yêu cầu Tí đặt ra.

**Input** (file gốc `CHUMDEN.INP`)
- Dòng thứ nhất chứa hai số nguyên n và k (1 ≤ k ≤ n ≤ 10⁶).
- Dòng thứ hai chứa n số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> (1 ≤ a<sub>i</sub> ≤ 10⁶), các số cách nhau một khoảng trắng.

**Output** (file gốc `CHUMDEN.OUT`): số nguyên duy nhất là kết quả của bài toán.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4 2<br>1 3 2 3 | 3 | Có 3 cách chọn thỏa mãn ở các vị trí bắt đầu và kết thúc là (1, 2), (1, 3) và (2, 4) |

**Ràng buộc:**
- Có 30% số test với 1 ≤ n ≤ 100.
- Có 30% số test với 100 < n ≤ 5·10³.
- Có 40% số test còn lại không ràng buộc gì thêm.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Đổi a<sub>i</sub> thành 1 nếu lẻ, 0 nếu chẵn: cần đếm đoạn có **tổng bằng k**.
- s<sub>r</sub> là số chùm lẻ trong r chùm đầu. Đoạn (i, r) thỏa mãn ⇔ s<sub>i−1</sub> = s<sub>r</sub> − k. Duyệt r, cộng `cnt[s_r - k]` rồi tăng `cnt[s_r]`. O(n).
- **Bẫy:** khởi tạo `cnt[0] = 1`; đáp án lớn, dùng `long long`.

→ [Lời giải C++](loi-giai/CHUMDEN/CHUMDEN.cpp) · [Lời giải Python](loi-giai/CHUMDEN/CHUMDEN.py)

</details>

---

## Bài 21. TONGKHONG – Tổng không

Cho số nguyên dương n và dãy số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>. Một đoạn con của dãy là một dãy các phần tử liên tiếp a<sub>L</sub>, …, a<sub>R</sub> trong đó 1 ≤ L ≤ R ≤ n. Hãy tính xem trong dãy đã cho có bao nhiêu đoạn con có tổng các phần tử bằng 0.

**Input** (file gốc `TONG.INP`)
- Dòng đầu chứa số nguyên dương n (1 ≤ n < 10⁵).
- Dòng thứ hai chứa n số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> (*bổ sung:* |a<sub>i</sub>| ≤ 10⁹).

**Output** (file gốc `TONG.OUT`): một số duy nhất là số đoạn con thỏa mãn đề bài.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4<br>3 4 -7 3 | 2 | Hai đoạn: 3 4 −7 và 4 −7 3 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Đoạn (L, R) có tổng 0 ⇔ hai tổng tiền tố s<sub>L−1</sub> và s<sub>R</sub> **bằng nhau**. Duyệt R, cộng số lần giá trị s<sub>R</sub> đã xuất hiện trước đó (tính cả s<sub>0</sub> = 0), đếm bằng `map` / `dict`. O(n log n).
- **Bẫy:** quên s<sub>0</sub> = 0 sẽ thiếu các đoạn bắt đầu từ phần tử đầu tiên. Dãy toàn số 0 cho đáp án khoảng 5·10⁹, dùng `long long`.

→ [Lời giải C++](loi-giai/TONGKHONG/TONGKHONG.cpp) · [Lời giải Python](loi-giai/TONGKHONG/TONGKHONG.py)

</details>

---

# 3. Mảng hiệu

## Bài 22. HANGCAY – Hàng cây sân trường

Ngôi trường của Tuấn chuẩn bị kỉ niệm ngày thành lập trường. Nhà trường đã trồng một hàng cây xanh trông rất đẹp. Hàng cây gồm n cây xanh được đánh số thứ tự từ 1 đến n (theo hướng từ trái sang phải) và cách đều nhau.

Để tưới nước cho cây, nhà trường có kế hoạch lắp đặt m (1 ≤ m ≤ n) vòi tưới nước tự động. Vòi nước thứ i được lắp tại vị trí cây thứ X<sub>i</sub> thì có thể tưới nước cho cây thứ X<sub>i</sub>, R<sub>i</sub> cây liền kề bên trái và R<sub>i</sub> cây liền kề bên phải, tức là vòi thứ i tưới được cho cây thứ j nếu |j − X<sub>i</sub>| ≤ R<sub>i</sub>. R<sub>i</sub> được gọi là bán kính tưới nước của vòi thứ i.

Cho biết vị trí lắp m vòi nước tại m cây có số thứ tự là X<sub>1</sub>, X<sub>2</sub>, …, X<sub>m</sub> (1 ≤ X<sub>1</sub> < X<sub>2</sub> < … < X<sub>m</sub> ≤ n) và các bán kính tưới nước R<sub>1</sub>, R<sub>2</sub>, …, R<sub>m</sub> (1 ≤ R<sub>i</sub> ≤ 100).

**Yêu cầu:** Tính xem có bao nhiêu cây được tưới nước khi lắp m vòi nước tự động như trên. Một cây được tưới nước nếu có ít nhất một vòi nước có thể tưới nước cho cây đó.

**Input** (file gốc `HangCay.Inp`)
- Dòng 1 ghi hai số nguyên dương n và m (2 ≤ n ≤ 2000; 1 ≤ m ≤ n) tương ứng là số cây và số vòi nước.
- m dòng tiếp theo, dòng thứ i ghi hai số nguyên X<sub>i</sub>, R<sub>i</sub>: số thứ tự của cây đặt vòi nước thứ i và bán kính tưới nước.

**Output** (file gốc `HangCay.Out`): một số nguyên duy nhất là số cây được tưới nước.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 8 2<br>2 2<br>5 1 | 6 | Vòi nước 1 đặt tại cây thứ 2, tưới các cây 1, 2, 3, 4.<br>Vòi nước 2 đặt tại cây thứ 5, tưới các cây 4, 5, 6.<br>Vậy có 6 cây được tưới nước. |

![Minh họa ví dụ HANGCAY](hinh/HANGCAY.png)

**Ràng buộc:**
- Có 30% số test có 2 ≤ n ≤ 200; m = 1.
- Có 30% số test có 2 ≤ n ≤ 200; không có cây nào được hai vòi nước trở lên cùng tưới.
- Có 40% số test có 200 < n ≤ 2000; 2 ≤ m ≤ n.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Đánh dấu trực tiếp: mỗi vòi đánh dấu tối đa 201 cây, tổng 4·10⁵ bước – đã đủ nhanh.
- Mảng hiệu: vòi tưới đoạn [l, r] thì `d[l]++`, `d[r + 1]--`. Cộng dồn d được số vòi tưới tới từng cây, đếm cây có giá trị > 0. O(n + m).
- **Bẫy:** cắt đoạn về trong [1, n] để không tràn chỉ số mảng.

→ [Lời giải C++](loi-giai/HANGCAY/HANGCAY.cpp) · [Lời giải Python](loi-giai/HANGCAY/HANGCAY.py)

</details>

---

## Bài 23. DAYSO – DS Dãy số

Cho dãy số A gồm N phần tử là các số nguyên dương a<sub>1</sub>, a<sub>2</sub>, …, a<sub>N</sub>. Thực hiện lần lượt Q thao tác trên dãy số đó, mỗi thao tác có một trong hai loại như sau:
- Loại 1: `1 p m x` – tăng giá trị các phần tử từ vị trí p tới vị trí m của dãy số A thêm x đơn vị.
- Loại 2: `2 u v` – tính tổng các phần tử của dãy số A từ vị trí u tới vị trí v.

**Yêu cầu:** Viết chương trình thực hiện Q thao tác và ghi ra kết quả của các thao tác loại 2.

**Input** (file gốc `CAU3.INP`)
- Dòng đầu tiên ghi hai số nguyên dương N, Q (0 < N, Q ≤ 10⁵).
- Dòng thứ hai gồm N số nguyên dương a<sub>i</sub> (0 < a<sub>i</sub> ≤ 10¹²), cách nhau một khoảng trắng.
- Q dòng tiếp theo, số đầu tiên của mỗi dòng là 1 hoặc 2:
  - Nếu là 1 thì theo sau là 3 số nguyên dương p, m, x (1 ≤ p ≤ m ≤ N; 1 ≤ x ≤ 10⁹).
  - Nếu là 2 thì theo sau là 2 số nguyên dương u, v (1 ≤ u ≤ v ≤ N).

*Bổ sung:* dữ liệu đảm bảo kết quả của mọi thao tác loại 2 nằm trong phạm vi số nguyên 64 bit.

**Output** (file gốc `CAU3.OUT`): gồm nhiều dòng, mỗi dòng ghi kết quả tương ứng với một thao tác loại 2.

**Ví dụ:**

| Input | Output |
|---|---|
| 8 4<br>5 6 9 1 2 1 10 15<br>1 4 7 15<br>2 3 8<br>1 2 5 17<br>2 1 6 | 98<br>137 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Làm trực tiếp từng thao tác: O(N·Q), chỉ đủ với N, Q vài nghìn.
- Mảng hiệu d của **phần tăng thêm**: thao tác loại 1 chỉ đổi hai ô `d[p] += x`, `d[m + 1] -= x`. Tổng phần tăng thêm của i phần tử đầu là

  tang(i) = Σ d[j]·(i − j + 1) = i·Σ d[j] − Σ d[j]·(j − 1), với j ≤ i.

- Các thao tác xen kẽ nhau nên không cộng dồn một lần được: dùng hai cây Fenwick (BIT) quản lí `d[j]` và `d[j]·(j − 1)`. Kết quả loại 2 là s<sub>v</sub> − s<sub>u−1</sub> + tang(v) − tang(u − 1), với s là tổng tiền tố của dãy ban đầu. O((N + Q) log N).
- Đây là bài khó nhất phần này; nếu chưa học Fenwick thì làm trước bài có mọi thao tác loại 1 đứng trước loại 2 (bài `tangdoan` trên HSG Judge).

→ [Lời giải C++](loi-giai/DAYSO/DAYSO.cpp) · [Lời giải Python](loi-giai/DAYSO/DAYSO.py)

</details>

---

# 4. Cửa sổ trượt

## Bài 24. BOMAX – Bộ ba số lớn nhất

**Yêu cầu:** Cho dãy số A gồm N số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>. Viết chương trình tìm bộ ba số liên tiếp có tổng lớn nhất trong dãy A (nếu có nhiều bộ ba có tổng lớn nhất thì lấy bộ ba có chỉ số nhỏ nhất).

**Input** (file gốc `BOMAX.INP`)
- Dòng 1: số nguyên dương N.
- Dòng 2: chứa N số nguyên a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub>.

**Output** (file gốc `BOMAX.OUT`)
- Dòng 1: tổng ba số liên tiếp có tổng lớn nhất.
- Dòng 2: hai số nguyên chỉ vị trí đầu và vị trí cuối của bộ số tìm được.

**Ví dụ:**

| Input | Output |
|---|---|
| 5<br>2 8 4 6 3 | 18<br>2 4 |
| 4<br>6 3 7 4 | 16<br>1 3 |

**Ràng buộc:**
- Có 30% số test có 3 ≤ N ≤ 50; |a<sub>i</sub>| ≤ 10⁵.
- Có 70% số test có 3 ≤ N ≤ 10⁵; |a<sub>i</sub>| ≤ 10¹⁸.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Cửa sổ 3 phần tử: khi dời sang phải một vị trí, cộng phần tử mới và trừ phần tử vừa ra khỏi cửa sổ. O(N).
- **Bẫy:** tổng tới ±3·10¹⁸ nên dùng `long long`; khởi tạo đáp án bằng bộ ba đầu tiên, không phải 0 (các số có thể âm hết); chỉ cập nhật khi **lớn hơn hẳn**.

→ [Lời giải C++](loi-giai/BOMAX/BOMAX.cpp) · [Lời giải Python](loi-giai/BOMAX/BOMAX.py)

</details>

---

## Bài 25. KHOBAU – Tìm kho báu

Trong trò chơi tìm kho báu của mụ phù thủy, chỉ có một con đường duy nhất để tìm ra kho báu. Trên con đường có một hàng N cây, cây thứ i có độ cao là H<sub>i</sub>. Để tìm được kho báu, Hoàng được mụ phù thủy đưa cho một khóa K. Nhiệm vụ của cậu ta là phải đánh dấu được nhiều cây nhất, các cây được đánh dấu là các cây có độ chênh lệch về chiều cao không vượt quá khóa K.

**Yêu cầu:** Cho N, K và H<sub>i</sub> (i = 1, 2, …, N). Xác định số lượng cây nhiều nhất và chiều cao của các cây mà Hoàng đánh dấu.

**Input** (file gốc `KHOBAU.INP`)
- Dòng đầu tiên chứa 2 số nguyên N và K (1 ≤ N ≤ 2·10⁴, 1 ≤ K ≤ 10⁹).
- Dòng thứ 2 chứa N số nguyên H<sub>1</sub>, H<sub>2</sub>, …, H<sub>N</sub> (1 ≤ H<sub>i</sub> ≤ 10⁹), cách nhau một dấu cách.

**Output** (file gốc `KHOBAU.OUT`)
- Dòng đầu tiên chứa số lượng cây nhiều nhất mà Hoàng cần đánh dấu.
- Dòng thứ 2 chứa chiều cao của các cây được đánh dấu, theo thứ tự trong dãy ban đầu.

*Bổ sung:*
- Hai cây bất kỳ được đánh dấu có chiều cao chênh lệch không quá K. Các cây được chọn không cần đứng cạnh nhau.
- Nếu có nhiều cách chọn cùng số cây, lấy cách có cây thấp nhất **thấp hơn**.
- Đề gốc ghi "nếu không có thì in ra −1"; dữ liệu trên hệ thống luôn đánh dấu được ít nhất 2 cây nên không xảy ra trường hợp này.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 8 11<br>10 5 90 6 20 9 16 100 | 5<br>10 5 6 9 16 | Cây thấp nhất 5, cây cao nhất 16, chênh lệch 11 |

*(Đề gốc in K = 10 nhưng kết quả mẫu có 16 − 5 = 11 > 10, nên sửa thành K = 11 cho khớp.)*

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Thứ tự không quan trọng khi chọn cây → sắp xếp tăng dần. Nhóm cây tốt nhất là một đoạn liên tiếp [l, r] của dãy đã sắp xếp có b[r] − b[l] ≤ K.
- Hai con trỏ: tăng r, trong khi b[r] − b[l] > K thì tăng l. Chỉ cập nhật khi dài **hơn hẳn** để giữ cách có cây thấp nhất thấp hơn. O(N log N).
- In lại theo thứ tự ban đầu: duyệt dãy gốc, in các cây có chiều cao trong [b[l], b[l] + K].

→ [Lời giải C++](loi-giai/KHOBAU/KHOBAU.cpp) · [Lời giải Python](loi-giai/KHOBAU/KHOBAU.py)

</details>

---

## Bài 26. DONU – Bánh mì và bánh rán

Mẹ của An đã lên kế hoạch ăn sáng bằng bánh mì hoặc bánh rán cho An trong n ngày (được đánh số từ 1 đến n). Mẹ của An viết một xâu s độ dài n, trong đó kí tự thứ i (1 ≤ i ≤ n) là '0' hoặc '1' biểu thị ngày thứ i sẽ ăn bánh mì hoặc bánh rán tương ứng.

An thích ăn bánh rán hơn bánh mì, nên muốn chọn một đoạn gồm k ký tự liên tiếp trong xâu s và thay đổi mỗi kí tự '0' trong đoạn này thành '1'. Gọi time là số ngày liên tiếp dài nhất mà An ăn bánh rán. Bạn hãy giúp An tìm giá trị time lớn nhất có thể đạt được bằng cách chọn một đoạn hợp lý.

**Input** (file gốc `DONU.INP`)
- Dòng đầu tiên chứa hai số nguyên n và k (1 ≤ k ≤ n ≤ 10⁶).
- Dòng thứ hai chứa xâu s độ dài n, chỉ gồm các ký tự '0' và '1'.

**Output** (file gốc `DONU.OUT`): một số nguyên là giá trị time lớn nhất.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 13 2<br>0101110000101 | 5 | Chọn đoạn ký tự từ thứ 2 đến thứ 3 là "10", đổi kí tự thứ 3 thành '1', time là 5 ngày: từ ngày thứ 2 đến ngày thứ 6 |
| 6 3<br>100001 | 4 | Chọn đoạn ký tự từ thứ 2 đến thứ 4 là "000", đổi tất cả thành '1', time là 4 ngày: từ ngày thứ 1 đến ngày thứ 4 |

**Ràng buộc:**
- Có 30% số test thỏa mãn 1 ≤ k ≤ n ≤ 10².
- Có 30% số test khác thỏa mãn 1 ≤ k ≤ n ≤ 10³.
- Có 40% số test còn lại không có thêm ràng buộc nào.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Đổi đoạn [i, i + k − 1] thành toàn '1' thì dãy '1' chứa đoạn này dài: (số '1' liên tiếp ngay bên trái) + k + (số '1' liên tiếp ngay bên phải).
- Tính trước `trai[i]` (số '1' liên tiếp kết thúc tại i) và `phai[i]` (bắt đầu từ i), mỗi vị trí i tính O(1). Tổng O(n).
- **Bẫy:** khác với bài "đổi tối đa k số 0": ở đây phải đổi một **đoạn liền** k ký tự.

→ [Lời giải C++](loi-giai/DONU/DONU.cpp) · [Lời giải Python](loi-giai/DONU/DONU.py)

</details>

---

# 5. Sắp xếp

## Bài 27. SOANHCA – Số anh cả

Cho số nguyên N (N > 0). M gọi là số anh cả của N nếu M được tạo thành từ các chữ số của N nhưng M lớn nhất. Chẳng hạn: N = 216 thì M = 621.

**Input** (file gốc `soanhca.inp`): một số nguyên N.

**Output** (file gốc `soanhca.out`): một số nguyên M.

**Ví dụ:**

| Input | Output |
|---|---|
| 216 | 621 |
| 10201 | 21100 |

**Ràng buộc** (đề gốc in "N ≤ 250" và "N > 250", có lẽ mất số mũ hoặc chữ "chữ số"; hiểu lại như sau):
- Có 80% số test có N ≤ 2⁵⁰.
- Có 20% số test có N rất lớn, từ 251 đến 1000 chữ số.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Muốn số lớn nhất thì chữ số lớn đứng trước: sắp xếp các chữ số **giảm dần**.
- **Bẫy:** N có thể có tới 1000 chữ số, phải đọc dạng xâu.

→ [Lời giải C++](loi-giai/SOANHCA/SOANHCA.cpp) · [Lời giải Python](loi-giai/SOANHCA/SOANHCA.py)

</details>

---

## Bài 28. TINHTONG – Tính tổng

Cho một dãy số nguyên dương có N phần tử và một chỉ số K. Hãy tính tổng K phần tử lớn nhất trong dãy số nguyên dương đã cho.

**Input** (file gốc `TONG.INP`)
- Dòng đầu tiên chứa hai số nguyên dương N và K (*bổ sung:* K ≤ N).
- Dòng thứ 2 chứa N số nguyên dương lần lượt là giá trị các phần tử trong dãy số (*bổ sung:* không quá 10⁹).

**Output** (file gốc `TONG.OUT`): số nguyên theo yêu cầu đề bài.

**Ví dụ:**

| Input | Output |
|---|---|
| 10 3<br>1 2 3 4 5 6 7 8 9 10 | 27 |

**Ràng buộc:**
- Có 40% số test có K = 2, N ≤ 10.
- Có 30% số test có K = 3, N ≤ 100.
- Có 30% số test có N ≤ 10⁵.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Sắp xếp giảm dần rồi cộng K phần tử đầu, O(N log N).
- **Bẫy:** các phần tử bằng nhau vẫn tính riêng; tổng tới 10¹⁴, dùng `long long`.

→ [Lời giải C++](loi-giai/TINHTONG/TINHTONG.cpp) · [Lời giải Python](loi-giai/TINHTONG/TINHTONG.py)

</details>

---

## Bài 29. NHAC – Nghe nhạc

Tại một trung tâm thương mại, người ta lắp một băng nhạc vào một máy phát nhạc. Khách hàng muốn nghe bài hát nào chỉ việc nhấn phím ứng với bài đó. Để tìm và phát bài thứ i trên băng, máy xuất phát từ đầu cuộn băng, quay băng để bỏ qua i − 1 bài ghi trước đó, thời gian quay băng bỏ qua mỗi bài và thời gian phát bài đó được tính là như nhau (băng nhạc ghi N bài hát, được mã số từ 1 đến N, có thời lượng tính theo phút đủ chứa toàn bộ các bài đã cho, với mỗi bài hát ta biết thời lượng phát của bài đó). Tính trung bình, các bài hát trong một ngày được khách hàng lựa chọn với số lần (tần suất) như nhau.

**Yêu cầu:** Hãy tìm cách ghi các bài trên băng sao cho tổng thời gian quay băng trong mỗi ngày là ít nhất.

**Input** (file gốc `NHAC.INP`)
- Dòng 1 là số tự nhiên N cho biết số lượng bài hát (*bổ sung:* 1 ≤ N ≤ 10⁵).
- Dòng 2 là N số nguyên dương thể hiện thời lượng tính theo phút của mỗi bài, cách nhau 1 dấu cách (*bổ sung:* không quá 10⁴).

**Output** (file gốc `NHAC.OUT`)
- N dòng đầu tiên thể hiện trật tự bài hát trên băng: mỗi dòng gồm hai số nguyên dương j và d cách nhau bởi dấu cách, trong đó j là mã số của bài hát cần ghi, d là thời gian tìm và phát bài đó theo trật tự ghi này.
- Dòng thứ N + 1 ghi tổng số thời gian quay băng nếu mỗi bài hát được phát một lần trong ngày.

*Bổ sung:* các bài có cùng thời lượng thì bài có mã số nhỏ hơn ghi trước.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3<br>8 3 4 | 2 3<br>3 7<br>1 15<br>25 | 3 + 7 + 15 = 25 |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Bài ghi ở vị trí đầu được cộng vào thời gian của **mọi** bài sau nó → bài ngắn ghi trước. Nếu hai bài kề nhau mà bài dài đứng trước, đổi chỗ thì tổng giảm.
- Sắp xếp cặp (thời lượng, mã số) tăng dần, cộng dồn d rồi cộng d vào tổng. O(N log N).
- **Bẫy:** tổng có thể tới 5·10¹³, dùng `long long`.

→ [Lời giải C++](loi-giai/NHAC/NHAC.cpp) · [Lời giải Python](loi-giai/NHAC/NHAC.py)

</details>

---

## Bài 30. MAXPRO – Tích lớn nhất

Cho ba số nguyên a, b, c và một số nguyên dương M.

**Yêu cầu:** Hãy tìm tích lớn nhất được tạo bởi hai trong ba số a, b, c. Vì kết quả có thể rất lớn nên chỉ cần in ra phần dư khi chia cho M.

**Input** (file gốc `MAXPRO.INP`): gồm bốn số nguyên a, b, c, M, cách nhau một dấu cách.

**Output** (file gốc `MAXPRO.OUT`): một số nguyên duy nhất là kết quả của bài toán.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 2 5 4 | 3 | Tích lớn nhất: 3 × 5 = 15.<br>15 chia 4 dư 3. Kết quả là 3. |
| 2 -3 -2 100 | 6 | Tích lớn nhất: (−2) × (−3) = 6.<br>6 chia 100 dư 6. Kết quả là 6. |

**Ràng buộc:**
- Có 70% số test có |a|, |b|, |c| ≤ 10⁹; 1 ≤ M ≤ 10⁹.
- Có 30% số test còn lại có |a|, |b|, |c| ≤ 10¹⁸; 1 ≤ M ≤ 10¹⁸.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Chỉ có ba tích a·b, b·c, a·c: lấy tích lớn nhất **trước**, rồi mới chia lấy dư.
- **Bẫy:** lấy dư từng tích rồi mới so sánh là sai. Tích tới 10³⁶, C++ dùng `__int128`.
- Trong ba số luôn có hai số cùng dấu (hoặc có số 0) nên tích lớn nhất không âm, không lo số dư âm.

→ [Lời giải C++](loi-giai/MAXPRO/MAXPRO.cpp) · [Lời giải Python](loi-giai/MAXPRO/MAXPRO.py)

</details>

---

## Bài 31. SHOES – Chọn giày

Một ngày Cristiano Ronaldo muốn đếm lại xem hiện tại mình đang có bao nhiêu chiếc giày. Sau khi kiểm tra, Ronaldo còn n chiếc giày, chiếc thứ i có màu độ sáng S<sub>i</sub>, số càng lớn thì màu càng sáng.

Mỗi trận đấu Ronaldo lấy ra một đôi sử dụng, sau trận đấu đó, anh tháo giày và tặng lại cho các fan hâm mộ của mình. Hai chiếc giày mà anh chọn phải có độ sáng chênh lệch nhau không quá d, tức là 2 chiếc giày thứ i và j (i ≠ j) có thể được chọn nếu |S<sub>i</sub> − S<sub>j</sub>| ≤ d.

**Yêu cầu:** Tính xem với n chiếc giày hiện có Ronaldo sẽ đá được tối đa bao nhiêu trận đấu.

**Input** (file gốc `SHOES.INP`)
- Dòng 1 chứa hai số nguyên n, d (1 ≤ n ≤ 2·10⁵; 0 ≤ d ≤ 10⁶ – đề gốc ghi 1 ≤ d nhưng ví dụ 1 và subtask 1 có d = 0).
- Dòng 2 chứa n số nguyên S<sub>1</sub>, S<sub>2</sub>, …, S<sub>n</sub> (0 ≤ S<sub>i</sub> ≤ 10⁶).

**Output** (file gốc `SHOES.OUT`): một số nguyên là kết quả của bài toán.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 6 0<br>3 1 5 1 1 1 | 2 | |
| 6 2<br>3 1 2 4 1 1 | 3 | Chọn các đôi giày có độ sáng (3, 1), (2, 4), (1, 1). Cũng có thể chọn (1, 2), (3, 4), (1, 1). |

**Ràng buộc:**
- Subtask 1: 50% số test có d = 0.
- Subtask 2: 30% số test tiếp theo có n ≤ 1000.
- Subtask 3: 20% số test còn lại không có ràng buộc gì.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- **d = 0:** chỉ ghép hai chiếc cùng độ sáng: đếm tần suất, cộng `cnt[x] / 2`.
- **Tổng quát:** sắp xếp tăng dần. Xét chiếc nhỏ nhất còn lại: chiếc hợp với nó nhất là chiếc **ngay sau**. Chênh lệch ≤ d thì ghép và bỏ qua cả hai, ngược lại chiếc nhỏ nhất không ghép được với ai, bỏ nó. O(n log n).

→ [Lời giải C++](loi-giai/SHOES/SHOES.cpp) · [Lời giải Python](loi-giai/SHOES/SHOES.py)

</details>

---

# 6. Tìm kiếm nhị phân

## Bài 32. PHILAO – Hàng cây phi lao

Cây phi lao là loại cây được trồng nhiều ở ven biển nước ta. Ngoài công dụng chắn gió, giữ đất, cây phi lao còn là nguyên liệu để làm giấy. Ở ven biển, ông Năm trồng cây phi lao thành một hàng dài gồm có n cây, các cây có độ cao lần lượt là a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> mét. Để đảm bảo chắn gió và giữ đất, ông Năm thu hoạch phi lao từ trên ngọn xuống để giữ lại phần gốc. Để thu hoạch m mét gỗ phi lao, ông Năm cưa hàng cây ở độ cao h mét nào đó (dĩ nhiên những cây có độ cao không lớn hơn h thì không bị cưa) sao cho thu hoạch phần ngọn đủ m mét gỗ và số gỗ phi lao dư ra là ít nhất.

Ví dụ, hàng cây có các cây với độ cao tương ứng là 20, 15, 10 và 18 mét, cần lấy 7 mét gỗ: ông Năm cưa hàng cây ở độ cao h = 15 là hợp lí nhất vì thu hoạch được 8 mét phần ngọn (dư 1 mét), phần gốc còn lại lần lượt là 15, 15, 10, 15 mét.

**Yêu cầu:**
- Tính tổng số lượng mét gỗ thu hoạch được nếu chọn cưa hàng cây ở độ cao bằng với cây phi lao thấp nhất.
- Hãy tìm vị trí h mét hợp lí nhất (h là số nguyên, *bổ sung:* h ≥ 0) sao cho thu hoạch được m mét gỗ và số mét gỗ dư ra là ít nhất.

**Input** (file gốc `PHILAO.INP`)
- Dòng thứ nhất ghi hai số nguyên dương n và m (1 ≤ n ≤ 10⁶; 1 ≤ m ≤ 10⁷).
- Dòng thứ hai ghi n số nguyên dương a<sub>1</sub>, a<sub>2</sub>, …, a<sub>n</sub> với a<sub>i</sub> là độ cao của cây thứ i (1 ≤ a<sub>i</sub> ≤ 10⁹), cách nhau một kí tự trắng.

**Output** (file gốc `PHILAO.OUT`)
- Dòng thứ nhất ghi số nguyên s là tổng số mét gỗ thu hoạch được nếu cưa hàng cây ở độ cao bằng với cây phi lao thấp nhất.
- Dòng thứ hai ghi số nguyên h tìm được để thu hoạch đủ m mét gỗ và số gỗ dư ra là ít nhất. Nếu không tìm được h thì ghi số −1.

**Ví dụ:**

| Input | Output |
|---|---|
| 4 7<br>20 15 10 18 | 23<br>15 |

**Ràng buộc:**
- Có 70% số test có n ≤ 10⁴.
- Có 30% số test có n ≤ 10⁶.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- go(h) = Σ max(0, a<sub>i</sub> − h) là số gỗ khi cưa ở độ cao h; cưa càng cao gỗ càng ít. Dư ít nhất ⇔ h **lớn nhất** mà go(h) ≥ m → chặt nhị phân h trong [0, 10⁹], mỗi lần tính go mất O(n), tổng khoảng 3·10⁷ bước.
- Dòng 1 là go(độ cao nhỏ nhất). Không tìm được h khi tổng độ cao mọi cây nhỏ hơn m.
- **Bẫy:** go(h) tới 10¹⁵, dùng `long long`.
- Python tính go 30 lần với n = 10⁶ thì quá chậm. Cách khác: sắp xếp giảm dần, nếu chỉ cưa i cây cao nhất (tổng s<sub>i</sub>) ở độ cao h thì được s<sub>i</sub> − i·h mét, cần ≥ m nên h ≤ ⌊(s<sub>i</sub> − m)/i⌋. Vì go(h) là giá trị lớn nhất của s<sub>i</sub> − i·h theo i, đáp án là giá trị lớn nhất của ⌊(s<sub>i</sub> − m)/i⌋.

→ [Lời giải C++](loi-giai/PHILAO/PHILAO.cpp) · [Lời giải Python](loi-giai/PHILAO/PHILAO.py)

</details>

---

## Bài 33. TRAMPS – Trạm phát sóng

Các trạm thu phát sóng viễn thông của thành phố được đặt trên một đường tròn được chia thành 10⁶ điểm cách đều nhau theo chiều kim đồng hồ. Có một vị trí trên đó được tính là mốc 0. Có N trạm thu sóng được đánh thứ tự từ 1 đến N. Trạm thứ i có vị trí a<sub>i</sub> (1 ≤ i ≤ N).

Thành phố dự kiến sẽ đầu tư K trạm phát sóng với phạm vi phát như nhau. Tuy nhiên, một trạm phát sóng với phạm vi phát càng dài thì chi phí càng cao nên thành phố cần tính toán để đầu tư các trạm phát sóng có phạm vi phát ngắn nhất, và phải đảm bảo các trạm thu sóng đều nhận được tín hiệu.

Khi một trạm phát sóng có phạm vi phát là R thì các trạm thu sóng trong khoảng cách là R theo cả 2 chiều kim đồng hồ đều nhận được tín hiệu. Ví dụ, trạm phát sóng tại vị trí 3 với phạm vi phát 1 thì cả trạm thu sóng ở vị trí 2 và 4 đều nhận được tín hiệu.

**Yêu cầu:** Tìm phạm vi phát ngắn nhất của K trạm sóng sẽ đầu tư để N trạm thu sóng đều nhận được tín hiệu.

**Input** (file gốc `TPS.INP`)
- Dòng đầu chứa số nguyên dương N (1 ≤ N ≤ 10³).
- N dòng tiếp theo, dòng thứ i chứa một số nguyên a<sub>i</sub> là vị trí trạm thu sóng thứ i (0 ≤ a<sub>i</sub> ≤ 10⁶). Không có hai trạm nào cùng vị trí.
- Dòng cuối cùng chứa số nguyên dương K là số trạm phát sóng. Chú ý, vị trí trạm phát có thể được đặt cùng vị trí của một trạm thu nào đó.

*Bổ sung:* trạm phát đặt tại các điểm nguyên trên đường tròn; K ≤ N.

**Output** (file gốc `TPS.OUT`): số nguyên duy nhất là phạm vi phát sóng ngắn nhất của K trạm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4<br>5<br>1000<br>12345<br>987<br>2 | 498 | Đặt một trạm phát sóng ở vị trí 503 và một trạm phát sóng ở vị trí 12340 có phạm vi phát sóng là 498. |
| 2<br>1<br>999999<br>1 | 1 | Đặt một trạm phát sóng ở vị trí 0 với phạm vi phát sóng là 1. |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Phạm vi R đủ thì phạm vi lớn hơn cũng đủ → **chặt nhị phân** R trong [0, 5·10⁵].
- Một trạm phát phủ một cung dài 2R. Trên **đường thẳng** thì tham lam: cung đầu bắt đầu từ trạm thu đầu tiên, cung sau bắt đầu từ trạm thu đầu tiên chưa được phủ.
- Trên **đường tròn** phải chọn điểm bắt đầu: sắp xếp, chép thêm một vòng (a<sub>i+N</sub> = a<sub>i</sub> + 10⁶), tính `ke[i]` là trạm thu đầu tiên không được phủ khi cung bắt đầu từ i (hai con trỏ). Từ điểm bắt đầu i nhảy K lần, qua được i + N là đủ.
- Chỉ cần thử các điểm bắt đầu từ 0 đến `ke[0]`, vì chắc chắn có một cung bắt đầu trong khoảng này.

→ [Lời giải C++](loi-giai/TRAMPS/TRAMPS.cpp) · [Lời giải Python](loi-giai/TRAMPS/TRAMPS.py)

</details>

---

# 7. Hai con trỏ

## Bài 34. TB – Khảo sát TB

*(THCS Quảng Nam 2020–2021)*

Cơ sở kinh doanh ABC nhận về n phiếu của đợt khảo sát. Nhân viên T cần phân tích dữ liệu dựa vào các phiếu khảo sát đó. Mỗi phiếu đã được tính điểm và ghi nhận lại theo cách của T. Điểm của phiếu số i là A<sub>i</sub> (với i ≠ j thì A<sub>i</sub> ≠ A<sub>j</sub>). Nếu 3 phiếu số i, j và k thỏa mãn điều kiện A<sub>i</sub> + A<sub>j</sub> = 2·A<sub>k</sub> (với i ≠ j, j ≠ k và i ≠ k) thì 3 phiếu đó có tính chất TB.

**Yêu cầu:** Cho biết điểm của n phiếu. Hỏi có bao nhiêu bộ 3 phiếu có tính chất TB?

**Input** (file gốc `TB.INP`)
- Dòng 1: chứa số nguyên dương n là số lượng phiếu (2 < n ≤ 10⁴).
- Dòng 2: chứa n số nguyên, số thứ i là A<sub>i</sub> – điểm của phiếu số i (|A<sub>i</sub>| ≤ 10⁶).

**Output** (file gốc `TB.OUT`): một số nguyên là kết quả tìm được theo yêu cầu.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>2 3 1 5 6 | 2 | Hai bộ có điểm (1, 2, 3) và (1, 3, 5) |

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- Sau khi sắp xếp, phiếu k nằm **giữa** hai phiếu kia. Cố định k, cho i chạy sang trái từ k − 1 và j chạy sang phải từ k + 1: tổng lớn hơn 2·A<sub>k</sub> thì lùi i, nhỏ hơn thì tăng j, bằng thì đếm rồi dời cả hai. O(n²) ≈ 5·10⁷ bước.
- Cách khác: duyệt cặp (i, j) cùng tính chẵn lẻ, kiểm tra trung bình cộng có trong mảng đánh dấu hay không.
- Python (CPython) không chạy kịp hai vòng lặp với n = 10⁴ trong 3 giây: lời giải mẫu dùng số nguyên lớn làm mảng bit, với mỗi k một phép AND đếm được mọi cặp đối xứng. Cũng có thể nộp cách hai con trỏ bằng **PyPy 3**.

→ [Lời giải C++](loi-giai/TB/TB.cpp) · [Lời giải Python](loi-giai/TB/TB.py)

</details>

---

## Bài 35. XAUDX – Xâu đối xứng

Cho một xâu ST (độ dài không quá 2·10³ kí tự) gồm các chữ cái in hoa ('A'…'Z'), chữ cái thường ('a'…'z') và chữ số ('0'…'9').

**Yêu cầu:** Hãy tìm độ dài của xâu con đối xứng dài nhất.

Một xâu được gọi là đối xứng nếu nó có ít nhất một kí tự và đọc từ trái sang phải hay từ phải sang trái đều giống nhau. Ví dụ: "B", "TOT", "BAILIAB" là các xâu đối xứng; "HOCBAI" là xâu không đối xứng.

*Bổ sung:* xâu con gồm các kí tự **liên tiếp** của ST; có phân biệt chữ hoa và chữ thường.

**Input** (file gốc `XAUDX.INP`): gồm một xâu ST.

**Output** (file gốc `XAUDX.OUT`): một số duy nhất là độ dài của xâu con đối xứng dài nhất.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| ABFGHIKLMLKIHGH | 11 | Xâu con GHIKLMLKIHG |

**Ràng buộc** (N là độ dài của xâu ST):
- Có 60% số test có N < 255.
- Có 40% số test có N ≤ 2·10³.

<details><summary>💡 Hướng giải (bấm để xem – tự làm trước!)</summary>

- **N < 255:** thử mọi xâu con rồi kiểm tra đối xứng, O(N³).
- **N ≤ 2000:** mở rộng từ tâm. Với mỗi tâm, cho i sang trái, j sang phải chừng nào `s[i] == s[j]`. O(N²).
- **Bẫy:** có hai loại tâm – một kí tự (độ dài lẻ) và giữa hai kí tự (độ dài chẵn, ví dụ "abba").

→ [Lời giải C++](loi-giai/XAUDX/XAUDX.cpp) · [Lời giải Python](loi-giai/XAUDX/XAUDX.py)

</details>
