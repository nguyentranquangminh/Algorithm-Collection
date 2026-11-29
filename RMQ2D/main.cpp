//https://www.codechef.com/JUNE16/problems/CHSQARR/
//https://codeforces.com/contest/15/problem/D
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


#define MAX 1010
#define LOG 9

int row, col;
int rmq[MAX][LOG + 1][MAX][LOG + 1];
int pref[MAX][MAX];

int getmax(int x, int y, int u, int v) {
        int k = 31 - __builtin_clz(u - x + 1);
        int p = 31 - __builtin_clz(v - y + 1);
        int res = rmq[x][k][y][p];
        maximize(res, rmq[u - MASK(k) + 1][k][y][p]);
        maximize(res, rmq[x][k][v - MASK(p) + 1][p]);
        maximize(res, rmq[u - MASK(k) + 1][k][v - MASK(p) + 1][p]);
        return res;
}

int getsum(int x, int y, int u, int v) {
        return pref[u][v] - pref[u][y - 1] - pref[x - 1][v] + pref[x - 1][y - 1];
}

void solve() {
        cin >> row >> col;
        FOR(i, 1, row) FOR(j, 1, col) cin >> rmq[i][0][j][0];

        FOR(i, 1, row) FOR(k, 1, LOG) FOR(j, 1, col - MASK(k) + 1)
            rmq[i][0][j][k] = max(rmq[i][0][j][k - 1], rmq[i][0][j + MASK(k - 1)][k - 1]);
        FOR(k, 1, LOG) FOR(i, 1, row - MASK(k) + 1) FOR(p, 0, LOG) FOR(j, 1, col - MASK(p) + 1)
            rmq[i][k][j][p] = max(rmq[i][k - 1][j][p], rmq[i + MASK(k - 1)][k - 1][j][p]);

        FOR(i, 1, row) FOR(j, 1, col)
            pref[i][j] = pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1] + rmq[i][0][j][0];

        int Q; cin >> Q;
        REP(love, Q) {
            int r, c; cin >> r >> c;
            int res = INF, sz = r * c;
            FOR(i, 1, row - r + 1) FOR(j, 1, col - c + 1)
                minimize(res, getmax(i, j, i + r - 1, j + c - 1) * sz - getsum(i, j, i + r - 1, j + c - 1));
            cout << res << "\n";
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

