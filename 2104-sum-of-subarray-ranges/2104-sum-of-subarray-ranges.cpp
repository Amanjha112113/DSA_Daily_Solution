class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long ans = 0;
        stack<int> st;

        // 1. Add contribution of each element as subarray minimum (subtracted)
        for (int right = 0; right <= n; ++right) {
            while (!st.empty() && (right == n || nums[st.top()] >= nums[right])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                ans -= (long long)nums[mid] * (mid - left) * (right - mid);
            }
            st.push(right);
        }

        while (!st.empty()) st.pop();

        // 2. Add contribution of each element as subarray maximum (added)
        for (int right = 0; right <= n; ++right) {
            while (!st.empty() && (right == n || nums[st.top()] <= nums[right])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                ans += (long long)nums[mid] * (mid - left) * (right - mid);
            }
            st.push(right);
        }

        return ans;
    }
};