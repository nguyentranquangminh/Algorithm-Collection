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

mt19937 rd(chrono::steady_clock::now().time_since_epoch().count());

int d4x[4] = {1, 0, -1, 0}; int d4y[4] = {0, 1, 0, -1};
int d8x[8] = {0, 1, 1, 1, 0, -1, -1, -1};
int d8y[8] = {1, 1, 0, -1, -1, -1, 0, 1};


#define MAX  40404

int n, m;
vector<int> adj[MAX];
int compID[MAX], numComp, num[MAX], low[MAX], t;
stack<int> stk;

vector<int> bigAdj[MAX], neg[MAX];
int deg[MAX];

int getnot(int x) {
        return x <= n ? x + n : x - n;
}

void dfs(int u) {
        t++;
        num[u] = low[u] = t;
        stk.push(u);
        for (auto v : adj[u]) if (compID[v] == 0) {
            if (num[v] == 0) {
                dfs(v);
                minimize(low[u], low[v]);
            } else minimize(low[u], num[v]);
        }
        if (num[u] == low[u]) {
            numComp++;
            while (true) {
                int v = stk.top(); stk.pop();
                compID[v] = numComp;
                if (v == u) break;
            }
        }
}
int mark[MAX];
void assign(int u, int value) {
        if (mark[u] >= 0) return;
        mark[u] = value;
        for (auto v : neg[u]) assign(v, 1 ^ value);
        for (auto v : bigAdj[u]) if (value) assign(v, value);
}

void solve() {
        cin >> m >> n;
        FOR(i, 1, m) {
            int u, v; cin >> u >> v;
            if (u < 0) u = n - u;
            if (v < 0) v = n - v;
            adj[getnot(u)].push_back(v);
            adj[getnot(v)].push_back(u);
        }
        FOR(i, 1, 2 * n) if (num[i] == 0) dfs(i);
        FOR(i, 1, n) if (compID[i] == compID[i + n])
            return (void) (cout << "NO");
        cout << "YES\n";
        FOR(i, 1, 2 * n) {
            neg[compID[i]].push_back(compID[getnot(i)]);
            for (auto j : adj[i]) if (compID[i] != compID[j])
                bigAdj[compID[i]].push_back(compID[j]);
        }
        FOR(i, 1, numComp) {
            sort(ALL(bigAdj[i]));
            bigAdj[i].erase(unique(ALL(bigAdj[i])), bigAdj[i].end());
            sort(ALL(neg[i]));
            neg[i].erase(unique(ALL(neg[i])), neg[i].end());
            for (auto j : bigAdj[i]) deg[j]++;
        }
        vector<int> topo; queue<int> q;
        FOR(i, 1, numComp) if (deg[i] == 0) q.push(i);

        while (!q.empty()) {
            int u = q.front(); q.pop();
            topo.push_back(u);
            for (auto v : bigAdj[u]) if (--deg[v] == 0)
                q.push(v);
        }
        memset(mark, -1, sizeof mark);
        for (auto u : topo) if (mark[u] < 0) assign(u, false);
        vector<int> ans;
        FOR(i, 1, n) if (mark[compID[i]] == 1) ans.push_back(i);
        cout << ans.size() << "\n";
        for (auto u : ans) cout << u << " ";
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

