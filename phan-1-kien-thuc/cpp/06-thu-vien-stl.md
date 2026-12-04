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

#define ll long long

int main() {
    vector<int> a = {5, 1, 4, 1, 5, 9, 2};

    sort(a.begin(), a.end());                        // 1 1 2 4 5 5 9
    sort(a.begin(), a.end(), greater<int>());        // giảm dần

    // Bỏ trùng (phải sort trước): 1 2 4 5 9
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());

    cout << *max_element(a.begin(), a.end()) << ' ';
    cout << accumulate(a.begin(), a.end(), 0LL) << ' ';
    cout << max({3, 7, 2}) << '\n';

    return 0;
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

    // Số phần tử trong đoạn [L, R]
    int L = 2, R = 5;
    cout << upper_bound(a.begin(), a.end(), R) - lower_bound(a.begin(), a.end(), L) << '\n';    // 3

    // Phần tử lớn nhất <= x
    int x = 4;
    int it = upper_bound(a.begin(), a.end(), x) - a.begin();

    if (it > 0)
        cout << a[it - 1] << '\n';    // 3

    return 0;
}
```

## 3. set và multiset

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    set<int> s = {5, 1, 3};
    s.insert(3);    // không thêm trùng

    cout << s.size() << ' ' << *s.begin() << ' ' << *s.rbegin() << '\n';    // 3 1 5
    cout << s.count(3) << '\n';                                             // 1
    cout << *s.lower_bound(2) << '\n';                                      // 3

    multiset<int> ms = {2, 2, 7};
    ms.erase(ms.find(2));    // xóa MỘT phần tử 2 (ms.erase(2) xóa tất cả)

    cout << ms.size() << '\n';    // 2
    return 0;
}
```

## 4. map – đếm tần suất

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    vector<ll> a = {1000000000000LL, 5, 5, -3, 5};

    map<ll, int> cnt;

    for (ll x : a)
        cnt[x]++;

    // Duyệt theo khóa tăng dần
    for (auto it : cnt)
        cout << it.first << ':' << it.second << ' ';

    cout << '\n';
    return 0;
}
```

## 5. queue, stack, deque, priority_queue

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    queue<int> q;
    q.push(1);
    q.push(2);
    cout << q.front();    // 1
    q.pop();

    stack<int> st;
    st.push(1);
    st.push(2);
    cout << st.top();     // 2
    st.pop();

    deque<int> dq;
    dq.push_back(1);
    dq.push_front(0);
    cout << dq.front() << dq.back();    // 0 1

    priority_queue<int> pq;    // lấy lớn nhất
    pq.push(3);
    pq.push(9);
    cout << pq.top();          // 9

    priority_queue<int, vector<int>, greater<int>> mn;    // lấy nhỏ nhất
    mn.push(3);
    mn.push(9);
    cout << mn.top();          // 3

    cout << '\n';
    return 0;
}
```

## 6. next_permutation – sinh hoán vị

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> p = {1, 2, 3};    // phải sort trước để sinh đủ

    // 123 132 213 231 312 321
    do {
        for (int x : p)
            cout << x;

        cout << ' ';
    } while (next_permutation(p.begin(), p.end()));

    cout << '\n';
    return 0;
}
```

---

## Bài tập

**6.1. (CHUDE – HSG 2020)** Đếm số giá trị khác nhau trong dãy n ≤ 10^6 số (làm 2 cách: `sort+unique` và mảng đánh dấu).

**6.2. (TAMBIA – HSG 2018)** Bảng m×n số, lật một số thì mọi tấm cùng số bị lật. Được lật ≤ k lần, hỏi lật được nhiều nhất bao nhiêu tấm. *(đếm tần suất → sort giảm → cộng k giá trị đầu)*

**6.3.** Cho n số và q truy vấn x: in số phần tử ≤ x.

**6.4. (HONSO – THT 2022)** Cho 3 số nguyên, hoán vị thành hỗn số a b/c (c ≠ 0) lớn nhất. *(dùng `next_permutation`; so sánh phân số mà không tràn `long long`)*

<details><summary>Lời giải 6.1</summary>

Cách 1: `sort` rồi `unique` (dồn các giá trị khác nhau lên đầu), O(n log n). Cách 2: ai ≤ 10^6 nên dùng mảng đếm `d`, O(n). Với n = 10^6 nhớ tắt đồng bộ `cin`.

**Cách 1:**

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;

int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Cách 1: sort + unique, O(n log n)
    sort(a, a + n);

    cout << unique(a, a + n) - a << '\n';
    return 0;
}
```

