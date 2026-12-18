from math import gcd

n = int(input())
a = sorted(map(int, input().split()), reverse=True)

# Chia mọi giá trị cho ước chung lớn nhất g, cuối cùng nhân đáp án với g
g = gcd(*a)
a = [x // g for x in a]
s = sum(a)
c = s // 2

# Chia xen kẽ từ món lớn nhất: q là các món của bạn thứ hai, p là các món của bạn thứ nhất
# Khi đó tổng của p không quá c và kém c không quá max / 2
q = a[0::2]
p = a[1::2]
p.sort()

# truoc[i]: vị trí cuối cùng trước i có p nhỏ hơn p[i]
# dau[x]: vị trí đầu tiên của giá trị x trong p
truoc = [-1] * len(p)
dau = {p[0]: 0}
for i in range(1, len(p)):
    if p[i] == p[i - 1]:
        truoc[i] = truoc[i - 1]
    else:
        truoc[i] = i - 1
        dau[p[i]] = i

# Thêm dần các món của q khi tổng <= c, bớt các món của p khi tổng > c
# f[w]: số k lớn nhất sao cho đạt được tổng w mà các món p[0..k-1] chưa bị bớt
# da[w]: các món trước vị trí da[w] đã được thử bớt từ tổng w
f = {sum(p): len(p)}
da = {}
for x in q:
    if c in f:
        break

    # Thêm món x, cho: các tổng > c vừa thay đổi
    cho = []
    for w, k in list(f.items()):
        if w <= c and k > f.get(w + x, -1):
            f[w + x] = k
            if w + x > c:
                cho.append(w + x)
                # Bớt món có giá trị w + x - c thì được đúng c
                if dau.get(w + x - c, n) < k:
                    f[c] = 0
                    break

    # Bớt món p[j], các món bằng nhau chỉ cần thử món cuối
    while cho and c not in f:
        w = cho.pop()
        j = f[w] - 1
        d = da.get(w, 0)
        da[w] = f[w]
        while j >= d:
            v = w - p[j]
            if j > f.get(v, -1):
                f[v] = j
                if v > c:
                    cho.append(v)
                    if dau.get(v - c, n) < j:
                        f[c] = 0
                        break
            j = truoc[j]

# Tổng đạt được lớn nhất không quá c
ans = max(w for w in f if w <= c)

print((s - 2 * ans) * g)
