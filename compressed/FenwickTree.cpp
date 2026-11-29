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

mt19937 rd(time(0));
/**
ii = pair<int, int>
FOR(i, a, b): a, b == int
**/

/*
struct FenwickTree {
    vector<int> v;
    int n;

    FenwickTree(int _n = 0) {
        n = _n;
        v.assign(n + 7, 0);
    }

    void update(int x, int c) {
        for (; x <= n; x += x & -x) v[x] += c;
    }

    void range_update(int _left, int _right, int value) {
        update(_left, +value);
        update(_right + 1, -value);
    }

    int get(int x) const {
        int res = 0;
        for (; x >= 1; x &= x - 1) res += v[x];
        return res;
    }

    int getSum(int l, int r) {
        return get(r) - get(l - 1);
    }
};
*/
struct FenwickTree2D {
        vector<vector<int>> v;
        int n, m;

        FenwickTree(int _n = 0, int _m = 0) {
                n = _n; m = _m;
                v = vector<vector<int>>(n + 2, vector<int>(m + 2, 0));
        }

        void update(int _x, int _y, int val) {
                for (int x = _x; x <= n; x += x & -x)
                for (int y = _y; y <= m; y += y & -y) v[x][y] += val;
        }

        int get(int _x, int _y) {
                int res = 0;
                for (int x = _x; x >= 1; x -= x & -x)
                for (int y = _y; y >= 1; y -= y & -y) res += v[x][y];
                return res;
        }

        void updBoard(int i, int j, int x, int y, int val) {
                update(i, j, val);
                update(i, y + 1, -val);
                update(x + 1, j, -val);
                update(x + 1, y + 1, val);
        }

        int getBoard(int i, int j, int x, int y) {
                return get(x, y) - get(i - 1, y) - get(x, j - 1) + get(i - 1, j - 1);
        }
};

//https://codeforces.com/contest/992/problem/E
struct FenwickTree {
        vector<ll> v;
        int n;
        FenwickTree(int _n = 0) {
            n = _n;
            v.assign(n + 1, 0);
        }
        void update(int x, int val) {
            for (; x <= n; x += x & -x) v[x] += val;
        }
        ll get(int x) {
            ll res = 0;
            for (; x >= 1; x -= x & -x) res += v[x];
            return res;
        }
        int lowerbound(ll x) {
            int res = 0; ll sum = 0;
            int lg = 31 - __builtin_clz(n);
            FORD(i, lg, 0) if ((res | MASK(i)) <= n) {
                if (sum + v[res | MASK(i)] < x) {
                    sum += v[res | MASK(i)];
                    res |= MASK(i);
                }
            }
            return res + 1;
        }
};

#define MAX  200200
int n, a[MAX];
int numQ;
FenwickTree bit;

int query() {
        ll sum = 0;
        while (true) {
            int x = bit.lowerbound(2*sum);
            if (x > n) return -1;
            sum = bit.get(x);
            if (sum == 2*a[x]) return x;
        }
}

void solve() {
        cin >> n >> numQ;
        FOR(i, 1, n) cin >> a[i];
        bit = FenwickTree(n);
        FOR(i, 1, n) bit.update(i, a[i]);
        REP(love, numQ) {
            int x, v; cin >> x >> v;
            bit.update(x, v - a[x]);
            a[x] = v;
            cout << query() << "\n";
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


