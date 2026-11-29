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

struct Edge {
        int from, to;
        int capa, flow;
        Edge(int _from = 0, int _to = 0, int _capa = 0) {
            from = _from; to = _to; capa = _capa; flow = 0;
        }
};

#define MAX 1010

int numNode, numEdge, sta, fin;
vector<Edge> edges;
vector<int> adj[MAX];

int addEdge(int u, int v, int c) {
        adj[u].push_back(edges.size());
        edges.push_back(Edge(u, v, c));
        adj[v].push_back(edges.size());
        edges.push_back(Edge(v, u, 0));
        return edges.size() - 2;
}

bool visited[MAX];
int trace[MAX];

bool findPath(int s, int t) {
        memset(visited, false, sizeof visited);
        queue<int> q;
        visited[s] = true;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto id : adj[u]) {
                if (edges[id].flow < edges[id].capa && !visited[edges[id].to]) {
                    visited[edges[id].to] = true;
                    trace[edges[id].to] = id;
                    q.push(edges[id].to);
                }
            }
        }
        return visited[t];
}

int maxFlow(int s, int t) {
        for (auto e : edges) e.flow = 0;
        int res = 0;
        while (findPath(s, t)) {
            int delta = INF;
            for (int u = t; u != s; u = edges[trace[u]].from)
                minimize(delta, edges[trace[u]].capa - edges[trace[u]].flow);
            for (int u = t; u != s; u = edges[trace[u]].from) {
                edges[trace[u]].flow += delta;
                edges[trace[u] ^ 1].flow -= delta;
            }
            res += delta;
            for (auto e : edges) cout << e.from << " " << e.to << " " << e.flow << " " << e.capa << "\n";
            cout << "\n\n";
        }

        return res;
}

void solve() {
        cin >> numNode >> numEdge >> sta >> fin;
        FOR(i, 1, numEdge) {
            int u, v, c; cin >> u >> v >> c;
            addEdge(u, v, c);
        }
        cout << maxFlow(sta, fin);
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

/*
struct FordFulkerson {
        struct Edge {
            int from, to;
            int capa, flow;
            Edge(int _from = 0, int _to = 0, int _capa = 0, int _flow = 0) {
                from = _from; to = _to; capa = _capa; flow = _flow;
            }
        };
        vector<vector<int>> adj;
        vector<Edge> edges;
        void addEdge(int u, int v, int c) {
            adj[u].push_back(edges.size());
            edges.push_back(Edge(u, v, c, 0));
            adj[v].push_back(edges.size());
            edges.push_back(Edge(v, u, 0, 0));
        }
        FordFulkerson(int n) {
            adj.assign(n + 1, vector<int>());
        }
        vector<int> trace;
        vector<bool> visited;
        bool findPath(int s, int t) {
            visited.assign(edges.size() + 1, false);
            visited[s] = true;
            queue<int> q; q.push(s);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (auto i : adj[u])
                if (!visited[edges[i].to] && edges[i].capa > edges[i].flow) {
                    visited[edges[i].to] = true;
                    trace[edges[i].to] = i;
                    q.push(edges[i].to);
                }
            }
            return visited[t];
        }
        int maxFlow(int s, int t) {
            trace.assign(edges.size() + 1, 0);
            visited.assign(edges.size() + 1, false);
            int res = 0;
            while (findPath(s, t)) {
                int delta = INF;
                for (int u = t; u != s; u = edges[trace[u]].from)
                    minimize(delta, edges[trace[u]].capa - edges[trace[u]].flow);
                for (int u = t; u != s; u = edges[trace[u]].from) {
                    edges[trace[u]].flow += delta;
                    edges[trace[u] ^ 1].flow -= delta;
                }
                res += delta;
            }
            return res;
        }
};

*/
