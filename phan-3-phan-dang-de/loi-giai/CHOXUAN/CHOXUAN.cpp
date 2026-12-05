// CHOXUAN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 54: Code c++
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N, K;
    cin >> N >> K;

    long long tong = 7 * K;

    if (N < tong)
        cout << -1;
    else
        cout << N - tong;

    return 0;
}
