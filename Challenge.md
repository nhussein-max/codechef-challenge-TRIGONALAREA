# Problem: Convex Polygon with Maximum Triangle Area

You are given **N** distinct points  

\((P_{1,x}, P_{1,y}), (P_{2,x}, P_{2,y}), \dots, (P_{N,x}, P_{N,y})\)  

on the coordinate plane, and **Q** queries in the form **L R X**.

In each query, consider the polygon formed by the points in the interval \([L, R]\), i.e., the points  

\((P_{L,x}, P_{L,y}), (P_{L+1,x}, P_{L+1,y}), \dots, (P_{R,x}, P_{R,y})\)  

along with the additional points \((0,0)\) and \((X,0)\).

- If this polygon is **not convex** (that is, the polygon contains an interior angle greater than \(180^\circ\)), output **−1**.  
- Otherwise, the polygon can be dissected into \(R - L + 1\) triangles, all of which contain \((X,0)\) as a vertex. Among these triangles, consider the one with the **maximum area**, and let this area be \(A\). Output \(2A\).

---

## Input Format

- The first line contains one integer **N** — the number of points.  
- The next **N** lines each contain two integers \(P_{i,x}\) and \(P_{i,y}\) — the x and y coordinates of the i-th point.  
- The next line contains one integer **Q** — the number of queries.  
- Each of the next **Q** lines contains three integers **L**, **R**, **X** representing a query.

---

## Output Format

For each query, output a single line:

- **−1** if the polygon is not convex,  
- Otherwise, **2A**, where **A** is the area of the largest triangle the polygon can be dissected into (per the problem description).

---

## Constraints

- \(1 \le N \le 10\,000\)  
- \(1 \le Q \le 2 \times 10^5\)  
- \(1 \le P_{i,x}, P_{i,y} \le 10^6\)  
- \(1 \le L \le R \le N\)  
- \(1 \le X \le 10^9\)  

**Note:** The points are distinct.

### Sample 1

| Description | Content |
|-------------|---------|
| **Input**   | <pre><code>2<br>42<br>42<br>3<br>1<br>1<br>3<br>1 2 6<br>1 1 5<br>2 2 4</code></pre> |
| **Output**  | <pre><code>8<br>10<br>4</code></pre> |

### Sample 2

### Sample 2

| Description | Content |
|-------------|---------|
| **Input**   | <pre><code>5<br>3 7<br>3 4<br>4 8<br>8 7<br>2 5<br>15<br>1 1 8<br>1 2 1<br>1 3 1<br>1 4 3<br>1 5 1<br>2 2 6<br>2 3 10<br>2 4 4<br>2 5 9<br>3 3 7<br>3 4 10<br>3 5 8<br>4 4 1<br>4 5 6<br>5 5 2</code></pre> |
| **Output**  | <pre><code>56<br>7<br>7<br>-1<br>-1<br>24<br>-1<br>-1<br>-1<br>56<br>80<br>40<br>7<br>38<br>10</code></pre> |