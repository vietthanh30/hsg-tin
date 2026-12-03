// DRB - Đua robot (HSG9 Hà Nội 2021-2022, bài 1)
// Dạng 1: xét trường hợp. Robot đi sau chỉ đuổi kịp khi chạy nhanh hơn;
// thời gian = khoảng cách / hiệu vận tốc (cả hai dương nên chia nguyên = phần nguyên).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("DRB.INP", "r")) { freopen("DRB.INP", "r", stdin); freopen("DRB.OUT", "w", stdout); }
    long long s1, v1, s2, v2;
    cin >> s1 >> v1 >> s2 >> v2;
    if (s1 < s2 && v1 > v2) cout << (s2 - s1) / (v1 - v2) << "\n";
    else if (s2 < s1 && v2 > v1) cout << (s1 - s2) / (v2 - v1) << "\n";
    else cout << -1 << "\n";
}
