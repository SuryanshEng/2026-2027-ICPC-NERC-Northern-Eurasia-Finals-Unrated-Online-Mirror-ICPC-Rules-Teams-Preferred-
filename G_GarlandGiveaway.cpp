#include <bits/stdc++.h>
using namespace std;

int fnd(vector<int> &d, int x) {
    while (d[x] != x) d[x] = d[d[x]], x = d[x];
    return x;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> head(n + 1, -1), nxt(2 * n), to(2 * n);
        int ec = 0;
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
            to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
        }
        vector<int> par(n + 1, 0), ord;
        ord.reserve(n);
        ord.push_back(1);
        for (size_t i = 0; i < ord.size(); i++) {
            int u = ord[i];
            for (int e = head[u]; e >= 0; e = nxt[e])
                if (to[e] != par[u]) {
                    par[to[e]] = u;
                    ord.push_back(to[e]);
                }
        }
        vector<int> sz(n + 1, 1);
        for (int i = n - 1; i >= 1; i--) sz[par[ord[i]]] += sz[ord[i]];
        vector<int> dsu(n + 1), cs(n + 1);
        for (int d = n; d >= 1; d--) {
            if (n % d) continue;
            bool any = false;
            for (int i = 1; i <= n; i++) dsu[i] = i, cs[i] = 1;
            for (int v = 2; v <= n; v++)
                if (sz[v] % d == 0) {
                    any = true;
                    int a = fnd(dsu, v), b = fnd(dsu, par[v]);
                    if (a != b) dsu[a] = b, cs[b] += cs[a];
                }
            if (any) {
                long long ans = 0;
                for (int v = 1; v <= n; v++)
                    if (fnd(dsu, v) == v) ans += (long long)cs[v] * (cs[v] - 1) / 2;
                printf("%lld\n", ans);
                break;
            }
        }
    }
}
