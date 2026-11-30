// MM1 - Mật mã (HSG9 Hà Nội 2022-2023, bài 2)
// Dạng 3: Xử lý xâu - tách các số trong xâu + đếm phần tử phân biệt (set).
// Bẫy: "00023" và "23" là cùng một số -> chuyển sang số nguyên trước khi đưa vào set.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("MM.INP", "r")) { freopen("MM.INP", "r", stdin); freopen("MM.OUT", "w", stdout); }
    string s; cin >> s;
    set<long long> st;
    long long cur = 0; bool in = false;
    for (char c : s) {
        if (isdigit(c)) { cur = cur * 10 + (c - '0'); in = true; }
        else { if (in) st.insert(cur); cur = 0; in = false; }
    }
    if (in) st.insert(cur);
    cout << st.size() << "\n";
}
