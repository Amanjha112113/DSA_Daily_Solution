class Solution {
    struct DSU {
        vector<int> p, r;
        DSU(int n) : p(n), r(n, 0) {
            iota(p.begin(), p.end(), 0);
        }
        int find(int x) {
            return p[x] == x ? x : p[x] = find(p[x]);
        }
        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return;
            if (r[a] < r[b]) swap(a, b);
            p[b] = a;
            if (r[a] == r[b]) r[a]++;
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        DSU dsu(n);
        for (const auto& pr : pairs) {
            dsu.unite(pr[0], pr[1]);
        }

        unordered_map<int, vector<int>> compIdx;
        unordered_map<int, string> compChars;
        for (int i = 0; i < n; ++i) {
            int root = dsu.find(i);
            compIdx[root].push_back(i);
            compChars[root].push_back(s[i]);
        }

        for (auto& [root, idxs] : compIdx) {
            auto& chars = compChars[root];
            sort(idxs.begin(), idxs.end());
            sort(chars.begin(), chars.end());
            for (size_t k = 0; k < idxs.size(); ++k) {
                s[idxs[k]] = chars[k];
            }
        }

        return s;
    }
};