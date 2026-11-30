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

<details><summary>Lời giải 4.2</summary>

```cpp
#include <bits/stdc++.h>
using namespace std;
const int OFF = 100000;
bool has[2 * OFF + 1];
int main() {
    int n; cin >> n;
    for (int i = 0; i < n; i++) { int x; cin >> x; has[x + OFF] = true; }
    int cnt = 0;
    for (int x = 1; x <= OFF; x++) if (has[x + OFF] && has[-x + OFF]) cnt++;
    cout << cnt << "\n";
}
```
</details>

<details><summary>Lời giải 4.4</summary>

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
            int k = j; while (k < n && a[i][k] == a[i][j]) k++;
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
