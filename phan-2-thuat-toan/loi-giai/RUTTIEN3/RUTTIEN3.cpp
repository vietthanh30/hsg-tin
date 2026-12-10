// RUTTIEN3 - tự viết: quy hoạch động (code sách RUTTIEN3_sub1.cpp vét cạn 2^n, chỉ đủ cho n nhỏ)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll f[1005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    // f[s] = số cách chọn một số tờ (mỗi tờ dùng tối đa 1 lần) có tổng s
    f[0] = 1;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        for (int s = m; s >= a; s--)
            f[s] += f[s - a];
    }

    cout << f[m] << '\n';
    return 0;
}
