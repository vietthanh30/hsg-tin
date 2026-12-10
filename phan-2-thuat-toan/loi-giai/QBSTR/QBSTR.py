# QBSTR - code Python (Phần 2, 10-quy-hoach-dong)
import sys, os

def main():
    x = " " + sys.stdin.readline().rstrip("\r\n")    # thêm ' ' để đánh số từ 1
    y = " " + sys.stdin.readline().rstrip("\r\n")
    m, n = len(x) - 1, len(y) - 1
    f = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if x[i] == y[j]:
                f[i][j] = f[i - 1][j - 1] + 1
            else:
                f[i][j] = max(f[i - 1][j], f[i][j - 1])
    print(f[m][n])

    k = []                                     # truy vết
    res, i, j = f[m][n], m, n
    while res != 0:
        if x[i] == y[j]:
            k.append(x[i])
            res -= 1
            i -= 1; j -= 1
        elif f[i - 1][j] == res:
            i -= 1
        else:
            j -= 1
    print("".join(reversed(k)))

main()
