#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000000;

int spf[MAX + 1];    // ước nguyên tố nhỏ nhất
int d[MAX + 1];      // d[p] = số phần tử chia hết cho p

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Sàng ước nguyên tố nhỏ nhất
    for (int i = 2; i <= MAX; i++)
        if (spf[i] == 0)
            for (int j = i; j <= MAX; j += i)
                if (spf[j] == 0)
                    spf[j] = i;

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int so_0 = 0, maxx = 0;
        vector<int> da_dung;

        for (int i = 1; i <= n; i++) {
            int x;
            cin >> x;
            x = abs(x);

            if (x == 0) {
                so_0++;
                continue;
            }

            // Tăng d[p] với mỗi ước nguyên tố p của x
            while (x > 1) {
                int p = spf[x];

                if (d[p] == 0)
                    da_dung.push_back(p);

                d[p]++;
                maxx = max(maxx, d[p]);

                while (x % p == 0)
                    x /= p;
            }
        }

        cout << so_0 + maxx << '\n';

        // Xóa mảng đếm cho bộ test sau
        for (int p : da_dung)
            d[p] = 0;
    }

    return 0;
}
