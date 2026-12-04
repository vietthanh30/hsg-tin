#include <bits/stdc++.h>
using namespace std;

#define ll long long

vector<ll> num;

// Sinh các số có chữ số tăng nghiêm ngặt bắt đầu từ x
void vet(ll x) {
    num.push_back(x);

    for (int i = x % 10 + 1; i <= 9; i++)
        vet(x * 10 + i);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    num.push_back(0);

    for (int i = 1; i <= 9; i++)
        vet(i);

    sort(num.begin(), num.end());

    int t;
    cin >> t;

    while (t--) {
        ll a;
        cin >> a;

        int it = upper_bound(num.begin(), num.end(), a) - num.begin();

        cout << num[it - 1] << '\n';
    }

    return 0;
}
