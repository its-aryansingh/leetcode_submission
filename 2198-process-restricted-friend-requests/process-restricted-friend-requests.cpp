#include <vector>
#include <numeric>

using namespace std;

class Solution {
    vector<int> parent, rank_arr;

    int find(int i) {
        if (parent[i] != i)
            parent[i] = find(parent[i]);
        return parent[i];
    }

    void unite(int rootU, int rootV) {
        if (rank_arr[rootU] < rank_arr[rootV]) {
            parent[rootU] = rootV;
        } else if (rank_arr[rootU] > rank_arr[rootV]) {
            parent[rootV] = rootU;
        } else {
            parent[rootV] = rootU;
            rank_arr[rootU]++;
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank_arr.assign(n, 0);

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool valid = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);
                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                unite(rootU, rootV);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};
