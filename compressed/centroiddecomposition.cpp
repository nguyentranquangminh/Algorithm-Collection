//https://codeforces.com/contest/342/problem/E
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
#define ld long double
#define next ____next
#define prev ____prev
#define left ____left
#define right ___right
#define lcm ___lcm
#define index ____index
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

const int dx[] = {1, 0, -1, 0, 1, -1, 1, -1};
const int dy[] = {0, 1, 0, -1, 1, -1, -1, 1};
/**
ii = pair<int, int>
FOR(i, a, b): a, b == int
**/

struct CentroidDecomposition {
        vector<set<int>> adj;
        vector<int> par, sz;
        vector<vector<int>> dist;
        vector<int> ans;
        int n;
        CentroidDecomposition(int _n = 0) {
            n = _n;
            par.assign(n + 1, 0);
            sz.assign(n + 1, 0);
            adj.assign(n + 1, set<int>());
            dist.assign(n + 1, vector<int>());
            ans.assign(n + 1, INF);
        }
        void dfs(int u, int p) {
            sz[u] = 1;
            for (auto v : adj[u]) if (v != p) {
                dist[v].push_back(dist[u].back() + 1);
                dfs(v, u);
                sz[u] += sz[v];
            }
        }
        int centroid(int u, int p, int n) {
            for (auto v : adj[u])
                if (v != p && sz[v] > n / 2) return centroid(v, u, n);
            return u;
        }
        void build(int u, int p) {
            dist[u].push_back(1);
            dfs(u, p);
            int c = centroid(u, p, sz[u]);
            par[c] = p;

            vector<int> children(ALL(adj[c]));
            for (auto v : children) {
                adj[v].erase(c);
                adj[c].erase(v);
                build(v, c);
            }
        }
        void update(int u) {
            ans[u] = 0;
            int p = u;
            FORD(i, (int)dist[u].size() - 1, 1) {
                p = par[p];
                minimize(ans[p], dist[u][i]);
            }
        }
        int get(int u) {
            int res = ans[u];
            int p = u;
            FORD(i, (int)dist[u].size() - 1, 1) {
                p = par[p];
                minimize(res, ans[p] + dist[u][i]);
            }
            return res;
        }
};

#define MAX 100100
int n, numQ;
vector<int> adj[MAX];

void solve() {
        cin >> n >> numQ;
        CentroidDecomposition mycd(n);
        FOR(i, 1, n - 1) {
            int u, v; cin >> u >> v;
            mycd.adj[u].insert(v);
            mycd.adj[v].insert(u);
        }
        mycd.build(1, 0);
        mycd.update(1);
        REP(love, numQ) {
            int T, u; cin >> T >> u;
            if (T == 1) mycd.update(u);
            if (T == 2) cout << mycd.get(u) << "\n";
        }
}

int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); srand(time(0));
        #ifndef ONLINE_JUDGE
        freopen("test.inp", "r", stdin);
        freopen("test.out", "w", stdout);
        #else
        //
        #endif // ONLINE_JUDGE
        int t = 1; //cin >> t;
        while (t--) solve();
}
