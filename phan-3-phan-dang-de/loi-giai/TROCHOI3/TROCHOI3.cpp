// TROCHOI3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 101: code c++, sub3, toán
#include <bits/stdc++.h>
using namespace std;

int n, q, p, x, y;
// hang[i]: hàng xoay ở lượt i, cot[i]: cột xoay ở lượt i
int hang[2005], cot[2005];
int xoay_hang[2005], xoay_cot[2005]; // số lần xoay hàng/cột ở lượt i

int trai(int u, int v) {
    return (u <= v) ? u + (n - v) : abs(v - u);
}

int phai(int u, int v) {
    return (u <= v) ? abs(v - u) : n - u + v;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> q;
    for (int i = 1; i <= q; ++i) {
        cin >> p >> x >> y;

        // Tìm vị trí ban đầu của p
        int r = (p - 1) / n + 1;
        int c = (p - 1) % n + 1;

        // Áp dụng các lượt xoay trước đó
        for (int j = 1; j < i; ++j) {
            if (hang[j] == r) c = (c - 1 + xoay_hang[j] + n) % n + 1;
            if (cot[j] == c)  r = (r - 1 + xoay_cot[j] + n) % n + 1;
        }

        // Ghi lại hành động xoay mới
        hang[i] = r;
        cot[i] = y;

        int d1 = trai(c, y);
        int d2 = phai(c, y);
        xoay_hang[i] = (d1 < d2) ? -d1 : d2;

        int d3 = trai(r, x);
        int d4 = phai(r, x);
        xoay_cot[i] = (d3 < d4) ? -d3 : d4;

        cout << min(d1, d2) + min(d3, d4) << '\n';
    }

    return 0;
}
