#include <bits/stdc++.h>
using namespace std;

// N = K = 30 cho kết quả khoảng 1.7 * 10^21, vượt long long nên dùng __int128
#define lll __int128
lll a[35];

// In số __int128 (cout không in trực tiếp được)
void in(lll x) {
    if (x >= 10)
        in(x / 10);
    cout << (int)(x % 10);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m;
    cin >> n >> k >> m;

    // Mô phỏng từng lượt, tong: tổng số sỏi ở các ô đứng trước ô i
    for (int luot = 1; luot <= k; luot++) {
        lll tong = 0;
        for (int i = 1; i <= n; i++) {
            if (i <= 2)
                a[i]++;
            else
                a[i] += tong;
            tong += a[i];
        }
    }

    in(a[m]);
    cout << '\n';
    return 0;
}
