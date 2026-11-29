//https://codeforces.com/group/FLVn1Sc504/contest/212925/problem/G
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


#define MAX 200200
const int NUM_VALUE = 100;
const int BLOCK_SIZE = 448;

int n, a[MAX];
int lazy[BLOCK_SIZE + 1][NUM_VALUE + 1];

void doLazy(int i) {
        int l = BLOCK_SIZE * i;
        int r = BLOCK_SIZE * (i + 1) - 1; minimize(r, n - 1);
        FOR(j, l, r) a[j] = lazy[i][a[j]];
        FOR(v, 1, NUM_VALUE) lazy[i][v] = v;
}

void manualUpdate(int l, int r, int oval, int nval) {
        doLazy(l / BLOCK_SIZE);
        FOR(i, l, r) if (a[i] == oval) a[i] = nval;
}

void solve() {
        cin >> n;
        REP(i, n) cin >> a[i];
        for (int i = 0; i < n; i += BLOCK_SIZE)
            FOR(v, 1, NUM_VALUE) lazy[i / BLOCK_SIZE][v] = v;

        int numQ; cin >> numQ;
        while (numQ--) {
            int l, r, oval, nval; cin >> l >> r >> oval >> nval; l--; r--;
            int blockL = l / BLOCK_SIZE;
            int blockR = r / BLOCK_SIZE;

            FOR(i, blockL + 1, blockR - 1) FOR(v, 1, NUM_VALUE)
                if (lazy[i][v] == oval) lazy[i][v] = nval;

            if (blockL == blockR) {
                manualUpdate(l, r, oval, nval);
                continue;
            }

            manualUpdate(BLOCK_SIZE * blockR, r, oval, nval);
            manualUpdate(l, BLOCK_SIZE * (blockL + 1) - 1, oval, nval);
        }
        for (int i = 0; i < n; i += BLOCK_SIZE) doLazy(i / BLOCK_SIZE);
        REP(i, n) cout << a[i] << " ";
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

