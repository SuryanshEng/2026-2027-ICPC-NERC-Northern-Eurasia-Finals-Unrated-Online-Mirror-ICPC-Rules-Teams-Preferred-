#include <bits/stdc++.h>
using namespace std;

int q = 0;
vector<pair<int,int>> E;
mt19937 rng(712367);

int ask(int p, vector<pair<int,int>> e) {
    q++;
    printf("? %d %d", p, (int)e.size());
    for (auto &pr : e) printf(" %d %d", pr.first, pr.second);
    printf("\n");
    fflush(stdout);
    int a;
    scanf("%d", &a);
    return a;
}

void solve(vector<int> B) {
    int sz = B.size();
    if (sz <= 1) return;
    if (sz == 2) { E.push_back({B[0], B[1]}); return; }
    int x = B[rng() % sz];
    vector<int> rep, Pid = {0};
    vector<vector<int>> comps;
    for (int y : B) {
        if (y == x) continue;
        int r = rep.size();
        if (ask(Pid[r], {{x, y}})) {
            rep.push_back(y);
            Pid.push_back(q);
            comps.push_back({y});
        } else {
            int idx;
            if (r == 1) idx = 0;
            else {
                int lo = 1, hi = r;
                while (lo < hi) {
                    int mid = (lo + hi) / 2;
                    if (!ask(Pid[mid], {{x, y}})) hi = mid;
                    else lo = mid + 1;
                }
                idx = lo - 1;
            }
            comps[idx].push_back(y);
        }
    }
    for (auto &c : comps) {
        int cand = c[0];
        for (size_t i = 1; i < c.size(); i++) {
            int y = c[i];
            if (ask(0, {{y, x}, {y, cand}})) cand = y;
        }
        E.push_back({x, cand});
        solve(c);
    }
}

int main() {
    int n;
    scanf("%d", &n);
    vector<int> all(n);
    iota(all.begin(), all.end(), 1);
    solve(all);
    printf("!");
    for (auto &e : E) printf(" %d %d", e.first, e.second);
    printf("\n");
    fflush(stdout);
}