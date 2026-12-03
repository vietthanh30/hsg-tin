# Bài 6. Thư viện STL – "vũ khí" của người thi C++

Dùng STL đúng chỗ giúp code ngắn, ít lỗi, và đủ nhanh. Bảng tóm tắt:

| Cấu trúc | Thao tác chính | Độ phức tạp | Bài trong bộ đề |
|---|---|---|---|
| `vector` | `push_back`, `[]`, `size` | O(1) | mọi bài |
| `sort` | sắp xếp | O(n log n) | TL, SIEUTHI, CHIANHOM |
| `lower_bound/upper_bound` | tìm kiếm nhị phân | O(log n) | DAYDEN, TIMSO6 |
| `set` / `multiset` | thêm, xóa, tìm, phần tử nhỏ nhất | O(log n) | MM1, TICHNN |
| `map` | đếm theo khóa bất kỳ | O(log n) | BONUS2, DCB |
| `unordered_map` | như map, không sắp xếp | O(1) trung bình | ROBOT4 |
| `queue` | BFS | O(1) | BANGSO1 |
| `stack` | ngoặc, phần tử gần nhất | O(1) | |
| `deque` | min/max trên cửa sổ trượt | O(1) | |
| `priority_queue` | lấy phần tử lớn nhất liên tục | O(log n) | |

## 1. sort, reverse, unique, min/max

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {5, 1, 4, 1, 5, 9, 2};
    sort(a.begin(), a.end());                          // 1 1 2 4 5 5 9
    sort(a.begin(), a.end(), greater<int>());          // giảm dần
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());      // bỏ trùng (sau khi sort): 1 2 4 5 9
    cout << *max_element(a.begin(), a.end()) << " "
         << accumulate(a.begin(), a.end(), 0LL) << " "
         << max({3, 7, 2}) << "\n";
}
```

## 2. lower_bound / upper_bound (mảng ĐÃ sắp xếp)

- `lower_bound(x)` → phần tử đầu tiên **≥ x**
- `upper_bound(x)` → phần tử đầu tiên **> x**
- Số phần tử trong đoạn [L, R] = `upper_bound(R) - lower_bound(L)` (bài DAYDEN)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {1, 3, 3, 5, 8};
    int L = 2, R = 5;
    cout << upper_bound(a.begin(), a.end(), R) - lower_bound(a.begin(), a.end(), L) << "\n";  // 3
    // phần tử lớn nhất <= x:
    int x = 4;
    auto it = upper_bound(a.begin(), a.end(), x);
    if (it != a.begin()) cout << *prev(it) << "\n";   // 3
}
```

## 3. set và multiset

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    set<int> s = {5, 1, 3};
    s.insert(3);                       // không thêm trùng
    cout << s.size() << " " << *s.begin() << " " << *s.rbegin() << "\n";  // 3 1 5
    cout << s.count(3) << "\n";        // 1
    auto it = s.lower_bound(2);        // 3
    cout << *it << "\n";
    multiset<int> ms = {2, 2, 7};
    ms.erase(ms.find(2));              // xóa MỘT phần tử 2 (ms.erase(2) xóa tất cả)
    cout << ms.size() << "\n";         // 2
}
```

## 4. map – đếm tần suất

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {1000000000000LL, 5, 5, -3, 5};
    map<long long, int> cnt;
    for (auto x : a) cnt[x]++;
    for (auto [v, c] : cnt) cout << v << ":" << c << " ";   // duyệt theo khóa tăng dần
    cout << "\n";
}
```

## 5. queue, stack, deque, priority_queue

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    queue<int> q; q.push(1); q.push(2); cout << q.front(); q.pop();
    stack<int> st; st.push(1); st.push(2); cout << st.top(); st.pop();
    deque<int> dq; dq.push_back(1); dq.push_front(0); cout << dq.front() << dq.back();
    priority_queue<int> pq; pq.push(3); pq.push(9); cout << pq.top();               // 9 (lớn nhất)
    priority_queue<int, vector<int>, greater<int>> mn; mn.push(3); mn.push(9); cout << mn.top();  // 3
    cout << "\n";
}
```

## 6. next_permutation – sinh hoán vị

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> p = {1, 2, 3};          // phải sort trước để sinh đủ
    do {
        for (int x : p) cout << x;
        cout << " ";
    } while (next_permutation(p.begin(), p.end()));   // 123 132 213 231 312 321
    cout << "\n";
}
```

---

## Bài tập

**6.1. (CHUDE – HSG 2020)** Đếm số giá trị khác nhau trong dãy n ≤ 10^6 số (làm 2 cách: `sort+unique` và mảng đánh dấu).

**6.2. (TAMBIA – HSG 2018)** Bảng m×n số, lật một số thì mọi tấm cùng số bị lật. Được lật ≤ k lần, hỏi lật được nhiều nhất bao nhiêu tấm. *(đếm tần suất → sort giảm → cộng k giá trị đầu)*

**6.3.** Cho n số và q truy vấn x: in số phần tử ≤ x.

