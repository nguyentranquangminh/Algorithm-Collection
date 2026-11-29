struct SegmentTree {
        vector<ll> st, lazy, heso;
        int n;
        SegmentTree(int b[], int _n = 0) {
            n = _n;
            st.assign(4 * n + 1, 0);
            lazy.assign(4 * n + 1, 0);
            heso.assign(4 * n + 1, 0);
            build(1, 1, n, b);
        }
        void pushDown(int i) {
            lazy[i << 1] += lazy[i];
            lazy[i << 1 | 1] += lazy[i];
 
            st[i << 1] += lazy[i] * heso[i << 1];
            st[i << 1 | 1] += lazy[i] * heso[i << 1 | 1];
 
            lazy[i] = 0;
        }
        void build(int i, int l, int r, int b[]) {
            if (l > r) return;
            if (l == r) {
                heso[i] = b[l];
                return;
            }
            int m = (l + r) >> 1;
            build(i << 1, l, m, b);
            build(i << 1 | 1, m + 1, r, b);
            heso[i] = heso[i << 1] + heso[i << 1 | 1];
        }
        void update(int i, int l, int r, int u, int v, int val) {
            if (l > r || u > v || l > v || r < u) return;
            if (u <= l && r <= v) {
                st[i] += heso[i] * val;
                lazy[i] += val;
                return;
            }
            pushDown(i);
            int m = (l + r) >> 1;
            update(i << 1, l, m, u, v, val);
            update(i << 1 | 1, m + 1, r, u, v, val);
            st[i] = st[i << 1] + st[i << 1 | 1];
        }
        void update(int l, int r, int val) {
            update(1, 1, n, l, r, val);
        }
        ll get(int i, int l, int r, int u, int v) {
            if (l > r || u > v || l > v || r < u) return 0;
            if (u <= l && r <= v) return st[i];
            pushDown(i);
            int m = (l + r) >> 1;
            ll L = get(i << 1, l, m, u, v);
            ll R = get(i << 1 | 1, m + 1, r, u, v);
            return L + R;
        }
        ll get(int l, int r) {
            return get(1, 1, n, l, r);
        }
};