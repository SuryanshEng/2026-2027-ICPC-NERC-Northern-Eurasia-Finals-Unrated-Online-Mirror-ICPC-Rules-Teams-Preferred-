#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    mt19937 rng(712367);
    while (t--) {
        int n;
        scanf("%d", &n);
        int S = n - 1;
        vector<vector<int>> s(n);
        vector<vector<char>> has(n, vector<char>(S, 0));
        for (int i = 0; i < n; i++) {
            int k;
            scanf("%d", &k);
            s[i].resize(k);
            for (auto &x : s[i]) {
                scanf("%d", &x);
                x--;
                has[i][x] = 1;
            }
        }
        vector<int> G(n);
        iota(G.begin(), G.end(), 0);
        auto uni = [&](int skip) {
            vector<char> mk(S, 0);
            int c = 0;
            for (int x : G)
                if (x != skip)
                    for (int st : s[x])
                        if (!mk[st]) mk[st] = 1, c++;
            return c;
        };
        for (int g = 0; g < n; g++) {
            if (find(G.begin(), G.end(), g) == G.end()) continue;
            if ((int)G.size() - 1 > uni(g)) G.erase(find(G.begin(), G.end(), g));
        }
        bool done = false;
        for (int att = 0; att < 20000 && !done; att++) {
            vector<int> side(n, -1), ca(S, 0), cb(S, 0);
            int st = G[rng() % G.size()];
            side[st] = 0;
            for (int x : s[st]) ca[x]++;
            bool ok = true;
            while (true) {
                vector<int> miss;
                for (int q = 0; q < S; q++)
                    if ((ca[q] > 0) != (cb[q] > 0)) miss.push_back(q);
                if (miss.empty()) break;
                int tq = miss[rng() % miss.size()];
                int need = ca[tq] > 0 ? 1 : 0;
                vector<int> cand;
                for (int x : G)
                    if (side[x] < 0 && has[x][tq]) cand.push_back(x);
                if (cand.empty()) { ok = false; break; }
                int c = cand[rng() % cand.size()];
                side[c] = need;
                for (int x : s[c]) (need ? cb[x] : ca[x])++;
            }
            if (!ok) continue;
            vector<int> A, B;
            for (int x = 0; x < n; x++) {
                if (side[x] == 0) A.push_back(x + 1);
                if (side[x] == 1) B.push_back(x + 1);
            }
            printf("%d", (int)A.size());
            for (int x : A) printf(" %d", x);
            printf("\n%d", (int)B.size());
            for (int x : B) printf(" %d", x);
            printf("\n");
            done = true;
        }
        if (!done) puts("-1");
    }
}
