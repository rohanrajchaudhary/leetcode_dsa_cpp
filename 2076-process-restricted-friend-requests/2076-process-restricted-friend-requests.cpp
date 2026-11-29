class Solution {
private:
    vector<int> parent;
    vector<int> groupSize;

    int findRoot(int person) {
        if (parent[person] != person) {
            parent[person] = findRoot(parent[person]);
        }
        return parent[person];
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        groupSize.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;
        result.reserve(requests.size());

        for (int i = 0; i < requests.size(); i++) {
            int rootU = findRoot(requests[i][0]);
            int rootV = findRoot(requests[i][1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool allowed = true;

            for (int j = 0; j < restrictions.size(); j++) {
                int rootX = findRoot(restrictions[j][0]);
                int rootY = findRoot(restrictions[j][1]);

                if ((rootX == rootU && rootY == rootV) ||
                    (rootX == rootV && rootY == rootU)) {
                    allowed = false;
                    break;
                }
            }

            result.push_back(allowed);

            if (allowed) {
                if (groupSize[rootU] < groupSize[rootV]) {
                    swap(rootU, rootV);
                }

                parent[rootV] = rootU;
                groupSize[rootU] += groupSize[rootV];
            }
        }

        return result;
    }
};