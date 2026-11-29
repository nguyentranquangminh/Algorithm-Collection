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
#define index ___index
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


struct PersistentSegmentTree {
        struct Node {
            int left, right;
            int val;
            Node(int _val = 0) {
                left = right = -1;
                val = _val;
            }
        };
        vector<Node> st;
        int n;
        vector<int> root;
        PersistentSegmentTree(int _n = 0) {
            n = _n;
            root.assign(n + 1, 0);
            root[0] = st.size();
            st.push_back(Node());
            build(root[0], 1, n);
        }
        void build(int id, int l, int r) {
            if (l > r) return;
            if (l == r) return;
            if (st[id].left == -1) {
                st[id].left = st.size();
                st.push_back(Node());
            }
            if (st[id].right == -1) {
                st[id].right = st.size();
                st.push_back(Node());
            }
            int m = (l + r) >> 1;
            build(st[id].left, l, m);
            build(st[id].right, m + 1, r);
            st[id].val = st[st[id].left].val + st[st[id].right].val;
        }
        void update(int oldID, int newID, int l, int r, int pos, int val) {
            if (l == r) {
                st[newID].val = st[oldID].val + val;
                return;
            }
            int m = (l + r) >> 1;
            if (pos <= m) {
                st[newID].right = st[oldID].right;
                st[newID].left = st.size();
                st.push_back(Node());
                update(st[oldID].left, st[newID].left, l, m, pos, val);
            } else {
                st[newID].left = st[oldID].left;
                st[newID].right = st.size();
                st.push_back(Node());
                update(st[oldID].right, st[newID].right, m + 1, r, pos, val);
            }
            st[newID].val = st[st[newID].left].val + st[st[newID].right].val;
        }
        void update(int pos, int val, int timer) {
            root[timer] = st.size();
            st.push_back(Node());
            update(root[timer - 1], root[timer], 1, n, pos, val);
        }
        int getsum(int id, int l, int r, int u, int v) {
            if (l > r || u > v || l > v || r < u) return 0;
            if (u <= l && r <= v) return st[id].val;
            int m = (l + r) >> 1;
            int L = getsum(st[id].left, l, m, u, v);
            int R = getsum(st[id].right, m + 1, r, u, v);
            //cout << id << " " << l << " " << r << " "<< L << " " << R << "\n";
            return L + R;
        }
        int getsum(int l, int r, int timer) {
            return getsum(root[timer], 1, n, l, r);
        }
};

#define MAX 100100

int numNode, numEdge, numQ, s;
int visited[MAX], nodecount;
vector<int> adj[MAX];
int cntA[MAX], cntB[MAX], cntC[MAX];

void dfs(int u, int p) {
        visited[u] = ++nodecount;
        for (auto v : adj[u]) if (v != p && visited[v] == 0)
            dfs(v, u);
}

void prepare(int cnt[], vector<ii>& segments, PersistentSegmentTree& myit) {
        sort(ALL(segments), [&](const ii& A, const ii& B){
                    return A.se == B.se ? A.fi < B.fi : A.se < B.se;
             });
        assert(segments.size() <= numNode);
        int c = 0;
        for (auto p : segments) {
            c++;
            maximize(cnt[p.se], c);
            myit.update(p.fi, 1, c);
        }
        FOR(i, 1, numNode) maximize(cnt[i], cnt[i - 1]);
}

void solve() {
        cin >> numNode >> numEdge >> numQ >> s;
        FOR(i, 1, numEdge) {
            int u, v; cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        FOR(i, 1, numNode) if (visited[i] == 0) dfs(i, i);

        vector<ii> segmentA, segmentB, segmentC;
        FOR(i, 1, numNode) {
            int left = 0, right = numNode + 1;
            for (auto j : adj[i]) if (visited[j] < visited[i]) {
                if (j < i) maximize(left, j);
                if (j > i) minimize(right, j);
            }
            if (left > 0) segmentA.push_back(mp(left, i));
            if (right < numNode + 1) segmentB.push_back(mp(i, right));
            if (0 < left && right < numNode + 1) segmentC.push_back(mp(left, right));
        }
        PersistentSegmentTree myitA(numNode);
        prepare(cntA, segmentA, myitA);
        PersistentSegmentTree myitB(numNode);
        prepare(cntB, segmentB, myitB);
        PersistentSegmentTree myitC(numNode);
        prepare(cntC, segmentC, myitC);

        int last = 0;
        REP(love, numQ) {
            int l, r; cin >> l >> r;
            l = (l + s * last - 1) % numNode + 1;
            r = (r + s * last - 1) % numNode + 1;
            if (l > r) swap(l, r);
            last = r - l + 1 - (myitA.getsum(l, r, cntA[r]) + myitB.getsum(l, r, cntB[r]) - myitC.getsum(l, r, cntC[r]));
            cout << last << "\n";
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

