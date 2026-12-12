n = int(input())
a = list(map(int, input().split()))

# Giữ lại lần xuất hiện đầu tiên của mỗi giá trị
da = set()
kq = []
for x in a:
    if x not in da:
        da.add(x)
        kq.append(x)

print(len(kq))
print(*kq)
