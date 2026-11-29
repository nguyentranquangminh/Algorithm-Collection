#include<bits/stdc++.h>
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define REP(i, b) for (int i = 0, _b = (b); i < _b; i++)
#define ii pair<int, int>
#define pb push_back
#define fi first
#define se second
#define mp make_pair
#define ALL(v) (v).begin(), (v).end()
#define MASK(i) (1LL << (i))
#define BIT(x, i) (((x) >> (i)) & 1LL)
#define ll long long
#define next ____next
#define prev ____prev
#define left ____left
#define right ___right
#define lcm ___lcm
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


struct DisjointSet  {
        int n;
        vector<int> lab, u_time;
        DisjointSet(int _n = 0) {
            n = _n;
            lab.assign(n + 1, -1);
            u_time.assign(n + 1, INF);
        }
        int find(int t, int x) {
            if (u_time[x] > t) return x;
            return find(t, lab[x]);
        }
        void join(int t, int x, int y) {
            x = find(t, x);
            y = find(t, y);
            if (x == y) return;
            if (lab[x] > lab[y]) swap(x, y);
            lab[x] += lab[y];
            lab[y] = x;
            u_time[y] = t;
        }
        bool isSame(int t, int x, int y) {
            return find(t, x) == find(t, y);
        }
};

struct Query {
        int type;
        int x, y;
        Query(int _type = 0, int _x = 0, int _y = 0) {
            type = _type; x = _x; y = _y;
        }
};

#define MAX 600600
int n, query;
Query q[MAX];
vector<int> times_connected[MAX];

void solve() {
        cin >> n >> query;
        FOR(i, 1, query) {
            cin >> q[i].type >> q[i].x;
            if (q[i].type != 3) cin >> q[i].y;
        }
        DisjointSet dsu(n);
        FOR(i, 1, query) if (q[i].type == 1) dsu.join(i, q[i].x, q[i].y);
        FOR(i, 1, query) if (q[i].type == 2) {
            int x = q[i].x, y = q[i].y;
            int l = 1, r = query + 1;
            while (true) {
                if (l == r) break;
                if (l + 1 == r) {
                    if (dsu.isSame(l, x, y)) r = l; else l = r;
                    break;
                }
                int m = (l + r) >> 1;
                if (dsu.isSame(m, x, y)) r = m; else l = m + 1;
            }
            if (l == query + 1) continue;

            times_connected[x].push_back(max(i, l));
            times_connected[y].push_back(max(i, l));
        }
        FOR(i, 1, n) sort(ALL(times_connected[i]));

        FOR(i, 1, query) if (q[i].type == 3) {
            int u = q[i].x;
            int jt = lower_bound(ALL(times_connected[u]), i) - times_connected[u].begin();
            cout << jt << "\n";
        }
}

int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0);
        #ifndef ONLINE_JUDGE
        freopen("test.inp", "r", stdin);
        freopen("test.out", "w", stdout);
        #else
        //
        #endif // ONLINE_JUDGE
        int t = 1; //cin >> t;
        while (t--) solve();
}
