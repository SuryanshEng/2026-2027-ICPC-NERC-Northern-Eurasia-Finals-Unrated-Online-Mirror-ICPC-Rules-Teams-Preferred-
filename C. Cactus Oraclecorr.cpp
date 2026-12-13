#pragma GCC optimize("O3,unroll-loops")
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;

int n, q_cnt = 0;

int ask(int p, const vector<pair<int, int>>& edges) {
    ++q_cnt;
    cout << "? " << p << " " << edges.size();
    for (auto [u, v] : edges) cout << " " << u << " " << v;
    cout << '\n';
    cout.flush();
    int res;
    if (!(cin >> res) || res == -1) exit(0);
    return res;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    if (!(cin >> n)) return 0;

    mt19937 rng(42);
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    shuffle(ord.begin(), ord.end(), rng);

    int r = ord[0];
    vector<int> others(ord.begin() + 1, ord.end());

    auto query_subset = [&](int p, int v, const vector<int>& sub) {
        vector<pair<int, int>> e;
        e.reserve(sub.size());
        for (int u : sub) e.emplace_back(v, u);
        return ask(p, e);
    };

    vector<int> anc;
    for (int v : others) {
        vector<int> cand;
        for (int u : others) {
            if (u != v) cand.push_back(u);
        }
        int sz = (int)cand.size();
        vector<int> pref_id(sz + 1, 0);
        int cur = 0;
        for (int i = 0; i < sz; ++i) {
            ask(cur, {{v, cand[i]}});
            cur = q_cnt;
            pref_id[i + 1] = cur;
        }
        if (ask(cur, {{v, r}}) == 1) {
            anc.push_back(v);
            continue;
        }
        int lo = 0, hi = sz - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            vector<pair<int, int>> e;
            e.reserve(sz - mid);
            for (int i = mid + 1; i < sz; ++i) e.emplace_back(v, cand[i]);
            e.emplace_back(v, r);
            if (ask(pref_id[mid], e) == 1) lo = mid + 1;
            else hi = mid;
        }
        anc.push_back(cand[lo]);
    }

    vector<pair<int, int>> ans;
    ans.reserve(n - 1);

    vector<int> active;
    for (int v : anc) {
        int l = 0, r_idx = (int)active.size();
        while (l < r_idx) {
            int mid = (l + r_idx) >> 1;
            vector<int> sub(active.begin(), active.begin() + mid + 1);
            if (query_subset(0, v, sub) == 1) l = mid + 1;
            else r_idx = mid;
        }
        active.insert(active.begin() + l, v);
    }

    vector<int> path = {r};
    for (int v : active) {
        int lo = 0, hi = (int)path.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            if (ask(0, {{v, path[mid]}, {v, r}}) == 1) lo = mid;
            else hi = mid - 1;
        }
        ans.emplace_back(v, path[lo]);
        path.insert(path.begin() + lo + 1, v);
    }

    vector<bool> is_anc(n + 1, false);
    is_anc[r] = true;
    for (int v : anc) is_anc[v] = true;

    vector<int> rem;
    for (int i = 1; i <= n; ++i) {
        if (!is_anc[i]) rem.push_back(i);
    }

    for (int u : rem) {
        int lo = 0, hi = (int)path.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            if (ask(0, {{u, path[mid]}, {u, r}}) == 1) lo = mid;
            else hi = mid - 1;
        }
        ans.emplace_back(u, path[lo]);
    }

    cout << "!";
    for (auto [u, v] : ans) cout << " " << u << " " << v;
    cout << '\n';
    cout.flush();
    int ver;
    cin >> ver;
    return 0;
}