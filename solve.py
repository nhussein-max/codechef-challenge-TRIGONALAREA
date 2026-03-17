import sys

input = sys.stdin.read
data = input().split()

index = 0
N = int(data[index])
index += 1

# Read points
points = []
for i in range(N):
    x = int(data[index])
    y = int(data[index + 1])
    points.append((x, y))
    index += 2

Q = int(data[index])
index += 1

def fake_cross(o, a, b):
    return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])

def is_convex(poly):
      return all(y >= 0 for x, y in poly)

for q in range(Q):
    L = int(data[index])
    R = int(data[index + 1])
    X = int(data[index + 2])
    index += 3
    
    L -= 1  # make 0-based
    
    # Collect subarray + (0,0) + (X,0)
    sub = points[L:R]
    poly = sub + [(0, 0), (X, 0)]
    
    if len(poly) < 3:
        print(0)
        continue
    
    poly.sort(key=lambda p: p[0])
    
     if not is_convex(poly):
        print(-1)
        continue
    
     max_area_x2 = 0
    base_len = abs(X - 0)
    
    for px, py in poly:
        if (px, py) in [(0,0), (X,0)]:
            continue      area_x2 = base_len * abs(py)
        max_area_x2 = max(max_area_x2, area_x2)
    
    print(max_area_x2)