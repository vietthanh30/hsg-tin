# Bài 7. Độ phức tạp thuật toán và chiến thuật làm bài thi

## 1. Ước lượng độ phức tạp từ giới hạn đề bài

Máy chấm chạy khoảng **10^8 phép tính đơn giản / giây**. Nhìn giới hạn là đoán được thuật toán cần dùng:

| Giới hạn n | Độ phức tạp chấp nhận | Thuật toán thường gặp |
|---|---|---|
| n ≤ 10 – 12 | O(n!), O(2^n · n) | vét cạn hoán vị, quay lui |
| n ≤ 20 – 25 | O(2^n) | duyệt tập con (bitmask) |
| n ≤ 100 – 500 | O(n^3) | QHĐ 3 vòng, duyệt bộ ba |
| n ≤ 2000 – 5000 | O(n^2) | QHĐ 2 chiều, duyệt mọi cặp, mọi đoạn con |
| n ≤ 10^5 – 10^6 | O(n log n) hoặc O(n) | sort, TKNP, tiền tố, two pointers, map |
| n ≤ 10^9 – 10^18 | O(1), O(log n), O(√n) | công thức toán, lũy thừa nhanh, duyệt ước |

**Ví dụ đọc đề DAYDEN (2025):** N ≤ 10^9 → không có mảng N phần tử; M, Q ≤ 10^5 → mỗi truy vấn O(log M) → sort + TKNP.

## 2. Subtask – "ăn điểm từng phần"

Đề Hà Nội **luôn** chia subtask, ví dụ (bài TROCHOI3 2025): 40% N < 100; 40% N < 1500; 20% không giới hạn.

**Chiến thuật:**

1. **Luôn có một lời giải vét cạn đúng** cho subtask nhỏ trước (5–15 phút).
2. Sau đó mới tối ưu cho subtask lớn.
3. Nếu chưa nghĩ ra lời giải đầy đủ: **ghép** nhiều lời giải theo điều kiện:

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Ví dụ minh họa: hai cách cùng tính 1 + 2 + ... + n
ll vet_can(int n) {
    ll s = 0;

    for (int i = 1; i <= n; i++)
        s += i;

    return s;
}

ll toi_uu(int n) {
    return 1LL * n * (n + 1) / 2;
}

int main() {
    int n;
    cin >> n;

    if (n <= 5000)
        cout << vet_can(n) << '\n';    // chắc chắn đúng
    else
        cout << toi_uu(n) << '\n';     // tối ưu (có thể chưa hoàn hảo)

    return 0;
}
```

## 3. Phân bổ thời gian 150 phút (đề 5 bài)

| Thời gian | Việc |
|---|---|
| 0 – 10' | Đọc **hết** đề, ghi dạng bài + subtask + độ khó dự kiến cho từng bài |
| 10 – 40' | Bài 1, 2 (dễ, mỗi bài 5 điểm) — làm **chắc chắn đúng 100%**, tự tạo test biên |
| 40 – 120' | Bài 3, 4, 5: mỗi bài làm subtask vét cạn trước, rồi tối ưu bài "nhìn ra" nhất |
| 120 – 150' | Kiểm tra tên file, `freopen`, `long long`, test ví dụ của **tất cả** bài; KHÔNG viết code mới lớn |

## 4. Tự kiểm tra bằng "đối chiếu" (stress test)

Khi có lời giải tối ưu `fast.cpp` và vét cạn `brute.cpp`, sinh test ngẫu nhiên nhỏ và so sánh. Trên Windows có thể dùng file `.bat`:

```bat
@echo off
:loop
gen.exe > in.txt
brute.exe < in.txt > out1.txt
fast.exe  < in.txt > out2.txt
fc out1.txt out2.txt > nul || (echo SAI! & type in.txt & pause & exit)
goto loop
```

Chương trình sinh test `gen.cpp`:

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

    int n = rng() % 8 + 1;
    cout << n << '\n';

    for (int i = 0; i < n; i++)
        cout << (int)(rng() % 21) - 10 << ' ';

    cout << '\n';
    return 0;
}
```

> Project này dùng đúng kỹ thuật đó để kiểm tra các lời giải mẫu ở Phần 3.

## 5. Checklist trước khi nộp

