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

const int dx[] = {1, 0, -1, 0, 1, -1, 1, -1};
const int dy[] = {0, 1, 0, -1, 1, -1, -1, 1};


#define MAX 100100

int n, a[MAX];

#define MAX_VALUE 1000100
int cnt[MAX_VALUE];
int mo[MAX_VALUE];

ll comb(int n) {
        return 1LL * n * (n - 1) * (n - 2) / 6;
}

void solve() {
        cin >> n;
        FOR(i, 1, n) cin >> a[i];


        FOR(i, 1, n) {
            for (int j = 1; j * j <= a[i]; j++) if (a[i] % j == 0) {
                cnt[j]++;
                if (j != a[i] / j) cnt[a[i] / j]++;
            }
        }

        mo[1] = 1;
        for (int i = 1; i < MAX_VALUE; i++)
            for (int j = 2 * i; j < MAX_VALUE; j += i)
                mo[j] -= mo[i];

        ll res = 0;
        REP(i, MAX_VALUE) res += 1LL * mo[i] * comb(cnt[i]);

        cout << res;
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
