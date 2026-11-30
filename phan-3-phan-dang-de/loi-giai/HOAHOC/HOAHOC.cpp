// HOAHOC - Hóa học (HSG9 Hà Nội 2023-2024, bài 1)
// Dạng 1: Toán - công thức. 3Fe + 2O2 -> Fe3O4: số mol sản phẩm = min(A/3, B/2).
// Bẫy: A, B tới 1e18 -> long long (KHÔNG dùng double vì mất chính xác).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("HOAHOC.INP", "r")) { freopen("HOAHOC.INP", "r", stdin); freopen("HOAHOC.OUT", "w", stdout); }
    long long a, b; cin >> a >> b;
    cout << min(a / 3, b / 2) << "\n";
}
