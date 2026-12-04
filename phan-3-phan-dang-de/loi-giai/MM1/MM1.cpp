#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    string s;
    cin >> s;

    s += '#';    // thêm ký tự chặn cuối để xử lý cụm số cuối cùng

    set<ll> st;
    ll so = 0;
    bool co_so = false;

    for (char c : s) {
        if (isdigit(c)) {
            so = so * 10 + (c - '0');
            co_so = true;
        }
        else {
            if (co_so)
                st.insert(so);

            so = 0;
            co_so = false;
        }
    }

    cout << st.size() << '\n';
    return 0;
}
