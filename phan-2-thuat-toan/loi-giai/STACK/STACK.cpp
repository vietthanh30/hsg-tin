// STACK - code trong "Cẩm nang thuật toán" (Phần 2, 12-stack-queue-deque), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int n,  top, t, x;

stack<int> st;

void xuat(){
    stack<int> st1=st;
    int d=0,a[10000];
    while(!st1.empty()){
        d++;
        a[d]=st1.top();
        st1.pop();
    }
    for(int i=d;i>=1;i--)
        cout<<a[i]<<" ";
    cout<<endl;
}
void giai()
{
    cin>>n;
    top = 0;
    for (int i = 1; i <= n; i++)
    {
        cin>>x;
        if (x == 0)
        {
            cin>>t;
            st.push(t);
            xuat();
        }
        else
        {
            if (st.empty()==true)
            {
                printf("-1");
                return;
            }
            x = st.top();
            st.pop();
            cout<<x<<" ";
            xuat();
        }
    }
}
int main()
{
    giai();
}
