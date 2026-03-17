#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Point {
    int x, y;
    Point() {}
    Point(int _x, int _y) : x(_x), y(_y) {}
    Point operator - (const Point &a) const {
        return Point(x - a.x, y - a.y);
    }
};

ll cross(const Point &a, const Point &b) {
    return (ll)a.x * b.y - (ll)a.y * b.x;
}

ll dot(const Point &a, const Point &b) {
    return (ll)a.x * b.x + (ll)a.y * b.y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    n++;

    vector<Point> a(n);
    vector<pair<Point,int>> ord(n);
    vector<int> id(n);

    for (int i = 1; i < n; i++) {
        cin >> a[i].x >> a[i].y;
        ord[i] = {a[i], i};
    }

    sort(ord.begin(), ord.end(), [](const pair<Point,int> &A, const pair<Point,int> &B){
        ll z = cross(A.first, B.first);
        if (z != 0) return z < 0;
        return A.first.x < B.first.x;
    });

    for (int i = 0; i < n; i++) {
        id[ord[i].second] = i;
    }

    int q;
    cin >> q;

    while (q--) {
        int L, R, X;
        cin >> L >> R >> X;
        R++;

        vector<int> s;
        s.push_back(0);
        for (int i = L; i < R; i++) {
            s.push_back(id[i]);
        }
        sort(s.begin(), s.end());

        bool bad = false;
        for (int i = 2; i < (int)s.size(); i++) {
            Point a1 = ord[s[i-2]].first;
            Point a2 = ord[s[i-1]].first;
            Point a3 = ord[s[i]].first;
            if (cross(a2 - a1, a3 - a2) > 0) {
                bad = true;
                break;
            }
        }

        if (bad || s.size() < 2) {
            cout << -1 << '\n';
            continue;
        }

        Point P = ord[s[s.size()-2]].first;
        Point Q = ord[s[s.size()-1]].first;
        Point Rpt = Point(X, 0);

        if (cross(Q - P, Rpt - Q) > 0) {
            cout << -1 << '\n';
            continue;
        }

        ll ans = 0;
        for (int i = 0; i + 1 < (int)s.size(); i++) {
            Point A = ord[s[i]].first;
            Point B = ord[s[i+1]].first;
            ll k = (ll)B.y - A.y;
            ll w = dot(B, A);
            ans = max(ans, k * X + w);
        }

        cout << ans << '\n';
    }

    return 0;
}