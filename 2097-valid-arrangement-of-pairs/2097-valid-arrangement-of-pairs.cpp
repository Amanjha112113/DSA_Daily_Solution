class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degreeDiff;
        
        adj.reserve(pairs.size());
        degreeDiff.reserve(pairs.size());

        for (const auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            degreeDiff[p[0]]++;
            degreeDiff[p[1]]--;
        }

        int startNode = pairs[0][0];
        for (const auto& [node, diff] : degreeDiff) {
            if (diff == 1) {
                startNode = node;
                break;
            }
        }

        vector<int> path;
        path.reserve(pairs.size() + 1);
        vector<int> st = {startNode};

        while (!st.empty()) {
            int curr = st.back();
            auto& neighbors = adj[curr];
            if (!neighbors.empty()) {
                int nextNode = neighbors.back();
                neighbors.pop_back();
                st.push_back(nextNode);
            } else {
                path.push_back(curr);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};