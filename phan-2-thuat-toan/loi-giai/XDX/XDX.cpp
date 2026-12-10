// XDX - tự viết (sách chỉ có code Python)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Số số đối xứng <= n
ll dem(ll n) {
    string s = to_string(n);
    int len = s.size();

    // Các số đối xứng có ít chữ số hơn: 9, 9, 90, 90, 900, ...
    ll res = 0;
    for (int d = 1; d < len; d++)
        res += 9 * (ll)pow(10, (d - 1) / 2);

    // Số đối xứng có len chữ số: chọn nửa đầu h, ghép nửa sau
    string nua = s.substr(0, (len + 1) / 2);
    ll h = stoll(nua);
    res += h - (ll)pow(10, nua.size() - 1);

    string dx = nua;
    string sau = nua.substr(0, len / 2);
    reverse(sau.begin(), sau.end());
    dx += sau;
    if (stoll(dx) <= n)
        res++;

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    cout << dem(n) << '\n';
    return 0;
}
