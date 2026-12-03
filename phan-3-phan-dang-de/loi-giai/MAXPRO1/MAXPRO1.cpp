// MAXPRO1 - Tích lớn nhất (HSG9 Hà Nội 2020-2021, bài 1)
// |a|,|b|,|c| tới 10^18 => tích tới 10^36, vượt long long (~9,2*10^18). Không dùng __int128
// (máy chấm 32-bit không có), thay bằng hai nhận xét:
// 1) Chọn cặp không cần tính tích: sắp x <= y <= z. Tích lớn nhất là y*z nếu y > 0, x*y nếu y < 0, 0 nếu y = 0.
//    (Ba số luôn có hai số cùng dấu nên tích lớn nhất luôn >= 0.)
// 2) Lấy dư của tích bằng "nhân Ấn Độ": a*b mod m = cộng dồn các a*2^k mod m; mỗi phép cộng < 2*10^18, không tràn.
#include <bits/stdc++.h>
using namespace std;
long long nhanAnDo(long long a, long long b, long long m) {   // a, b >= 0
    a %= m; b %= m;
    long long r = 0;
    while (b > 0) {
        if (b & 1) r = (r + a) % m;
        a = (a + a) % m;
        b >>= 1;
    }
    return r;
}
int main() {
    if (fopen("MAXPRO1.INP", "r")) { freopen("MAXPRO1.INP", "r", stdin); freopen("MAXPRO1.OUT", "w", stdout); }
    long long v[3], m; cin >> v[0] >> v[1] >> v[2] >> m;
    sort(v, v + 3);
    long long x = v[0], y = v[1], z = v[2];
    long long p, q;                                    // tích lớn nhất = p * q (luôn >= 0)
    if (y > 0) { p = y; q = z; }
    else if (y < 0) { p = -x; q = -y; }                // x*y = (-x)*(-y), cả hai đều dương
    else { p = 0; q = 0; }
    cout << nhanAnDo(p, q, m) << "\n";
}
