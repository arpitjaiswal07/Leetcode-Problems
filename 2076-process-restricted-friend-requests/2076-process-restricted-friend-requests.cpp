#include <numeric>
#include <utility>
#include <vector>

using namespace std;

class UnionFind {
public:
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return;

        if (rank[ra] < rank[rb]) {
            swap(ra, rb);
        }
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) {
            rank[ra]++;
        }
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        UnionFind uf(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int pu = uf.find(req[0]);
            int pv = uf.find(req[1]);
            bool allowed = true;

            if (pu != pv) {
                for (const auto& res : restrictions) {
                    int px = uf.find(res[0]);
                    int py = uf.find(res[1]);
                    if ((pu == px && pv == py) || (pu == py && pv == px)) {
                        allowed = false;
                        break;
                    }
                }
            }

            ans.push_back(allowed);
            if (allowed && pu != pv) {
                uf.unite(pu, pv);
            }
        }

        return ans;
    }
};
