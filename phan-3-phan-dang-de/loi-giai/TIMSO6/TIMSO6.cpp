// TIMSO6 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 109: code c++ mẫu
#include <bits/stdc++.h>
using namespace std;

#define int long long

vector <int> num;
int t,a,it;

void vet(int x){
    num.push_back(x);
    for (int i = x%10+1; i <= 9; i++){
        vet(x*10+i);
    }
}

signed main (){
    ios_base::sync_with_stdio (false);
    cin.tie (NULL);cout.tie (NULL);
    num.push_back (0);
    for (int i = 1; i <= 9; i++) vet(i);
    sort (num.begin (), num.end ());
    cin >> t;
    for(int i=1;i<=t;i++){
        cin>>a;
        it = upper_bound(num.begin(), num.end(), a) - num.begin();
        if (it == 0) {
            cout << 0 << endl;
        }
        else cout << num[--it] << endl;
    }
}
