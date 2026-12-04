x, y, z = map(int, input().split())

# Điều kiện chặt nhất ở giây cuối: T0 * y + z * y >= z * x
can = z * (x - y)

print((can + y - 1) // y)
