// CX - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 215: Code c++, 2019 hsg9 hanoi
#include<bits/stdc++.h>
using namespace std;

string S1, S2;

int main()
{
    // freopen("cx.inp","r",stdin);
    // freopen("cx.out","w",stdout);

    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> S1 >> S2;
    int u = -1, v = -1;
    bool kt=false;
    for(char c = 'z'; c >= 'a'; c--)
    {
        while( true )
        {
            int check = 0, nu, nv;
            for(int i = u+1; i < (int)S1.size(); i++)
                if( S1[i] == c )
                {
                    check = 1;
                    nu = i;
                    break;
                }

            if( !check ) break;
            check = 0;

            for(int i = v+1; i < (int)S2.size(); i++)
                if( S2[i] == c )
                {
                    check = 1;
                    nv = i;
                    break;
                }

            if( check )
            {
                u = nu;
                v = nv;
                kt=true;
                cout << c;
            }
            else break;
        }
    }
    if(kt==false) cout<<"-1";
}
