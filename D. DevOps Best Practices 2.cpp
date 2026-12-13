#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, set<string>> m;
    while (n--) {
        string u;
        int f;
        cin >> u >> f;
        while (f--) {
            string p;
            cin >> p;
            m[p].insert(u);
        }
    }
    vector<string> r;
    for (auto &[p, s] : m)
        if (s.size() > 1) r.push_back(p);
    printf("%d\n", (int)r.size());
    for (auto &p : r) puts(p.c_str());
}