#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
 
        long long ab = std::lcm(A, B);
        long long bc = std::lcm(B, C);
        long long ac = std::lcm(A, C);
        long long abc = std::lcm(ab, C);

        auto countUgly = [&](long long x) -> long long {
            return (x / A) + (x / B) + (x / C)
                 - (x / ab) - (x / bc) - (x / ac)
                 + (x / abc);
        };

        long long left = 1, right = 2e9;
        while (left < right) {
            long long mid = left + (right - left) / 2;
            if (countUgly(mid) >= n) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        return static_cast<int>(left);
    }
};
