
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        int start = pairs[0][0];

        for (auto& [node, diff] : degree) {
            if (diff == 1) {
                start = node;
                break;
            }
        }

        vector<int> path;

        function<void(int)> dfs = [&](int node) {
            while (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();
                dfs(next);
            }
            path.push_back(node);
        };

        dfs(start);
        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};
