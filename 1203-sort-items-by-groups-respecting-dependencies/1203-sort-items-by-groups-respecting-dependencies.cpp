#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        int totalGroups = nextGroupId;
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndeg(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndeg(totalGroups, 0);

        for (int i = 0; i < n; ++i) {
            for (int prev : beforeItems[i]) {
                itemAdj[prev].push_back(i);
                itemIndeg[i]++;

                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        auto topoSort = [](const vector<vector<int>>& adj, vector<int>& indeg, int numNodes) -> vector<int> {
            queue<int> q;
            for (int u = 0; u < numNodes; ++u) {
                if (indeg[u] == 0) {
                    q.push(u);
                }
            }

            vector<int> order;
            order.reserve(numNodes);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : adj[u]) {
                    if (--indeg[v] == 0) {
                        q.push(v);
                    }
                }
            }

            return (int)order.size() == numNodes ? order : vector<int>{};
        };

        vector<int> sortedItems = topoSort(itemAdj, itemIndeg, n);
        if (sortedItems.empty()) return {};

        vector<int> sortedGroups = topoSort(groupAdj, groupIndeg, totalGroups);
        if (sortedGroups.empty()) return {};

        vector<vector<int>> groupedItems(totalGroups);
        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
