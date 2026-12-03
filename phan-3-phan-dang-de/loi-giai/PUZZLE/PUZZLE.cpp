// PUZZLE - Ghép hình (Tin học trẻ 2021 vòng chung khảo, bài 1)
// Ba hình chữ nhật ghép thành một hình chữ nhật chỉ có 2 kiểu:
//   (1) cả ba xếp thành một hàng: cùng chiều cao h, chiều rộng = w1 + w2 + w3;
//   (2) một hình đứng riêng (w1 x h1), hai hình còn lại cùng chiều rộng w chồng lên nhau, h2 + h3 = h1.
// Thử mọi hoán vị và mọi cách xoay (2^3).
// Đường chéo = phần nguyên của căn(W^2 + H^2). W tới 6*10^9 nên W^2 tới 3,6*10^19: TRÀN long long.
// Không dùng __int128 (máy chấm 32-bit không có) và không dùng sqrt số thực (sai số):
//   r^2 <= W^2 + H^2  <=>  (r - W)(r + W) <= H^2   (với r >= W; H là một cạnh nên H^2 <= 4*10^18 vừa long long)
//   so sánh d*X <= M bằng X <= M / d (chia nguyên) để không phải nhân -> chặt nhị phân r trong [W, W + H].
#include <bits/stdc++.h>
using namespace std;
bool khongVuot(long long r, long long W, long long H) {    // r^2 <= W^2 + H^2 ?
    if (r == W) return true;
    return r + W <= H * H / (r - W);
}
long long duongCheo(long long W, long long H) {
    long long lo = W, hi = W + H;                            // đáp án nằm trong [W, W + H]
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (khongVuot(mid, W, H)) lo = mid; else hi = mid - 1;
    }
    return lo;
}
int main() {
    if (fopen("PUZZLE.INP", "r")) { freopen("PUZZLE.INP", "r", stdin); freopen("PUZZLE.OUT", "w", stdout); }
    long long R[3][2];
    for (int i = 0; i < 3; i++) cin >> R[i][0] >> R[i][1];
    int p[3] = {0, 1, 2};
    long long best = -1;
    do {
        for (int m = 0; m < 8; m++) {
            long long w[3], h[3];
            for (int k = 0; k < 3; k++) {
                bool xoay = (m >> k) & 1;
                w[k] = R[p[k]][xoay]; h[k] = R[p[k]][!xoay];
            }
            if (h[0] == h[1] && h[1] == h[2]) best = max(best, duongCheo(w[0] + w[1] + w[2], h[0]));
            if (w[1] == w[2] && h[1] + h[2] == h[0]) best = max(best, duongCheo(w[0] + w[1], h[0]));
        }
    } while (next_permutation(p, p + 3));
    cout << best << "\n";
}
