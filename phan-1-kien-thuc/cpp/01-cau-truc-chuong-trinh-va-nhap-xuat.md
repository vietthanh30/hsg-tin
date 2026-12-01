# Bài 1. Cấu trúc chương trình và Nhập/Xuất

## 1. Khung chương trình dùng khi đi thi

```cpp
#include <bits/stdc++.h>      // nạp toàn bộ thư viện chuẩn (có sẵn trên MinGW/Code::Blocks)
using namespace std;

int main() {
    ios::sync_with_stdio(false);  // tăng tốc cin/cout
    cin.tie(nullptr);

    // Đọc/ghi file nếu có file .INP, nếu không thì dùng bàn phím/màn hình.
    if (fopen("TENBAI.INP", "r")) {
        freopen("TENBAI.INP", "r", stdin);
        freopen("TENBAI.OUT", "w", stdout);
    }

    long long a, b;
    cin >> a >> b;
    cout << a + b << "\n";
    return 0;
}
```

**Ghi nhớ:**

| Việc | Lưu ý |
|---|---|
| Tên file | Phải **đúng** tên đề cho: `CATHINH.CPP`, `CATHINH.INP`, `CATHINH.OUT`. Sai tên là 0 điểm. |
| `freopen` | Để đọc/ghi file. Dùng `if (fopen(...))` để vừa chạy thử trên máy (gõ tay) vừa nộp bài được. |
| `"\n"` thay `endl` | `endl` xả bộ đệm mỗi lần nên rất chậm khi in 1e5 dòng. |
| `sync_with_stdio(false)` | Sau dòng này **không trộn** `scanf/printf` với `cin/cout`. |

> Đề Hà Nội ghi "Vào từ thiết bị nhập chuẩn" → đọc bàn phím; ghi "đọc từ tệp X.INP" → dùng file. Khung trên làm được **cả hai**.

## 2. Các kiểu đọc dữ liệu hay gặp

### 2.1. Đọc n rồi đọc n số

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    cout << accumulate(a.begin(), a.end(), 0LL) << "\n";  // chú ý 0LL, không phải 0
}
```

### 2.2. Đọc không biết trước số lượng (đọc tới hết file)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long x, sum = 0;
    while (cin >> x) sum += x;   // dừng khi hết dữ liệu
    cout << sum << "\n";
}
```

### 2.3. Đọc cả dòng có dấu cách: `getline`

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    string line;
    getline(cin, line);          // QUAN TRỌNG: bỏ ký tự xuống dòng còn sót sau số n
    for (int i = 0; i < n; i++) {
        getline(cin, line);
        cout << line.size() << "\n";
    }
}
```

> **Bẫy kinh điển:** `cin >> n;` xong gọi ngay `getline` sẽ nhận được **xâu rỗng** (phần cuối dòng chứa n). Luôn gọi `getline` một lần "bỏ đi" trước.

### 2.4. Đọc từng dòng, mỗi dòng không biết có bao nhiêu số

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        long long x, s = 0;
        while (ss >> x) s += x;
        cout << s << "\n";
    }
}
```

## 3. Xuất dữ liệu có định dạng

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    double x = 3.14159;
    cout << fixed << setprecision(2) << x << "\n";   // 3.14
    int h = 8, m = 5;
    printf("%02d:%02d\n", h, m);                      // 08:05  (bài TG - HSG 2022)
    cout << setw(5) << setfill('0') << 42 << "\n";    // 00042
}
```

## 4. Nhập/xuất nhanh khi dữ liệu rất lớn (≥ 10^6 số)

`cin` sau khi `sync_with_stdio(false)` đã đủ nhanh cho ~10^7 số. Khi in nhiều dòng, gom vào một `string` rồi in một lần:

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int q; cin >> q;
    string out;
    while (q--) { long long x; cin >> x; out += to_string(x * 2); out += '\n'; }
    cout << out;
}
```

---

## Bài tập

**1.1.** Nhập 3 số nguyên `a, b, c` (|a|,|b|,|c| ≤ 10^9) trên 3 dòng, in tổng. *(Đáp án cần `long long` vì tổng tới 3·10^9.)*

**1.2.** File `TONG.INP` chứa nhiều dòng, mỗi dòng có một số số nguyên. Ghi ra `TONG.OUT` tổng từng dòng.

**1.3.** Nhập `n` và `n` họ tên (có dấu cách). In ra họ tên dài nhất (nếu nhiều thì in người xuất hiện trước).

**1.4.** Nhập số giây `t` (t ≤ 10^9). In ra dạng `hh:mm:ss` (giờ có thể lớn hơn 99).

<details><summary>Lời giải 1.1</summary>

Tổng ba số tới 3·10^9 vượt giới hạn `int` (≈ 2,1·10^9) nên khai báo `long long`.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b, c;              // tổng tới 3·10^9 > 2·10^9 (giới hạn int) -> phải long long
    cin >> a >> b >> c;             // cin bỏ qua dấu xuống dòng, 3 dòng hay 1 dòng đều đọc được
    cout << a + b + c << "\n";
}
```

</details>

<details><summary>Lời giải 1.2</summary>

Đọc **từng dòng** bằng `getline` (vì mỗi dòng có số lượng số khác nhau), rồi tách số trong dòng bằng `stringstream`. Dòng trống cho tổng 0.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    ifstream fin("TONG.INP");
    ofstream fout("TONG.OUT");
    string line;
    while (getline(fin, line)) {    // đọc từng dòng cho tới hết file
        stringstream ss(line);      // tách các số trong dòng
        long long x, s = 0;
        while (ss >> x) s += x;
        fout << s << "\n";
    }
}
```

</details>

<details><summary>Lời giải 1.3</summary>

Họ tên có dấu cách nên phải dùng `getline`, và phải "nuốt" phần còn lại của dòng chứa n trước. So sánh bằng `>` để khi bằng nhau vẫn giữ người xuất hiện trước.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    string s, best;
    getline(cin, s);                // bỏ phần còn lại của dòng chứa n
    for (int i = 0; i < n; i++) {
        getline(cin, s);
        if (!s.empty() && s.back() == '\r') s.pop_back();   // file soạn trên Windows
        if (s.size() > best.size()) best = s;               // > (không phải >=): giữ người trước
    }
    cout << best << "\n";
}
```

</details>

<details><summary>Lời giải 1.4</summary>

Giờ = t / 3600; phút = phần dư sau khi bỏ giờ, chia 60; giây = t % 60. `%02lld` in đủ 2 chữ số (giờ lớn hơn 99 vẫn in đủ).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long t; cin >> t;
    long long h = t / 3600, m = t % 3600 / 60, s = t % 60;
    printf("%02lld:%02lld:%02lld\n", h, m, s);   // %02lld: ít nhất 2 chữ số, thêm 0 bên trái
}
```

</details>
