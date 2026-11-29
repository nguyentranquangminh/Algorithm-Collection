//https://www.codechef.com/MAY17/problems/GPD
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
#define index ____index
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
/**
ii = pair<int, int>
FOR(i, a, b): a, b == int
**/

struct Node {
        Node* next[2];
        Node() {
            REP(i, 2) next[i] = nullptr;

        }
};
#define LOG 31
#define MAX 200200
Node* root[MAX];
int n, numQ;
void addTrie(int p, int i, int w) {
        Node* u = root[i];
        FORD(j, LOG - 1, 0) {
            int bit = BIT(w, j);
            u->next[bit] = new Node();
            u = u->next[bit];
        }
        u = root[i];
        Node* v = root[p];
        FORD(j, LOG - 1, 0) {
            int bit = BIT(w, j);
            if (v == nullptr) break;
            u->next[bit ^ 1] = v->next[bit ^ 1];
            v = v->next[bit];
            u = u->next[bit];
        }
}
ii query(int i, int val) {
        Node* u = root[i];
        Node* v = root[i];
        int mn = 0, mx = 0;
        FORD(j, LOG - 1, 0) {
            int bit = BIT(val, j);
            if (u->next[bit] != nullptr) u = u->next[bit];
            else {
                mn += MASK(j);
                u = u->next[bit ^ 1];
            }

            if (v->next[bit ^ 1] != nullptr) {
                mx += MASK(j);
                v = v->next[bit ^ 1];
            } else v = v->next[bit];
        }
        return mp(mn, mx);
}
void add_root(int val) {
        root[1] = new Node();
        Node* u = root[1];

        FORD(i, LOG - 1, 0) {
            int bit = BIT(val, i);
            u->next[bit] = new Node();
            u = u->next[bit];
        }
}
void solve() {
        cin >> n >> numQ;
        map<int, int> indices;

        int r, w; cin >> r >> w;
        indices[r] = 1;
        add_root(w);

        FOR(i, 2, n) {
            int id, p, w; cin >> id >> p >> w;
            indices[id] = i;
            root[i] = new Node();

            addTrie(indices[p], i, w);
        }
        int prevmin = 0, prevmax = 0;
        FOR(i, 1, numQ) {
            int T; cin >> T;
            T ^= prevmax ^ prevmin;
            assert(T == 0 || T == 1);
            if (T == 0) {
                int id, p, w; cin >> p >> id >> w;
                id ^= prevmax ^ prevmin;
                p ^= prevmin ^ prevmax;
                w ^= prevmax ^ prevmin;
                indices[id] = n + i;
                root[n + i] = new Node();
                addTrie(indices[p], n + i, w);
            }
            if (T == 1) {
                int id, x; cin >> id >> x;
                id ^= prevmax ^ prevmin;
                x ^= prevmax ^ prevmin;
                ii res = query(indices[id], x);
                prevmin = res.fi, prevmax = res.se;
                cout << prevmin << " " << prevmax << "\n";
            }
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
