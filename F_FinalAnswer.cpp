#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        long long k;
        scanf("%d %lld", &n, &k);
        vector<long long> a(n);
        for (auto &x : a) scanf("%lld", &x);
        sort(a.rbegin(), a.rend());
        __int128 T = 0;
        for (auto x : a) T += x;
        __int128 pre = 0, best = 0;
        bool has = false;
        long long lim = min<long long>(k, n);
        for (long long s = 1; s <= lim; s++) {
            pre += a[s - 1];
            __int128 v = (__int128)(k - s + 1) * a[0] + (pre - a[0]) - (__int128)k * (s < n ? a[s] : 0);
            if (!has || v > best) best = v, has = true;
        }
        printf("%.12f\n", (double)((long double)best / (long double)T));
    }
}
