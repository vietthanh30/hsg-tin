#include <bits/stdc++.h>
using namespace std;

// Chia n cho d chừng nào còn chia hết, đếm số mũ
void phan_tich(int n) {
    cout << n << " =";
    bool dau = true;
    for (int d = 2; 1LL * d * d <= n; d++)
        if (n % d == 0) {
            int mu = 0;
            while (n % d == 0) {
                n /= d;
                mu++;
            }
            if (!dau)
                cout << " *";
            cout << ' ' << d;
            if (mu > 1)
                cout << '^' << mu;
            dau = false;
        }

    // Phần còn lại lớn hơn 1 là một thừa số nguyên tố
    if (n > 1) {
        if (!dau)
            cout << " *";
        cout << ' ' << n;
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    phan_tich(n);
    return 0;
}
