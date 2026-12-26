class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> c(101, 0);
        
        for(int b : bulbs) {
            c[b]++;
        }
        
        vector<int>res;
        for(int i = 1; i <= 100; ++i){
            if(c[i] % 2 != 0) {
                res.push_back(i);
            }
        }
        return res;
    }
};