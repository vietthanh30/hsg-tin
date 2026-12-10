// DEMBOI - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long solve() {
    long long N;
    cin >> N;
    return (N / 3) + (N / 5) - (N / 15);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        cout << solve() << '\n';
    }
    return 0;
}
