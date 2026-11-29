#include <bits/stdc++.h>
using namespace std;

template<class X, class Y>
    bool minimize(X &x, const Y &y) {
        X eps = 1e-9;
        if (x > y + eps) {
            x = y;
            return true;
        } else return false;
    }
template<class X, class Y>
    bool maximize(X &x, const Y &y) {
        X eps = 1e-9;
        if (x + eps < y) {
            x = y;
            return true;
        } else return false;
    }
template<class T>
    T Abs(const T &x) {
        return (x < 0 ? -x : x);
    }

#define MAX_N 30303
#define MAX_QUERY 200200

struct Query {
    int k;
    int l, r;
    int lc;

    Query(int _l = 0, int _r = 0, int _k = 0, int _lc = 0) {
        l = _l; r = _r; k = _k; lc = _lc;
    }

    bool operator < (const Query& a) const {
        return k < a.k;
    }
};

int n, q;
int a[MAX_N], id[MAX_N], b[MAX_N];
int st[MAX_N * 4];
vector<Query> queries;

bool cmp(int x, int y) {
    return a[x] < a[y];
}

void buildTree(int id, int l, int r) {
    if (l == r) {
        st[id] = 1;
        return;
    }

    int mid = (l + r) >> 1;
    buildTree(id * 2, l, mid);
    buildTree(id * 2 + 1, mid + 1, r);

    st[id] = st[id * 2] + st[id * 2 + 1];
}

void update(int id, int l, int r, int u) {
    if (u < l || u > r) return;
    if (l == r) {
        st[id] = 0;
        return;
    }

    int mid = (l + r) >> 1;
    update(id * 2, l, mid, u);
    update(id * 2 + 1, mid + 1, r, u);

    st[id] = st[id * 2] + st[id * 2 + 1];
}

int get(int id, int l, int r, int u, int v) {
    if (l > v || r < u) return 0;
    if (l >= u && r <= v) return st[id];

    int mid = (l + r) >> 1;
    return get(id * 2, l, mid, u, v) + get(id * 2 + 1, mid + 1, r, u, v);
}

void loadQueries(void) {
    for (int i = 1; i <= n; i++) b[i] = 1;

    int l, r, k;
    cin >> q;
    for (int i = 1; i <= q; i++) {
        cin >> l >> r >> k;
        Query u(l, r, k, i);
        queries.push_back(u);
    }
    sort(queries.begin(), queries.end());
}

void process(void) {
    int i = 1, res[n + 7];
    for (auto q : queries) {
        while (a[id[i]] <= q.k && i <= n) {
            b[id[i]] = 0;

            update(1, 1, n, id[i]);
            i++;
        }
        res[q.lc] = get(1, 1, n, q.l, q.r);
    }
    for (int i = 1; i <= q; i++) cout << res[i] << "\n";
}

int main() {
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL); cout.tie(NULL);
    freopen("KQUERY.inp", "r", stdin);
    freopen("KQUERY.out", "w", stdout);
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) id[i] = i;
	sort(id + 1, id + 1 + n, cmp);

	buildTree(1, 1, n);

	loadQueries();

	process();
}





