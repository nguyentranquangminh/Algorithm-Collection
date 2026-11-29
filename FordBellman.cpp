//https://cses.fi/problemset/task/1197/
#include<bits/stdc++.h>
#define FOR(i, a, b)    for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a)   for (int i = (b), _a = (a); i >= _a; i--)
#define RESET(a, value) memset(a, (value), sizeof(a))
#define ii              pair<int, int>
#define pb              push_back
#define fi              first
#define se              second
#define ALL(v)          (v).begin(), (v).end()
#define MASK(i)         (1LL << (i))
#define BIT(x, i)       (((x) >> (i)) & 1LL)
#define CNTBIT(x)       __builtin_popcountll(x)
#define sz(x) ((int)x.size())
#define ll              long long
#define next            ___next
#define left            ___left
#define right           ___right
#define lcm             ___lcm
using namespace std;
 
template<class M> M myabs(M x) {return x < 0 ? -x : x;}
template<class M1, class M2> bool minimize(M1 &x, const M2 &y) {if (x > y) {x = y; return true;} return false;}
template<class M1, class M2> bool maximize(M1 &x, const M2 &y) {if (x < y) {x = y; return true;} return false;}
 
const int INF = (int)1e9 + 7;
const ll INFLL = (ll)1e18 + 7LL;
const double PI = 4 * atan(1.00);
 
struct Edge {
        int u, v;
        int w;
        bool used;
 
        Edge(int _u = 0, int _v = 0, int _w = 0) {
                u = _u; v = _v; w = _w; used = false;
        }
};
 
#define MAX 5050
 
int numNode, numEdge;
Edge edges[MAX];
ll d[MAX]; int trace[MAX];
vector<int> adj[MAX];
 
bool findNegativeCycle() {
        int negStart = -1;
        FOR(love, 1, numNode) FOR(i, 1, numEdge) {
                int u = edges[i].u, v = edges[i].v;
                int w = edges[i].w;
                if (d[u] < INFLL && minimize(d[v], d[u] + w)) {
                        trace[v] = u;
                        negStart = v;
                }
        }
 
        if (negStart == -1) return cout << "NO", false;
 
        int u = negStart;
        FOR(i, 1, numNode) u = trace[u];
 
        vector<int> negCycle; negCycle.pb(u);
 
        for (int v = trace[u]; v != u; v = trace[v]) negCycle.pb(v);
 
        reverse(ALL(negCycle));
        cout << "YES\n";
        for (auto p : negCycle) cout << p << " "; cout << negCycle.front();
 
        return true;
}
 
void dfs(int u, int par, int id) {
        swap(d[u], d[par]);
        for (auto i : adj[u]) if (!edges[i].used) {
                edges[i].used = true;
                int v = edges[i].u ^ edges[i].v ^ u;
                dfs(v, u, i);
        }
}
 
int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); cout.tie(0);
        //freopen("test.inp", "r", stdin);
        cin >> numNode >> numEdge;
        FOR(i, 1, numEdge) {
                int u, v, w; cin >> u >> v >> w;
                edges[i] = Edge(u, v, w);
                adj[v].pb(i);
        }
        FOR(i, 1, numNode) d[i] = INFLL;
 
        FOR(i, 1, numEdge) if (!edges[i].used) {
                d[edges[i].u] = 0;
                dfs(edges[i].u, edges[i].u, i);
        }
 
        RESET(trace, -1);
        FOR(i, 1, numNode) FOR(j, 1, numEdge) {
                int u = edges[j].u, v = edges[j].v;
                int w = edges[j].w;
                if (d[u] < INFLL && minimize(d[v], d[u] + w)) trace[v] = u;
        }
 
        findNegativeCycle();
}
