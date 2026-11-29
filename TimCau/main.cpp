#include<bits/stdc++.h>
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define ALL(v) (v).begin(), (v).end()
#define ii   pair<int, int>
#define fi   first
#define se   second
#define MASK(i) (1LL << (i))
#define BIT(x, i) (((x) >> (i)) & 1)
#define div   ___div
#define next   ___next
#define prev   ___prev
#define left   ___left
#define right   ___right
#define __builtin_popcount __builtin_popcountll
using namespace std;
template<class X, class Y>
    bool minimize(X &x, const Y &y) {
        X eps = 1e-9;
        if (x > y + eps) {
            x = y;
            return true;
        } else return false;
    }
template<class X, class Y>
    bool maximize(X &x, const Y &y) {
        X eps = 1e-9;
        if (x + eps < y) {
            x = y;
            return true;
        } else return false;
    }
template<class T>
    T Abs(const T &x) {
        return (x < 0 ? -x : x);
    }


#define MAX 250250

struct Edge {
    int u, v;
    bool used, isBridge;

    Edge(int _u = 0, int _v = 0) {
        u = _u; v = _v; used = false; isBridge = false;
    }
};

int numNode, numEdge, cnt;
int low[MAX], num[MAX];
vector<int> adj[MAX];
Edge edges[MAX];

void dfs(int u) {
    low[u] = numNode + 1;
    num[u] = ++cnt;

    for (int index : adj[u]) if (!edges[index].used) {
        edges[index].used = true;
        int v = edges[index].u ^ edges[index].v ^ u;
        // tìm đầu mút còn lại

        if (num[v] == 0) {
            dfs(v);
            minimize(low[u], low[v]);
            edges[index].isBridge = (low[v] > num[u]);
        }
        else minimize(low[u], num[v]);
    }
}

int main() {
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL); cout.tie(NULL);
    freopen("cau.inp", "r", stdin);
    freopen("cau.out", "w", stdout);
    cin >> numNode >> numEdge;
    int u, v;
    FOR(i, 1, numEdge) {
        cin >> u >> v;
        edges[i] = Edge(u, v);
        adj[u].push_back(i);
        adj[v].push_back(i);
    }

    FOR(i, 1, numNode) if (num[i] == 0) dfs(i);

    FOR(i, 1, numEdge)
        if (edges[i].isBridge) cout << edges[i].u << " " << edges[i].v << "\n";
}

