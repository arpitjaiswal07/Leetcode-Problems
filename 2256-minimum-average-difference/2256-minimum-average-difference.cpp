class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long prefix = 0;
        long long suffix = 0;
        for (int x : nums) suffix += x;

        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; ++i) {
            prefix += nums[i];
            suffix -= nums[i];

            long long leftAvg = prefix / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : suffix / (n - 1 - i);
            long long diff = llabs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }
        return ans;
    }
};
