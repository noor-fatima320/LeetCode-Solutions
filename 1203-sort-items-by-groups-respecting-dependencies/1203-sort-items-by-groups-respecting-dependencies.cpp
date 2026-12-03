
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        
        // Assign unique groups to items having group -1
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build item and group dependency graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort function
        auto topoSort = [](vector<vector<int>>& graph, vector<int>& indegree) {
            vector<int> result;
            queue<int> q;

            for (int i = 0; i < (int)indegree.size(); i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                result.push_back(node);

                for (int next : graph[node]) {
                    indegree[next]--;

                    if (indegree[next] == 0) {
                        q.push(next);
                    }
                }
            }

            if (result.size() != graph.size()) {
                return vector<int>();
            }

            return result;
        };

        // Sort groups
        vector<int> sortedGroups = topoSort(groupGraph, groupIndegree);

        if (sortedGroups.empty() && m > 0) {
            return {};
        }

        // Sort items
        vector<int> sortedItems = topoSort(itemGraph, itemIndegree);

        if (sortedItems.size() != n) {
            return {};
        }

        // Group items according to sorted group order
        vector<vector<int>> groupedItems(m);

        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};
