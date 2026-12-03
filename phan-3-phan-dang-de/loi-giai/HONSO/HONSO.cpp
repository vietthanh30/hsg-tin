// HONSO - Hỗn số (Tin học trẻ 2022 vòng sơ khảo, bài 1)
// Thử cả 6 hoán vị (next_permutation), bỏ hoán vị có mẫu c = 0.
// Giá trị a b/c = (a*c + b)/c. |a*c + b| ≤ 10^18 + 10^9 vẫn vừa long long.
// So sánh hai phân số KHÔNG dùng __int128 (máy chấm 32-bit không có):
//   viết mỗi phân số thành q + r/d với d > 0, 0 ≤ r < d; so q trước, bằng nhau thì so r1*d2 với r2*d1
//   (r < d ≤ 10^9 nên tích < 10^18, không tràn).
#include <bits/stdc++.h>
using namespace std;
struct HonSo { long long q, r, d; };            // giá trị = q + r/d
HonSo tao(long long a, long long b, long long c) {
    long long t = a * c + b, d = c;
    if (d < 0) { t = -t; d = -d; }               // đưa mẫu về dương
    long long q = t / d, r = t % d;
    if (r < 0) { q--; r += d; }                  // C++ chia làm tròn về 0 -> chỉnh thành làm tròn xuống
    return {q, r, d};
}
bool lonHon(HonSo x, HonSo y) {
    if (x.q != y.q) return x.q > y.q;
    return x.r * y.d > y.r * x.d;
}
int main() {
    if (fopen("HONSO.INP", "r")) { freopen("HONSO.INP", "r", stdin); freopen("HONSO.OUT", "w", stdout); }
    vector<long long> v(3); for (auto &x : v) cin >> x;
    sort(v.begin(), v.end());
    bool found = false; long long A = 0, B = 0, C = 1; HonSo best{};
    do {
        long long a = v[0], b = v[1], c = v[2];
        if (c == 0) continue;                    // trong do-while, continue nhảy tới điều kiện
        HonSo h = tao(a, b, c);
        if (!found || lonHon(h, best)) { found = true; best = h; A = a; B = b; C = c; }
    } while (next_permutation(v.begin(), v.end()));
    if (!found) cout << -1 << "\n"; else cout << A << " " << B << " " << C << "\n";
}
