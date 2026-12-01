# XIII. LOANG

> Bản gốc: [thuat_toan_NQV.pdf – trang 116](../thuat_toan_NQV.pdf#page=119)

## 1. Loang bfs trên bảng

### Bài 63. MLT – Miền liên thông

Cho một bảng hình chữ nhật chia thành **M x N** ô vuông đơn vị (**M** dòng, **N** cột). Mỗi ô vuông đơn vị ghi một số **0** hoặc **1**. Một miền **0** của bảng là tập hợp các ô ghi giá trị **0** và có chung cạnh. Địa chỉ của một miền là địa chỉ (dòng, cột) của ô đầu tiên thuộc miền theo thứ tự duyệt từ trái sang phải, từ trên xuống dưới.

**Yêu cầu**: Hãy tính số miền **0** và tìm miền **0** có diện tích lớn nhất của bảng.

**Input**:
- Dòng đầu có hai số nguyên dương **M** và **N (0 < M, N ≤ 100)**.
- **M** dòng tiếp theo thể hiện ma trận kề biểu diễn đồ thị.

**Output**:
- Dòng đầu ghi số lượng miền **0.**
- Dòng thứ hai ghi diện tích của miền **0** lớn nhất.
- Dòng thứ ba ghi hai số nguyên dương **u v** là tọa độ của một ô trong một miền **0** có diện tích lớn nhất. Nếu có nhiều ô thỏa đề bài, xuất ô đầu tiên gặp được khi đi từ trái sang phải, từ trên xuống dưới. Nếu không có ô thỏa, xuất **0 0**.

**Ví dụ:**

| Input | Output |
|---|---|
| ![bảng ví dụ (các miền 0 được tô màu)](../hinh/mlt-vidu.png) | 3<br>5<br>1 2 |

*(Input dạng chữ: `4 5` / `1 0 0 0 1` / `0 1 0 0 1` / `1 0 1 1 1` / `1 0 0 0 0`)*

**Tóm tắt đề**

Cho bảng m × n gồm các ô 0 1. Tìm số lượng miền 0 và miền 0 lớn nhất.

**Giải OLPK10 2011liên thông, bảng**

mlt pc https://youtu.be/nOxSd0t-gQU

**Ý tưởng**: duyệt từng ô của bảng, tại mỗi ô (i,j) chưa được loang trước đó ta tiến hành loang từ ô (i,j). Ta dùng các số 2, 3, 4, … để đánh số hiệu cho các ô thuộc cùng 1 miền liên thông. Khi loang đến ô nào ta gán ô đó 1 giá trị là số hiệu của miền liên thông.

```
1 0 0 0 1          1 2 2 2 1
0 1 0 0 1    →     3 1 2 2 1
1 0 1 1 1          1 4 1 1 1
1 0 0 0 0          1 4 4 4 4
```

**code c mau, xai thu vien queue**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m, a[1001][1001],smax=0, xmax, ymax;
int h[4]={-1,0,1,0};
int c[4]={0,1,0,-1};

void nhap(){
    cin>>n>>m;
    for (int i=1; i<=n; i++){
        for (int j=1; j<=m; j++) cin>>a[i][j];

    }
}
void loang(int x,int y){
    int s=0,xx,yy;
    queue<int> qx,qy;
    qx.push(x);qy.push(y);a[x][y]=2;
    while (!qx.empty()){
        xx=qx.front();
        yy=qy.front();
        qx.pop();qy.pop();s++;
       // cout<<xx<<" "<<yy<<" "<<s<<endl;
        for(int i=0;i<=3;i++)
            if (a[xx+h[i]][yy+c[i]] == 0){
                qx.push(xx+h[i]);qy.push(yy+c[i]);
                a[xx+h[i]][yy+c[i]] = 2;
            }
    }
    if (s > smax){
        smax = s;
        xmax = x;
        ymax = y;
    }
}
void giai(){
    for (int i=0; i<=n; i++) {a[i][0] = -1; a[i][m+1] = -1;}
    for (int j=0; j<=m; j++) {a[0][j] = -1; a[n+1][j] = -1;}
    int d=0;
    for (int i=1; i<=n; i++){
        for (int j=1; j<=m; j++){
            if (a[i][j] == 0){
                d++;
                loang(i,j);
            }
        }
    }
    cout << d << endl << smax << endl << xmax << " " << ymax << endl;
}
int main(){
    freopen("MLT.inp", "r", stdin);
    freopen("MLT.out", "w", stdout);
    nhap();
    giai();
}
```

## 2. Loang bfs trạng thái

*(Mục này để trống trong bản gốc.)*
