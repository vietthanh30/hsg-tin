// QUEUE860 - code trong "Cẩm nang thuật toán" (Phần 2, 12-stack-queue-deque), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int k,top=0,bot=1,st[1000001],a,b;

queue<int> q;

void xuat(){
    queue<int> q1 = q;
    while(!q1.empty()){
        cout<<q1.front()<<" ";
        q1.pop();
    }
    cout<<endl;
}


void xuli()
{
    cin>>k;
    for (int i=1;i<=k;i++)
    {
        cin>>a;
        if (a==0)
        {
            cin>>b;
            q.push(b);
            xuat();
        }
        else{
            if (q.empty()==true){
                cout<<"-1";
                return;
            }
            cout<<q.front()<<" ";
            q.pop();
            xuat();
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    xuli();
}
