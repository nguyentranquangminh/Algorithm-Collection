//https://judge.yosupo.jp/problem/binomial_coefficient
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

#define MAX 10

int modulo;
int prime[MAX], Exp[MAX], pw[MAX], phi[MAX], M[MAX], IM[MAX];
int sz;
vector<int> fact[MAX];

int mypow(int x, ll k, int modulo) {
        int res = 1 , mul = x;
        while (k > 0) {
            if (k & 1) res = 1LL * res * mul % modulo;
            mul = 1LL * mul * mul % modulo;
            k >>= 1;
        }
        return res;
}
int t;
void init() {
        cin >> t >> modulo;
        int tmp_m = modulo;
        for (int i = 2; i * i <= tmp_m; i++) if (tmp_m % i == 0) {
            sz++;
            prime[sz] = i;
            pw[sz] = 1;
            while (tmp_m % i == 0) {
                tmp_m /= i;
                Exp[sz]++;
                pw[sz] = pw[sz] * i;
            }
        }
        if (tmp_m > 1) {
            prime[++sz] = tmp_m;
            Exp[sz] = 1;
            pw[sz] = tmp_m;
        }
        FOR(i, 1, sz) {
            fact[i].assign(pw[i], 0);
            fact[i][0] = 1;
            M[i] = modulo / pw[i];

            phi[i] = pw[i] - pw[i] / prime[i];
            IM[i] = mypow(M[i], phi[i] - 1, pw[i]);
            for (int j = 1; j < pw[i]; j++) {
                if (j % prime[i]) fact[i][j] = 1LL * fact[i][j - 1] * j % pw[i];
                else fact[i][j] = fact[i][j - 1];
            }
        }
}

ll getExp(ll n, int p) {
        ll res = 0;
        while (n > 0) {
            res += n / p;
            n /= p;
        }
        return res;
}

int calc(ll n, int id, bool inv) { // calculate n! mod (prime[id]^Exp[id])
        int ans = 1;
        while (n > 0) {
            int m = mypow(fact[id][pw[id] - 1], n / pw[id], pw[id]);
            ans = 1LL * ans * m % pw[id];
            ans = 1LL * ans * fact[id][n % pw[id]] % pw[id];
            n /= prime[id];
        }
        if (inv) ans = mypow(ans, phi[id] - 1, pw[id]);
        return ans;
}

int Lucas(ll n, ll k, int id) {
        ll e = getExp(n, prime[id]) - getExp(k, prime[id]) - getExp(n - k, prime[id]);
        if (e >= Exp[id]) return 0;
        int mod = mypow(prime[id], e, pw[id]);
        mod = 1LL * mod * calc(n, id, false) % pw[id];
        mod = 1LL * mod * calc(k, id, true) % pw[id];
        mod = 1LL * mod * calc(n - k, id, true) % pw[id];
        return mod;
}

int CRT(ll k, ll n) {
        int ans = 0;
        FOR(i, 1, sz) {
            int a = Lucas(n, k, i);
            ans = (ans + 1LL * a * M[i] % modulo * IM[i] % modulo) % modulo;
        }
        return ans;
}

void solve() {
        ll k, n; cin >> n >> k;
        cout << CRT(k, n) << "\n";
}

signed main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); srand(time(0));
        #ifndef ONLINE_JUDGE
        freopen("test.inp", "r", stdin);
        freopen("test.out", "w", stdout);
        #else
        //
        #endif // ONLINE_JUDGE
        init();
        while (t--) solve();
}
