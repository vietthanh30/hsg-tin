# XIV. CTDL NÂNG CAO

> Bản gốc: [thuat_toan_NQV.pdf – trang 118](../thuat_toan_NQV.pdf#page=121)

## 1. Heap, Priority queue

### Bài 64. QBHEAP – Hàng đợi có độ ưu tiên

Cho trước một danh sách rỗng. Người ta xét hai thao tác trên danh sách đó:
- Thao tác **"+V"** (ở đây **V** là một số tự nhiên **<= 10⁹**): Nếu danh sách đang có ít hơn **15000** phần tử thì thao tác này bổ sung thêm phần tử **V** vào danh sách; Nếu không, thao tác này không có hiệu lực.
- Thao tác "-": Nếu danh sách đang không rỗng thì thao tác này loại bỏ tất cả các phần tử lớn nhất của danh sách; Nếu không, thao tác này không có hiệu lực.

**Yêu cầu**: Liệt kê những giá trị khác nhau có trong danh sách theo thứ tự giảm dần sau khi thực hiện dãy thao tác.

**Input**: Gồm nhiều dòng, mỗi dòng ghi một thao tác. Thứ tự các thao tác trên các dòng được liệt kê theo đúng thứ tự sẽ thực hiện. Có không quá **5\*10⁴** dòng.

**Output**
- Dòng 1: Ghi số lượng những giá trị khác nhau còn lại trong danh sách.
- Các dòng tiếp theo: Liệt kê những giá trị khác nhau đó theo thứ tự giảm dần, mỗi dòng 1 số.

**Ví dụ:**

| Input | Output |
|---|---|
| +1<br>+3<br>+2<br>+3<br>-<br>+4<br>+4<br>-<br>+2<br>+9<br>+7<br>+8<br>- | 4<br>8<br>7<br>2<br>1 |

**giải**

https://youtu.be/VBFTCWo2J7o

**Heap** (**Priority Queue**) là cấu trúc dữ liệu lưu trữ 1 tập hợp các phần tử và cho phép lấy ra phần tử lớn nhất (mặc định) (hoặc nhỏ nhất – viết hàm so sánh) một cách nhanh chóng.

https://vnoi.info/wiki/translate/wcipeg/Binary-Heap

```cpp
priority_queue <int> a;

void xuli()
    dau=s[0];
    if(dau=='+')
        if(a.size()>=15000) return;
        long long x=xau_thanh_so(s);
        a.push(x);
    else
        if (!a.empty())
           num = a.top();
           while (!a.empty() && a.top()==num)
               a.pop();

void xuat()
    int d = 0;
    while (!a.empty())
        d++;
        res[d] = a.top();
        while (!a.empty() && a.top()==res[d])
            a.pop();
    cout << d << endl;
    for (int i = 1; i <= d; i++)
        cout << res[i] << endl;
```

Cài đặt Heap min

```cpp
struct cmp{
    bool operator() (ll a , ll b)  //true neu a nam duoi b
    {
        return a > b ;
    }
};

priority_queue <ll , vector<ll> , cmp> hmin;
```

**code c mẫu**

```cpp
#include<bits/stdc++.h>
using namespace std;

priority_queue <int> a;

long long res[100000];

int d=0;
char dau;
string s;
long long num=0;
long long xau_thanh_so(string s)
{
    long long x=0;
    int n=s.length();
    for(int i=1;i<=s.length()-1;i++)
    {
        x=x*10+int(s[i])-48;
    }
    return x;
}
void xuli()
{
    dau=s[0];
    if(dau=='+')
    {
        if(a.size()>=15000) return;
        long long x=xau_thanh_so(s);
        a.push(x);
    }
    else if (!a.empty())
    {
        num = a.top();
        while (!a.empty() && a.top()==num)
            a.pop();
    }
}
void xuat()
{
    int d = 0;
    while (!a.empty())
    {
        d++;
        res[d] = a.top();
        while (!a.empty() && a.top()==res[d])
            a.pop();
    }
    cout << d << endl;
    for (int i = 1; i <= d; i++)
        cout << res[i] << endl;

}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
  //  freopen("QBHEAP.inp","r",stdin);//
//    freopen("QBHEAP.out","w",stdout);
    while (cin>>s)
    {
        xuli();
    }
    xuat();

}
```

## 2. Segment tree

### Bài 65. QUERY – Truy vấn

Hệ thống quản lý nhân sự của công ty X cần quản lý thông tin về lương của **n** nhân viên dánh số từ **1** tới **n**. Lương khởi điểm của tất cả các nhân viên là **0** và hệ thống cần cung cấp hai lệnh:
- Lệnh cập nhật **S**(i, k): Đặt lương cho nhân viên **i** là **k (1 ≤ i ≤ n; 0 ≤ k ≤ 10⁹)**
- Lệnh truy vấn **Q**(i, j): Cho biết lương của nhân viên hưởng lương cao nhất trong số các nhân viên từ **i** tới **j (i ≤ i ≤ j ≤ n)**

**Yêu cầu:** Cho một dãy **m** lệnh thuộc một trong hai loại trên, hãy trả lời tất cả các lệnh truy vấn

**Input**
- Dòng 1 chứa hai số nguyên dương **n, m** ≤ 10⁵.
- **m** dòng tiếp theo, mỗi dòng chứa thông tin về một lệnh, đầu tiên là một ký tự thuộc **{S; Q}**
  - Nếu ký tự đầu dòng là **S**, tiếp theo là hai số nguyên **i, k** cho biết lệnh đó là **S**(i, k)
  - Nếu ký tự đầu dòng là Q, tiếp theo là hai số nguyên **i, j** cho biết lệnh đó là **Q**(i, j)

**Output** : Tuong ứng với mỗi lệnh truy vấn **Q** trong file dữ liệu, ghi ra trên một dòng một số nguyên là câu trả lời cho truy vấn đó.

**Subtask**
- 80% test có **m, n ≤ 10³.**
- 20% test có **m, n ≤ 10⁵.**

**Ví dụ**

| Input | Output | |
|---|---|---|
| 5 6<br>S 2 1<br>S 4 5<br>Q 2 4<br>S 3 6<br>S 2 7<br>Q 1 4 | 5<br>7 | 0 0 0 0 0<br>0 1 0 0 0<br>0 1 0 5 0<br>5<br>0 1 6 5 0<br>0 7 6 5 0<br>7 |

**giải**

video query sub1 c https://youtu.be/XhiAeoamziU

video query sub2 c https://youtu.be/L6pQzxjKVRo

Segment Tree là một cấu trúc dữ liệu được sử dụng rất nhiều trong các kỳ thi, đặc biệt là trong những bài toán xử lý đoạn con phần tử của dãy

Segment Tree là một cây có đặc điểm mỗi nút là lá hoặc có đúng 2 nút con, với mỗi nút quản lý một đoạn trên dãy số.

Với một dãy số gồm N phần tử, nút gốc sẽ lưu thông tin về đoạn [1, N], nút con trái của nó sẽ lưu thông tin về đoạn [1, N/2] và nút con phải sẽ lưu thông tin về đoạn [N/2+1,N]. Tổng quát hơn: nếu nút A lưu thông tin đoạn [i, j], thì 2 con của nó: A₁ và A₂ và sẽ lưu thông tin của các đoạn [i, (i + j)/2] và đoạn [(i+j)/2+1, j]

**Ví dụ:** Xét một dãy gồm 7 phần tử, Segment Tree sẽ quản lý các đoạn như sau:

![segment tree 7 phần tử](../hinh/segment-tree.png)

**Cài đặt**

Để cài đặt, ta có thể dùng một mảng 1 chiều, phần tử thứ nhất của mảng thể hiện nút gốc. Phần tử thứ id sẽ có 2 con là 2\*id (con trái) và 2\*id+1 (con phải). Với cách cài đặt này, người ta đã chứng minh được bộ nhớ cần dùng cho ST không quá 4\*n phần tử.

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

int ST[400005],n,m,u,v;
char c;

// Lệnh cập nhật: A(i) = v
// Hàm cập nhật trên cây ST, cập nhật cây con gốc id quản lý đọạn [l, r]

void update(int id, int l, int r, int i, int v) {
    if (i < l || r < i) {
        // i nằm ngoài đoạn [l, r], ta bỏ qua nút i
        return ;
    }
    if (l == r) {
        // Đoạn chỉ gồm 1 phần tử, không có nút con
        ST[id] = v;
        return ;
    }

    // Gọi đệ quy để xử lý các nút con của nút id
    int mid = (l + r) / 2;
    update(id*2, l, mid, i, v);
    update(id*2 + 1, mid+1, r, i, v);

    // Cập nhật lại giá trị max của đoạn [l, r] theo 2 nút con:
    ST[id] = max(ST[id*2], ST[id*2 + 1]);
}

// Truy vấn: tìm max đoạn [u, v]
// Hàm tìm max các phần tử trên cây ST nằm trong cây con gốc id - quản lý
// đoạn [l, r]

int get(int id, int l, int r, int u, int v) {
    if (v < l || r < u) {
        // Đoạn [u, v] không giao với đoạn [l, r], ta bỏ qua đoạn này
        return -INFINITY;
    }
    if (u <= l && r <= v) {
          // Đoạn [l, r] nằm hoàn toàn trong đoạn [u, v] mà ta đang truy vấn, ta
        // trả lại thông tin lưu ở nút id
        return ST[id];
    }
    int mid = (l + r) / 2;
    // Gọi đệ quy với các con của nút id
    return max(get(id*2, l, mid, u, v), get(id*2 + 1, mid+1, r, u, v));
}

int main(){
    freopen("a.inp","r",stdin);
    freopen("a.out","w",stdout);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        cin>>c>>u>>v;
        if(c=='S'){
            update(1,1,n,u,v);
        }
        else{
            cout<<get(1,1,n,u,v)<<endl;
        }
    }
    return 0;
}
```
