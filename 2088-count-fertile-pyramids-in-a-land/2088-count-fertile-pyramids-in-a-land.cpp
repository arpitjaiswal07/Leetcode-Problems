#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        auto countRegular = [](vector<vector<int>> dp) {
            int m = dp.size();
            int n = dp[0].size();
            int total = 0;

            for (int i = m - 2; i >= 0; --i) {
                for (int j = 1; j < n - 1; ++j) {
                    if (dp[i][j] == 1) {
                        dp[i][j] = 1 + min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]});
                        total += dp[i][j] - 1;
                    }
                }
            }
            return total;
        };

        int regular = countRegular(grid);
        reverse(grid.begin(), grid.end());
        int inverse = countRegular(grid);

        return regular + inverse;
    }
};
