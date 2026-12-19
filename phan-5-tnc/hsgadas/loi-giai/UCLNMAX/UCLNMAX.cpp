#include <bits/stdc++.h>
using namespace std;

const int M = 1e6;
int cnt[M + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        cnt[x]++;
    }

    // Thử d từ lớn đến nhỏ: d là ước chung của hai số khi dãy có ít nhất hai bội của d
    for (int d = M; d >= 1; d--) {
        int dem = 0;
        for (int x = d; x <= M; x += d)
            dem += cnt[x];
        if (dem >= 2) {
            cout << d << '\n';
            break;
        }
    }
    return 0;
}
