#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P { ll x, y; };
ll cr(P a, P b, P c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); }

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        int N = 2 * n;
        vector<P> p(N);
        for (auto &q : p) scanf("%lld %lld", &q.x, &q.y);
        vector<int> idx(N);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return p[a].x != p[b].x ? p[a].x < p[b].x : p[a].y < p[b].y; });
        vector<int> h;
        for (int i : idx) {
            while (h.size() >= 2 && cr(p[h[h.size() - 2]], p[h.back()], p[i]) <= 0) h.pop_back();
            h.push_back(i);
        }
        size_t lo = h.size() + 1;
        for (int k = N - 2; k >= 0; k--) {
            int i = idx[k];
            while (h.size() >= lo && cr(p[h[h.size() - 2]], p[h.back()], p[i]) <= 0) h.pop_back();
            h.push_back(i);
        }
        vector<char> hv(N, 0);
        for (int x : h) hv[x] = 1;
        long long cnt = 0;
        int m = N - 1;
        vector<int> ord(m);
        vector<P> d(m);
        auto half = [](const P &v) { return (v.y > 0 || (v.y == 0 && v.x > 0)) ? 0 : 1; };
        for (int i = 0; i < N; i++) {
            int c = 0;
            for (int j = 0; j < N; j++)
                if (j != i) ord[c++] = j;
            auto dv = [&](int j) { return P{p[j].x - p[i].x, p[j].y - p[i].y}; };
            sort(ord.begin(), ord.end(), [&](int a, int b) {
                P u = dv(a), v = dv(b);
                int hu = half(u), hw = half(v);
                if (hu != hw) return hu < hw;
                return u.x * v.y - u.y * v.x > 0;
            });
            for (int k = 0; k < m; k++) d[k] = dv(ord[k]);
            int e = 0;
            for (int k = 0; k < m; k++) {
                if (e < k + 1) e = k + 1;
                while (e < k + m) {
                    P v = d[e % m];
                    if (d[k].x * v.y - d[k].y * v.x > 0) e++;
                    else break;
                }
                int L = e - k - 1, j = ord[k];
                if (j > i && (L % 2 == 0 || !(hv[i] && hv[j]))) cnt++;
            }
        }
        printf("%lld\n", cnt);
    }
}
