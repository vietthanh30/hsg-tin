// CATHINH - Cắt hình (HSG9 Hà Nội 2024-2025, bài 1)
// Dạng 1: Toán - công thức O(1). Bẫy: tràn số (M*N tới 1e18 -> long long).
// Ý tưởng: cắt được (M/K)*(N/K) hình vuông, phần còn lại = M*N - (M/K)*(N/K)*K*K.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("CATHINH.INP", "r")) { freopen("CATHINH.INP", "r", stdin); freopen("CATHINH.OUT", "w", stdout); }
    long long m, n, k;
    cin >> m >> n >> k;
    cout << m * n - (m / k) * (n / k) * k * k << "\n";
}
