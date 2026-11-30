// DEMSO - Đếm số (HSG9 Hà Nội 2016-2017, bài 1)
// Dạng 2: Sàng số lượng ước: với mỗi d, cộng 1 vào mọi bội của d. O(n log n).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("DEMSO.INP", "r")) { freopen("DEMSO.INP", "r", stdin); freopen("DEMSO.OUT", "w", stdout); }
    int n, k; cin >> n >> k;
    vector<int> d(n + 1, 0);
    for (int i = 1; i <= n; i++) for (int j = i; j <= n; j += i) d[j]++;
    cout << count(d.begin() + 1, d.end(), k) << "\n";
}
