// TBG - Tải bài giảng (HSG9 Hà Nội 2021-2022, bài 3)
// Dạng 1: công thức. Đợi T0 giây rồi xem: tại giây t phải có (T0 + t)*Y >= t*X với mọi t = 1..Z.
// Vì X > Y, điều kiện chặt nhất ở t = Z  =>  T0 = ceil(Z*(X - Y) / Y).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TBG.INP", "r")) { freopen("TBG.INP", "r", stdin); freopen("TBG.OUT", "w", stdout); }
    long long x, y, z;
    cin >> x >> y >> z;
    cout << (z * (x - y) + y - 1) / y << "\n";   // chia làm tròn lên với số dương
}
