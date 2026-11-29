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
#define sz(x) ((int)(x).size())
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

mt19937 rd(time(0));
/**
ii = pair<int, int>
FOR(i, a, b): a, b == int
**/

#define MAX 1000100

string s1, s2;
ii h[MAX], hashValue, pw[MAX];
const int BASE = 256;
const int P1 = (int)1e9 + 7;
const int P2 = (int)1e8 + 7;

ii getHash(int l, int r) {
        ii res;
        res.fi = (h[r].fi - 1LL * h[l - 1].fi * pw[r - l + 1].fi % P1 + P1) % P1;
        res.se = (h[r].se - 1LL * h[l - 1].se * pw[r - l + 1].se % P2 + P2) % P2;
        return res;
}

void solve() {
        cin >> s1 >> s2;
        pw[0].fi = pw[0].se = 1;
        FOR(i, 1, s1.length()) {
            pw[i].fi = 1LL * pw[i - 1].fi * BASE % P1;
            pw[i].se = 1LL * pw[i - 1].se * BASE % P2;
        }
        FOR(i, 1, sz(s2)) {
            hashValue.fi = (1LL * hashValue.fi * BASE % P1 + s2[i - 1]) % P1;
            hashValue.se = (1LL * hashValue.se * BASE % P2 + s2[i - 1]) % P2;
        }
        FOR(i, 1, sz(s1)) {
            h[i].fi = (1LL * h[i - 1].fi * BASE % P1 + s1[i - 1]) % P1;
            h[i].se = (1LL * h[i - 1].se * BASE % P2 + s1[i - 1]) % P2;
        }
        //cout << hashValue.fi << " " << hashValue.se << "\n";
        FOR(i, 1, sz(s1) - sz(s2) + 1) {
            if (getHash(i, i + sz(s2) - 1) == hashValue) cout << i << " ";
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
        #endif // ONLINE_JUDGE*/
        int t = 1; //cin >> t;
        while (t--) solve();
}

//https://oj.vnoi.info/problem/substr