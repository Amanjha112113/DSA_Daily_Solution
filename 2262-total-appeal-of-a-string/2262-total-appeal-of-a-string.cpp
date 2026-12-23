class Solution {
public:
    long long appealSum(string s) {
        vector<int> lastPos(26, -1);
        long long totalAppeal = 0;
        long long currAppeal = 0;

        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - 'a';
            currAppeal += i - lastPos[c];
            lastPos[c] = i;
            totalAppeal += currAppeal;
        }

        return totalAppeal;
    }
};