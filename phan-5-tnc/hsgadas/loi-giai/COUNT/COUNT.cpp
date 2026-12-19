#include <bits/stdc++.h>
using namespace std;

const int M = 1e7 + 5;
int cnt[M];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // q: số giá trị khác nhau, p: số lần lặp nhiều nhất
    int q = 0, p = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        if (cnt[x] == 0)
            q++;
        cnt[x]++;
        p = max(p, cnt[x]);
    }

    cout << q << '\n' << p << '\n';
    return 0;
}
