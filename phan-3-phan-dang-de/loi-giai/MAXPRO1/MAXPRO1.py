a, b, c, m = map(int, input().split())

# Python không tràn số nên tính thẳng tích
print(max(a * b, a * c, b * c) % m)
