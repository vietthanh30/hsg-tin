// TAOSO - Tạo số (HSG9 Hà Nội 2014-2015, bài 3)
// Dạng 2 + 5: Phân tích thừa số nguyên tố + sắp xếp với hàm so sánh tự viết.
// Ghép các xâu để được số lớn nhất: sắp xếp theo quy tắc a đứng trước b nếu a+b > b+a.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TAOSO.INP", "r")) { freopen("TAOSO.INP", "r", stdin); freopen("TAOSO.OUT", "w", stdout); }
    long long t; cin >> t;
    vector<string> p;
    for (long long i = 2; i * i <= t; i++)
        while (t % i == 0) { p.push_back(to_string(i)); t /= i; }
    if (t > 1) p.push_back(to_string(t));
    sort(p.begin(), p.end(), [](const string &a, const string &b) { return a + b > b + a; });
    string res;
    for (auto &s : p) res += s;
    cout << (res.empty() ? "1" : res) << "\n";
}
