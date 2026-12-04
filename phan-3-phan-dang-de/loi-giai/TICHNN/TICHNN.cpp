#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    set<ll> st;    // các số đã đi qua
    ll ans = LLONG_MAX;

    for (int j = 1; j <= n; j++) {
        ll x;
        cin >> x;

        if (!st.empty()) {
            if (x >= 0) {
                // Ghép với số nhỏ nhất đứng trước
                if (*st.begin() < x)
                    ans = min(ans, *st.begin() * x);
            }
            else {
                // Ghép với số lớn nhất vẫn nhỏ hơn x
                auto it = st.lower_bound(x);

                if (it != st.begin())
                    ans = min(ans, *prev(it) * x);
            }
        }

        st.insert(x);
    }

    if (ans == LLONG_MAX)
        cout << "NO\n";
    else
        cout << ans << '\n';

    return 0;
}
