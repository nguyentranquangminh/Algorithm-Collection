//https://cses.fi/problemset/task/2104/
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
#define ALPHABET 26
struct Node {
        int next[ALPHABET];
        int fail;
        vector<int> matches;
        int result;
        Node() {
            REP(i, ALPHABET) next[i] = -1;
            fail = 0;
            matches.clear();
            result = INF;
        }
 
};
 
#define MAX 500500
 
string st;
int n, ans[MAX];
vector<Node> trie;
 
void addTrie(string s, int i) {
        int u = 0;
        for (auto ch : s) {
            int c = ch - 'a';
            if (trie[u].next[c] == -1) {
                trie[u].next[c] = trie.size();
                trie.push_back(Node());
            }
            u = trie[u].next[c];
        }
        trie[u].matches.push_back(i);
}
 
vector<int> bfs_order;
void AC_BFS() {
        queue<int> q;
        REP(c, ALPHABET) {
            if (trie[0].next[c] == -1) {
                trie[0].next[c] = 0;
            } else {
                q.push(trie[0].next[c]);
            }
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            bfs_order.push_back(u);
            int f = trie[u].fail;
            REP(c, ALPHABET) {
                if (trie[u].next[c] == -1) {
                    trie[u].next[c] = trie[f].next[c];
                } else {
                    trie[trie[u].next[c]].fail = trie[f].next[c];
                    q.push(trie[u].next[c]);
                }
            }
        }
}
 
void solve() {
        cin >> st >> n;
        trie.push_back(Node());
        FOR(i, 1, n) {
            string s; cin >> s;
            addTrie(s, i);
            ans[i] -= s.length() - 1;
        }
        AC_BFS();
 
        int u = 0;
        REP(i, st.length()) {
            int c = st[i] - 'a';
            u = trie[u].next[c];
            minimize(trie[u].result, i + 1);
        }
 
        FORD(i, bfs_order.size() - 1, 0) {
            int u = bfs_order[i];
            if (trie[u].result >= INF) continue;
            minimize(trie[trie[u].fail].result, trie[u].result);
            for (auto i : trie[u].matches) ans[i] += trie[u].result;
        }
        FOR(i, 1, n) cout << (ans[i] <= 0 ? -1 : ans[i]) << "\n";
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
