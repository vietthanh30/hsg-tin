C = 10 ** 6

n = int(input())
a = sorted(int(input()) % C for i in range(n))
k = int(input())

# Duỗi đường tròn: chép thêm một vòng nữa
a += [x + C for x in a]


# Phạm vi R có đủ không: mỗi trạm phát phủ một cung dài 2R
def ok(R):
    # ke[i]: trạm thu đầu tiên không được phủ nếu cung bắt đầu từ trạm thu i
    ke = []
    j = 0
    for x in a:
        while j < 2 * n and a[j] - x <= 2 * R:
            j += 1
        ke.append(j)

    # Một cung nào đó phải bắt đầu ở một trạm thu trong khoảng 0..ke[0]: thử hết
    for dau in range(min(n, ke[0] + 1)):
        i = dau
        t = 0
        while t < k and i < dau + n:
            i = ke[i]
            t += 1
        if i >= dau + n:
            return True
    return False


# Chặt nhị phân phạm vi nhỏ nhất
l, r = 0, C // 2
ans = r
while l <= r:
    R = (l + r) // 2
    if ok(R):
        ans = R
        r = R - 1
    else:
        l = R + 1

print(ans)
