# Chương 9. Sắp xếp – Tìm kiếm nhị phân – Tham lam

*(Cẩm nang: SORTTANG, SORTGIAM, CHON, XUATHIEN. Bộ đề: DAYDEN 2025, TROCHOI2 2024, TIMSO6 2024, TROCHOI1 2024, TPS 2023, HVCON 2019, SIEUTHI 2017, CHIANHOM 2015, TICHNN 2020)*

## 9.1. Sắp xếp

```cpp
#include <bits/stdc++.h>
using namespace std;
struct TS { string ten; int diem; };
int main() {
    vector<int> a = {5, 2, 9, 1};
    sort(a.begin(), a.end());                       // tăng
    sort(a.begin(), a.end(), greater<int>());       // giảm
    vector<TS> d = {{"An", 7}, {"Binh", 9}, {"Chi", 7}};
    // CHON – chọn đội tuyển: điểm giảm dần, bằng điểm giữ thứ tự ban đầu
    stable_sort(d.begin(), d.end(), [](const TS &x, const TS &y) { return x.diem > y.diem; });
    for (auto &t : d) cout << t.ten << " ";
    cout << "\n";
}
```

**Sắp xếp với phép so sánh đặc biệt** (TAOSO 2015, "ghép số lớn nhất"): `a + b > b + a`.

## 9.2. Tìm kiếm nhị phân trên mảng đã sắp xếp (XUATHIEN)

Tự viết (cần thuộc để biến tấu):

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {1, 3, 3, 5, 8, 13};
    int x = 5;
    int lo = 0, hi = a.size() - 1, pos = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (a[mid] == x) { pos = mid; break; }
        if (a[mid] < x) lo = mid + 1; else hi = mid - 1;
    }
    cout << pos << "\n";                                                     // 3
    cout << upper_bound(a.begin(), a.end(), 3) - lower_bound(a.begin(), a.end(), 3) << "\n";  // số lần xuất hiện: 2
}
```

**DAYDEN (2025):** đếm số lệnh X trong [P−K, P+K] bằng `upper_bound − lower_bound` → [lời giải](../phan-3-phan-dang-de/loi-giai/DAYDEN/DAYDEN.cpp).
**TIMSO6 (2024):** sinh 511 số có chữ số tăng dần, mỗi truy vấn `upper_bound − 1` → [lời giải](../phan-3-phan-dang-de/loi-giai/TIMSO6/TIMSO6.cpp).

## 9.3. Tìm kiếm nhị phân trên ĐÁP ÁN ⭐

Dấu hiệu: đề hỏi "**nhỏ nhất / lớn nhất** sao cho …" và có **tính đơn điệu**: nếu x thỏa thì mọi x' > x (hoặc < x) cũng thỏa. Khi đó chỉ cần viết `check(x)`.

```cpp
#include <bits/stdc++.h>
using namespace std;
// Mẫu: tìm x NHỎ NHẤT trong [lo, hi] mà check(x) đúng (check đơn điệu: sai...sai đúng...đúng)
bool check(long long x) { return x * x >= 1000000007LL; }
int main() {
    long long lo = 0, hi = 2000000000LL;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    cout << lo << "\n";   // 31623
    // Tìm x LỚN NHẤT mà check(x) đúng (đúng...đúng sai...sai): mid = lo + (hi - lo + 1) / 2;
    //   if (check(mid)) lo = mid; else hi = mid - 1;
}
```

| Bài | Đáp án được chặt | check(x) |
|---|---|---|
| TROCHOI2 (2024) | độ dài khung k | mọi đoạn dài k có tổng ≥ m (tiền tố) |
| TPS (2023) | bán kính R | tham lam phủ vòng tròn bằng ≤ K trạm |
| HVCON (2019) | giá trị v | có hình vuông k×k toàn ô ≥ v (tiền tố 2D) |
| XEPHINH (cẩm nang) | số tầng | đủ hình để xếp |

## 9.4. Tham lam (greedy)

Tham lam = mỗi bước chọn phương án "tốt nhất hiện tại". **Phải chứng minh** (ít nhất bằng lập luận đổi chỗ) hoặc đối chiếu với vét cạn trên test nhỏ.

| Bài | Chiến lược tham lam |
|---|---|
| SIEUTHI (2017) | sắp giảm, gom từng nhóm k món, món thứ k mỗi nhóm miễn phí |
| CHIANHOM (2015) | sắp tăng, mở nhóm tại số nhỏ nhất chưa có nhóm, nhét mọi số ≤ số đó + h |
| TROCHOI1 (2024) | cố định kỹ năng "cày", chọn các kỹ năng khác có s+e lớn nhất |
| CX (2019) | lấy ký tự lớn nhất còn chung ở cả hai phần còn lại, ở vị trí sớm nhất |
| VNI (2022) | mua mỗi ngày nếu sau đó có giá cao hơn, bán vào ngày giá cao nhất |
| TONGCS1 (2020) | dùng nhiều chữ số 9 nhất |

**Lập luận đổi chỗ (SIEUTHI):** giả sử một nhóm miễn phí món giá x nhưng có món y > x ở nhóm "sau" (rẻ hơn) bị trả tiền… đổi chỗ x, y không làm tăng tiền ⇒ có phương án tối ưu dạng "sắp giảm rồi chia nhóm liên tiếp".

---

## Bài tập
1. **SORTTANG / SORTGIAM / CHON** – luyện `sort` và hàm so sánh.
2. **XUATHIEN** – Q truy vấn số lần xuất hiện của x.
3. **TROCHOI2 (2024)**, **TPS (2023)**, **HVCON (2019)** – chặt nhị phân đáp án.
4. Cho n đoạn [l, r], chọn nhiều đoạn đôi một không giao nhau nhất. *(sort theo r, tham lam)*
