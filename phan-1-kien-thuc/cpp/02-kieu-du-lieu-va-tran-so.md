# Bài 2. Kiểu dữ liệu, phép toán và TRÀN SỐ

Tràn số là nguyên nhân mất điểm số 1 của học sinh. Đề Hà Nội **gần như năm nào** cũng có bài 1 với dữ liệu tới 10^9 – 10^18.

## 1. Bảng kiểu dữ liệu

| Kiểu | Phạm vi | Khi nào dùng |
|---|---|---|
| `int` | ≈ ±2,1·10^9 | chỉ số mảng, số ≤ 10^9 **và** không nhân với nhau |
| `long long` | ≈ ±9,2·10^18 | **mặc định** khi đề cho số ≥ 10^9 hoặc có phép nhân/tổng |
| `unsigned long long` | 0 … 1,8·10^19 | hiếm, khi cần gấp đôi phạm vi |
| `double` | ~15 chữ số chính xác | số thực; **không** dùng cho số nguyên lớn |
| `long double` | ~18 chữ số | `sqrtl`, so sánh phân số lớn |

> **Quy tắc vàng:** đề có số ≥ 10^9, có tổng của nhiều số, hoặc có phép nhân → dùng `long long` cho **mọi** biến liên quan.

> **Không dùng `__int128` khi thi HSG.** Đây là kiểu riêng của trình dịch GCC bản **64-bit**, không thuộc C++ chuẩn. Máy chấm (Themis kèm trình dịch cài sẵn) có thể là bản 32-bit, khi đó bài dùng `__int128` **lỗi biên dịch và mất trọn điểm**. Khi số vượt `long long`, dùng các cách ở mục 2 bên dưới: nhân Ấn Độ, so sánh bằng phép chia, hoặc xét dấu.

## 2. Các bẫy tràn số

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    int a = 1000000000, b = 1000000000;

    ll x = a * b;          // SAI: a * b tính bằng int rồi mới gán -> tràn
    ll y = 1LL * a * b;    // ĐÚNG
    ll z = (ll)a * b;      // ĐÚNG

    cout << x << ' ' << y << ' ' << z << '\n';

    // i * i tới 1e10 -> cần 1LL
    ll s = 0;

    for (int i = 1; i <= 100000; i++)
        s += 1LL * i * i;

    cout << s << '\n';
    return 0;
}
```

**Kiểm tra nhanh trước khi nộp:** với giới hạn lớn nhất, kết quả lớn cỡ nào? Ví dụ bài CATHINH: M·N ≤ 10^18 < 9,2·10^18 → `long long` vừa đủ.

**Khi tích vượt cả `long long`** (hai số tới 10^18, tích tới 10^36), có ba kỹ thuật thay cho `__int128`:

1. **Nhân Ấn Độ** để tính a·b mod m với a, b, m tới 10^18. Tách b theo các bit, cộng dồn a·2^k; mỗi phép cộng < 2·10^18 nên không tràn.
2. **So sánh bằng phép chia:** muốn kiểm tra a·b ≤ M (a > 0) thì kiểm tra b ≤ M / a (chia nguyên), không cần nhân.
3. **Xét dấu thay vì tính tích:** ví dụ bài MAXPRO1 chỉ cần biết cặp nào cho tích lớn nhất, nên không phải nhân ra.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll m;

// Nhân Ấn Độ: x * y % m với x, y >= 0, m <= 10^18
ll nhan(ll x, ll y) {
    if (y == 0)
        return 0;

    ll res = nhan(x, y / 2);
    res = (res * 2) % m;          // res * 2 < 2 * 10^18: không tràn

    if (y % 2 == 1)
        res = (res + x) % m;

    return res;
}

int main() {
    ll a = 1000000000000000000LL;
    ll b = 999999999999999999LL;
    m = 1000000007;

    // a * b mod m, dù a * b cỡ 10^36
    cout << nhan(a % m, b % m) << '\n';

    // So sánh a * b <= M mà không cần nhân
    ll M = 4000000000000000000LL;

    if (b <= M / a)
        cout << "a*b <= M\n";
    else
        cout << "a*b > M\n";

    return 0;
}
```

## 3. Chia nguyên, chia lấy dư, làm tròn

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll a = 17, b = 5;
    cout << a / b << ' ' << a % b << '\n';        // 3 2
    cout << -17 / 5 << ' ' << -17 % 5 << '\n';    // -3 -2  (C++ làm tròn về 0!)

    // Chia làm tròn lên với a, b > 0
    cout << (a + b - 1) / b << '\n';              // 4

    // Số dư luôn không âm (khi v có thể âm)
    ll m = 5, v = -17;
    cout << (v % m + m) % m << '\n';              // 3

    return 0;
}
```

## 4. Căn bậc hai chính xác cho số lớn

`sqrt` trả về `double`, với số ~10^18 có thể lệch ±1. Luôn hiệu chỉnh:

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll can_nguyen(ll x) {
    ll r = sqrtl((long double)x);

    while (r * r > x)
        r--;

    while ((r + 1) * (r + 1) <= x)
        r++;

    return r;
}

int main() {
    cout << can_nguyen(999999999999999999LL) << '\n';    // 999999999
    return 0;
}
```

