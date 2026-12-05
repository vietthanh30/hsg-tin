// DNA - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 88: code c++
#include <bits/stdc++.h>
using namespace std;

string bo_sung(char x) {
    if (x == 'A') return "T";
    if (x == 'T') return "A";
    if (x == 'G') return "C";
    return "G";
}

int main() {
    string s;
    cin >> s;

    string mach_goc = "", mach_bo_sung = "";
    long long i = 0, n = s.size();

    while (i < n) {
        long long so = 0;
        while (isdigit(s[i])) {
            so = so * 10 + (s[i] - '0');
            i++;
        }
        char nu = s[i++];
        mach_goc.append(so, nu);
    }

    for (char x : mach_goc) {
        mach_bo_sung += bo_sung(x);
    }

    cout << mach_bo_sung << endl;
    return 0;
}
