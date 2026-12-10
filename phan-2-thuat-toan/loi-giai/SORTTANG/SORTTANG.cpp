// SORTTANG - tự viết (sách chỉ có code Python)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 1e6 + 5;

ll a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    sort(a + 1, a + n + 1);

    cout << a[k] << '\n';
    return 0;
}
