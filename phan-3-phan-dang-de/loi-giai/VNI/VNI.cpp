// VNI - Cổ phiếu VNI (HSG9 Hà Nội 2021-2022, bài 5)
// Dạng 7: Mảng hậu tố (max hậu tố + tổng hậu tố) + tham lam.
// Tham lam: ngày i nên mua 1 cổ phiếu nếu sau đó có ngày giá cao hơn, và bán tất cả
//   vào ngày giá cao nhất phía sau. Lãi ngày i = sufMax[i] - A[i] (>= 0).
// Lãi khi bắt đầu từ ngày T = tổng các lãi từ T đến N -> tổng hậu tố, trả lời O(1).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("VNI.INP", "r")) { freopen("VNI.INP", "r", stdin); freopen("VNI.OUT", "w", stdout); }
    int n; cin >> n;
    vector<long long> a(n + 2), suf(n + 2, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];
    long long mx = 0;
    for (int i = n; i >= 1; i--) {
        mx = max(mx, a[i]);
        suf[i] = suf[i + 1] + (mx - a[i]);
    }
    int q; cin >> q;
    while (q--) { int t; cin >> t; cout << suf[t] << "\n"; }
}
