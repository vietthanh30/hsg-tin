# Chương 15. Cấu trúc dữ liệu nâng cao

*(Cẩm nang: QBHEAP, QUERY. Bộ đề: DOANTOT 2024, DD 2023 — dành cho học sinh muốn lấy trọn điểm bài 5)*

## 15.1. Heap – hàng đợi ưu tiên (QBHEAP)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    // Ghép n sợi dây, chi phí ghép = tổng độ dài; tổng chi phí nhỏ nhất -> luôn ghép 2 sợi ngắn nhất
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    for (long long x : {4, 3, 2, 6}) pq.push(x);
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b; pq.push(a + b);
    }
    cout << cost << "\n";   // 29
}
```

## 15.2. Disjoint Set Union (DSU) – gộp tập hợp

Hai thao tác gần O(1): `find(x)` (gốc của tập chứa x), `unite(a, b)` (gộp hai tập).

```cpp
#include <bits/stdc++.h>
using namespace std;
vector<int> par, sz;
int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }     // nén đường đi
bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (sz[a] < sz[b]) swap(a, b);
    par[b] = a; sz[a] += sz[b];
    return true;
}
int main() {
    int n = 6; par.resize(n); sz.assign(n, 1);
    iota(par.begin(), par.end(), 0);
    unite(0, 1); unite(2, 3); unite(1, 3);
    cout << (find(0) == find(2)) << " " << sz[find(0)] << "\n";   // 1 4
}
```

**DOANTOT (HSG 2024):** thêm lần lượt các đoạn thẳng, gộp các "tập đẹp" giao nhau, sau mỗi lần in **tích** độ tốt mod 10^9+7.
Hướng giải: giữ các tập dưới dạng các **đoạn hợp rời nhau** trong `map<L, (R, size)>`; khi thêm [l, r], lấy ra mọi đoạn giao với [l, r] (dùng `lower_bound`), gộp thành một đoạn mới. Tích cập nhật: **chia** cho size các tập cũ (nhân nghịch đảo modulo – Chương 12) rồi nhân size mới. Mỗi đoạn được lấy ra tối đa 1 lần ⇒ O(N log N).

## 15.3. Cây chỉ số nhị phân – Fenwick (BIT)

Cập nhật điểm + truy vấn tổng tiền tố, O(log n), code rất ngắn.

```cpp
#include <bits/stdc++.h>
using namespace std;
int n = 10; vector<long long> bit(n + 1, 0);
void update(int i, long long v) { for (; i <= n; i += i & -i) bit[i] += v; }
long long query(int i) { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
int main() {
    update(3, 5); update(7, 2); update(3, 1);
    cout << query(5) << " " << query(10) - query(3) << "\n";   // 6 2
}
```

## 15.4. Segment tree (QUERY)

Cập nhật điểm, truy vấn min/max/tổng trên đoạn, O(log n).

```cpp
#include <bits/stdc++.h>
using namespace std;
int n; vector<long long> t;
void build(const vector<long long> &a, int v, int l, int r) {
    if (l == r) { t[v] = a[l]; return; }
    int m = (l + r) / 2;
    build(a, 2 * v, l, m); build(a, 2 * v + 1, m + 1, r);
    t[v] = max(t[2 * v], t[2 * v + 1]);
}
void update(int v, int l, int r, int pos, long long val) {
    if (l == r) { t[v] = val; return; }
    int m = (l + r) / 2;
    if (pos <= m) update(2 * v, l, m, pos, val); else update(2 * v + 1, m + 1, r, pos, val);
    t[v] = max(t[2 * v], t[2 * v + 1]);
}
long long query(int v, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return LLONG_MIN;
    if (ql <= l && r <= qr) return t[v];
    int m = (l + r) / 2;
    return max(query(2 * v, l, m, ql, qr), query(2 * v + 1, m + 1, r, ql, qr));
}
int main() {
    vector<long long> a = {5, 2, 8, 1, 9, 3};
    n = a.size(); t.assign(4 * n, 0);
    build(a, 1, 0, n - 1);
    cout << query(1, 0, n - 1, 1, 3) << " ";   // 8
    update(1, 0, n - 1, 2, 0);
    cout << query(1, 0, n - 1, 1, 3) << "\n";  // 2
}
```

**DD – Dãy đẹp (HSG 2023), 100% điểm:** đoạn [l, r] đẹp ⇔ các phần tử **phân biệt** và `max − min = r − l`. Duyệt r, với mỗi l lưu `f(l) = max(l..r) − min(l..r) − (r − l) ≥ 0`; cập nhật max/min bằng **ngăn xếp đơn điệu** + segment tree cộng đoạn, đếm số l có f(l) = 0 (= số lượng giá trị nhỏ nhất khi min = 0), l giới hạn bởi lần xuất hiện trước của a_r. Subtask n ≤ 2000: duyệt mọi (l, r) cập nhật max/min/đếm trùng trong O(n²).

---

## Bài tập
1. **QBHEAP** – cài đặt các lệnh thêm / lấy max.
2. Đếm số thành phần liên thông sau mỗi lần thêm cạnh (DSU).
3. **QUERY** – cập nhật điểm, truy vấn tổng đoạn (BIT hoặc segment tree).
4. **DOANTOT (2024)** subtask L = R, N ≤ 30: mô phỏng trực tiếp.
