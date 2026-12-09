class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int m = s.size();
        int n = sub.size();
        if (n > m) return false;

        bool allowed[128][128] = {false};
        for (const auto& pair : mappings) {
            allowed[pair[0]][pair[1]] = true;
        }

        for (int i = 0; i <= m - n; ++i) {
            bool ok = true;
            for (int j = 0; j < n; ++j) {
                if (sub[j] != s[i + j] && !allowed[sub[j]][s[i + j]]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }

        return false;
    }
};
