// SNTLN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 207: code c++
#include<bits/stdc++.h>
using namespace std;

bool ktnt(long long x){
    if(x<2) return false;
    for(int i=2;i*i<=x;i++){
        if(x%i==0) return false;
    }
    return true;
}

long long xau_thanh_so(string t){
    long long k=0;
    for(int i=0;i<t.size();i++){
        int x=int(t[i])-48;
        k=k*10+x;
    }
    return k;
}



int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    // freopen("sntln.inp","r",stdin);
    // freopen("sntln.out","w",stdout);
    string s,t;
    cin>>s;
    int maxx=0,j,x;
    for(int i=0;i<=s.size()-1;i++){
        if(s[i]>='0'&&s[i]<='9'){
            t="";
            j=i;
            while(s[j]>='0'&&s[j]<='9'&& j<s.size()){
                t=t+s[j];
                if (t.size()>5) break;
                x=xau_thanh_so(t);
                if (ktnt(x)==true && x>maxx)  maxx=x;
                j++;
            }
        }
    }
    cout<<maxx;
}
