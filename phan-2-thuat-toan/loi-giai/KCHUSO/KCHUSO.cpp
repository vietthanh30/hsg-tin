// KCHUSO - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include<bits/stdc++.h>
using namespace std;
int d;

int lt(int n){
    int s=1;
    for(int i=1; i<=n; i++)
        s*=10;
    return s;
}

int scs(long long s){
    int d=0;
    if(s==0) return 1;
    while(s>0){ // sửa: S -> s
        d++;
        s/=10;
    }
    return d;
}

int main(){
    int m,n,k;
    cin>>m>>n>>k;
    d=lt(k);
    long long s=1;
    for(int i=1; i<=n; i++)
        s = (s*(m%d))%d;
    if(scs(s)<k)
        for(int i=0; i<k-scs(s); i++) cout<<"0";
    cout<<s;
}
