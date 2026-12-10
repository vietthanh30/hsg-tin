// TODASO - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long n,ssh,sc,s1,s2;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    cin>>n;
    ssh=(n+1)/2;
    sc=1+3*(ssh-1);
    s1=(1+sc)*ssh/2;

    ssh=n/2;
    sc=2+3*(ssh-1);
    s2=(2+sc)*ssh/2;
    cout<<s1+s2;
}
