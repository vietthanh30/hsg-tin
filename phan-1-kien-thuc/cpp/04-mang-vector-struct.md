# Bài 4. Mảng, vector, pair, struct

## 1. Mảng tĩnh và vector

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAXN = 1000005;

int a[MAXN];    // mảng lớn khai báo NGOÀI main (vùng nhớ toàn cục, tự bằng 0)

int main() {
    int n;
    cin >> n;

    // Đánh chỉ số từ 1 cho dễ làm tiền tố
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    vector<ll> v(n + 1, 0);                        // vector cấp phát động, khởi tạo 0
    vector<vector<int>> g(5, vector<int>(7, 0));   // mảng 2 chiều 5 x 7

    v.push_back(10);

    cout << v.size() << ' ' << g[4][6] << '\n';
    return 0;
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

#define ll long long

int main() {
    // (kích thước, giá trị) - bài TL: sắp xếp tranh theo kích thước
    vector<pair<ll, ll>> p = {{9, 2}, {2, 3}, {4, 5}};

    // Sắp theo first, bằng nhau thì theo second
    sort(p.begin(), p.end());

    for (int i = 0; i < (int)p.size(); i++)
        cout << p[i].first << ':' << p[i].second << ' ';

    cout << '\n';
    return 0;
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

// Điểm giảm dần, bằng điểm thì tuổi tăng dần
bool cmp(const HocSinh &x, const HocSinh &y) {
    if (x.diem != y.diem)
        return x.diem > y.diem;

    return x.tuoi < y.tuoi;
}

int main() {
    vector<HocSinh> ds = {{"An", 9, 15}, {"Binh", 9, 14}, {"Chi", 10, 15}};

    sort(ds.begin(), ds.end(), cmp);

    for (HocSinh h : ds)
        cout << h.ten << ' ';

    cout << '\n';    // Chi Binh An
    return 0;
}
```

> Hàm so sánh phải là "nhỏ hơn nghiêm ngặt": **không** được trả `true` khi hai phần tử bằng nhau (dùng `>=` sẽ làm chương trình chết).

## 4. Mảng 2 chiều – duyệt 4/8 hướng

```cpp
#include <bits/stdc++.h>
using namespace std;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int main() {
    int m = 3, n = 4;
    vector<vector<int>> a(m, vector<int>(n, 1));

    int i = 1, j = 1, s = 0;

    for (int d = 0; d < 4; d++) {
        int u = i + dx[d];
        int v = j + dy[d];

        // Kiểm tra ô (u, v) còn trong bảng
        if (u >= 0 && u < m && v >= 0 && v < n)
            s += a[u][v];
    }

    cout << s << '\n';
    return 0;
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int mx = 0;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        mx = max(mx, x);

        cout << mx;
        if (i < n)
            cout << ' ';
    }

    cout << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 4.2</summary>

Các số khác nhau đôi một, |a| ≤ 10^5: đánh dấu `co[x + 10^5]` (dịch chỉ số để số âm thành chỉ số không âm), rồi đếm x > 0 có cả x và −x. n tới 10^6 nên tắt đồng bộ `cin`.

```cpp
#include <bits/stdc++.h>
using namespace std;

const int OFF = 100000;

bool co[2 * OFF + 1];    // co[x + OFF] = true nếu x có trong dãy

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        co[x + OFF] = true;
    }

    int ans = 0;

    for (int x = 1; x <= OFF; x++)
        if (co[x + OFF] && co[-x + OFF])
            ans++;

    cout << ans << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 4.3</summary>

`d[j]` = số phiếu của người j. Đề nói phiếu không hợp lệ coi như không bầu, nên chỉ ô đúng bằng "X" mới được tính. Bảng tới 5000 × 5000 = 25 triệu ô (khoảng 50 MB) nên tự đọc qua bộ đệm `fread`; `getchar` trên macOS mất gần 2 giây.

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 5005;

int d[N];    // d[j] = số phiếu của người j

// Bảng có tới 25 triệu ô nên đọc từng ký tự qua bộ đệm fread cho nhanh
char buf[1 << 16];
int len = 0, pos = 0;

int doc_ky_tu() {
    if (pos == len) {
        len = fread(buf, 1, sizeof(buf), stdin);
        pos = 0;

        if (len <= 0)
            return EOF;
    }

    return buf[pos++];
}

bool la_trang(int c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

int main() {
    int n = 0;
    int c = doc_ky_tu();

    while (!isdigit(c))
        c = doc_ky_tu();

    while (isdigit(c)) {
        n = n * 10 + (c - '0');
        c = doc_ky_tu();
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            while (la_trang(c))
                c = doc_ky_tu();

            // Một ô là một cụm ký tự; chỉ đúng "X" mới là phiếu hợp lệ
            int dai = 0;
            bool toan_x = true;

            while (c != EOF && !la_trang(c)) {
                if (c != 'X')
                    toan_x = false;

                dai++;
                c = doc_ky_tu();
            }

            if (toan_x && dai == 1)
                d[j]++;
        }
    }

    int ma = 0;

    for (int j = 1; j <= n; j++)
        ma = max(ma, d[j]);

    int r = 0;

    for (int j = 1; j <= n; j++)
        if (d[j] == ma)
            r++;

    printf("%d %d\n", r, ma);

    bool dau = true;

    for (int j = 1; j <= n; j++) {
        if (d[j] == ma) {
            if (!dau)
                printf(" ");

            printf("%d", j);
            dau = false;
        }
    }

    printf("\n");
    return 0;
}
```

</details>

<details><summary>Lời giải 4.4</summary>

Quét từng hàng tìm các "đoạn chạy" cùng loại [j, k); đoạn nào có cây và dài ≥ t thì đánh dấu giữ lại. Làm tương tự với từng cột. Đáp số = số ô có cây mà chưa được đánh dấu. Với ví dụ của đề DCC cho 10.

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 105;

int m, n, t;
int a[N][N];
bool giu[N][N];

int main() {
    cin >> m >> n >> t;

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];

    // Các dãy theo hàng: [j, k) cùng loại
    for (int i = 1; i <= m; i++) {
        int j = 1;

        while (j <= n) {
            int k = j;

            while (k <= n && a[i][k] == a[i][j])
                k++;

            if (a[i][j] != 0 && k - j >= t)
                for (int c = j; c < k; c++)
                    giu[i][c] = true;

            j = k;
        }
    }

    // Các dãy theo cột
    for (int j = 1; j <= n; j++) {
        int i = 1;

        while (i <= m) {
            int k = i;

            while (k <= m && a[k][j] == a[i][j])
                k++;

            if (a[i][j] != 0 && k - i >= t)
                for (int r = i; r < k; r++)
                    giu[r][j] = true;

            i = k;
        }
    }

    int ans = 0;

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            if (a[i][j] != 0 && !giu[i][j])
                ans++;

    cout << ans << '\n';
    return 0;
}
```

</details>
