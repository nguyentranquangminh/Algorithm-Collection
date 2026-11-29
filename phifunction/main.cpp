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


#define MAX 1000101

int n;
int phi[MAX];
bool isPrime[MAX];
ll f[MAX], pref[MAX];

void prepare() {


        memset(isPrime, true, sizeof isPrime);
        isPrime[0] = isPrime[1] = false;
        for (int i = 2; i * i < MAX; i++) if (isPrime[i])
            for (int j = i * i; j < MAX; j += i) isPrime[j] = false;
        FOR(i, 2, MAX - 1) phi[i] = i;
        REP(i, MAX) if (isPrime[i])
            for (int j = i; j < MAX; j += i) phi[j] = phi[j] / i * (i - 1);
        FOR(i, 1, MAX - 1) f[i] = f[i - 1] + phi[i];
        FOR(i, 1, MAX - 1) pref[i] = pref[i - 1] + i;
}

ll sum(int l, int r) {
        return pref[r] - pref[l - 1];
}

void solve() {
        cin >> n; if (n == 0) exit(0);

        ll res = 0;

        for (int L = 1; L <= n;) {
            int x = n / L;
            int H = n / x;
            res += sum(L, H) * f[x];
            L = H + 1;
        }
        cout << res << "\n";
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
        prepare();
        while (true) solve();
}
