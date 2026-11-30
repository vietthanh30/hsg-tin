# Chương 8. Toán tổ hợp

*(Cẩm nang: EVENPAIR. Bộ đề: EVENPAIR 2022, CAPSO1, CAPSO2)*

## 8.1. Quy tắc cộng, quy tắc nhân, đếm phần bù

- **Cộng:** việc làm theo phương án A **hoặc** B (rời nhau) → |A| + |B|.
- **Nhân:** việc gồm bước 1 **rồi** bước 2 → |A| · |B|.
- **Phần bù:** đếm "không thỏa" dễ hơn → Tổng − (không thỏa).

**EVENPAIR (THT 2022):** số cặp 1 ≤ A ≤ B ≤ N với A·B chẵn. Tổng số cặp N(N+1)/2, trừ cặp cả hai lẻ: o(o+1)/2 với o = ⌈N/2⌉ → [lời giải](../phan-3-phan-dang-de/loi-giai/EVENPAIR/EVENPAIR.cpp).

## 8.2. Hoán vị, chỉnh hợp, tổ hợp

| Khái niệm | Công thức | Ý nghĩa |
|---|---|---|
| Hoán vị | n! | xếp n phần tử |
| Chỉnh hợp | A(n,k) = n!/(n−k)! | chọn k phần tử **có thứ tự** |
| Tổ hợp | C(n,k) = n!/(k!(n−k)!) | chọn k phần tử **không thứ tự** |
| Cặp không thứ tự | C(n,2) = n(n−1)/2 | số cặp i < j |

## 8.3. Tính C(n, k)

**Tam giác Pascal** (n ≤ 5000, có thể lấy mod): C(n,k) = C(n−1,k−1) + C(n−1,k).

```cpp
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long C[1001][1001];
int main() {
    for (int n = 0; n <= 1000; n++) {
        C[n][0] = 1;
        for (int k = 1; k <= n; k++) C[n][k] = (C[n - 1][k - 1] + C[n - 1][k]) % MOD;
    }
    cout << C[10][3] << " " << C[1000][500] << "\n";   // 120 ...
}
```

**Giai thừa + nghịch đảo** (n ≤ 10^6, mod nguyên tố): C(n,k) = n! · inv(k!) · inv((n−k)!).

```cpp
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
const int N = 1000000;
long long f[N + 1], inv_f[N + 1];
long long power(long long a, long long b) {
    long long r = 1; a %= MOD;
    for (; b; b >>= 1, a = a * a % MOD) if (b & 1) r = r * a % MOD;
    return r;
}
long long C(int n, int k) { return (k < 0 || k > n) ? 0 : f[n] * inv_f[k] % MOD * inv_f[n - k] % MOD; }
int main() {
    f[0] = 1;
    for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
    inv_f[N] = power(f[N], MOD - 2);
    for (int i = N; i > 0; i--) inv_f[i - 1] = inv_f[i] * i % MOD;
    cout << C(10, 3) << "\n";
}
```

## 8.4. Đếm cặp theo tần suất

Số cặp (i < j) có a_i = a_j: với mỗi giá trị xuất hiện c lần cộng c(c−1)/2. Số cặp có tổng chẵn: chọn 2 chẵn + chọn 2 lẻ.

## 8.5. Bao hàm – loại trừ
Xem Chương 3, mục 3.4.

---

## Bài tập
1. **EVENPAIR** (THT 2022). Làm thêm biến thể: A·B chia hết cho 3.
2. Đếm số cặp (i < j) có a_i + a_j chia hết cho k (n ≤ 10^5) – đếm theo số dư.
3. Đếm số tam giác tạo từ n điểm trên đường tròn: C(n, 3).
4. Đếm số đường đi từ (0,0) đến (m,n) chỉ đi phải/xuống: C(m+n, m).
