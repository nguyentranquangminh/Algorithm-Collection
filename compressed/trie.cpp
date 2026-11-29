#include<bits/stdc++.h>
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
using namespace std;
template<class M1, class M2> bool maximize(M1 &x, M2 y) {
        if (x < y) {x = y; return true;} else return false;
}

#define MAX 250250
#define LET 27

struct Node {
        int pa;
        int ch[LET];
        bool isWord;
        int cnt;
        Node() {};
        Node(const int &_pa) {
                pa = _pa;
                FOR(i, 'a', 'z') ch[i - 'a'] = -1;
                isWord = false;
                cnt = 0;
        }
};

vector<Node> trie;

int n, res;
int id[MAX];
char s[MAX];

void update(const int &i, const char &c) {
        trie.push_back(Node(i));
        trie[i].ch[c - 'a'] = (int)trie.size() - 1;
}

void init() {
        trie.clear();
        trie.push_back(Node(-1));
        cin >> n;
        FOR(i, 1, n) {
                string s; cin >> s;
                int l = s.length();
                int u = 0;
                FOR(j, 0, l - 1) {
                        if (trie[u].ch[s[j] - 'a'] < 0) update(u, s[j]);
                        u = trie[u].ch[s[j] - 'a'];
                }
                trie[u].isWord = true;
                id[u] = i;
        }
}

void visit(int u) {
        FOR(i, 'a', 'z') {
                int v = trie[u].ch[i - 'a'];
                if (v < 0) continue;
                trie[v].cnt = trie[u].cnt + trie[v].isWord;
                maximize(res, trie[v].cnt);
                visit(v);
        }
}


int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0); cout.tie(0);
        freopen("trie.inp", "r", stdin);
        freopen("trie.out", "w", stdout);
        init();
        res = -1;
        visit(0);
        cout << res;

}
