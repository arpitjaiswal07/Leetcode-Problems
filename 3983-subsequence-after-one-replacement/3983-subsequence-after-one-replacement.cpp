class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        vector<int> pref(m, -1);
        int j = 0;
        for (int i = 0; i < m; ++i) {
            while (j < n && t[j] != s[i]) {
                ++j;
            }
            if (j == n) break;
            pref[i] = j++;
        }

        if (pref[m - 1] != -1) return true;

        vector<int> suff(m, -1);
        j = n - 1;
        for (int i = m - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j < 0) break;
            suff[i] = j--;
        }

        for (int k = 0; k < m; ++k) {
            int left_idx = (k > 0) ? pref[k - 1] : -1;
            if (k > 0 && left_idx == -1) continue;

            int right_idx = (k + 1 < m) ? suff[k + 1] : n;
            if (k + 1 < m && right_idx == -1) continue;

            if (right_idx - left_idx >= 2) return true;
        }

        return false;
    }
};
