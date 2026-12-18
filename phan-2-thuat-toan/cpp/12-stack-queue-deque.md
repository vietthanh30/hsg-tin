# XII. STACK – QUEUE - DEQUEUE

> Bản gốc: [thuat_toan_NQV.pdf – trang 106](../thuat_toan_NQV.pdf#page=109)

## 1. Stack (t9d4)

### Bài 1. STACK – Cài đặt stack

![cây đựng đĩa CD](../hinh/stack-cd.png)

Cho các đĩa cd được đánh số (có thể trùng nhau) và 1 cây đựng đĩa. Bạn có 2 thao tác sau:
- **0 x**: lấy đĩa **x** bỏ vào cây
- **1**: lấy đĩa trên cùng ra khỏi cây đĩa

Bạn được yêu cầu thực hiện **n** thao tác, sau mỗi thao tác hãy cho biết những đĩa nào đang ở trong cây đựng đĩa.

**Input**
- Dòng đầu là số tự nhiên **n (0 < n < 100)**
- **n** dòng tiếp theo, mỗi dòng ghi 1 trong 2 thao tác:
  - **0 x**
  - **1**

**Output**
- Ứng với mỗi thao tác <u>**0 x**</u> ta xuất ra danh sách các đĩa trong cây từ dưới lên.
- Ứng với mỗi thao tác <u>**1**</u> ta xuất số đầu là đĩa được lấy ra, sau đó đến danh sách các đĩa còn lại trong cây từ dưới lên.
- Nếu khi gọi thao tác **1** mà trong cây không còn đĩa ta xuất **-1**, các thao tác sau không cần làm.

Ví dụ:

| Input | Output | Giải thích |
|---|---|---|
| 10<br>0 3<br>0 5<br>1<br>0 3<br>0 2<br>1<br>1<br>1<br>1<br>0 2 | 3<br>3 5<br><u>5</u> 3<br>3 3<br>3 3 2<br><u>2</u> 3 3<br><u>3</u> 3<br><u>3</u><br>-1 | đến thao tác thứ 9, trong cây không còn đĩa. |

**Giải STACK**

https://youtu.be/eII4JBG9bGs

**Stack** là một kiểu dữ liệu giống như mảng 1 chiều được trang bị hai thao tác là:
- Push(x): thêm một phần tử x vào cuối
- Pop: lấy (xóa) phần tử cuối.

Stack giống như một chồng đĩa, đĩa được đặt vào chồng sau cùng sẽ nằm trên các đĩa khác và được lấy ra đầu tiên.

**code c++**

```cpp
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
    freopen("stack.inp", "r", stdin);
    freopen("stack.out", "w", stdout);
    giai();
}
```

giống như mảng 1 chiều, nhưng chỉ có thể thêm phần tử vào cuối, hoặc xóa phần tử cuối của nó.

![minh họa stack](../hinh/stack-minhhoa.png)

tạo 1 stack (ngăn xếp) để lưu trữ các số nguyên. và thực hiện q thao tác thuộc 1 trong 2 dạng sau:

1 x: thêm số nguyên x vào stack

0: lấy phần tử trên cùng ra khỏi stack

yêu cầu: với mỗi thao tác 0, xuất giá trị của phần tử vừa lấy ra, nếu không lấy được phần tử nào thì xuất "khong"

| input | output |
|---|---|
| 7<br>1 2<br>1 4<br>0<br>1 5<br>0<br>0<br>0 | 4<br>5<br>2<br>khong |

```cpp
stack<int> st;

int main(){
     cin>>q;
     for(int i = 1; i ≤ q; i ++)
          cin>>x;
          if(x == 1)
               cin>>y;
               st.push(y);
          else
               if(st.empty()==true)
                    cout<<"khong";
               else
                    cout<<st.top();
                    st.pop();
```

## 2. DCTRAI – Tìm đoạn trái dài nhất ≥ aᵢ của mỗi phần tử aᵢ (t9d7)

Cho dãy số **a₁, a₂, …, a_N**. Với mỗi phần tử **aᵢ**, tìm dãy **aⱼ, aⱼ₊₁,…, aᵢ** dài nhất mà các phần tử đều không nhỏ hơn **aᵢ.**

**Input:**
- Dòng đầu gồm số nguyên **n (n ≤ 10⁵)**
- Dòng sau gồm n số nguyên **a₁, a₂, …, aₙ (aᵢ ≤ 10⁹)**

**Output**: vị trí j tìm được

| Input | Output |
|---|---|
| 6<br>3 4 0 1 2 1 | 1 2 1 4 5 4 |

Giới hạn

75% số test có n ≤ 10³.

25% test có n ≤ 10⁵

**Giải**

https://youtu.be/_b1DRHtibkY

L[i] là vị trí xa i nhất về bên trái sao cho giá trị của các phần tử bắt đầu tại điểm đó đến vị trí i đều ≥ a[i],

Ví dụ với dãy số:

![ví dụ L[5] = 3](../hinh/dctrai-vidu.png)

L[5] = 3

<u>**Cách tìm Lᵢ:**</u>

**Cách đơn giản**: từ vị trí i, ta lùi dần về bên trái để tìm vị trí j có a[j] < a[i], L[i] = j+1

**Cải tiến:** Để tìm a[j] < a[i] ta không cần xét hết các phần tử nằm bên trái i, có thể bỏ bớt các phần tử không cần thiết. Vd: khi tìm ***L[8]***, thì ***a[3], a[4]*** không cần thiết phải kiểm tra vì a[3], a[4] > a[5], nếu a[5] ≥ a[8] thì a[3], a[4] ≥ a[8], ta kiểm tra tiếp a[2] luôn. Tương tự, a[1] ta cũng không cần so sánh. Tức khi tìm ***L[8]***, ta chỉ cần tạo 1 danh sách {a[2], a[5], a[6]; a[7]} để so sánh

**Nhận xét**: Khi xét đến vị trí i, danh sách các phần tử cần so sánh với a[i] có dạng {A_k1 ≤ A_k2 ≤ ... ≤ A_kx)

**Để tạo danh sách này ta dùng stack** lưu chỉ số các phần tử trong mảng a[], khi xét đến vị trí i, ta tính ***L[i]*** và cập nhật lại danh sách.

**code c mẫu**

```cpp
#include <bits/stdc++.h>
using namespace std;

int tmp, mx, mxi, test, n, i;
int a[30010], l[30010], r[30010],p[30010];
stack<int> st;
void nhap(){
    scanf("%d\n",&n);
    for(i=1; i<=n; i++)
        scanf("%d ",&a[i]);
}

void tinh_left(){
    for(int i=1; i<=n; i++){
        while(!st.empty()&&a[st.top()]>=a[i]) st.pop();
        if(st.empty()) l[i]=1;
        else l[i]=st.top()+1;
        st.push(i);
    }
}

void giai()
{
    tinh_left();
    for(int i=1;i<=n;i++) cout<<l[i]<<" ";
}
int main(){
        nhap();
        giai();
}
```

## 3. Queue (hàng đợi)

### Bài 61. QUEUE860 – Cài đặt Queue

![hàng đợi](../hinh/queue-hangdoi.png)

Trước các quầy bán vé thường có một hàng đợi (cấu tạo bởi hai hàng rào song song) để đảm bảo khách hàng phải xếp hàng một để mua vé. Tên mỗi khách hàng được kí hiệu bởi một số nguyên dương (có thể trùng tên). Bạn có hai loại thao tác:
- **0 x**: gọi khách hàng tên **x** đứng vào hàng đợi.
- **1**: bán vé cho khách hàng đang đứng sát quầy vé và mời khách ra khỏi hàng đợi.

Bạn được yêu cầu thực hiện **k** thao tác, sau mỗi thao tác hãy cho biết những khách hàng nào đang ở trong hàng đợi.

**Input**
- Dòng đầu là số tự nhiên **k**
- **k** dòng tiếp theo, mỗi dòng ghi **1** trong **2** thao tác:
  - **0 x**
  - **1**

**Output**
- Ứng với mỗi thao tác **0**, xuất ra danh sách các khách hàng tính từ sát quầy vé về cuối hàng đợi.
- Ứng với mỗi thao tác **1**, ta xuất số đầu là tên khách hàng vừa mua vé và rời khỏi hàng đợi, sau đó đến danh sách các khách hàng còn lại tính từ sát quầy vé về cuối hàng đợi.
- Nếu khi gọi thao tác **1** mà trong hàng đợi không còn khách hàng ta xuất **-1**, các thao tác sau không cần làm.

**Ví dụ**

| Input | Output | Giải thích |
|---|---|---|
| 10<br>0 3<br>0 5<br>1<br>0 3<br>0 2<br>1<br>1<br>1<br>1<br>0 2 | 3<br>3 5<br>**3** 5<br>5 3<br>5 3 2<br>**5** 3 2<br>**3** 2<br>**2**<br>-1 | số gạch chân là tên khách hàng mua được vé, đến thao tác thứ 9, trong hàng đợi không còn khách. |

**Giải QUEUE**

**Nghe giảng:** https://youtu.be/aCHORzmxhz8

**Queue** là 1 cấu trúc dữ liệu giống mảng 1 chiều, để lưu 1 dãy các phần tử từ vị trí back đến vị trí front, được trang bị 2 thao tác
- push(x): thêm phần tử vào queue x vào đầu back
- pop(): lấy 1 phần tử ra khỏi queue ở đầu front

![queue và stack](../hinh/queue-stack.png)

**code c mẫu**

https://ideone.com/VC6oOD

```cpp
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
```

## 4. Dequeue

### Bài 62. MINIMUM – Giá trị nhỏ nhất

Cho dãy số nguyên *A* = (*a*₁, *a*₂, … , *aₙ*) và một số nguyên dương *k* ≤ *n*. Với mỗi giá trị *i* **(1 ≤ i ≤ n − k + 1)**, hãy xác định giá trị nhỏ nhất trong *k* phần tử liên tiếp: *aᵢ*, *aᵢ₊₁*, … , *aᵢ₊ₖ₋₁*

**Input**
- Dòng 1 chứa hai số nguyên dương *n* ≤ **5.10⁵**, *k* ≤ *n* cách nhau bởi dấu cách
- Dòng 2 chứa *n* số nguyên dương *a*₁, *a*₂, … , *aₙ* **(∀i: aᵢ ≤ 10⁶)** cách nhau bởi dấu cách

**Output:** *n* − *k* + **1** dòng, dòng thứ *i* ghi giá trị nhỏ nhất trong các phần tử *aᵢ*, *aᵢ₊₁*, … , *aᵢ₊ₖ₋₁*.

**Ví dụ:**

| Input | Output |
|---|---|
| 5 3<br>2 1 5 3 4 | 1<br>1<br>3 |

**Tóm tắt**

*cho dãy số a₁, a₂, …, aₙ. Tìm giá trị nhỏ nhất trong các đoạn gồm k số liên tiếp.*

**Giải dequeue,**

https://youtu.be/6rCpymIw54I

Ý tưởng: tìm min của đoạn sau dựa trên thông tin của đoạn trước (tịnh tiến đoạn)

![tịnh tiến đoạn](../hinh/minimum-doan.png)

Khi xét đoạn số 1, ta chỉ giữ lại các phần tử a₁; a₃; a₅; a₆ để tìm min cho đoạn tiếp theo. Tạo danh sách lưu các phần tử ứng viên. Mỗi khi sang đoạn mới ta cập nhật lại danh sách này bằng cách thêm phần tử mới và bỏ bớt phần tử không thuộc đoạn mới và không còn là ứng viên ra.

<u>**Cấu trúc dữ liệu dequeue (Double Ended Queue)**</u>: là sự kết hợp giữa Queue và Stack, các phần tử có thể được push vào và pop ra ở 2 đầu ***back, front***

![deque](../hinh/minimum-deque.png)

Đầu tiên, ta khởi tạo dequeue sẽ chứa các giá trị tăng dần trong đoạn a₁ … aₖ₋₁, Khi đưa a[i] vào đầu back của dequeue, những số nào trong dequeue ≥ aᵢ ta có thể bỏ đi.

```cpp
    for(int i=1;i<=k-1;i++){
        while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
    }
```

Duyệt các phần tử a[k] → a[n], khi xét a[i] là ta tìm min của đoạn từ a[i-k+1] tới a[i]. Ta thực hiện:
- bỏ hết các phần tử ở đầu back và lớn hơn a[i] ra (vì các phần tử này không là ứng viên) và Thêm a[i] vào dequeue ở đầu back,
- bỏ hết các phần tử ở đầu bot nến nằm ngoài đoạn đang xét (i-k+1 → i)
- phần tử min của đoạn là dq[front]

```cpp
    for (int i = k; i <= n; i++){
        while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
        if (q.front() + k <= i) q.pop_front();
        cout << a[q.front()] << '\n';
    }
```

**code c mau**

```cpp
#include <bits/stdc++.h>
using namespace std;
#define taskname "MINIMUM"
const int maxN = 5e5 + 1;
int n, k, a[maxN];

deque<int> q;

void nhap(){
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
}

void Solve(){
    for(int i=1;i<=k-1;i++){
        while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
    }
    for (int i = k; i <= n; i++){
        while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
        if (q.front() + k <= i) q.pop_front();
        cout << a[q.front()] << '\n';
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen(taskname".inp", "r", stdin);
    freopen(taskname".out", "w", stdout);
    nhap();
    Solve();
}
```
