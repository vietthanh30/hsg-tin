#include <bits/stdc++.h>
using namespace std;

#define ll long long

bool cmp(const string &a, const string &b) {
    return a + b > b + a;
}

int main() {
    ll t;
    cin >> t;

    // Phân tích thừa số nguyên tố
    vector<string> p;

    for (ll i = 2; i * i <= t; i++) {
        while (t % i == 0) {
            p.push_back(to_string(i));
            t /= i;
        }
    }

    if (t > 1)
        p.push_back(to_string(t));

    // Ghép các thừa số thành số lớn nhất
    sort(p.begin(), p.end(), cmp);

    string ans = "";

    for (string x : p)
        ans += x;

    if (ans == "")
        ans = "1";

    cout << ans << '\n';
    return 0;
}
