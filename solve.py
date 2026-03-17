import sys
from math import atan2
input = sys.stdin.readline

DEBUG = False

def triangle_area(points):
    """
    points: [(x1, y1), (x2, y2), (x3, y3)]
    returns: area (float)
    """
    (x1, y1), (x2, y2), (x3, y3) = points
    
    # Cross product formula
    area = abs(
        x1 * (y2 - y3) +
        x2 * (y3 - y1) +
        x3 * (y1 - y2)
    ) / 2
    
    return area

def is_convex(points):
    """
    points: list of (x, y) tuples in cyclic order (closed polygon assumed)
    Returns True only if the polygon is strictly convex
    (no self-intersections, no reflex angles ≥ 180°)
    """
    n = len(points)
    if n < 3:
        return False

    def cross(o, a, b):
        return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])

    # We will remember the first non-zero turn direction
    prev_sign = 0

    for i in range(n):
        o = points[i]
        a = points[(i + 1) % n]
        b = points[(i + 2) % n]

        cr = cross(o, a, b)

        if cr == 0:
            # Collinear — check if we're going backwards (reflex 180°)
            # This catches many self-intersecting cases
            dot = (a[0] - o[0]) * (b[0] - o[0]) + (a[1] - o[1]) * (b[1] - o[1])
            if dot < 0:  # points are moving in opposite direction → bad
                return False
            continue  # otherwise neutral, skip

        sign = 1 if cr > 0 else -1

        if prev_sign == 0:
            prev_sign = sign
        elif sign != prev_sign:
            return False

    return True
    
def order_points_clockwise(points, start=(0, 0)):
    """
    Orders all points clockwise around 'start'.
    Keeps every point (even if concave or collinear).
    Assumes points are roughly in general position (no three exactly collinear
    with start is very rare in floating point).
    """
    if not points:
        return []

    # Move start to index 0 if it exists, otherwise use the given start
    points = list(set(points))           # remove exact duplicates (optional)
    if start not in points:
        points.append(start)             # add start if missing

    # Put start first
    points.remove(start)
    ordered = [start]

    # Sort remaining points by polar angle from start (clockwise)
    def polar_angle(p):
        # atan2(y, x) → angle in (-pi, pi]
        # We negate angle → clockwise instead of counter-clockwise
        return -atan2(p[1] - start[1], p[0] - start[0])

    def dist_sq(p):
        dx = p[0] - start[0]
        dy = p[1] - start[1]
        return dx*dx + dy*dy

    # Sort by angle (primary), then distance (secondary) for collinear points
    remaining = sorted(points, key=lambda p: (polar_angle(p), dist_sq(p)))

    ordered.extend(remaining)

    return ordered

# Read input
N = int(input())
P = [tuple(map(int, input().split())) for _ in range(N)]

# --- Queries ---
N_Q = int(input())
Qs = [tuple(map(int, input().split())) for _ in range(N_Q)]

for i in range(N_Q):
    L, R, X = Qs[i]
    L -= 1
    if DEBUG: 
        print('Query ', i)

    points = P[L:R]
    points.extend([(0,0), (X,0)])
    ordered_points = order_points_clockwise(points)
    convexity = is_convex(ordered_points)
    if DEBUG:
        print('  Points: ', points)
        print('  Ordered: ', ordered_points)
        print(f'  L, R: ({L},{R})')
        print('  X = ', X)
        print('  is_convex = ', convexity)


    # 1. Convexity
    if not convexity:
        print(-1)
        continue

    max_area = 0
    # 2. Check triangles
    for i in range(len(ordered_points) - 1):
        p1 = ordered_points[i]
        p2 = ordered_points[i + 1]
        
        if p1 == (X, 0) or p2 == (X, 0):
            continue
        
        area = triangle_area((p1, p2, (X, 0)))
        if area > max_area:
            max_area = area
        
        if DEBUG:
            print(f'  Checking {[p1, p2, (X, 0)]}: Area = {area}')
        


    # 4. Max triangle area
    print(max_area*2)