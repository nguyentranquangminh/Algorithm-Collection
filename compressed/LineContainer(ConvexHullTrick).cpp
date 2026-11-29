struct Line {
        mutable ll k, m, p;
        bool operator < (const Line& cmp) const {return k < cmp.k;}
        bool operator < (ll x) const {return p < x;}
};
struct LineContainer : multiset<Line, less<>> {
        ll div(ll a, ll b) {
            return a / b - ((a ^ b) < 0 && (a % b));
        }
        bool isect(iterator x, iterator y) {
            if (y == end()) return x->p = INF, 0;
            if (x->k == y->k) x->p = x->m > y->m ? INF : -INF;
            else x->p = div(y->m - x->m, x->k - y->k);
            return x->p >= y->p;
        }
        void add(ll k, ll m) {
            auto z = insert({k, m, 0}), y = z, x = z; z++;
            while (isect(y, z)) z = erase(z);
            if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
            while ((y = x) != begin() && (--x)->p >= y->p)
                isect(x, erase(y));
        }
        ll query(ll x) {
            auto q = *lower_bound(x);
            return q.k * x + q.m;
        }
};