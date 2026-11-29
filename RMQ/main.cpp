#include <bits/stdc++.h>
using namespace std;

#define MAX  100100
#define LOG 21
#define MASK(i) (1 << (i))
#define CHEAPER(x, y) ((a[x] < a[y]) ? x : y)

int n;
int a[MAX], lg2[MAX];
int f[MAX][LOG + 1];

int getMin(int l, int r) {
    int k = lg2[r - l + 1];
    return CHEAPER(f[l][k], f[r - MASK(k) + 1][k]);
}

int main() {
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL);cout.tie(NULL);
    freopen("SparseTable.inp", "r", stdin);
    freopen("SparseTable.out", "w", stdout);

    for (int i = 1; i <= n; i++) {
        while(MASK(lg2[i]) <= i) lg2[i]++;
        lg2[i]--;
    }

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    for (int i = 1; i <= n; i++) f[i][0] = i;
    for (int j = 1; j <= LOG; j++) for (int i = 1; i <= n - MASK(j) + 1; i++)
        f[i][j] = CHEAPER(f[i][j - 1], f[i + MASK(j - 1)][j - 1]);

    int numQuery, u, v;
    cin >> numQuery;
    for (int i = 1; i <= numQuery; i++) {
        cin >> u >> v;
        if (u > v) swap(u, v);
        cout << getMin(u + 1, v + 1) << "\n";
    }

}




























