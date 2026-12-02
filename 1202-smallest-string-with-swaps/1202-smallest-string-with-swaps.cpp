class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](auto& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }
            return parent[x];
        };

        for (const auto& p : pairs) {
            int ra = find(find, p[0]);
            int rb = find(find, p[1]);
            if (ra != rb) {
                parent[rb] = ra;
            }
        }

        unordered_map<int, string> groups;
        for (int i = 0; i < n; ++i) {
            groups[find(find, i)].push_back(s[i]);
        }

        for (auto& [root, chars] : groups) {
            sort(chars.rbegin(), chars.rend());
        }

        for (int i = 0; i < n; ++i) {
            int root = find(find, i);
            s[i] = groups[root].back();
            groups[root].pop_back();
        }

        return s;
    }
};
