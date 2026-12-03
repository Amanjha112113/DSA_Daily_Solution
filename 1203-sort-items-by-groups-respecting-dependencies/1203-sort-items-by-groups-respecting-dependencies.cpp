#include <queue>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGrp = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGrp++;
            }
        }
        int totalGroups = nextGrp;

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndeg(n, 0);

        vector<unordered_set<int>> grpAdjSet(totalGroups);
        vector<int> grpIndeg(totalGroups, 0);

        for (int v = 0; v < n; ++v) {
            int gv = group[v];
            for (int u : beforeItems[v]) {
                itemAdj[u].push_back(v);
                ++itemIndeg[v];

                int gu = group[u];
                if (gu != gv && grpAdjSet[gu].insert(gv).second) {
                    ++grpIndeg[gv];
                }
            }
        }

        auto topoSort = [](int numNodes, const auto& adj, vector<int>& indeg) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < numNodes; ++i) {
                if (indeg[i] == 0) {
                    q.push(i);
                }
            }
            vector<int> order;
            order.reserve(numNodes);
            while (!q.empty()) {
                int curr = q.front();
                q.pop();
                order.push_back(curr);
                for (int nxt : adj[curr]) {
                    if (--indeg[nxt] == 0) {
                        q.push(nxt);
                    }
                }
            }
            return (static_cast<int>(order.size()) == numNodes) ? order : vector<int>{};
        };

        vector<vector<int>> grpAdj(totalGroups);
        for (int g = 0; g < totalGroups; ++g) {
            grpAdj[g].assign(grpAdjSet[g].begin(), grpAdjSet[g].end());
        }

        vector<int> groupOrder = topoSort(totalGroups, grpAdj, grpIndeg);
        if (groupOrder.empty()) {
            return {};
        }

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndeg);
        if (itemOrder.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};