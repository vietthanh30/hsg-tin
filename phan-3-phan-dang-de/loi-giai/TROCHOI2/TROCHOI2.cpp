#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 1000005;

int n;
ll m;
ll s[N];

// Mọi đoạn dài k đều có tổng >= m
bool check(int k) {
    for (int i = 0; i + k <= n; i++)
        if (s[i + k] - s[i] < m)
            return false;

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }

    int l = 1, r = n;

    while (l < r) {
        int mid = (l + r) / 2;

        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }

    cout << l << '\n';
    return 0;
}
