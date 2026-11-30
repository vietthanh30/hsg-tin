// SIEUTHI - Siêu thị (HSG9 Hà Nội 2016-2017, bài 2)
// Dạng 5: Tham lam + sắp xếp. Sắp giảm dần, chia thành từng nhóm k sản phẩm liên tiếp:
//   mỗi nhóm được miễn phí sản phẩm rẻ nhất (phần tử thứ k, 2k, 3k, ...).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("SIEUTHI.INP", "r")) { freopen("SIEUTHI.INP", "r", stdin); freopen("SIEUTHI.OUT", "w", stdout); }
    int n, k; cin >> n >> k;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.rbegin(), a.rend());
    long long sum = 0;
    for (int i = 0; i < n; i++) if ((i + 1) % k != 0) sum += a[i];
    cout << sum << "\n";
}
