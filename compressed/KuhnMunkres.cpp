#include<bits/stdc++.h>
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define REP(i, b) for (int i = 0, _b = (b); i < _b; i++)
#define ii pair<int, int>
#define pb push_back
#define fi first
#define se second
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



#define MAX 202

int n;
int a[MAX][MAX], f[MAX];
int adj[MAX][MAX], trace[MAX];
int Assigned[MAX];
multiset<pair<int, ii>> myset[MAX];
FOR(i, 1, n) FOR(j, n + 1, 2 * n) myset.insert(make_pair(make_pair(i, j)))
bool bfs(int S) {
        queue<int> q; q.push(S);
        memset(trace, 0, sizeof trace);
        trace[S] = -1;
        int ok = -1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u <= n) {
                FOR(v, n + 1, 2 * n) if (adj[u][v] == 1) {
                    trace[v] = u;
                    q.push(v);
                }
                continue;
            }

            bool exist = false;
            FOR(v, 1, n) if (adj[u][v] == 1) {
                trace[v] = u;
                q.push(v);
                exist = true;
            }

            if (!exist && Assigned[u] == 0) {
                int v = u;

                while (trace[v] > 0) {
                    if (v > n) Assigned[v] = u;
                    adj[trace[v]][v] = 0;
                    adj[v][trace[v]] = 1;
                    v = trace[v];
                }

                return true;
            }
        }


        int d = INF;
        pair<int, ii> p = make_pair(INF, make_pair(INF));
        FOR(u, 1, n) if (trace[u] != 0) minimize(p, *myset[u].begin());
        FOR(v, n + 1, 2 * n) if (trace[v] == 0) minimize()
        return true;
        FOR(u, 1, n) if (trace[u] != 0) f[u] -= d;
        FOR(v, n + 1, n * 2) if (trace[v] != 0) f[v] += d;
        FOR(u, 1, n) FOR(v, n + 1, 2 * n) if (f[u] + f[v] == a[u][v] && adj[v][u] == 0)
            adj[u][v] = 1;

        return false;
}

void solve() {
        cin >> n;
        FOR(i, 1, 2 * n) FOR(j, 1, 2 * n) a[i][j] = -INF;
        int u, v, c;
        while (cin >> u >> v >> c) a[u][v + n] = -c;


        FOR(i, 1, n) {
            int k = n + 1;
            FOR(j, n + 1, 2 * n) if (a[i][k] < a[i][j]) k = j;
            f[i] = a[i][k];
            adj[i][k] = 1;
        }
        FOR(i, 1, n) FOR(j, n + 1, 2 * n) {
            myset[i].insert(make_pair(f[i] + f[j] - a[i][j], make_pair(i, j)));
            myset[j].insert(make_pair(f[i] + f[j] - a[i][j], make_pair(i, j)));
        }
        FOR(i, 1, n) while (true) if (bfs(i)) break;
        int res = 0;
        FOR(i, 1, n) FOR(j, n + 1, 2 * n) if (adj[j][i] == 1) res += a[i][j];
        cout << -res << "\n";
        FOR(i, 1, n) FOR(j, n + 1, 2 * n) if (adj[j][i] == 1) cout << i << " " << j - n << "\n";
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
