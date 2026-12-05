// CAPSO1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 211: code c mẫu, 2019 hsg9 hanoi
#include<bits/stdc++.h>
#define mino "capso"
using namespace std;

int a, b, k;

int main()
{
    // freopen(mino".inp","r",stdin);
    // freopen(mino".out","w",stdout);

    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    cin >> a >> b >> k;


    int L = ceil(sqrt(1.0*a));

    int u= ceil(cbrt(a));

    int res = 0;
    for(int x = L; x*x <= b; x++)
    {
        // cout<<"x="<<x<<endl;    // sửa: bản gốc còn để dòng in thử, làm sai kết quả
        for(int y = u; y*y*y <= b; y++)
        {   // cout<<"y="<<y<<endl;
            if( abs(x*x - y*y*y) <= k )
            {
                res++;
            }
        }
    }
    cout << res;
}
