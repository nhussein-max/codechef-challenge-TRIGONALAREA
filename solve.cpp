#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cmath>
#include <vector>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <ctime>
#include <cassert>
#include <complex>
#include <string>
#include <cstring>
#include <chrono>
#include <random>
#include <bitset>
#include <array>
using namespace std;

#ifdef LOCAL
	#define eprintf(...) {fprintf(stderr, __VA_ARGS__);fflush(stderr);}
#else
	#define eprintf(...) 42
#endif

using ll = long long;
using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;
template<typename T>
using pair2 = pair<T, T>;
using pii = pair<int, int>;
using pli = pair<ll, int>;
using pll = pair<ll, ll>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll myRand(ll B) {
	return (ull)rng() % B;
}

#define pb push_back
#define mp make_pair
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second

clock_t startTime;
double getCurrentTime() {
	return (double)(clock() - startTime) / CLOCKS_PER_SEC;
}

struct Point {
	int x, y;

	Point() : x(), y() {}
	Point(int _x, int _y) : x(_x), y(_y) {}

	void scan() {
		scanf("%d%d", &x, &y);
	}

	Point operator + (const Point &a) const {
		return Point(x + a.x, y + a.y);
	}
	Point operator - (const Point &a) const {
		return Point(x - a.x, y - a.y);
	}
	ll operator % (const Point &a) const {
		return (ll)x * a.x + (ll)y * a.y;
	}
	ll operator * (const Point &a) const {
		return (ll)x * a.y - (ll)y * a.x;
	}

	bool operator < (const Point &a) const {
		ll z = *this * a;
		if (z != 0) return z < 0;
		return x < a.x;
	}
};

const ll INF = (ll)1e18;
const ll D = (ll)2e12;
int B;
const int N = 10010;
const int QQ = 200200;
const int C = 100100;
int n;
Point a[N];
pair<Point, int> ord[N];
int id[N];
set<int> setik;
int bad = 0;
int L, R;
ll ANS[QQ];
set<ll> vals[2 * C];
ll maxVal[2 * C];
set<int> activeY;

inline bool getBad(int x, int y, int z) {
	if (x == -1 || y == -1 || z == -1) return false;
	return (ord[y].first - ord[x].first) * (ord[z].first - ord[y].first) > 0;
}
inline void addSide(int p, int q) {
	if (p == -1 || q == -1) return;
	int k = ord[q].first.y - ord[p].first.y;
	ll v = (D + ord[q].first * ord[p].first) * N + p;
	activeY.insert(k);
	vals[C + k].insert(-v);
	maxVal[C + k] = -(*vals[C + k].begin());
}
inline void remSide(int p, int q) {
	if (p == -1 || q == -1) return;
	int k = ord[q].first.y - ord[p].first.y;
	ll v = (D + ord[q].first * ord[p].first) * N + p;
	vals[C + k].erase(-v);
	if (vals[C + k].empty()) {
		activeY.erase(k);
	} else {
		maxVal[C + k] = -(*vals[C + k].begin());
	}
}
void myAdd(int p) {
	//eprintf("myAdd %d : (%d %d)\n", p, ord[p].first.x, ord[p].first.y);
	auto it = setik.upper_bound(p);
	int q1 = -1, q2 = -1, p1 = -1, p2 = -1;
	if (it != setik.end()) {
		q1 = *it;
		it++;
		if (it != setik.end()) q2 = *it;
		it--;
	}
	assert(it != setik.begin());
	it--;
	p1 = *it;
	assert(p1 < p);
	if (it != setik.begin()) p2 = *prev(it);
	bad -= getBad(p2, p1, q1);
	bad -= getBad(p1, q1, q2);
	bad += getBad(p2, p1, p);
	bad += getBad(p1, p, q1);
	bad += getBad(p, q1, q2);
	remSide(p1, q1);
	addSide(p1, p);
	addSide(p, q1);
	setik.insert(p);
}
void myRem(int p) {
	//eprintf("myRem %d : (%d %d)\n", p, ord[p].first.x, ord[p].first.y);
	auto it = setik.lower_bound(p);
	assert(it != setik.begin() && it != setik.end() && *it == p);
	int q1 = -1, q2 = -1, p1 = -1, p2 = -1;
	it++;
	if (it != setik.end()) {
		q1 = *it;
		it++;
		if (it != setik.end()) q2 = *it;
		it--;
	}
	it--;
	it--;
	p1 = *it;
	if (it != setik.begin()) p2 = *prev(it);
	bad += getBad(p2, p1, q1);
	bad += getBad(p1, q1, q2);
	bad -= getBad(p2, p1, p);
	bad -= getBad(p1, p, q1);
	bad -= getBad(p, q1, q2);
	remSide(p1, p);
	remSide(p, q1);
	addSide(p1, q1);
	setik.erase(p);
}
ll solve(int X) {
	if (bad > 0) return -1;
	Point P, Q, R = Point(X, 0);
	assert((int)setik.size() >= 2);
	auto it = setik.end();
	it--;
	Q = ord[*it].first;
	it--;
	P = ord[*it].first;
	if ((Q - P) * (R - Q) > 0) return -1;
	ll ans = 0;
	for (int k : activeY) {
		ll w = maxVal[C + k] / N - D;
		ans = max(ans, (ll)k * X + w);
	}
	return ans;
}

struct Query {
	int l, r, x, id;

	Query() : l(), r(), x(), id() {}

	void scan(int _id) {
		id = _id;
		scanf("%d%d%d", &l, &r, &x);
		r++;
	}

	bool operator < (const Query &Q) const {
		int id1 = l / B, id2 = Q.l / B;
		if (id1 != id2) return id1 < id2;
		return (id1 & 1) ^ (r < Q.r);
	}
};
Query Q[QQ];

int main()
{
	startTime = clock();
//	freopen("input.txt", "r", stdin);
//	freopen("output.txt", "w", stdout);

	scanf("%d", &n);
	n++;
	for (int i = 1; i < n; i++) {
		a[i].scan();
		ord[i] = mp(a[i], i);
	}
	sort(ord, ord + n);
	for (int i = 0; i < n; i++)
		id[ord[i].second] = i;

	int q;
	scanf("%d", &q);
	for (int i = 0; i < q; i++)
		Q[i].scan(i);
	B = max(1, (int)(n / sqrt(q) + 0.5));
	sort(Q, Q + q);
	setik.insert(0);
	L = R = 1;
	for (int i = 0; i < q; i++) {
		while(R < Q[i].r) myAdd(id[R++]);
		while(L > Q[i].l) myAdd(id[--L]);
		while(R > Q[i].r) myRem(id[--R]);
		while(L < Q[i].l) myRem(id[L++]);
		ANS[Q[i].id] = solve(Q[i].x);
	}
	for (int i = 0; i < q; i++)
		printf("%lld\n", ANS[i]);

	return 0;
}