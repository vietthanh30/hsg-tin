#include <bits/stdc++.h>
using namespace std;

const int N = 1e3 + 5;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // Hai con trỏ: đoạn [l, r] luôn gồm các phần tử đôi một khác nhau
    // vt[x]: vị trí gần nhất của giá trị x
    map<int, int> vt;
    int l = 1, best = 0, dau = 1;
    for (int r = 1; r <= n; r++) {
        if (vt.count(a[r]) && vt[a[r]] >= l)
            l = vt[a[r]] + 1;
        vt[a[r]] = r;
        if (r - l + 1 > best) {
            best = r - l + 1;
            dau = l;
        }
    }

    cout << dau << '\n';
    cout << best << '\n';
    return 0;
}
