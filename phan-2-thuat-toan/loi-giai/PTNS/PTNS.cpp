// PTNS - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int n,a[1000005],p[5000005],ma,s; // sửa: aᵢ ≤ 5·10^6

void sang(int maxx){
     for(int i = 1; i <= maxx; i++) p[i] = i;
     for(int i = 2; i <= sqrt(maxx); i++)
          if(p[i] == i)
               for(int j = i * i; j <= maxx; j += i)
                    if(p[j] == j) p[j] = i;
}

int ptts(long long n){   //chi phan tich duoc cac so n <= 10^7
     int d=0;
     int i = p[n];
     while(n > 1){
          d++;
          n = n / i;
          i = p[n];
     }
     return d;
}
int main(){
    sang(5e6); // sửa: aᵢ ≤ 5·10^6
     cin>>n;
     for(int i=1;i<=n;i++) {
          cin>>a[i];
          s=ptts(a[i]);
          if(s>ma) ma=s;
     }
     cout<<ma;
}
