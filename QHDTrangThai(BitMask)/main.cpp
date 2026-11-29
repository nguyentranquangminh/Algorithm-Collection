#include <bits/stdc++.h>
using namespace std;

#define MAX 21
#define MASK(i) (1 << (i))
#define BIT(mask, i) (((mask) >> (i)) & 1)

int n, indexCount;
int f[MASK(MAX) + 7], a[MASK(MAX) + 7], indices[MAX + 7];

int main() {
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL);cout.tie(NULL);
    freopen("BITMASK.inp", "r", stdin);
    freopen("BITMASK.out", "w", stdout);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    memset(f, -1, sizeof(f));

    f[0] = 0;
    for (int mask = 0; mask < MASK(n); mask++) {
        indexCount = 0;
        for (int i = 0; i < n; i++) if (!BIT(mask, i))
            indices[++indexCount] =  i;

        for (int i = 1; i <= indexCount; i++) {
            int newMask = mask | MASK(indices[i]);
            int score;
            if (i == 1 || i == indexCount) score = 0;
            else score = min(a[indices[i - 1]], a[indices[i + 1]]);
            f[newMask] = max(f[newMask], f[mask] + score);
        }
    }

    cout << f[MASK(n) - 1] << "\n";
}
