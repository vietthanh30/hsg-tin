// CATHINH - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 86: Code C++
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long m, n, k;
    cin >> m >> n >> k;

    long long so_hang = m / k;
    long long so_cot = n / k;
    long long dt_cat = so_hang * so_cot * k * k;
    long long dt_con = m * n - dt_cat;

    cout << dt_con;
    return 0;
}
