#include <bits/stdc++.h>
using namespace std;

bool la_nt(int x) {
    if (x < 2)
        return false;
    for (int i = 2; i * i <= x; i++)
        if (x % i == 0)
            return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // n có đúng 3 ước khi n = p * p với p là số nguyên tố
    int p = round(sqrt(n));
    if (p * p == n && la_nt(p))
        cout << 1 << '\n';
    else
        cout << 0 << '\n';
    return 0;
}
