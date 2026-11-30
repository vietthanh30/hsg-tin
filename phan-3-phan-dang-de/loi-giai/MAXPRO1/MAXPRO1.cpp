// MAXPRO1 - Tích lớn nhất (HSG9 Hà Nội 2020-2021, bài 1)
// Dạng 10: Tràn số. |a|,|b|,|c| tới 1e18 => tích tới 1e36, vượt long long (~9.2e18).
// Dùng __int128 (có trên GCC/MinGW 64-bit) để so sánh và lấy dư; số âm phải đưa về [0, M).
// Cách không dùng __int128: lấy dư từng thừa số rồi nhân theo kiểu "nhân Ấn Độ" (mulmod),
//   còn so sánh tích dựa vào dấu + so sánh a*b > c*d bằng phép chia.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("MAXPRO1.INP", "r")) { freopen("MAXPRO1.INP", "r", stdin); freopen("MAXPRO1.OUT", "w", stdout); }
    long long a, b, c, m; cin >> a >> b >> c >> m;
    __int128 p = max({(__int128)a * b, (__int128)a * c, (__int128)b * c});
    __int128 r = ((p % m) + m) % m;
    cout << (long long)r << "\n";
}
