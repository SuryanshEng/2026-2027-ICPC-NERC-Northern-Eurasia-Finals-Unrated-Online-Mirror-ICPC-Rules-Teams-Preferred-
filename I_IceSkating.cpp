#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<string> g(n);
    static char buf[4100];
    for (int i = 0; i < n; i++) {
        scanf("%s", buf);
        g[i] = buf;
    }
    const short INF = 30000;
    int W = m + 1;
    vector<short> nr((size_t)(n + 1) * W, INF), nd((size_t)(n + 1) * W, INF);
    for (int i = 0; i < n; i++)
        for (int j = m - 1; j >= 0; j--)
            nr[(size_t)i * W + j] = g[i][j] == '.' ? j : nr[(size_t)i * W + j + 1];
    for (int i = n - 1; i >= 0; i--)
        for (int j = 0; j < m; j++)
            nd[(size_t)i * W + j] = g[i][j] == '.' ? i : nd[(size_t)(i + 1) * W + j];
    vector<int> gn(m + 2, 0), gc(m + 2, 0);
    int best = 0;
    for (int i = n - 1; i >= 0; i--) {
        gc[m] = gc[m + 1] = 0;
        for (int j = m - 1; j >= 0; j--) {
            int val = 0;
            if (g[i][j] != 'X') {
                int K0 = 1 + min(gn[j], min(gc[j + 1], gn[j + 1]));
                val = K0;
                if (K0 >= 2) {
                    int d = 1;
                    while (true) {
                        int r = nr[(size_t)i * W + j + d];
                        if (r == INF) break;
                        int d1 = r - j;
                        if (d1 >= K0) break;
                        int c = nd[(size_t)(i + d1) * W + j];
                        if (c == INF) break;
                        int d2 = c - i;
                        if (d2 >= K0) break;
                        if (d2 == d1) { val = d1; break; }
                        d = d2;
                    }
                }
            }
            gc[j] = val;
            best = max(best, val);
        }
        swap(gn, gc);
    }
    printf("%d\n", best);
}
