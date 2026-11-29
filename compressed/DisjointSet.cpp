#include <bits/stdc++.h>
using namespace std;

template<class X,class Y>
    bool minimize(X &x,const Y &y) {
        if (x > y) {
            x = y;
            return true;
        }
    }
template<class X,class Y>
    bool maximize(X &x,const Y &y) {
        if (x < y) {
            x = y;
            return true;
        }
        return false;
    }
template<class T>
    T Abs(const T &x) {
        return (x<0?-x:x);
    }

struct DisjointSet {
    vector<int> lab;

    DisjointSet(int n = 0) {
        lab.assign(n + 1, -1);
    }

    int find(int x) {
        return lab[x] < 0 ? x : lab[x] = find(lab[x]);
    }

    bool join(int a, int b) {
        int x = find(a);
        int y = find(b);
        if (x == y) return false;
        if (lab[x] > lab[y]) swap(x, y);
        lab[x] += lab[y];
        lab[y] = x;
        return true;
    }
};


// end of template, here is solution

#define fi first
#define se second
#define maxN 200200
int n;
int comID[maxN], high[maxN], co[maxN];
pair<int, int> edges[maxN];
vector <int> adj[maxN];

int bfs(int s) {
    memset(high, -1, sizeof(high));
    queue <int> q;
    q.push(s);
    high[s] = 0;
    int res = s;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        res = u;
        for (auto v : adj[u]) if (high[v] < 0) {
            high[v] = high[u] + 1;
            q.push(v);
        }
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL);cout.tie(NULL);
    freopen("disjointset.inp", "r", stdin);
    freopen("disjointset.out", "w", stdout);
    int t, k; cin >> t >> k;
    for (int I = 1; I <= k; I++) {
        int numComp = 0;
        memset(comID, 0 , sizeof(comID));
        cin >> n;
        for (int i = 0; i <= n; i++) adj[i].clear();
        for (int i = 1; i <= n; i++) cin >> co[i];
        for (int i = 1; i < n; i++) cin >> edges[i].fi >> edges[i].se;

        DisjointSet dsu(n);
        for (int i = 1 ; i < n; i++) if (co[edges[i].fi] == co[edges[i].se])
            dsu.join(edges[i].fi, edges[i].se);

        for (int i = 1; i <= n; i++)
        if (dsu.find(i) == i)   comID[i] = ++numComp;

        for (int i = 1; i <= n; i++)
        if (dsu.find(i) != i)   comID[i] = comID[dsu.find(i)];

        for (int i = 1; i < n; i++) if (co[edges[i].fi] != co[edges[i].se]) {
            int u = comID[edges[i].fi];
            int v = comID[edges[i].se];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int t = bfs(bfs(1));
        cout << (high[t] + 1) / 2 << "\n";
    }
}
