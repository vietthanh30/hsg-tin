// CHIANHOM - Chia nhóm (HSG9 Hà Nội 2014-2015, bài 2)
// Dạng 5: Tham lam sau khi sắp xếp: mở nhóm mới tại số nhỏ nhất chưa có nhóm,
//   nhét vào mọi số <= số đó + h.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("CHIANHOM.INP", "r")) { freopen("CHIANHOM.INP", "r", stdin); freopen("CHIANHOM.OUT", "w", stdout); }
    int n; long long h; cin >> n >> h;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    int groups = 0;
    for (int i = 0; i < n;) {
        groups++;
        long long start = a[i];
        while (i < n && a[i] - start <= h) i++;
    }
    cout << groups << "\n";
}
