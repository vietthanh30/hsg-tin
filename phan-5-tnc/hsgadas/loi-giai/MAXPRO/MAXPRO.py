a, b, c, m = map(int, input().split())

# Trong ba số luôn có hai số cùng dấu (hoặc có số 0) nên tích lớn nhất không âm
print(max(a * b, b * c, a * c) % m)
