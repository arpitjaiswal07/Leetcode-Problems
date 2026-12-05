class Solution {
public:
    std::string resultingString(std::string s) {
        std::string ans;
        ans.reserve(s.size());

        for (char ch : s) {
            if (!ans.empty()) {
                int diff = std::abs(ans.back() - ch);
                if (diff == 1 || diff == 25) {
                    ans.pop_back();
                    continue;
                }
            }
            ans.push_back(ch);
        }
        return ans;
    }
};
