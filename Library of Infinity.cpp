#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 25];
size_t ilen = 0, ipos = 0;
inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') x = x * 10 + (c - '0'), c = gc();
    return x;
}

int main() {
    int t = readInt();
    while (t--) {
        int n = readInt();
        vector<int> offA(n + 1, 0), offB(n + 1, 0), arrA, arrB;
        for (int r = 0; r < n; r++) {
            int a = readInt();
            for (int i = 0; i < a; i++) arrA.push_back(readInt());
            offA[r + 1] = arrA.size();
        }
        for (int r = 0; r < n; r++) {
            int b = readInt();
            for (int i = 0; i < b; i++) arrB.push_back(readInt());
            offB[r + 1] = arrB.size();
        }
        bool ok = true;
        vector<int> rho(n, 0);
        for (int r = 0; r < n && ok; r++) {
            int a = offA[r + 1] - offA[r], b = offB[r + 1] - offB[r];
            if (a != b) { ok = false; break; }
            int p = -1;
            for (int u = 0; u < a; u++)
                if (arrA[offA[r] + u] == arrB[offB[r]]) { p = u; break; }
            if (p < 0) { ok = false; break; }
            for (int i = 0; i < a; i++)
                if (arrB[offB[r] + i] != arrA[offA[r] + (p + i) % a]) { ok = false; break; }
            rho[r] = p;
        }
        if (!ok) { puts("-1"); continue; }
        vector<int> vals = arrA;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int V = vals.size(), N = V + n;
        vector<int> id(arrA.size());
        for (size_t i = 0; i < arrA.size(); i++)
            id[i] = lower_bound(vals.begin(), vals.end(), arrA[i]) - vals.begin();
        vector<vector<pair<int, int>>> adj(N);
        for (int r = 0; r < n; r++)
            for (int u = offA[r]; u < offA[r + 1]; u++) {
                int b = (u - offA[r]) < rho[r];
                adj[id[u]].push_back({V + r, -b});
                adj[V + r].push_back({id[u], b});
            }
        const long long UN = LLONG_MIN;
        vector<long long> val(N, UN);
        vector<int> comp(N, -1), q;
        int cc = 0;
        for (int s = 0; s < N && ok; s++) {
            if (val[s] != UN) continue;
            val[s] = 0;
            comp[s] = cc;
            q.clear();
            q.push_back(s);
            for (size_t i = 0; i < q.size() && ok; i++) {
                int u = q[i];
                for (auto [to, d] : adj[u]) {
                    if (val[to] == UN) {
                        val[to] = val[u] + d;
                        comp[to] = cc;
                        q.push_back(to);
                    } else if (val[to] != val[u] + d) {
                        ok = false;
                        break;
                    }
                }
            }
            cc++;
        }
        if (!ok) { puts("-1"); continue; }
        vector<vector<int>> g(V);
        vector<int> indeg(V, 0);
        for (int r = 0; r < n; r++)
            for (int u = offA[r]; u + 1 < offA[r + 1]; u++) {
                int x = id[u], z = id[u + 1];
                if (val[x] == val[z]) {
                    g[x].push_back(z);
                    indeg[z]++;
                }
            }
        vector<int> st;
        vector<char> removed(V, 0);
        for (int i = 0; i < V; i++)
            if (!indeg[i]) st.push_back(i);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            removed[u] = 1;
            for (int z : g[u])
                if (--indeg[z] == 0) st.push_back(z);
        }
        vector<char> hasF(cc, 0);
        vector<long long> fv(cc, 0);
        for (int i = 0; i < V && ok; i++)
            if (!removed[i]) {
                int c = comp[i];
                if (!hasF[c]) hasF[c] = 1, fv[c] = val[i];
                else if (fv[c] != val[i]) ok = false;
            }
        if (!ok) { puts("-1"); continue; }
        vector<pair<int, long long>> bv(V);
        for (int i = 0; i < V; i++) bv[i] = {comp[i], val[i]};
        sort(bv.begin(), bv.end());
        long long ans = 0;
        for (int i = 0; i < V;) {
            int j = i;
            while (j < V && bv[j].first == bv[i].first) j++;
            long long c = hasF[bv[i].first] ? fv[bv[i].first] : bv[(i + j) / 2].second;
            for (int k = i; k < j; k++) ans += llabs(bv[k].second - c);
            i = j;
        }
        printf("%lld\n", ans);
    }
}