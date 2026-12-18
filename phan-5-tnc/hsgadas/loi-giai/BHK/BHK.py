n = int(input())

# Sinh các số chỉ gồm chữ số 0, 2, 7 theo thứ tự tăng dần: x sinh ra x * 10 + {0, 2, 7}
# Số 10^9 chứa chữ số 1 nên chỉ cần xét các số có không quá 9 chữ số
ds = [2, 7]
for x in ds:
    if x < 10 ** 8:
        for c in (0, 2, 7):
            ds.append(x * 10 + c)

# Lấy số đầu tiên chia hết cho n (S chia hết cho n và S > 0 thì S >= n)
ans = 0
for x in ds:
    if x % n == 0:
        ans = x
        break

print(ans)
