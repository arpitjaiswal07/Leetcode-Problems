class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pn(n + 1, 0), pc(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        for (int j = 1; j <= n; ++j) {
            for (int i = 0; i < j; ++i) {
                long long candidate = dp[i] 
                                    + pn[j] * (pc[j] - pc[i]) 
                                    + 1LL * k * (pc[n] - pc[i]);
                if (candidate < dp[j]) {
                    dp[j] = candidate;
                }
            }
        }

        return dp[n];
    }
};
