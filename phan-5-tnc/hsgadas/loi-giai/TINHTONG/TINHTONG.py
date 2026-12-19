n, k = map(int, input().split())
a = list(map(int, input().split()))

# Sắp xếp giảm dần, cộng K phần tử đầu
a.sort(reverse=True)

print(sum(a[:k]))