**6.4. (HONSO – THT 2022)** Cho 3 số nguyên, hoán vị thành hỗn số a b/c (c ≠ 0) lớn nhất. *(dùng `next_permutation`; so sánh phân số mà không tràn `long long`)*

<details><summary>Lời giải 6.1</summary>

Cách 1: `sort` rồi `unique` (dồn các giá trị khác nhau lên đầu), O(n log n). Cách 2: ai ≤ 10^6 nên dùng mảng đánh dấu `seen`, O(n). Với n = 10^6 nhớ tắt đồng bộ `cin`.

**Cách 1:**

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {                          // Cách 1: sort + unique, O(n log n)
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<int> a(n); for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    cout << unique(a.begin(), a.end()) - a.begin() << "\n";   // unique dồn phần tử khác nhau lên đầu
}
```

**Cách 2:**

```cpp
#include <bits/stdc++.h>
using namespace std;
bool seen[1000001];                   // ai ≤ 10^6 -> mảng đánh dấu, O(n)
int main() {                          // Cách 2: mảng đánh dấu
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    int dem = 0;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        if (!seen[x]) { seen[x] = true; dem++; }   // lần đầu gặp x
    }
    cout << dem << "\n";
}
```

</details>

<details><summary>Lời giải 6.2</summary>

Lật một tấm ghi v thì mọi tấm ghi v đều lật, nên mỗi lần lật được đúng "số tấm ghi v". Đếm tần suất bằng `map`, sắp giảm dần, cộng k giá trị đầu. Ví dụ của đề TAMBIA cho 13.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m, n; long long k; cin >> m >> n >> k;
    map<int, long long> cnt;                      // cnt[giá trị] = số tấm ghi giá trị đó
    for (int i = 0; i < m * n; i++) { int x; cin >> x; cnt[x]++; }
    vector<long long> f;
    for (auto [v, c] : cnt) f.push_back(c);
    sort(f.rbegin(), f.rend());                   // giảm dần
    long long s = 0;
    for (long long i = 0; i < (long long)f.size() && i < k; i++) s += f[i];   // lật k giá trị nhiều tấm nhất
    cout << s << "\n";
}
```

</details>

<details><summary>Lời giải 6.3</summary>

Sắp xếp một lần; với mỗi truy vấn x, `upper_bound` trả vị trí phần tử đầu tiên > x, nên số phần tử ≤ x chính là vị trí đó. O((n + q) log n). Input: n, dãy a, q, rồi q số x.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<long long> a(n); for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    int q; cin >> q;
    while (q--) {
        long long x; cin >> x;
        // upper_bound: vị trí phần tử đầu tiên > x -> trước nó toàn phần tử ≤ x
        cout << upper_bound(a.begin(), a.end(), x) - a.begin() << "\n";
    }
}
```

</details>

<details><summary>Lời giải 6.4</summary>

Thử cả 6 hoán vị bằng `next_permutation`, bỏ hoán vị có c = 0. Giá trị hỗn số là (a·c + b)/c, tử số tới 10^18. Nếu nhân chéo hai phân số thì tích tới 10^27, tràn `long long`. **Không dùng `__int128`** (xem Bài 2). Thay vào đó, viết mỗi phân số thành *phần nguyên q + phần dư r/d* (d > 0, 0 ≤ r < d), so q trước; nếu bằng nhau mới so r₁·d₂ với r₂·d₁. Vì r < d ≤ 10^9 nên tích < 10^18, không tràn.

```cpp
#include <bits/stdc++.h>
using namespace std;
struct HonSo { long long q, r, d; };            // giá trị = q + r/d
HonSo tao(long long a, long long b, long long c) {
    long long t = a * c + b, d = c;              // |a*c + b| <= 10^18 + 10^9: vừa long long
    if (d < 0) { t = -t; d = -d; }               // đưa mẫu về dương
    long long q = t / d, r = t % d;
    if (r < 0) { q--; r += d; }                  // C++ chia làm tròn về 0 -> chỉnh thành làm tròn xuống
    return {q, r, d};
}
bool lonHon(HonSo x, HonSo y) {
    if (x.q != y.q) return x.q > y.q;
    return x.r * y.d > y.r * x.d;                // r < d <= 10^9 -> tích < 10^18
}
int main() {
    vector<long long> v(3); for (auto &x : v) cin >> x;
    sort(v.begin(), v.end());                    // next_permutation cần bắt đầu từ dãy tăng
    bool found = false; long long A = 0, B = 0, C = 1; HonSo best{};
    do {
        long long a = v[0], b = v[1], c = v[2];
        if (c == 0) continue;                    // trong do-while, continue nhảy tới điều kiện
        HonSo h = tao(a, b, c);
        if (!found || lonHon(h, best)) { found = true; best = h; A = a; B = b; C = c; }
    } while (next_permutation(v.begin(), v.end()));
    if (!found) cout << -1 << "\n"; else cout << A << " " << B << " " << C << "\n";
}
```

</details>
