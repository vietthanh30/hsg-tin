n = int(input())
a = list(map(int, input().split()))

# Sắp xếp để các giá trị bằng nhau đứng liền nhau, dem: số lần lặp của x tính đến vị trí đang xét
a.sort()
ans = 0
gia_tri = 0
dem = 0
truoc = None
for x in a:
    if x == truoc:
        dem += 1
    else:
        dem = 1
        truoc = x
    # Lớn hơn hẳn mới cập nhật nên giữ được giá trị nhỏ nhất
    if dem > ans:
        ans = dem
        gia_tri = x

print(gia_tri)
print(ans)
