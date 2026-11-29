//https://cses.fi/problemset/task/2102/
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
#define ALPHABET 26

struct Node {
        int child[ALPHABET];
        int fail;
        int next[ALPHABET];
        int par;
        vector<int> matches;
        Node() {
            REP(i, ALPHABET) child[i] = next[i] = -1;
            fail = par = -1;
            matches.clear();
        }
};

#define MAX 500500

int n;
string st[MAX];
vector<Node> trie;

void addTrie(int id) {
        int u = 0;
        for (auto ch : st[id]) {
            int c = ch - 'a';
            if (trie[u].child[c] == -1) {
                trie[u].child[c] = trie.size();
                trie.push_back(Node());
            }
            u = trie[u].child[c];
        }
        trie[u].matches.push_back(id);
}

void BFS_AC() {
        queue<int> q;
        REP(c, ALPHABET) {
            int u = trie[0].child[c];
            trie[0].next[c] = 0;
            if (u == -1) continue;
            trie[0].next[c] = u;
            trie[u].fail = 0;
            q.push(u);
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            int f = trie[u].fail;
            for (auto i : trie[f].matches)
                trie[u].matches.push_back(i);
            REP(c, 26) {
                int v = trie[u].child[c];
                if (v == -1) trie[u].next[c] = max(0, trie[f].next[c]);
                else {
                    trie[u].next[c] = v;
                    trie[v].fail = max(0, trie[f].next[c]);

                    q.push(v);
                }
            }
        }
}
bool ok[MAX];
void solve() {
        cin >> st[0] >> n;
        FOR(i, 1, n) cin >> st[i];
        trie.push_back(Node());
        FOR(i, 1, n) addTrie(i);
        BFS_AC();
        int u = 0;
        for (auto ch : st[0]) {
            int c = ch - 'a';
            u = trie[u].next[c];
            for (auto i : trie[u].matches) ok[i] = true;
            trie[u].matches.clear();
        }
        FOR(i, 1, n) cout << (ok[i] ? "YES\n" : "NO\n");
}

int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); srand(time(0));
        #ifndef ONLINE_JUDGE
        freopen("test.inp", "r", stdin);
        freopen("test.out", "w", stdout);
        #else
        //
        #endif // ONLINE_JUDGE
        int t = 1; //cin >> t;
        while (t--) solve();
}