- [ ] Tên file chương trình / input / output đúng đề (hoa/thường theo đề).
- [ ] `freopen` đúng tên, **không** để `freopen` trỏ tới file của bài khác.
- [ ] Biến tổng, tích, kết quả là `long long`; `1LL *` trước phép nhân `int`.
- [ ] Mảng đủ lớn (+5), khai báo toàn cục nếu lớn.
- [ ] Trường hợp biên: n = 1, tất cả bằng nhau, số âm, số 0, kết quả "không tồn tại" (-1/NO).
- [ ] Không còn dòng in debug (`cout << "debug"`).
- [ ] In đúng định dạng: mỗi kết quả một dòng hay cùng dòng?
- [ ] Đã chạy với test lớn nhất để đo thời gian.

## 6. Các lỗi thường gặp và cách sửa

| Hiện tượng | Nguyên nhân hay gặp |
|---|---|
| Kết quả âm / sai với test lớn | tràn `int` |
| Chạy quá thời gian (TLE) | độ phức tạp cao; `endl`; truyền vector không dùng `&` |
| Chương trình "chết" (RTE) | truy cập ngoài mảng; chia cho 0; đệ quy quá sâu; mảng lớn trong hàm |
| Sai vài test | quên trường hợp biên; dùng `double`; `sqrt` lệch |
| 0 điểm cả bài | sai tên file; quên `freopen`; in thừa chữ |

---

## Bài tập

**7.1.** Với mỗi giới hạn sau, đoán độ phức tạp cần đạt: (a) n ≤ 10^18; (b) n ≤ 2000; (c) n ≤ 10^6, Q ≤ 10^6; (d) n ≤ 20.

**7.2.** Viết `brute.cpp` cho bài TICHNN (O(n^2)) và tự đối chiếu với lời giải O(n log n) ở `phan-3-phan-dang-de/loi-giai/TICHNN`.

<details><summary>Đáp án 7.1</summary>

(a) O(1)/O(log n)/O(√n) – công thức hoặc duyệt ước tới 10^9 là quá chậm, chỉ duyệt được tới ~10^7–10^8; (b) O(n^2); (c) O(n log n) hoặc O(n + Q) – tiền xử lý rồi trả lời O(1)/O(log n); (d) O(2^n · n).
</details>

<details><summary>Lời giải 7.2</summary>

Lời giải nhanh O(n log n) chính là [`TICHNN.cpp`](../../phan-3-phan-dang-de/loi-giai/TICHNN/TICHNN.cpp), chép ra thành `fast.cpp`. Vét cạn thử mọi cặp i < j:

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Vét cạn O(n^2): thử mọi cặp i < j
    ll ans = LLONG_MAX;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i] < a[j])
                ans = min(ans, a[i] * a[j]);

    if (ans == LLONG_MAX)
        cout << "NO\n";
    else
        cout << ans << '\n';

    return 0;
}
```

Sinh test: dùng `gen.cpp` ở mục 4, chỉ sửa `n = rng() % 8 + 2` vì đề cho n ≥ 2. Trên Windows chạy file `.bat` ở mục 4; trên macOS/Linux dùng script sau (để 4 file `gen.cpp`, `brute.cpp`, `fast.cpp`, `doi_chieu.sh` cùng thư mục):

```bash
#!/bin/bash
# doi_chieu.sh — macOS/Linux, chạy: bash doi_chieu.sh
# macOS không có <bits/stdc++.h>: thêm  -I <thư mục repo>/scripts/include  vào CXX
CXX="g++ -O2 -std=c++17"
$CXX gen.cpp -o gen && $CXX brute.cpp -o brute && $CXX fast.cpp -o fast || exit 1
for i in $(seq 1 1000); do
    ./gen > in.txt
    ./brute < in.txt > out1.txt
    ./fast  < in.txt > out2.txt
    if ! cmp -s out1.txt out2.txt; then
        echo "SAI o test $i"; cat in.txt; exit 1
    fi
done
echo "Khop 1000 test"
```

Kết quả mong đợi: `Khop 1000 test`. Thử cố ý làm sai `fast.cpp` (ví dụ đổi `lower_bound` thành `upper_bound`) để thấy script in ra test sai.

</details>
