//https://codeforces.com/contest/86/problem/D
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

const int BLOCK_SIZE = 448;

struct Query {
        int l, r;
        int id;
        ll res;
        Query(int _l = 0, int _r = 0, int _id = 0) {
             l = _l; r = _r; id = _id; res = 0;
        }
        bool operator < (const Query& cmp) const {
            return r < cmp.r;
        }
};

#define MAX 200200
#define MAX_VALUE 1000100

int n, a[MAX], Q;
vector<Query> q[MAX];
int cnt[MAX_VALUE];
ll answer[MAX];

void solve() {
        cin >> n >> Q;
        REP(i, n) cin >> a[i];

        FOR(i, 1, Q) {
            int l, r; cin >> l >> r; l--; r--;
            q[l].push_back(Query(l, r, i));
        }

        FOR(i, 1, n) sort(ALL(q[i]));

        for (int l = 0; l < n; l += BLOCK_SIZE) {
            int r = min(n - 1, l + BLOCK_SIZE - 1);
            vector<Query> outQuery;
            FOR(i, l, r) for (auto qr : q[i]) outQuery.push_back(qr);
            sort(ALL(outQuery));
            memset(cnt, 0, sizeof cnt);
            ll res = 0;

            int curR = l;
            for (auto &qr : outQuery) {
                int nxtR = qr.r;
                while (curR <= nxtR) {
                    cnt[a[curR]]++;
                    res += 1LL * a[curR] * (cnt[a[curR]] + cnt[a[curR]] - 1);
                    curR++;
                }

                FOR(i, l, qr.l - 1) {
                    cnt[a[i]]--;
                    res -= 1LL * a[i] * (cnt[a[i]] + cnt[a[i]] + 1);
                }

                answer[qr.id] = res;
                FOR(i, l, qr.l - 1) {
                    cnt[a[i]]++;
                    res += 1LL * a[i] * (cnt[a[i]] + cnt[a[i]] - 1);
                }
            }

        }

        FOR(i, 1, Q) cout << answer[i] << "\n";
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

