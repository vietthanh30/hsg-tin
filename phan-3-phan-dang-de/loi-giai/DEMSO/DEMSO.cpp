#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int d[N];

int main() {
    int n, k;
    cin >> n >> k;

    // Sàng đếm ước: mỗi i là ước của mọi bội của nó
    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i)
            d[j]++;

    int ans = 0;

    for (int i = 1; i <= n; i++)
        if (d[i] == k)
            ans++;

    cout << ans << '\n';
    return 0;
}
