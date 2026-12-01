# Bài 4. Mảng, vector, pair, struct

## 1. Mảng tĩnh và vector

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1000005;
int a[MAXN];                // mảng lớn khai báo NGOÀI main (vùng nhớ toàn cục, tự = 0)

int main() {
    int n; cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];   // đánh chỉ số từ 1 cho dễ làm tiền tố

    vector<long long> v(n + 1, 0);               // vector cấp phát động, khởi tạo 0
    vector<vector<int>> g(5, vector<int>(7, 0)); // mảng 2 chiều 5 x 7
    v.push_back(10);
    cout << v.size() << " " << g[4][6] << "\n";
}
```

| Lưu ý | Chi tiết |
|---|---|
| Mảng lớn trong `main` | dễ **tràn stack** (> ~1–8 MB). Khai báo toàn cục hoặc dùng `vector`. |
| Bộ nhớ | `int` = 4 byte, `long long` = 8 byte. Mảng `long long` 10^7 phần tử = 80 MB. |
| Mảng 2 chiều 5000×5000 `int` | = 100 MB → thường **vượt** giới hạn (bài ITABLE1 phải xử lý từng hàng). |
| Truy cập ngoài mảng | không báo lỗi mà cho kết quả sai/ chết chương trình → luôn khai báo dư vài phần tử. |

## 2. pair và sắp xếp theo nhiều khóa

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    // (kích thước, giá trị) - bài TL: sắp xếp tranh theo kích thước
    vector<pair<long long, long long>> p = {{9, 2}, {2, 3}, {4, 5}};
    sort(p.begin(), p.end());              // sắp theo first, bằng nhau thì theo second
    for (auto [a, b] : p) cout << a << ":" << b << " ";
    cout << "\n";
}
```

## 3. struct và hàm so sánh

```cpp
#include <bits/stdc++.h>
using namespace std;
struct HocSinh {
    string ten;
    int diem, tuoi;
};
int main() {
    vector<HocSinh> ds = {{"An", 9, 15}, {"Binh", 9, 14}, {"Chi", 10, 15}};
    // điểm giảm dần, bằng điểm thì tuổi tăng dần
    sort(ds.begin(), ds.end(), [](const HocSinh &x, const HocSinh &y) {
        if (x.diem != y.diem) return x.diem > y.diem;
        return x.tuoi < y.tuoi;
    });
    for (auto &h : ds) cout << h.ten << " ";
    cout << "\n";   // Chi Binh An
}
```

> Hàm so sánh phải là "nhỏ hơn nghiêm ngặt": **không** được trả `true` khi hai phần tử bằng nhau (dùng `>=` sẽ làm chương trình chết).

## 4. Mảng 2 chiều – duyệt 4/8 hướng

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m = 3, n = 4;
    vector<vector<int>> a(m, vector<int>(n, 1));
    const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    int i = 1, j = 1, s = 0;
    for (int d = 0; d < 4; d++) {
        int u = i + dx[d], v = j + dy[d];
        if (u >= 0 && u < m && v >= 0 && v < n) s += a[u][v];   // kiểm tra trong bảng
    }
    cout << s << "\n";
}
```

---

## Bài tập

**4.1. (DIEMTHUONG – HSG 2016)** Cho dãy a. Với mỗi k từ 1 đến n in max(a1..ak).

**4.2. (TANGQUA – HSG 2018)** Cho n số đôi một khác nhau, |ai| ≤ 10^5. Đếm số cặp có tổng 0. *(gợi ý: mảng đánh dấu dịch chỉ số +10^5)*

**4.3. (VOTE – HSG 2021)** Bảng N×N ký tự 'X'/'0', đếm số 'X' mỗi cột, in những cột nhiều nhất.

**4.4. (DCC – HSG 2016)** Bảng m×n các loại cây, giữ lại các cây thuộc một dãy ≥ t cây liền nhau cùng loại theo hàng hoặc cột. Đếm số cây phải di chuyển.

<details><summary>Lời giải 4.1</summary>

Max của a1..ak = max(max của a1..a(k−1), ak), nên cập nhật một biến `mx` trong lúc đọc, không cần lưu mảng. Đề DIEMTHUONG in tất cả trên **một dòng**.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    int mx = 0;                     // a[i] dương nên 0 là "âm vô cùng"
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        mx = max(mx, x);            // max của a1..ak cập nhật dần, không cần lưu mảng
        cout << mx << (i + 1 < n ? " " : "\n");
    }
}
```

