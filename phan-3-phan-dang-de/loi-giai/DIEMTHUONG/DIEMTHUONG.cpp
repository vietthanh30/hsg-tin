// DIEMTHUONG - Điểm thưởng (HSG9 Hà Nội 2015-2016, bài 2)
// Max tiền tố: max(a1..ak) = max(max(a1..a(k-1)), ak) -> cập nhật một biến khi đọc. O(n).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("DIEMTHUONG.INP", "r")) { freopen("DIEMTHUONG.INP", "r", stdin); freopen("DIEMTHUONG.OUT", "w", stdout); }
    int n; cin >> n;
    int mx = 0;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        mx = max(mx, x);
        cout << mx << (i + 1 < n ? " " : "\n");
    }
}
