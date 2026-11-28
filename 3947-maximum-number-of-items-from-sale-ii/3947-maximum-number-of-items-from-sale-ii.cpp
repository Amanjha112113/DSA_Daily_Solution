class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        int minPrice = INT_MAX;

        for (const auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        vector<int> multCount(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                multCount[f] += freq[m];
            }
        }

        vector<pair<int, int>> sortedItems;
        sortedItems.reserve(n);
        for (const auto& item : items) {
            int gain = multCount[item[0]] - 1;
            if (gain > 0) {
                sortedItems.push_back({item[1], gain});
            }
        }

        sort(sortedItems.begin(), sortedItems.end());

        long long remBudget = budget;
        long long boostedItems = 0;
        long long bestTotal = remBudget / minPrice;

        for (auto& [price, gain] : sortedItems) {
            if (price >= 2LL * minPrice || remBudget < price) {
                break;
            }
            long long take = min((long long)gain, remBudget / price);
            remBudget -= take * price;
            boostedItems += take * 2;
            bestTotal = max(bestTotal, boostedItems + remBudget / minPrice);
        }

        return (int)bestTotal;
    }
};