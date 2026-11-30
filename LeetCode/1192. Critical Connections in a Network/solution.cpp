/*

1192. Critical Connections in a Network

There are n servers numbered from 0 to n - 1 connected by undirected server-to-server connections forming a network where connections[i] = [ai, bi] represents a connection between servers ai and bi. Any server can reach other servers directly or indirectly through the network.

A critical connection is a connection that, if removed, will make some servers unable to reach some other server.

Return all critical connections in the network in any order.

Example 1:


Input: n = 4, connections = [[0,1],[1,2],[2,0],[1,3]]
Output: [[1,3]]
Explanation: [[3,1]] is also accepted.

Example 2:

Input: n = 2, connections = [[0,1]]
Output: [[0,1]]

*/

class Solution {
private:
    std::vector<std::vector<int>> graph;
    std::vector<int> disc;
    std::vector<int> low;
    
    std::vector<std::vector<int>> res;
    
    int timer = 0;
    
    void dfs(int u, int parent) {
        disc[u] = low[u] = timer++;

        for (int v : graph[u]) {
            if (v == parent) { continue; }
            
            if (disc[v] == -1) {
                dfs(v, u);
                
                low[u] = min(low[u], low[v]);
                
                if (low[v] > disc[u]) {
                    res.push_back({ u, v });
                }
            } else {
                low[u] = min(low[u], disc[v]);
            }
        }
    }
    
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        graph.assign(n, {});

        disc.assign(n, -1);
        low.assign(n, -1);
        
        for (auto& edge : connections) {
            int u = edge[0];
            int v = edge[1];
            
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
        
        dfs(0, -1);
        
        return res;
    }
};