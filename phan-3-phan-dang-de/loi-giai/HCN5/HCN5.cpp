// HCN5 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 84: Code c++
#include <bits/stdc++.h>
using namespace std;

struct Rect {
    long long area;
    long long length;
    int id;
};

bool cmp(const Rect &A, const Rect &B) {
    if (A.area != B.area) return A.area > B.area;
    if (A.length != B.length) return A.length > B.length;
    return A.id < B.id;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    Rect a[100005];
    for (int i = 0; i < N; ++i) {
        long long D, R;
        cin >> D >> R;
        a[i].area = D * R;
        a[i].length = D;
        a[i].id = i;
    }

    Rect sorted[100005];
    for (int i = 0; i < N; ++i) sorted[i] = a[i];

    sort(sorted, sorted + N, cmp);

    int rankArr[100005];
    int curRank = 1;
    if (N > 0) rankArr[sorted[0].id] = curRank;
    for (int i = 1; i < N; ++i) {
        if (!(sorted[i].area == sorted[i-1].area && sorted[i].length == sorted[i-1].length)) {
            ++curRank;
        }
        rankArr[sorted[i].id] = curRank;
    }

    int lis[100005];
    int len = 0;
    for (int i = 0; i < N; ++i) {
        int x = rankArr[i];
        int l = 0, r = len;
        while (l < r) {
            int mid = (l + r) / 2;
            if (lis[mid] < x) l = mid + 1;
            else r = mid;
        }
        lis[l] = x;
        if (l == len) ++len;
    }

    cout << len << '\n';
    return 0;
}
