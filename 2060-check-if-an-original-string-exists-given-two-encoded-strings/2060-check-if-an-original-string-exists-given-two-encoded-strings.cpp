#include <algorithm>
#include <cctype>
#include <cstring>
#include <string>

using namespace std;

class Solution {
    int memo[41][41][2001];

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n = s1.size(), m = s2.size();
        if (i == n && j == m) {
            return diff == 0;
        }

        int& res = memo[i][j][diff + 1000];
        if (res != -1) {
            return res;
        }

        if (i < n && !isdigit(s1[i]) && diff < 0) {
            return res = dfs(s1, s2, i + 1, j, diff + 1);
        }

        if (j < m && !isdigit(s2[j]) && diff > 0) {
            return res = dfs(s1, s2, i, j + 1, diff - 1);
        }

        if (i < n && j < m && !isdigit(s1[i]) && !isdigit(s2[j]) && diff == 0) {
            return res = (s1[i] == s2[j]) && dfs(s1, s2, i + 1, j + 1, 0);
        }

        if (i < n && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < min(n, i + 3) && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + val)) {
                    return res = 1;
                }
            }
        }

        if (j < m && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < min(m, j + 3) && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - val)) {
                    return res = 1;
                }
            }
        }

        return res = 0;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(memo, -1, sizeof(memo));
        return dfs(s1, s2, 0, 0, 0);
    }
};
