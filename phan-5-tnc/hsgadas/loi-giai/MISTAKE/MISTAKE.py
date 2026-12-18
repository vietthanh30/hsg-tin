a, b = input().split()

# Nhỏ nhất: mọi chữ số 6 thành 5; lớn nhất: mọi chữ số 5 thành 6
nho = int(a.replace('6', '5')) + int(b.replace('6', '5'))
lon = int(a.replace('5', '6')) + int(b.replace('5', '6'))

print(nho, lon)
