// CHUDE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 205: Code c++
#include<bits/stdc++.h>
using namespace std;

int n, x, d[1000005];

void nhap(){
    cin>> n;
    for(int i=1;i<=n;i++) {
            cin>>x ;
            d[x]++;
    }
}
void xuli(){
    int res=0;
    for(int i=1;i<=1000000;i++){
        if(d[i]>0){
            res++;
        }
    }
    cout<<res;
}
int main()
{
    //freopen("chude.inp","r",stdin);
    //freopen("chude.out","w",stdout);
    nhap();
    xuli();
}
