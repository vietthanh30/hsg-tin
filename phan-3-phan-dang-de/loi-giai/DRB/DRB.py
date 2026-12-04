s1 = int(input())
v1 = int(input())
s2 = int(input())
v2 = int(input())

# Robot đi sau chỉ đuổi kịp khi chạy nhanh hơn
if s1 < s2 and v1 > v2:
    print((s2 - s1) // (v1 - v2))
elif s2 < s1 and v2 > v1:
    print((s1 - s2) // (v2 - v1))
else:
    print(-1)
