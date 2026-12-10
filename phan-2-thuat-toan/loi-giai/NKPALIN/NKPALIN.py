# NKPALIN - code Python (Phần 2, 10-quy-hoach-dong)
import sys
from array import array

def main():
    s = " " + sys.stdin.readline().strip()     # đánh số từ 1
    n = len(s) - 1
    # f[i][j], 1 <= i <= j <= n; thêm hàng n + 1 và cột 0 toàn số 0 để khỏi kiểm tra biên
    f = [None] * (n + 2)
    f[n + 1] = array("h", [0]) * (n + 2)       # 'h': số nguyên 2 byte, đủ cho giá trị <= 2000
    for i in range(n, 0, -1):
        duoi = f[i + 1]
        row = [0] * (n + 2)
        row[i] = 1
        si = s[i]
        for j in range(i + 1, n + 1):
            if si == s[j]:
                row[j] = duoi[j - 1] + 2
            else:
                row[j] = duoi[j] if duoi[j] > row[j - 1] else row[j - 1]
        f[i] = array("h", row)

    res = []                                   # truy vết
    i, j = 1, n
    while i <= n and j >= i:
        if s[i] == s[j]:
            res.append(s[i])
            i += 1; j -= 1
        elif f[i][j] == f[i + 1][j]:
            i += 1
        else:
            j -= 1
    nua = "".join(res)
    # độ dài lẻ thì ký tự giữa chỉ in một lần
    print(nua + (nua[::-1] if f[1][n] % 2 == 0 else nua[-2::-1]))

main()
