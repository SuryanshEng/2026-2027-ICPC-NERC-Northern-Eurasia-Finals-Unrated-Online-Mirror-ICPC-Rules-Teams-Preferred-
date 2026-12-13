#include <bits/stdc++.h>
using namespace std;

static char s[1000005], a[1000005], b[1000005];

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d %s %s %s", &n, s, a, b);
        int ca = 0, cb = 0, tp = 0;
        for (int i = 0; i < n; i++) {
            if (i) tp ^= (s[i - 1] == 'D');
            int w = tp ^ (i & 1);
            ca += (a[i] - '0') ^ w;
            cb += (b[i] - '0') ^ w;
        }
        puts(ca == cb ? "YES" : "NO");
    }
}