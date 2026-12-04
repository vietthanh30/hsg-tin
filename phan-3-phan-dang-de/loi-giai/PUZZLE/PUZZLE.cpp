#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Kiểm tra r^2 <= W^2 + H^2 mà không tính W^2 (có thể tràn long long):
// r^2 <= W^2 + H^2  <=>  (r - W) * (r + W) <= H^2
bool khong_vuot(ll r, ll W, ll H) {
    if (r == W)
        return true;

    return r + W <= H * H / (r - W);
}

// Phần nguyên độ dài đường chéo, chặt nhị phân trong [W, W + H]
ll duong_cheo(ll W, ll H) {
    ll l = W, r = W + H;

    while (l < r) {
        ll mid = l + (r - l + 1) / 2;

        if (khong_vuot(mid, W, H))
            l = mid;
        else
            r = mid - 1;
    }

    return l;
}

int main() {
    ll R[3][2];

    for (int i = 0; i < 3; i++)
        cin >> R[i][0] >> R[i][1];

    int p[3] = {0, 1, 2};
    ll ans = -1;

    // Thử mọi thứ tự và mọi cách xoay của 3 hình
    do {
        for (int mask = 0; mask < 8; mask++) {
            ll w[3], h[3];

            for (int i = 0; i < 3; i++) {
                int xoay = (mask >> i) & 1;
                w[i] = R[p[i]][xoay];
                h[i] = R[p[i]][1 - xoay];
            }

            // Kiểu 1: ba hình xếp thành một hàng, cùng chiều cao
            if (h[0] == h[1] && h[1] == h[2])
                ans = max(ans, duong_cheo(w[0] + w[1] + w[2], h[0]));

            // Kiểu 2: hình 0 đứng riêng, hình 1 và 2 chồng lên nhau
            if (w[1] == w[2] && h[1] + h[2] == h[0])
                ans = max(ans, duong_cheo(w[0] + w[1], h[0]));
        }
    } while (next_permutation(p, p + 3));

    cout << ans << '\n';
    return 0;
}