## 5. So sánh số thực

Không so sánh `==` với số thực. Dùng sai số: `fabs(a - b) < 1e-9`. Tốt nhất: **biến đổi về số nguyên** (nhân chéo phân số) như bài HONSO, DRB.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    // So sánh a/b và c/d (b, d > 0) mà không dùng số thực
    ll a = 1, b = 3, c = 2, d = 6;

    if (a * d == c * b)
        cout << "bang nhau\n";

    return 0;
}
```

## 6. Thao tác bit cơ bản

| Biểu thức | Ý nghĩa |
|---|---|
| `x & 1` | x lẻ? |
| `x >> 1`, `x << 1` | chia 2, nhân 2 |
| `1 << k` | 2^k (dùng `1LL << k` khi k ≥ 31) |
| `mask >> i & 1` | bit thứ i của mask (dùng để duyệt tập con — bài TIMSO6) |
| `__builtin_popcount(x)` | số bit 1 |

---

## Bài tập

**2.1. (kiểu HOAHOC)** Cho A, B ≤ 10^18. In `A/3 + B/2` (phần nguyên). Hỏi: có tràn không?

**2.2.** Cho n ≤ 10^9 khay trứng, mỗi khay 12 quả. In số quả.

**2.3.** Cho a, b ≤ 10^9. In `a·b mod 10^9+7`.

**2.4.** Cho a, b, c (|·| ≤ 10^9). In phần nguyên của `(a + b + c) / 3` theo kiểu làm tròn xuống (kể cả khi âm).

**2.5. (kiểu DRB)** Hai robot ở vị trí S1, S2 chạy cùng chiều với vận tốc V1, V2. In phần nguyên thời gian gặp nhau, hoặc -1.

<details><summary>Lời giải 2.1</summary>

**Không tràn:** A/3 ≤ 3,4·10^17 và B/2 ≤ 5·10^17, nên tổng < 9,2·10^18 (giới hạn của `long long`). Điều bắt buộc là A, B phải khai báo `long long`, vì 10^18 không vừa `int`.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll A, B;
    cin >> A >> B;

    // A / 3 <= 3.4 * 10^17, B / 2 <= 5 * 10^17 -> tổng không tràn long long
    cout << A / 3 + B / 2 << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 2.2</summary>

12·10^9 > 2,1·10^9 nên `int` tràn; dùng `long long` (hoặc viết `12LL * n`).

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll n;
    cin >> n;

    // n * 12 tới 1.2 * 10^10 > 2.1 * 10^9 -> int sẽ tràn
    cout << n * 12 << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 2.3</summary>

a·b ≤ 10^18 vẫn vừa `long long`; lấy dư từng thừa số trước khi nhân là thói quen tốt (khi a, b đã là số dư < 10^9+7 thì tích luôn < 10^18).

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll MOD = 1000000007;

int main() {
    ll a, b;
    cin >> a >> b;

    // Lấy dư từng số trước khi nhân cho an toàn
    cout << (a % MOD) * (b % MOD) % MOD << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 2.4</summary>

Tổng tới 3·10^9 → `long long`. C++ chia số âm làm tròn **về 0** (−7/3 = −2), nên phải tự lùi thêm 1 khi tổng âm và không chia hết.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Chia làm tròn xuống, b > 0
ll chia_xuong(ll a, ll b) {
    ll q = a / b;    // C++ làm tròn về 0

    // a âm, không chia hết -> lùi thêm 1
    if (a % b != 0 && a < 0)
        q--;

    return q;
}

int main() {
    ll a, b, c;
    cin >> a >> b >> c;

    // -7 / 3: C++ cho -2, đúng phải là -3
    cout << chia_xuong(a + b + c, 3) << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 2.5</summary>

Robot ở phía sau đuổi kịp chỉ khi chạy nhanh hơn; thời gian = khoảng cách / hiệu vận tốc, cả hai đều dương nên phép chia nguyên chính là phần nguyên. Các trường hợp còn lại in −1. Input theo đề DRB: 4 dòng S1, V1, S2, V2.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll s1, v1, s2, v2;
    cin >> s1 >> v1 >> s2 >> v2;

    // Robot đi sau chỉ đuổi kịp khi chạy nhanh hơn
    if (s1 < s2 && v1 > v2)
        cout << (s2 - s1) / (v1 - v2) << '\n';
    else if (s2 < s1 && v2 > v1)
        cout << (s1 - s2) / (v2 - v1) << '\n';
    else
        cout << -1 << '\n';

    return 0;
}
```

</details>
