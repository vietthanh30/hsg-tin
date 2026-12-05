// TG2 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 137: Code c++
#include<bits/stdc++.h>
using namespace std;

int main(){
    int n,a,g,p;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a;
        g = 8 + a/60;
        p = a%60;
        if(g<10) cout<<"0";
        cout<<g<<":";
        if(p<10) cout<<"0";
        cout<<p<<endl;
    }
}
