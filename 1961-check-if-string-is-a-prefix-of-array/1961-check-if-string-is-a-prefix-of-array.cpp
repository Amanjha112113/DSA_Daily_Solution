class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string t = "";
        for (const string& w : words) {
            t += w;
            if (t == s) return true;
            if (t.length() > s.length()) return false;
        }
        return false;
    }
};