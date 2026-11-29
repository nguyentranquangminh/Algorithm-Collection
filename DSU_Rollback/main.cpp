struct DisjointSet {
        vector<int> lab;
        vector<pair<ii, ii>> roll;
        int n;
        DisjointSet(int _n = 0) {
            n = _n;
            lab.assign(n + 1, -1);
        }
        int find(int x) {
            return lab[x] < 0 ? x : find(lab[x]);
        }
        bool join(int u, int v) {
            int x = find(u), y = find(v);
            roll.push_back(mp(mp(x, lab[x]), mp(y, lab[y])));
            if (x == y) return false;
            if (lab[x] > lab[y]) swap(x, y);
            lab[x] += lab[y];
            lab[y] = x;
            return true;
        }
        void rollback(int n) {
            REP(love, n) {
                ii x = roll.back().fi;
                ii y = roll.back().se;
                roll.pop_back();
                lab[x.fi] = x.se;
                lab[y.fi] = y.se;
            }
        }
};

