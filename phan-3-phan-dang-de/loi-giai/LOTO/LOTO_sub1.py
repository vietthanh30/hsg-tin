# LOTO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 19: code py
task = int(input())

M, K, C = map(int, input().split())

a = list(map(int, input().split()))

all_core = set(a)
first_k = set(a[:K])
first_k1 = set(a[:K - 1])

J = int(input())
cnt = [0] * 8
fr = {}    # sửa: bản gốc chỉ làm nhiệm vụ 1; thêm đếm số lượt đăng ký cho nhiệm vụ 2

for _ in range(J):
    a = list(map(int, input().split()))

    for v in a:
        fr[v] = fr.get(v, 0) + 1

    x = sum(v in first_k1 for v in a)
    y = sum(v in first_k for v in a)
    z = sum(v in all_core for v in a)

    if y == K:
        g = 1
    elif z == K:
        g = 2
    elif x >= K - 1:
        g = 3
    elif y >= K - 1:
        g = 4
    elif z >= K - 1:
        g = 5
    elif z >= K - 2:
        g = 6
    else:
        g = 7

    cnt[g] += 1

if task == 1:
    print(cnt[C])
else:
    mx = max(fr.values())
    print(*sorted(v for v in fr if fr[v] == mx))
