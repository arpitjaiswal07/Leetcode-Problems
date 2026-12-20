#include <vector>
#include <stack>
#include <limits>

class Solution {
public:
    long long subArrayRanges(std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());

        auto sumSubarrayMins = [&]() -> long long {
            std::stack<int> st;
            long long total = 0;
            for (int i = 0; i <= n; ++i) {
                long long cur = (i < n) ? static_cast<long long>(nums[i])
                                        : std::numeric_limits<long long>::min();
                while (!st.empty() && static_cast<long long>(nums[st.top()]) >= cur) {
                    int mid = st.top();
                    st.pop();
                    int left = st.empty() ? -1 : st.top();
                    int right = i;
                    total += static_cast<long long>(nums[mid]) * (mid - left) * (right - mid);
                }
                st.push(i);
            }
            return total;
        };

        auto sumSubarrayMaxs = [&]() -> long long {
            std::stack<int> st;
            long long total = 0;
            for (int i = 0; i <= n; ++i) {
                long long cur = (i < n) ? static_cast<long long>(nums[i])
                                        : std::numeric_limits<long long>::max();
                while (!st.empty() && static_cast<long long>(nums[st.top()]) <= cur) {
                    int mid = st.top();
                    st.pop();
                    int left = st.empty() ? -1 : st.top();
                    int right = i;
                    total += static_cast<long long>(nums[mid]) * (mid - left) * (right - mid);
                }
                st.push(i);
            }
            return total;
        };

        return sumSubarrayMaxs() - sumSubarrayMins();
    }
};
