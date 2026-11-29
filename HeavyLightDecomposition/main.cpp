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
inline char gc() {
	static char buf[1 << 16];
	static size_t bc, be;
	if (bc >= be) {
		buf[0] = 0, bc = 0;
		be = fread(buf, 1, sizeof(buf), stdin);
	}
	return buf[bc++];
}
int readInt() {
	int a, c;
	while ((a = gc()) < 40);
	if (a == '-') return -readInt();
	while ((c = gc()) >= 48) a = a * 10 + c - 480;
	return a - 48;
}
static const int buf_size = 1 << 16;
static int write_pos = 0;
static char write_buf[buf_size];
uint32_t digits10(uint64_t v) {
    int len = 1;
    while (v >= 10000)
        v /= 10000, len += 4;
    return len + (v < 100 ? v >= 10 : 2 + (v >= 1000));
}
unsigned u64ToAsciiTable(uint64_t value) {
    static const char digits[201] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
    uint32_t const length = digits10(value);
    uint32_t next = length - 1;
    char *dst = &write_buf[write_pos];
    for (; value >= 100; next -= 2, value /= 100) {
        auto const i = (value % 100) * 2;
        dst[next] = digits[i + 1], dst[next - 1] = digits[i];
    }
    // Handle last 1-2 digits
    if (value < 10) {
        dst[next] = '0' + value;
    } else {
        auto i = uint32_t(value) * 2;
        dst[next] = digits[i + 1], dst[next - 1] = digits[i];
    }
    return length;
}
template <typename T = int> inline void write(T x, char end = 0) {
    if (__builtin_expect(write_pos + 21 >= buf_size, 0)) fwrite(write_buf, 1, write_pos, stdout), write_pos = 0;
    if (x < 0) write<char>('-'), x = -x;
    write_pos += u64ToAsciiTable(x);
    if (end) write<char>(end);
}
template <> inline void write<char>(const char x, char) {
    if (__builtin_expect(write_pos == buf_size, 0)) fwrite(write_buf, 1, buf_size, stdout), write_pos = 0;
    write_buf[write_pos++] = x;
}
template <> inline void write<string>(const string s, char end) {
    for (const char c : s)
        write<char>(c);
    if (end) write<char>(end);
}
struct Flusher {
    ~Flusher() {
        if (write_pos) fwrite(write_buf, 1, write_pos, stdout), write_pos = 0;
    }
} flusher;
 
struct SegmentTree {
    vector<int> st, lazy;
    int n;
    SegmentTree(int _n = 0) {
        n = _n;
        st.assign(4 * n + 1, 0);
    }
    void update(int i, int l, int r, int pos, int val) {
        if (l == r) {
            st[i] = val;
            return;
        }
        int m = (l + r) >> 1;
        if (pos <= m) update(i << 1, l, m, pos, val);
        else update(i << 1 | 1, m + 1, r, pos, val);
        st[i] = max(st[i << 1], st[i << 1 | 1]);
    }
    void update(int pos, int val) {
        update(1, 1, n, pos, val);
    }
    int get(int i, int l, int r, int u, int v) {
        if (l > r || u > v || l > v || r < u) return 0;
        if (u <= l && r <= v) return st[i];
        int m = (l + r) >> 1;
        int L = get(i << 1, l, m, u, v);
        int R = get(i << 1 | 1, m + 1, r, u, v);
        return max(L, R);
    }
    int get(int l, int r) {
        return get(1, 1, n, l, r);
    }
};
 
#define MAX 200200
#define LOG 17
 
int n, numQ;
int val[MAX];
vector<int> adj[MAX];
int numChild[MAX];
int high[MAX], head[MAX], par[MAX][LOG + 1], pos[MAX], nodecount;
SegmentTree myit;
 
void dfs(int u, int p) {
    numChild[u] = 1;
    for (auto v : adj[u]) if (v != p) {
        par[v][0] = u;
        high[v] = high[u] + 1;
        dfs(v, u);
        numChild[u] += numChild[v];
    }
}
void hld(int u, int p) {
    if (head[u] == 0) head[u] = u;
    pos[u] = ++nodecount;
    int mxVt = -1;
    for (auto v : adj[u])  
        if (v != p && (mxVt == -1 || numChild[v] > numChild[mxVt]))
            mxVt = v;
    if (mxVt != -1) {
        head[mxVt] = head[u];
        hld(mxVt, u);
    }
    for (auto v : adj[u]) if (v != p && v != mxVt) hld(v, u);
}
 
int getlca(int x, int y) {
    if (high[x] < high[y]) swap(x, y);
    FORD(i, LOG, 0) if (high[par[x][i]] >= high[y]) x = par[x][i];
    if (x == y) return x;
    FORD(i, LOG, 0) if (par[x][i] != par[y][i]) {
        x = par[x][i];
        y = par[y][i];
    }
    return par[x][0];
}
 
int query(int u, int v) {
    int res = 0;
    while (head[u] != head[v]) {
        maximize(res, myit.get(pos[head[u]], pos[u]));
        u = par[head[u]][0];
    }
    maximize(res, myit.get(pos[v], pos[u]));
    return res;
}
 
void solve() {
    //cin >> n >> numQ;
    n = readInt(); numQ = readInt();
    FOR(i, 1, n) val[i] = readInt();
    FOR(i, 1, n - 1) {
        int u, v; u = readInt(); v = readInt();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    high[0] = -1;
    dfs(1, 1);
    hld(1, 1);
    FOR(j, 1, LOG) FOR(i, 1, n) par[i][j] = par[par[i][j - 1]][j - 1];
    myit = SegmentTree(n);
    FOR(i ,1, n) myit.update(pos[i], val[i]);
    REP(love, numQ) {
        int T; T = readInt();
        if (T == 1) {
            int s, x; s = readInt(); x = readInt();
            myit.update(pos[s], x);
        }
        if (T == 2) {
            int u, v; u = readInt(); v = readInt();
            int lca = getlca(u, v);
            //cout << u << " " << v << " " << lca << "\n";
            //cout << v << " " << lca << " " << query(v, lca) << " ";
            write(max(query(u, lca), query(v, lca))); 
            write(' ');
        }
    }
    //cout << query(5, 1) << "\n";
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
        return 0;
}