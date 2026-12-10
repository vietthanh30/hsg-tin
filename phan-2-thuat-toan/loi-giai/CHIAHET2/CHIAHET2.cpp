// CHIAHET2 - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    long long a, b, k;
    cin >> k >> a >> b;
    cout<<b/k - (a-1)/k;
}
