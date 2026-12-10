s = input()

# Đếm kí tự nằm trong khoảng '0'..'9'
dem = 0
for c in s:
    if '0' <= c <= '9':
        dem += 1

print(dem)
