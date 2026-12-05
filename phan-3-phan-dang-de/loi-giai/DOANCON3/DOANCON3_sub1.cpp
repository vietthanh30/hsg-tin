// DOANCON3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 115: code sub1
#include <bits/stdc++.h>
using namespace std;

long long n,x[100005],s[100005],a,b,c,d,e,f,t,ma,s1,s2,s3;

void giai1(){
    ma=-4e18;    // sửa: bản gốc để ma = 0, sai khi tổng lớn nhất âm
    a=0;
    for(int b=1;b<=n;b++){
        if(s[a]>s[b-1]) a=b-1;
        s1=s[b]-s[a];
        c=b;
        for(int d=b+1;d<=n;d++){
            if(s[c]>s[d-1]) c=d-1;
            s2=s[d]-s[c];
            e=d;
            for(int f=d+1;f<=n;f++){
                if(s[e]>s[f-1]) e=f-1;
                s3=s[f]-s[e];
                if(s1+s2+s3>ma){
                    ma=s1+s2+s3;
                }
            }
        }
    }
    cout<<ma;
}

int main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>x[i];
        s[i]=s[i-1]+x[i];
    }
    giai1();
}
