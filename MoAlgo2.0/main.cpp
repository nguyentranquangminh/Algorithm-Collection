//https://www.codechef.com/problems/GERALD07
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

const int dx[] = {1, 0, -1, 0, 1, -1, 1, -1};
const int dy[] = {0, 1, 0, -1, 1, -1, -1, 1};

struct DisjointSet {
        vector<int> lab;
        vector<pair<ii, ii>> roll;
        int n;
        DisjointSet(int _n = 0) {
            n = _n;
            lab.assign(n + 1, -1);
        }
        int find(int x) {
            return lab[x] < 0 ? x : find(lab[x]);
        }
        bool join(int u, int v) {
            int x = find(u), y = find(v);
            roll.push_back(mp(mp(x, lab[x]), mp(y, lab[y])));
            if (x == y) return false;
            if (lab[x] > lab[y]) swap(x, y);
            lab[x] += lab[y];
            lab[y] = x;
            return true;
        }
        void rollback(int n) {
            REP(love, n) {
                ii x = roll.back().fi;
                ii y = roll.back().se;
                roll.pop_back();
                lab[x.fi] = x.se;
                lab[y.fi] = y.se;
            }
        }
};

struct Query {
        int l, r;
        int id;
        Query(int _l = 0, int _r = 0, int _id = 0) {
             l = _l; r = _r; id = _id;
        }
        bool operator < (const Query& cmp) const {
            return r < cmp.r;
        }
};

#define MAX 200200
//const int BLOCK_SIZE = 448;

int numNode, numEdge, numQ;
ii edges[MAX];
vector<Query> q[MAX];
int answer[MAX];

void solve() {
        cin >> numNode >> numEdge >> numQ;
        REP(i, numEdge) cin >> edges[i].fi >> edges[i].se;
        REP(i, numEdge) q[i].clear();
        FOR(i, 1, numQ) {
            int l, r; cin >> l >> r; l--; r--;
            q[l].push_back(Query(l, r, i));
        }
        int BLOCK_SIZE = 0;
        while (BLOCK_SIZE * BLOCK_SIZE <= numEdge) BLOCK_SIZE++;
        for (int l = 0; l < numEdge; l += BLOCK_SIZE) {
            int r = min(numEdge - 1, l + BLOCK_SIZE - 1);
            vector<Query> outQuery;
            FOR(i, l, r) for (auto qr : q[i]) outQuery.push_back(qr);
            DisjointSet dsu(numNode);
            int numComp = numNode;

            sort(ALL(outQuery));
            int curR = r + 1;
            for (auto qr : outQuery) {
                while (curR <= qr.r) {
                    numComp -= dsu.join(edges[curR].fi, edges[curR].se);
                    curR++;
                }
                answer[qr.id] = numComp;
                FOR(i, qr.l, min(qr.r, r))
                    answer[qr.id] -= dsu.join(edges[i].fi, edges[i].se);
                dsu.rollback(min(qr.r, r) - qr.l + 1);
            }
        }
        FOR(i, 1, numQ) cout << answer[i] << "\n";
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
        int t = 1; cin >> t;
        while (t--) solve();
}
