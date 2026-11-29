#include<bits/stdc++.h>
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, a, b) for (int i = (a), _b = (b); i >= _b; i--)
#define fi first
#define se second
#define MAX 200200
#define LOG 19

using namespace std;

int numNode, numQuery;
int par[MAX][LOG + 1], dist[MAX], high[MAX];
vector<pair<int, int>> adj[MAX];

void makeConnect(int u = 1) {
        for (auto p : adj[u]) {
                if (p.se == par[u][0]) continue;
                par[p.se][0] = u;
                dist[p.se] = dist[u] + p.fi;
                high[p.se] = high[u] + 1;
                makeConnect(p.se);
        }
}

int getLCA(int x, int y) {
        if (high[x] < high[y]) swap(x, y);

        FORD(k, LOG, 0) if (high[par[x][k]] >= high[y]) x = par[x][k];
        if (x == y) return x;

        FORD(k, LOG, 0) if (par[x][k] != par[y][k]) {
                x = par[x][k];
                y = par[y][k];
        }

        return par[x][0];
}

int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); cout.tie(0);
        freopen("LCA.inp", "r", stdin);
        freopen("LCA.out", "w", stdout);
        cin >> numNode >> numQuery;
        FOR(i, 2, numNode) {
                int u, v, w; cin >> u >> v >> w;
                adj[u].push_back({w, v});
                adj[v].push_back({w, u});
        }
        par[1][0] = 1;
        high[0] = -1;
        makeConnect();

        FOR(k, 1, LOG) FOR(i, 1, numNode)
                par[i][k] = par[par[i][k - 1]][k - 1];

        FOR(love, 1, numQuery) {
                int u, v; cin >> u >> v;
                cout << dist[u] + dist[v] - 2 * dist[getLCA(u, v)] << "\n";
        }
}
