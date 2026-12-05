// MM1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 138: Code c++
#include<bits/stdc++.h>
using namespace std;
#define ll long long

ll xau_thanh_so(string s){
    ll u=0;
    for(int i=0;i<s.size();i++){
        if(u==0&&s[i]=='0') continue;
        u = u*10 + (int(s[i])-48);
    }
    return u;
}

int d[1000];

int main(){
    string s,t="";
    cin>>s;
    for(int i=0;i<s.size();i++){
        if('0'<=s[i]&&s[i]<='9') t=t+s[i];
        else{
            if(t!=""){
                ll k=xau_thanh_so(t);
              //  cout<<k<<endl;
                d[k]++;
            }
            t="";
        }
    }
    if(t!=""){
                ll k=xau_thanh_so(t);
             //   cout<<k<<endl;
                d[k]++;
            }
    ll res=0;
    for(int i=0;i<1000;i++){
        if(d[i]>0) res++;
    }
    cout<<res;
}
