#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll P = 1000000007LL;

ll pw(ll b, ll e) {
    ll r = 1;
    b %= P;
    while (e) {
        if (e & 1) r = r * b % P;
        b = b * b % P;
        e >>= 1;
    }
    return r;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        map<ll, int> cnt;
        for (int i = 0; i < n; i++) {
            ll x;
            scanf("%lld", &x);
            cnt[x]++;
        }
        vector<ll> v = {0};
        vector<int> c = {cnt.count(0) ? cnt[0] : 0};
        for (auto &[val, k] : cnt)
            if (val) { v.push_back(val); c.push_back(k); }
        int m = v.size();
        vector<vector<char>> adj(m, vector<char>(m, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < m; j++)
                if (i != j) {
                    ll d = (v[j] - v[i] + P) % P;
                    adj[i][j] = pw(d, (P - 1) / 2) == 1;
                }
        auto bfs = [&](bool rev) {
            vector<char> vis(m, 0);
            vector<int> q = {0};
            vis[0] = 1;
            for (size_t i = 0; i < q.size(); i++)
                for (int j = 0; j < m; j++)
                    if (!vis[j] && (rev ? adj[j][q[i]] : adj[q[i]][j])) {
                        vis[j] = 1;
                        q.push_back(j);
                    }
            return vis;
        };
        auto R = bfs(false), Q = bfs(true);
        bool ok = true;
        for (int i = 0; i < m; i++) if (!R[i]) ok = false;
        if (!ok) { puts("-1"); continue; }
        vector<int> cyc = {0}, outside, rest;
        for (int i = 1; i < m; i++) (Q[i] ? outside : rest).push_back(i);
        while (!outside.empty()) {
            int sz = cyc.size();
            bool found = false;
            for (size_t wi = 0; wi < outside.size() && !found; wi++) {
                int w = outside[wi];
                for (int i = 0; i < sz; i++) {
                    int u = cyc[i], x = cyc[(i + 1) % sz];
                    if (adj[u][w] && adj[w][x]) {
                        cyc.insert(cyc.begin() + i + 1, w);
                        outside.erase(outside.begin() + wi);
                        found = true;
                        break;
                    }
                }
            }
            if (found) continue;
            int c0 = cyc[0];
            for (size_t a = 0; a < outside.size() && !found; a++) {
                int w = outside[a];
                if (!adj[c0][w]) continue;
                for (size_t b = 0; b < outside.size(); b++) {
                    int z = outside[b];
                    if (adj[c0][z] || !adj[w][z]) continue;
                    cyc.insert(cyc.begin() + 1, {w, z});
                    outside.erase(remove(outside.begin(), outside.end(), w), outside.end());
                    outside.erase(remove(outside.begin(), outside.end(), z), outside.end());
                    found = true;
                    break;
                }
            }
        }
        vector<int> path;
        for (int w : rest) {
            if (path.empty() || adj[w][path[0]]) {
                path.insert(path.begin(), w);
            } else if (adj[path.back()][w]) {
                path.push_back(w);
            } else {
                for (size_t i = 0; i + 1 < path.size(); i++)
                    if (adj[path[i]][w] && adj[w][path[i + 1]]) {
                        path.insert(path.begin() + i + 1, w);
                        break;
                    }
            }
        }
        vector<int> order = cyc;
        for (int w : path) order.push_back(w);
        ll prev = 0;
        vector<ll> res;
        for (int node : order) {
            for (int k = 0; k < c[node]; k++) {
                ll d = (v[node] - prev + P) % P;
                res.push_back(d ? pw(d, (P + 1) / 4) : 0);
                prev = v[node];
            }
        }
        for (ll x : res) printf("%lld ", x);
        puts("");
    }
}