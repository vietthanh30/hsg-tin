#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll s1, v1, s2, v2;
    cin >> s1 >> v1 >> s2 >> v2;

    // Robot đi sau chỉ đuổi kịp khi chạy nhanh hơn
    if (s1 < s2 && v1 > v2)
        cout << (s2 - s1) / (v1 - v2) << '\n';
    else if (s2 < s1 && v2 > v1)
        cout << (s1 - s2) / (v2 - v1) << '\n';
    else
        cout << -1 << '\n';

    return 0;
}
