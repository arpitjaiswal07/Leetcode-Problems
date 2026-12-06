class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> inDeg, outDeg;

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            graph[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [node, _] : graph) {
            if (outDeg[node] - inDeg[node] == 1) {
                start = node;
                break;
            }
        }

        vector<vector<int>> result;
        
        auto dfs = [&](auto& self, int u) -> void {
            auto& neighbors = graph[u];
            while (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                self(self, v);
                result.push_back({u, v});
            }
        };

        dfs(dfs, start);
        reverse(result.begin(), result.end());
        return result;
    }
};
