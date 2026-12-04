#include <bits/stdc++.h>
using namespace std;

const int MAX = 100000;

bool snt[MAX];

int main() {
    // Sàng nguyên tố tới 10^5
    for (int i = 2; i < MAX; i++)
        snt[i] = true;

    for (int i = 2; i * i < MAX; i++)
        if (snt[i])
            for (int j = i * i; j < MAX; j += i)
                snt[j] = false;

    string t;
    getline(cin, t);

    int n = t.size();
    int maxx = -1;

    // Xét mọi xâu con toàn chữ số có độ dài <= 5
    for (int i = 0; i < n; i++) {
        int x = 0;

        for (int j = i; j < n && j < i + 5 && isdigit(t[j]); j++) {
            x = x * 10 + (t[j] - '0');

            if (snt[x])
                maxx = max(maxx, x);
        }
    }

    cout << maxx << '\n';
    return 0;
}
