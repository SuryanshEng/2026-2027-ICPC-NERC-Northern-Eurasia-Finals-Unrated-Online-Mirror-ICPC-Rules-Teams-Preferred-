#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

int main() {
    int t;
    scanf("%d", &t);
    const ld PI = acosl(-1.0L);
    const ld BIG = 1e10L;
    while (t--) {
        int n, m;
        long long r;
        scanf("%d %d %lld", &n, &m, &r);
        vector<ld> vx(n), vy(n);
        for (int i = 0; i < n; i++) {
            long long x, y;
            scanf("%lld %lld", &x, &y);
            vx[i] = x; vy[i] = y;
        }
        vector<long long> T(m + 1);
        for (int i = 0; i < m; i++) scanf("%lld", &T[i]);
        T[m] = 360000000LL;
        vector<ld> px(m), py(m);
        for (int i = 0; i < m; i++) {
            ld a = PI * (ld)T[i] / (180000000.0L);
            px[i] = r * cosl(a);
            py[i] = r * sinl(a);
        }
        vector<ld> ang(n);
        for (int e = 0; e < n; e++) {
            int f = (e + 1) % n;
            ang[e] = atan2l(vy[f] - vy[e], vx[f] - vx[e]);
        }
        int s = min_element(ang.begin(), ang.end()) - ang.begin();
        vector<ld> A(n);
        for (int k = 0; k < n; k++) A[k] = ang[(s + k) % n];
        auto valid = [&](int i, int k) {
            int j = (i + k) % m;
            ld dx = px[j] - px[i], dy = py[j] - py[i];
            ld th = atan2l(-dx, dy) + PI / 2;
            if (th > PI) th -= 2 * PI;
            int q = lower_bound(A.begin(), A.end(), th) - A.begin();
            if (q == n) q = 0;
            int e = (s + q) % n;
            ld val = dx * (vy[e] - py[i]) - dy * (vx[e] - px[i]);
            return val > 0;
        };
        vector<int> F(m + 1);
        for (int i = 0; i < m; i++) {
            int K = 0;
            if (valid(i, 1)) {
                int lo = 1, hi = m - 1;
                while (lo < hi) {
                    int mid = (lo + hi + 1) / 2;
                    if (valid(i, mid)) lo = mid; else hi = mid - 1;
                }
                K = lo;
            }
            F[i] = i + K;
        }
        F[m] = m;
        vector<ld> dp(m + 1, 0);
        auto W = [&](int i, int j) {
            ld c = 2 * r * sinl(PI * (ld)(T[j] - T[i]) / 360000000.0L);
            if (j > F[i]) c += BIG * (j - F[i]);
            return c;
        };
        auto cost = [&](int i, int j) { return dp[i] + W(i, j); };
        vector<int> ci(m + 2), cs(m + 2);
        int hd = 0, tl = 0;
        auto insert = [&](int c) {
            while (tl > hd) {
                int b = ci[tl - 1];
                int st = max(cs[tl - 1], c + 1);
                if (cost(c, st) <= cost(b, st)) { tl--; continue; }
                int lo = st + 1, hi = m + 1;
                while (lo < hi) {
                    int mid = (lo + hi) / 2;
                    if (cost(c, mid) <= cost(b, mid)) hi = mid; else lo = mid + 1;
                }
                if (lo <= m) { ci[tl] = c; cs[tl] = lo; tl++; }
                return;
            }
            ci[tl] = c; cs[tl] = c + 1; tl++;
        };
        dp[0] = 0;
        insert(0);
        for (int j = 1; j <= m; j++) {
            while (tl - hd >= 2 && cs[hd + 1] <= j) hd++;
            dp[j] = cost(ci[hd], j);
            if (j < m) insert(j);
        }
        if (dp[m] > 5e9L) puts("-1");
        else printf("%.9f\n", (double)dp[m]);
    }
}
