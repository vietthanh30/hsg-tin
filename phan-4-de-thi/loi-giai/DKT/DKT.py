from collections import Counter

s = input()

# Đếm số ký tự xuất hiện ít nhất 2 lần (phân biệt hoa thường)
d = Counter(s)
print(sum(1 for c in d if d[c] > 1))
