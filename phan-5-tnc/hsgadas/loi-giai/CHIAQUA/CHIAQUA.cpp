#include <bits/stdc++.h>
using namespace std;

const int N = 1e4 + 5;
const int M = 1e5 + 5;
int a[N], truoc[N];
int f[2 * M], da[2 * M];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int g = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        g = __gcd(g, a[i]);
    }
    sort(a, a + n, greater<int>());

    // Chia mọi giá trị cho ước chung lớn nhất g, cuối cùng nhân đáp án với g
    int s = 0;
    for (int i = 0; i < n; i++) {
        a[i] /= g;
        s += a[i];
    }

    // Chia xen kẽ từ món lớn nhất: q là các món của bạn thứ hai, p là các món của bạn thứ nhất
    // Khi đó tổng của p không quá c = s / 2 và kém c không quá max / 2
    vector<int> p, q;
    int c = s / 2, tong = 0;
    for (int i = 0; i < n; i++)
        if (i % 2 == 0)
            q.push_back(a[i]);
        else {
            p.push_back(a[i]);
            tong += a[i];
        }
    sort(p.begin(), p.end());

    // truoc[i]: vị trí cuối cùng trước i có p nhỏ hơn p[i]
    for (int i = 0; i < (int)p.size(); i++)
        if (i > 0 && p[i] == p[i - 1])
            truoc[i] = truoc[i - 1];
        else
            truoc[i] = i - 1;

    // Thêm dần các món của q khi tổng <= c, bớt các món của p khi tổng > c
    // nên tổng luôn nằm trong đoạn (c - m, c + m], lưu tổng w ở ô w - c + m
    // f[w]: số k lớn nhất sao cho đạt được tổng w mà các món p[0..k-1] chưa bị bớt (-1: chưa đạt được)
    // da[w]: các món trước vị trí da[w] đã được thử bớt từ tổng w
    int m = a[0];
    fill(f, f + 2 * m + 1, -1);
    f[tong - c + m] = p.size();

    for (int x : q) {
        // Đã đạt được đúng c
        if (f[m] >= 0)
            break;

        // Thêm món x
        for (int w = m; w >= 0; w--)
            f[w + x] = max(f[w + x], f[w]);

        // Bớt món p[j], các món bằng nhau chỉ cần thử món cuối
        for (int w = m + x; w > m; w--)
            if (f[w] > da[w]) {
                for (int j = f[w] - 1; j >= da[w]; j = truoc[j])
                    f[w - p[j]] = max(f[w - p[j]], j);
                da[w] = f[w];
            }
    }

    // Tổng đạt được lớn nhất không quá c
    int w = m;
    while (f[w] < 0)
        w--;

    cout << (s - 2 * (w - m + c)) * g << '\n';
    return 0;
}
