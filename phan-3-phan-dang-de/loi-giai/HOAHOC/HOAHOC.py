a, b = map(int, input().split())

# Dùng // (chia nguyên), không dùng / vì số thực sai với số tới 10^18
print(min(a // 3, b // 2))
