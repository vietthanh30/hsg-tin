// KCSD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 204: code c++, full
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const int INF = 1e9;
int n, k;

string mul(string a,int b){
    string s="";
    int carry=0,x;

    for(int j=a.size()-1;j>=0;j--){

            x = (a[j]-48) * b + carry;
            carry = x / 10;
            s = char(x%10+48)+s;
        }
        while(carry){
            s=char(carry % 10 + 48)+s;
            carry /= 10;
        }
    return s;
}

void solve(){
    string s="1";
    for(int i=1;i<=n;i++){
        s = mul(s,i);
    }
 //   cout<<s<<endl;
    int m=s.size();
    for(int i=0;i<k;i++)   cout << s[i];
}

int main(){
    cin >> n >> k;
    solve();
}
