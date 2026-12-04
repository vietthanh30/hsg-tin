// GIFT - Đố vui tin học (HSG9 - Đề kiểm tra số 2, bài 2)
// Dãy con tăng dài nhất có điều kiện a[j] >= a[i] + K (chỉ số tăng).
// f[i] = 1 + max{ f[j] : j < i, a[j] <= a[i] - K }.
// Cách 1 (đủ điểm với N <= 10^4): QHĐ O(N^2) = 10^8 phép so sánh đơn giản.
// Cách 2 (dưới đây, O(N log V)): cây Fenwick lưu max f theo giá trị a, hỏi max trên đoạn [1, a[i]-K].
#include <bits/stdc++.h>
using namespace std;
const int V = 1000000;
int bit[V + 1];
void upd(int x, int v) { for (; x <= V; x += x & -x) bit[x] = max(bit[x], v); }
int get(int x) { int r = 0; for (; x > 0; x -= x & -x) r = max(r, bit[x]); return r; }
int main() {
    if (fopen("GIFT.INP", "r")) { freopen("GIFT.INP", "r", stdin); freopen("GIFT.OUT", "w", stdout); }
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, k; cin >> n >> k;
    int best = 0;
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        int f = get(a - k) + 1;          // a - k <= 0 -> get trả 0
        upd(a, f);
        best = max(best, f);
    }
    cout << best << "\n";
}
