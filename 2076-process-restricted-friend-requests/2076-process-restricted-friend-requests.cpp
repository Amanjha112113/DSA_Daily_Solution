class Solution {
    vector<int> parent;
    
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        
        vector<bool> ans;
        ans.reserve(requests.size());
        
        for (const auto& req : requests) {
            int pu = find(req[0]);
            int pv = find(req[1]);
            
            if (pu == pv) {
                ans.push_back(true);
                continue;
            }
            
            bool valid = true;
            for (const auto& res : restrictions) {
                int px = find(res[0]);
                int py = find(res[1]);
                if ((pu == px && pv == py) || (pu == py && pv == px)) {
                    valid = false;
                    break;
                }
            }
            
            if (valid) {
                parent[pu] = pv;
            }
            ans.push_back(valid);
        }
        
        return ans;
    }
};