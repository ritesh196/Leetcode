
class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& graph,
                                vector<int>& indegree) {
        queue<int> q;
        
        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (order.size() != graph.size())
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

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

        vector<int> groupOrder =
            topologicalSort(groupGraph, groupIndegree);

        if (groupOrder.empty() && m > 0)
            return {};

        vector<int> itemOrder =
            topologicalSort(itemGraph, itemIndegree);

        if (itemOrder.empty() && n > 0)
            return {};

        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> result;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
