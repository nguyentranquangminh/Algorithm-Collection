#include<bits/stdc++.h>
#define FOR(i, a, b)    for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a)   for (int i = (b), _a = (a); i >= _a; i--)
#define RESET(a, value) memset(a, (value), sizeof(a))
#define ii              pair<int, int>
#define pb              push_back
#define x               first
#define y               second
#define ALL(v)          (v).begin(), (v).end()
#define MASK(i)         (1LL << (i))
#define BIT(x, i)       (((x) >> (i)) & 1LL)
#define CNTBIT(x)       __builtin_popcountll(x)
#define ll              long long
#define next            ___next
#define left            ___left
#define right           ___right
#define lcm             ___lcm
using namespace std;

template<class M> M myabs(M x) {
        return x < 0 ? -x : x;
}
template<class M1, class M2> bool minimize(M1 &x, const M2 &y) {
        if (x > y) {x = y; return true;} return false;
}
template<class M1, class M2> bool maximize(M1 &x, const M2 &y) {
        if (x < y) {x = y; return true;} return false;
}

const int INF = (int)1e9 + 7;
const ll INFLL = (ll)1e18 + 7LL;
const double PI = 4 * atan(1.00);

#define MAX 200200

int n; ii points[MAX], ans[MAX], p0;

void init() {
        //freopen("test.inp", "r", stdin);
        //freopen("test.out", "w", stdout);
        cin >> n;
        FOR(i, 1, n) {
                int x, y; cin >> x >> y;
                points[i] = {x, y};
        }
}

int CCW(ii p1, ii p2, ii p3) {
        ll k = 1LL * (p2.x - p1.x)*(p3.y - p1.y) - 1LL * (p2.y - p1.y)*(p3.x - p1.x) ;
        if (k == 0) return 0;
        return (k > 0) ? -1 : 1;
}

bool cmp(ii b, ii c) {
        int _ccw = CCW(p0, b, c);
        if (_ccw == -1) return true;
        if (_ccw == 1) return false;

        return 1LL * (1LL * (p0.x - b.x) * (p0.x - b.x) + 1LL * (p0.y - b.y) * (p0.y - b.y))
                < 1LL * (1LL * (p0.x - c.x) * (p0.x - c.x) + 1LL * (p0.y - c.y) * (p0.y - c.y));
}

void solve() {
        // find simple closePath
        int pos = 1;
        FOR(i, 1, n) if (points[i].y < points[pos].y) pos = i;
                else if (points[i].y == points[pos].y &&
                         points[i].x < points[pos].x) pos = i;
        p0 = points[pos];
        sort(points + 1, points + 1 + n, cmp);

        //FOR(i, 1, n) cout << points[i].x << " " << points[i].y << "\n";
        //Graham
        int m = 3, tmp; FOR(i, 1, 3) ans[i] = points[i];
        FOR(i, 4, n) {
                while (CCW(ans[m - 1], ans[m], points[i]) > 0) m--;
                tmp = i;
                ans[++m] = points[i];
        }

        cout << m << "\n";
        FOR(i, 1, m) cout << ans[i].x << " " << ans[i].y << "\n";
}

int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); cout.tie(0);
        init();
        solve();
}
