// TICHNN - Tích nhỏ nhất (HSG9 quận Cầu Giấy 2019-2020, bài 3)
// Dạng 5: Tham lam + set (multiset) các phần tử đã duyệt.
// Cố định j, cần a_i < a_j với i < j sao cho a_i * a_j nhỏ nhất:
//   a_j >= 0: chọn a_i nhỏ nhất (nếu nó < a_j).
//   a_j < 0 : tích nhỏ nhất khi a_i LỚN NHẤT mà vẫn < a_j  -> lower_bound trong set.
// Độ phức tạp: O(n log n).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TICHNN.INP", "r")) { freopen("TICHNN.INP", "r", stdin); freopen("TICHNN.OUT", "w", stdout); }
    int n; cin >> n;
    set<long long> st;
    long long best = LLONG_MAX;
    for (int j = 0; j < n; j++) {
        long long x; cin >> x;
        if (!st.empty()) {
            if (x >= 0) {
                if (*st.begin() < x) best = min(best, *st.begin() * x);
            } else {
                auto it = st.lower_bound(x);          // phần tử đầu tiên >= x
                if (it != st.begin()) best = min(best, *prev(it) * x);
            }
        }
        st.insert(x);
    }
    if (best == LLONG_MAX) cout << "NO\n"; else cout << best << "\n";
}
