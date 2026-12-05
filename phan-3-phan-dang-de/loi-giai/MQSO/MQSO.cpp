// MQSO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 107: code c++ mẫu
#include <bits/stdc++.h>
using namespace std;

int n,d[10],r;
string s;

int kt(int x){
    while(x>0){
        if (d[x%10]==1) return 0;
        x=x/10;
    }
    return 1;
}

int main (){
    ios_base::sync_with_stdio (false);
    cin.tie (NULL);cout.tie (NULL);
    cin>>n>>s;
    for(int i=0;i<s.size();i++) d[int(s[i])-48]=1;
    for (int i = 1; i <= n; i++) r=r+kt(i);
    cout<<r;
}
