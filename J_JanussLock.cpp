#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    string a(n, 0), b(n, 0), c(n, 0);
    for (auto &x : a) { int v; scanf("%d", &v); x = v; }
    for (auto &x : b) { int v; scanf("%d", &v); x = v; }
    for (auto &x : c) { int v; scanf("%d", &v); x = v; }
    set<pair<string, string>> seen;
    queue<pair<string, string>> q;
    seen.insert({a, b});
    q.push({a, b});
    while (!q.empty()) {
        auto cur = q.front();
        q.pop();
        if (cur.first == c && cur.second == c) {
            puts("YES");
            return 0;
        }
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++) {
                string x = cur.first, y = cur.second;
                reverse(x.begin() + i, x.begin() + j + 1);
                sort(y.begin() + i, y.begin() + j + 1);
                if (seen.insert({x, y}).second) q.push({x, y});
            }
    }
    puts("NO");
}
