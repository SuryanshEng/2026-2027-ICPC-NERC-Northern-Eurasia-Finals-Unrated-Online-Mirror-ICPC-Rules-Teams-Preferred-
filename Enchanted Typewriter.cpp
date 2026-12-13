#include <bits/stdc++.h>
using namespace std;

static inline bool vw(char c) {
    return c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

int main() {
    int t;
    scanf("%d", &t);
    static char buf[1000005];
    while (t--) {
        scanf("%s", buf);
        string s(buf);
        int n = s.size(), v = 0;
        for (char c : s) v += vw(c);
        string p = s;
        if (v & 1) reverse(p.begin(), p.end());
        int l = 0, r = n - 1, f = v & 1;
        string res;
        res.reserve(n);
        bool ok = true;
        while (l <= r) {
            int a = f ? l : r, b = f ? r : l;
            if (!vw(p[a])) {
                res += p[a];
                if (f) l++; else r--;
            } else if (vw(p[b])) {
                res += p[b];
                if (f) r--; else l++;
                f ^= 1;
            } else {
                ok = false;
                break;
            }
        }
        if (!ok) puts("-1");
        else {
            reverse(res.begin(), res.end());
            puts(res.c_str());
        }
    }
}