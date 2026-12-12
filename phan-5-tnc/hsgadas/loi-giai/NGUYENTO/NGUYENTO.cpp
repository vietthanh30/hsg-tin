#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
bool ko[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Sàng Eratosthenes: ko[x] = true nếu x không phải số nguyên tố
    ko[0] = ko[1] = true;
    for (int i = 2; i * i < N; i++)
        if (!ko[i])
            for (int j = i * i; j < N; j += i)
                ko[j] = true;

    int n;
    cin >> n;

    // Đếm các phần tử là số nguyên tố
    int dem = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (!ko[x])
            dem++;
    }

    cout << dem << '\n';
    return 0;
}
