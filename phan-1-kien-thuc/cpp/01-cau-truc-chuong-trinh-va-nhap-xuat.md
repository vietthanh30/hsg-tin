# Bài 1. Cấu trúc chương trình và Nhập/Xuất

## 1. Khung chương trình dùng khi đi thi

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll a, b;
    cin >> a >> b;

    cout << a + b << '\n';
    return 0;
}
```

**Ghi nhớ:**

| Việc | Lưu ý |
|---|---|
| `#include <bits/stdc++.h>` | Nạp toàn bộ thư viện chuẩn (có sẵn trên MinGW/Code::Blocks). |
| `#define ll long long` | Viết `ll` cho gọn; dùng cho mọi số có thể vượt 2·10^9. |
| `ios::sync_with_stdio(false);` `cin.tie(nullptr);` | Tăng tốc `cin/cout`. Sau hai dòng này **không trộn** `scanf/printf` với `cin/cout`. |
| `'\n'` thay `endl` | `endl` xả bộ đệm mỗi lần nên rất chậm khi in 1e5 dòng. |
| Tên file | Phải **đúng** tên đề cho: `CATHINH.CPP`, `CATHINH.INP`, `CATHINH.OUT`. Sai tên là 0 điểm. |

### 1.1. Khi đề yêu cầu đọc/ghi file

Đề Hà Nội ghi "Vào từ thiết bị nhập chuẩn" → đọc bàn phím, dùng nguyên khung trên. Đề ghi "đọc từ tệp `X.INP`, ghi ra tệp `X.OUT`" → thêm hai dòng `freopen` ngay đầu `main`:

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    freopen("TENBAI.INP", "r", stdin);
    freopen("TENBAI.OUT", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll a, b;
    cin >> a >> b;

    cout << a + b << '\n';
    return 0;
}
```

> Khi chạy thử trên máy, đặt tạm `//` trước hai dòng `freopen` để gõ dữ liệu từ bàn phím; **nhớ bỏ `//` trước khi nộp**. Các lời giải mẫu trong tài liệu này đều đọc bàn phím (giống đề "thiết bị nhập chuẩn").

## 2. Các kiểu đọc dữ liệu hay gặp

### 2.1. Đọc n rồi đọc n số

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    int n;
    cin >> n;

    ll sum = 0;    // tổng có thể vượt int

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        sum += x;
    }

    cout << sum << '\n';
    return 0;
}
```

### 2.2. Đọc không biết trước số lượng (đọc tới hết file)

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll x, sum = 0;

    // Dừng khi hết dữ liệu
    while (cin >> x)
        sum += x;

    cout << sum << '\n';
    return 0;
}
```

### 2.3. Đọc cả dòng có dấu cách: `getline`

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    string line;
    getline(cin, line);    // QUAN TRỌNG: bỏ ký tự xuống dòng còn sót sau số n

    for (int i = 0; i < n; i++) {
        getline(cin, line);
        cout << line.size() << '\n';
    }

    return 0;
}
```

> **Bẫy kinh điển:** `cin >> n;` xong gọi ngay `getline` sẽ nhận được **xâu rỗng** (phần cuối dòng chứa n). Luôn gọi `getline` một lần "bỏ đi" trước.

### 2.4. Đọc từng dòng, mỗi dòng không biết có bao nhiêu số

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    string line;

    while (getline(cin, line)) {
        stringstream ss(line);
        ll x, s = 0;

        while (ss >> x)
            s += x;

        cout << s << '\n';
    }

    return 0;
}
```

## 3. Xuất dữ liệu có định dạng

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    double x = 3.14159;
    cout << fixed << setprecision(2) << x << '\n';    // 3.14

    int h = 8, m = 5;
    printf("%02d:%02d\n", h, m);                       // 08:05  (bài TG - HSG 2022)

    cout << setw(5) << setfill('0') << 42 << '\n';     // 00042
    return 0;
}
```

## 4. Nhập/xuất nhanh khi dữ liệu rất lớn (≥ 10^6 số)

`cin` sau khi `sync_with_stdio(false)` đã đủ nhanh cho ~10^7 số. Khi in rất nhiều dòng, dùng `'\n'` (không dùng `endl`) là đủ:

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        ll x;
        cin >> x;

        cout << x * 2 << '\n';
    }

    return 0;
}
```

---

## Bài tập

**1.1.** Nhập 3 số nguyên `a, b, c` (|a|,|b|,|c| ≤ 10^9) trên 3 dòng, in tổng. *(Đáp án cần `long long` vì tổng tới 3·10^9.)*

**1.2.** File `TONG.INP` chứa nhiều dòng, mỗi dòng có một số số nguyên. Ghi ra `TONG.OUT` tổng từng dòng.

**1.3.** Nhập `n` và `n` họ tên (có dấu cách). In ra họ tên dài nhất (nếu nhiều thì in người xuất hiện trước).

**1.4.** Nhập số giây `t` (t ≤ 10^9). In ra dạng `hh:mm:ss` (giờ có thể lớn hơn 99).

<details><summary>Lời giải 1.1</summary>

Tổng ba số tới 3·10^9 vượt giới hạn `int` (≈ 2,1·10^9) nên khai báo `long long`. `cin` bỏ qua dấu xuống dòng nên 3 dòng hay 1 dòng đều đọc được.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll a, b, c;
    cin >> a >> b >> c;

    cout << a + b + c << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 1.2</summary>

Đề bắt đọc/ghi file nên dùng `freopen`. Đọc **từng dòng** bằng `getline` (vì mỗi dòng có số lượng số khác nhau), rồi tách số trong dòng bằng `stringstream`. Dòng trống cho tổng 0.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    freopen("TONG.INP", "r", stdin);
    freopen("TONG.OUT", "w", stdout);

    string line;

    // Đọc từng dòng cho tới hết file
    while (getline(cin, line)) {
        stringstream ss(line);
        ll x, s = 0;

        while (ss >> x)
            s += x;

        cout << s << '\n';
    }

    return 0;
}
```

</details>

<details><summary>Lời giải 1.3</summary>

Họ tên có dấu cách nên phải dùng `getline`, và phải "nuốt" phần còn lại của dòng chứa n trước. So sánh bằng `>` để khi bằng nhau vẫn giữ người xuất hiện trước.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    string s, best = "";
    getline(cin, s);    // bỏ phần còn lại của dòng chứa n

    for (int i = 0; i < n; i++) {
        getline(cin, s);

        // File soạn trên Windows có thêm '\r' cuối dòng
        if (!s.empty() && s.back() == '\r')
            s.pop_back();

        if (s.size() > best.size())
            best = s;
    }

    cout << best << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 1.4</summary>

Giờ = t / 3600; phút = phần dư sau khi bỏ giờ, chia 60; giây = t % 60. `%02lld` in đủ 2 chữ số (giờ lớn hơn 99 vẫn in đủ).

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll t;
    cin >> t;

    ll h = t / 3600;
    ll m = t % 3600 / 60;
    ll s = t % 60;

    printf("%02lld:%02lld:%02lld\n", h, m, s);
    return 0;
}
```

</details>
