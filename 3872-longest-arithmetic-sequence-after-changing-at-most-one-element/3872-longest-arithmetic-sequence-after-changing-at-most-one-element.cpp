class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;
        
        vector<int> prefix(n, 2), suffix(n, 2);
        prefix[0] = 1;
        suffix[n - 1] = 1;
        
        for (int idx = 2; idx < n; ++idx) {
            if (nums[idx] - nums[idx - 1] == nums[idx - 1] - nums[idx - 2]) {
                prefix[idx] = prefix[idx - 1] + 1;
            }
        }
        
        for (int idx = n - 3; idx >= 0; --idx) {
            if (nums[idx + 1] - nums[idx] == nums[idx + 2] - nums[idx + 1]) {
                suffix[idx] = suffix[idx + 1] + 1;
            }
        }
        
        int best = max(suffix[1] + 1, prefix[n - 2] + 1);
        
        for (int idx = 1; idx < n - 1; ++idx) {
            int prevIdx = idx - 1;
            int nextIdx = idx + 1;
            best = max({best, prefix[prevIdx] + 1, suffix[nextIdx] + 1});
            
            long long gap = (long long)nums[nextIdx] - nums[prevIdx];
            if (gap % 2 == 0) {
                long long step = gap / 2;
                int combined = 3;
                if (prevIdx > 0 && (long long)nums[prevIdx] - nums[prevIdx - 1] == step) {
                    combined += prefix[prevIdx] - 1;
                }
                if (nextIdx < n - 1 && (long long)nums[nextIdx + 1] - nums[nextIdx] == step) {
                    combined += suffix[nextIdx] - 1;
                }
                best = max(best, combined);
            }
        }
        
        return best;
    }
};