**Cách 2:**

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000000;

int d[MAX + 1];    // d[x] = số lần x xuất hiện

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Cách 2: mảng đếm, O(n)
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        d[x]++;
    }

    int ans = 0;

    for (int i = 1; i <= MAX; i++)
        if (d[i] > 0)
            ans++;

    cout << ans << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 6.2</summary>

Lật một tấm ghi v thì mọi tấm ghi v đều lật, nên mỗi lần lật được đúng "số tấm ghi v". Các số ≤ 10^5 nên đếm tần suất bằng mảng `d`, sắp giảm dần, cộng k giá trị đầu. Ví dụ của đề TAMBIA cho 13.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAX = 100000;

ll d[MAX + 1];    // d[v] = số tấm bìa ghi số v

int main() {
    int m, n;
    ll k;
    cin >> m >> n >> k;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            int x;
            cin >> x;
            d[x]++;
        }
    }

    // Lật k giá trị có nhiều tấm nhất
    sort(d + 1, d + MAX + 1, greater<ll>());

    ll ans = 0;

    for (int i = 1; i <= MAX && i <= k; i++)
        ans += d[i];

    cout << ans << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 6.3</summary>

Sắp xếp một lần; với mỗi truy vấn x, `upper_bound` trả vị trí phần tử đầu tiên > x, nên số phần tử ≤ x chính là vị trí đó. O((n + q) log n). Input: n, dãy a, q, rồi q số x.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

ll a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> a[i];

    sort(a, a + n);

    int q;
    cin >> q;

    // upper_bound: vị trí phần tử đầu tiên > x -> trước nó toàn phần tử <= x
    while (q--) {
        ll x;
        cin >> x;

        cout << upper_bound(a, a + n, x) - a << '\n';
    }

    return 0;
}
```

</details>

<details><summary>Lời giải 6.4</summary>

Thử cả 6 hoán vị bằng `next_permutation`, bỏ hoán vị có c = 0. Giá trị hỗn số là (a·c + b)/c, tử số tới 10^18. Nếu nhân chéo hai phân số thì tích tới 10^27, tràn `long long`. **Không dùng `__int128`** (xem Bài 2). Thay vào đó, viết mỗi phân số thành *phần nguyên q + phần dư r/d* (d > 0, 0 ≤ r < d), so q trước; nếu bằng nhau mới so r₁·d₂ với r₂·d₁. Vì r < d ≤ 10^9 nên tích < 10^18, không tràn.

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Hỗn số a b/c viết thành q + r/d với d > 0, 0 <= r < d
struct HonSo {
    ll q, r, d;
};

HonSo tao(ll a, ll b, ll c) {
    ll t = a * c + b;
    ll d = c;

    if (d < 0) {
        t = -t;
        d = -d;
    }

    ll q = t / d, r = t % d;

    // Chia trong C++ làm tròn về 0, chỉnh thành làm tròn xuống
    if (r < 0) {
        q--;
        r += d;
    }

    return {q, r, d};
}

// So sánh không cần __int128: r < d <= 10^9 nên r * d không tràn
bool lon_hon(HonSo x, HonSo y) {
    if (x.q != y.q)
        return x.q > y.q;

    return x.r * y.d > y.r * x.d;
}

int main() {
    ll v[3];
    cin >> v[0] >> v[1] >> v[2];

    sort(v, v + 3);

    bool co = false;
    ll A = 0, B = 0, C = 1;
    HonSo best;

    // Thử cả 6 hoán vị, bỏ hoán vị có mẫu bằng 0
    do {
        ll a = v[0], b = v[1], c = v[2];

        if (c == 0)
            continue;

        HonSo h = tao(a, b, c);

        if (!co || lon_hon(h, best)) {
            co = true;
            best = h;
            A = a;
            B = b;
            C = c;
        }
    } while (next_permutation(v, v + 3));

    if (!co)
        cout << -1 << '\n';
    else
        cout << A << ' ' << B << ' ' << C << '\n';

    return 0;
}
```

</details>
