#include <bits/stdc++.h>
using namespace std;

int nho[100], lon[100];

int tong_cs(int x) {
    int s = 0;
    while (x > 0) {
        s += x % 10;
        x /= 10;
    }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l, r;
    cin >> l >> r;

    // nho[s], lon[s]: số nhỏ nhất, lớn nhất trong đoạn [l, r] có tổng các chữ số bằng s
    fill(nho, nho + 100, -1);
    int ans = 0;
    for (int x = l; x <= r; x++) {
        int s = tong_cs(x);
        if (nho[s] == -1)
            nho[s] = x;
        lon[s] = x;
        ans = max(ans, lon[s] - nho[s]);
    }

    cout << ans << '\n';
    return 0;
}
