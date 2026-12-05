// CARD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 10: code ct+
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    deque<ll> q;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        q.push_back(x);
    }

    while (q.size() >= 2) {
        ll x = q.front();
        q.pop_front();

        ll y = q.front();
        q.pop_front();

        if (x > y)
            q.push_front(x);
        else if (x < y)
            q.push_front(y);
    }

    if (q.empty())
        cout << 0 << '\n';
    else
        cout << q.front() << '\n';

    return 0;
}