</details>

<details><summary>Lời giải 4.2</summary>

Các số khác nhau đôi một, |a| ≤ 10^5: đánh dấu `has[x + 10^5]` (dịch chỉ số để số âm thành chỉ số không âm), rồi đếm x > 0 có cả x và −x. n tới 10^6 nên tắt đồng bộ `cin`.

```cpp
#include <bits/stdc++.h>
using namespace std;
const int OFF = 100000;
bool has[2 * OFF + 1];              // has[x + OFF] = true nếu x có trong dãy
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);   // n tới 10^6
    int n; cin >> n;
    for (int i = 0; i < n; i++) { int x; cin >> x; has[x + OFF] = true; }
    int cnt = 0;
    for (int x = 1; x <= OFF; x++) if (has[x + OFF] && has[-x + OFF]) cnt++;
    cout << cnt << "\n";
}
```

</details>

<details><summary>Lời giải 4.3</summary>

`cnt[j]` = số phiếu của người j. Đề nói phiếu không hợp lệ coi như không bầu, nên chỉ ô đúng bằng "X" mới được tính. Bảng tới 5000 × 5000 = 25 triệu ô (khoảng 50 MB) nên tự đọc qua bộ đệm `fread`; `getchar` trên macOS mất gần 2 giây.

```cpp
#include <bits/stdc++.h>
using namespace std;
// 25 triệu ô (~50 MB) -> tự đọc qua bộ đệm fread, nhanh hơn cin/getchar nhiều lần.
static char buf[1 << 16];
int len = 0, pos = 0;
int gc() {
    if (pos == len) { len = fread(buf, 1, sizeof buf, stdin); pos = 0; if (len <= 0) return EOF; }
    return buf[pos++];
}
int cnt[5005];
int main() {
    int n = 0, ch = gc();
    while (ch < '0' || ch > '9') ch = gc();
    while (ch >= '0' && ch <= '9') { n = n * 10 + (ch - '0'); ch = gc(); }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t') ch = gc();
            int dai = 0; bool toanX = true;          // một ô = một "từ" ngăn bởi dấu cách
            while (ch != EOF && ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t') {
                if (ch != 'X') toanX = false;
                dai++; ch = gc();
            }
            if (toanX && dai == 1) cnt[j]++;        // chỉ đúng "X" là phiếu hợp lệ
        }
    int mx = *max_element(cnt, cnt + n), soNguoi = 0;
    for (int j = 0; j < n; j++) if (cnt[j] == mx) soNguoi++;
    printf("%d %d\n", soNguoi, mx);
    bool dau = true;
    for (int j = 0; j < n; j++)
        if (cnt[j] == mx) { printf(dau ? "%d" : " %d", j + 1); dau = false; }
    printf("\n");
}
```

</details>

<details><summary>Lời giải 4.4</summary>

Quét từng hàng tìm các "đoạn chạy" cùng loại [j, k); đoạn nào có cây và dài ≥ t thì đánh dấu giữ lại. Làm tương tự với từng cột. Đáp số = số ô có cây mà chưa được đánh dấu. Với ví dụ của đề DCC cho 10.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m, n, t; cin >> m >> n >> t;
    vector<vector<int>> a(m, vector<int>(n));
    for (auto &r : a) for (auto &x : r) cin >> x;
    vector<vector<bool>> keep(m, vector<bool>(n, false));
    for (int i = 0; i < m; i++)                       // các dãy theo hàng
        for (int j = 0; j < n;) {
            int k = j; while (k < n && a[i][k] == a[i][j]) k++;   // [j, k) cùng loại
            if (a[i][j] != 0 && k - j >= t) for (int c = j; c < k; c++) keep[i][c] = true;
            j = k;
        }
    for (int j = 0; j < n; j++)                       // các dãy theo cột
        for (int i = 0; i < m;) {
            int k = i; while (k < m && a[k][j] == a[i][j]) k++;
            if (a[i][j] != 0 && k - i >= t) for (int r = i; r < k; r++) keep[r][j] = true;
            i = k;
        }
    int cnt = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (a[i][j] && !keep[i][j]) cnt++;
    cout << cnt << "\n";
}
```

</details>
