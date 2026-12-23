class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0, cur = 0;
        vector<int> lastPos(26, -1);
        
        for (int i = 0; i < s.length(); ++i) {
            int c = s[i] - 'a';
            cur += i - lastPos[c];
            ans += cur;
            lastPos[c] = i;
        }
        
        return ans;
    }
};
