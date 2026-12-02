/*

675. Cut Off Trees for Golf Event

You are asked to cut off all the trees in a forest for a golf event. The forest is represented as an m x n matrix. In this matrix:

- 0 means the cell cannot be walked through.
- 1 represents an empty cell that can be walked through.
- A number greater than 1 represents a tree in a cell that can be walked through, and this number is the tree's height.

In one step, you can walk in any of the four directions: north, east, south, and west. If you are standing in a cell with a tree, you can choose whether to cut it off.

You must cut off the trees in order from shortest to tallest. When you cut off a tree, the value at its cell becomes 1 (an empty cell).

Starting from the point (0, 0), return the minimum steps you need to walk to cut off all the trees. If you cannot cut off all the trees, return -1.

Note: The input is generated such that no two trees have the same height, and there is at least one tree needs to be cut off.

*/

class Solution {
private:
    int bfs(std::vector<std::vector<int>>& forest, int sr, int sc, int tr, int tc) {
        int m = forest.size();
        int n = forest[0].size();
        
        std::vector<std::vector<int>> dist(m, std::vector<int>(n, -1));
        std::queue<std::pair<int, int>> q;
        
        q.push({sr, sc});
        dist[sr][sc] = 0;
        
        int directions[5] = {-1, 0, 1, 0, -1};
        
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            if (r == tr && c == tc) {
                return dist[r][c];
            }

            for (int i = 0; i < 4; i++) {
                int nr = r + directions[i];
                int nc = c + directions[i + 1];

                if (nr < 0 || nr >= m || nc < 0 || nc >= n) {
                    continue;
                }

                if (forest[nr][nc] == 0 || dist[nr][nc] != -1) {
                    continue;
                }

                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
        
        return -1;
    }
public:
    int cutOffTree(vector<vector<int>>& forest) {
        int m = forest.size();
        int n = forest[0].size();

        if (forest[0][0] == 0) {
            return -1;
        }

        std::vector<std::tuple<int, int, int>> trees;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (forest[r][c] > 1) {
                    trees.push_back({forest[r][c], r, c});
                }
            }
        }

        std::sort(trees.begin(), trees.end());

        int result = 0;
        int sr = 0;
        int sc = 0;

        for (auto [height, r, c] : trees) {
            int steps = bfs(forest, sr, sc, r, c);

            if (steps == -1) {
                return -1;
            }

            result += steps;
            forest[r][c] = 1;

            sr = r;
            sc = c;
        }

        return result;
    }
};