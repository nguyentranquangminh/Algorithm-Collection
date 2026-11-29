#include<bits/stdc++.h>
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define RESET(a, value) memset(a, (value), sizeof(a))
#define ii pair<int, int>
#define pb push_back
#define fi first
#define se second
#define ALL(v) (v).begin(), (v).end()
#define MASK(i) (1LL << (i))
#define BIT(x, i) (((x) >> (i)) & 1LL)
#define ll long long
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
const double PI = 4 * atan(1.00);
const int MOD = (int)1e9 + 7;

struct Matrix {
        int board[3][3];

        Matrix operator * (const Matrix &a) {
                Matrix res;
                FOR(i, 0, 2) FOR(j, 0, 2) res.board[i][j] = 0;

                FOR(i, 0, 2) FOR(j, 0, 2) FOR(k, 0, 2) {
                        res.board[i][j] += 1LL * board[i][k] * a.board[k][j] % MOD;
                        if (res.board[i][j] > MOD) res.board[i][j] -= MOD;
                }
                return res;
        }
};

#define MAX 1010


int n, a[MAX];

Matrix mypow(Matrix a, int k) {
        Matrix res = a, mul = a;
        k--;
        while (k > 0) {
                if (k & 1) res = res * mul;
                mul = mul * mul;
                k >>= 1;
        }
        return res;
}

void add(int &x, int y) {
        x += y;
        if (x > MOD) x -= MOD;
}

void solve() {
        cin >> n;
        Matrix base;
        FOR(i, 0, 2) FOR(j, 0, 2) base.board[i][j] = 1;
        base.board[0][0] = base.board[0][1] = base.board[2][0] = base.board[1][1] = 0;

        Matrix start;
        FOR(i, 0, 2) FOR(j, 0, 2) {
                if (j == 0) start.board[i][j] = 1;
                if (j == 1) start.board[i][j] = 2;
                if (j == 2) start.board[i][j] = 4;
        }

        Matrix res = start * mypow(base, n - 3);
        FOR(i, 0, 2) {
                FOR(j, 0, 2) cout << res.board[i][j] << " ";
                cout << "\n";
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




