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



#define MAX 10101

int numNodeLeft, numNodeRight, numEdge, t;
vector<int> adj[MAX];
int visited[MAX], assigned[MAX];

bool visit(int u) {
        if (visited[u] == t) return false;
        visited[u] = t;
        for (auto v :adj[u]) if (!assigned[v] || visit(assigned[v])) {
            assigned[v] = u;
            return true;
        }
        return false;
}

void solve() {
        cin >> numNodeLeft >> numNodeRight >> numEdge;
        FOR(i, 1, numEdge) {
            int u, v; cin >> u >> v;
            adj[u].push_back(v);
        }

        int Count = 0;
        FOR(i, 1, numNodeLeft) {
            t++;
            Count += visit(i);
        }

        cout << Count << "\n";
        FOR(i, 1, numNodeRight) if (int j = assigned[i]) {
            cout << j << " " << i << "\n";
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
