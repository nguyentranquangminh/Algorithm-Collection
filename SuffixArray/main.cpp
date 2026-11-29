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


#define MAX 5000500

string st;
int n;
int pos[MAX], lcp[MAX], sa[MAX];
ii id[MAX];

int cnt[MAX], p[MAX], order[MAX];
void sort_O_n(int sa[]) {
        memset(cnt, 0, (n + 1) * sizeof (int));
        FOR(i, 1, n) cnt[id[i].se]++;
        FOR(i, 1, n) cnt[i] += cnt[i - 1];
        FOR(i, 1, n) p[cnt[id[i].se]--] = i;

        memset(cnt, 0, (n + 1) * sizeof (int));
        FOR(i, 1, n) cnt[id[i].fi]++;
        FOR(i, 1, n) cnt[i] += cnt[i - 1];
        FORD(i, n, 1) sa[cnt[id[p[i]].fi]--] = p[i];
}

void solve() {
        cin >> st;
        n = st.length(); st = '#' + st;

        FOR(i, 1, n) sa[i] = i;
        sort(sa + 1, sa + 1 + n, [&](const int& i, const int& j){
                    return st[i] < st[j];
             });
        pos[sa[1]] = 1;
        FOR(i, 2, n) pos[sa[i]] = pos[sa[i - 1]] + (st[sa[i - 1]] != st[sa[i]]);

        int lg2 = 31 - __builtin_clz(n);
        FOR(j, 0, lg2) {
            FOR(i, 1, n) {
                int x = pos[i];
                int y = i + MASK(j) <= n ? pos[i + MASK(j)] : 0;
                id[i] = mp(x, y);
            }
//            sort(sa + 1, sa + 1 + n, [&](const int& i, const int& j){
//                        return id[i] < id[j];
//                 });
            sort_O_n(sa);
            pos[sa[1]] = 1;
            FOR(i, 2, n) pos[sa[i]] = pos[sa[i - 1]] + (id[sa[i - 1]] != id[sa[i]]);
            //FOR(i, 1, n) cout << sa[i] << " "; cout << "\n";

            if (*max_element(pos + 1, pos + 1 + n) == n) break;
        }
        FOR(i, 1, n) cout << sa[i] << " "; cout << "\n";
        FOR(i, 1, n) cout << pos[i] << " "; cout << "\n";

        int h = 0;
        FOR(i, 1, n) {
            int t = pos[i];
            if (t == n) {h = 0; continue;}
            int j = sa[t + 1];
            while (i + h <= n && j + h <= n && st[i + h] == st[j + h]) h++;
            lcp[t] = h;
            if (h > 0) h--;
        }

        //FOR(i, 1, n) cout << lcp[i] << " "; cout << "\n";
//        id[1] = mp(2, 1);
//        id[2] = mp(6, 1);
//        id[3] = mp(3, 3);
//        id[4] = mp(4, 0);
//        id[5] = mp(1, 1);
//        id[6] = mp(2, 2);
//        id[7] = mp(5, 5);
//        id[8] = mp(3, 1);
//        id[9] = mp(3, 1);
//        FOR(i, 1, n) sa[i] = i;
//        sort_O_n(sa);
//        FOR(i, 1, n) cout << sa[i] << " ";
}

int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0);
        #ifndef ONLINE_JUDGE
        freopen("test.inp", "r", stdin);
        freopen("test.out", "w", stdout);
        #else

        #endif // ONLINE_JUDGE*/
        int t = 1; //cin >> t;
        while (t--) solve();
}
